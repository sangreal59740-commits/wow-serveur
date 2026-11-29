// Fonctions communes aux spés soutien (Soutiens.cpp, Pisteur.cpp...).
#pragma once

#include "ClassesModule.h"
#include "SoutiensData.h"

#include "Entities/Creature.h"
#include "Entities/Player.h"
#include "Entities/Totem.h"
#include "Entities/Unit.h"
#include "Globals/ObjectMgr.h"
#include "Groups/Group.h"
#include "Maps/Map.h"
#include "Server/WorldSession.h"
#include "Spells/Spell.h"
#include "Spells/SpellAuras.h"
#include "Spells/SpellMgr.h"
#include "Grids/GridNotifiers.h"
#include "Grids/GridNotifiersImpl.h"
#include "Grids/CellImpl.h"

#include <algorithm>
#include <cmath>

using namespace soutiens_data;

namespace cmangos_module
{
    static inline uint64 SRaw(Unit const* u) { return u->GetObjectGuid().GetRawValue(); }

    // allié touché par une aura de p, retrouvé même si p n'est plus sur une carte (déconnexion : GetMap() planterait)
    static inline Unit* SAllie(Player* p, uint64 g)
    {
        if (!p || g == SRaw(p))
            return nullptr;
        ObjectGuid og(g);
        if (p->IsInWorld())
            return p->GetMap()->GetUnit(og);
        if (og.IsPlayer())
        {
            Player* u = sObjectMgr.GetPlayer(og);
            return (u && u->IsInWorld()) ? u : nullptr;
        }
        return nullptr;
    }

    static inline uint32 SRank(Player const* p, const uint32_t* arr, uint32 n)
    {
        uint32 r = 0;
        for (uint32 i = 0; i < n; ++i)
            if (arr[i] && p->HasSpell(arr[i]))
                r = i + 1;
        return r;
    }

    // membres du groupe vivants à moins de `range` mètres de `center` (le joueur seul s'il n'a pas de groupe)
    static inline void SGroupe(Player* p, Unit* center, float range, std::vector<Player*>& out)
    {
        if (Group* g = p->GetGroup())
        {
            for (GroupReference* ref = g->GetFirstMember(); ref; ref = ref->next())
                if (Player* m = ref->getSource())
                    if (m->IsInWorld() && m->IsAlive() && m->GetMap() == p->GetMap() && center->IsWithinDistInMap(m, range))
                        out.push_back(m);
        }
        else if (p->IsAlive() && center->IsWithinDistInMap(p, range))
            out.push_back(p);
    }

    static inline void SEnnemis(Unit* center, Unit* caster, float range, std::vector<Unit*>& out)
    {
        std::list<Unit*> list;
        MaNGOS::AnyUnitInObjectRangeCheck check(center, range);
        MaNGOS::UnitListSearcher<MaNGOS::AnyUnitInObjectRangeCheck> searcher(list, check);
        Cell::VisitAllObjects(center, searcher, range);
        for (Unit* u : list)
            if (u && u != caster && u->IsAlive() && caster->CanAttack(u) &&
                !(u->GetTypeId() == TYPEID_UNIT && static_cast<Creature*>(u)->IsTotem()))
                out.push_back(u);
    }

    static inline bool SCritique(Spell* spell, Unit* victim)
    {
        if (!spell)
            return false;
        for (auto const& t : spell->GetTargetList())
            if (t.targetGUID == victim->GetObjectGuid())
                return t.isCrit;
        return false;
    }

    // aura posée par `caster` sur `u`, remplacée seulement si une valeur change
    static inline void SPose(Unit* u, Unit* caster, uint32 spellId, int32 b0, int32 b1 = 0, int32 b2 = 0)
    {
        if (SpellAuraHolder* h = u->GetSpellAuraHolder(spellId, caster->GetObjectGuid()))
        {
            int32 want[3] = { b0, b1, b2 };
            bool same = true;
            for (int i = 0; i < 3; ++i)
                if (Aura* a = h->GetAuraByEffectIndex(SpellEffectIndex(i)))
                    if (a->GetModifier()->m_amount != want[i])
                        same = false;
            if (same)
                return;
            u->RemoveAurasByCasterSpell(spellId, caster->GetObjectGuid());
        }
        caster->CastCustomSpell(u, spellId, &b0, &b1, &b2, TRIGGERED_OLD_TRIGGERED);
    }

    // rend de la ressource à un allié selon sa barre : rage (points), énergie (points) ou mana (% du maximum)
    static inline void SRessource(Player* from, Unit* to, int32 rage, int32 energie, int32 manaPct)
    {
        int32 bp = 0;
        uint32 sid = 0;
        switch (to->GetPowerType())
        {
            case POWER_RAGE: bp = rage * 10; sid = SG_H_RAGE[0]; break;
            case POWER_ENERGY: bp = energie; sid = SG_H_ENERGIE[0]; break;
            case POWER_MANA: bp = int32(to->GetMaxPower(POWER_MANA)) * manaPct / 100; sid = SG_H_MANA[0]; break;
            default: break;
        }
        if (sid && bp > 0)
            from->CastCustomSpell(to, sid, &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
    }

    static inline bool SDans(const uint32_t* arr, uint32 n, uint32 id)
    {
        for (uint32 i = 0; i < n; ++i)
            if (arr[i] == id)
                return true;
        return false;
    }

}

namespace cmangos_module
{
    // modifie la valeur d'un effet d'une aura déjà posée (retire puis réapplique son effet)
    static inline void SAjuste(Unit* u, uint32 spellId, ObjectGuid caster, int eff, int32 delta)
    {
        if (!delta)
            return;
        if (SpellAuraHolder* h = u->GetSpellAuraHolder(spellId, caster))
            if (Aura* a = h->GetAuraByEffectIndex(SpellEffectIndex(eff)))
            {
                a->ApplyModifier(false, true);
                a->GetModifier()->m_amount += delta;
                a->ApplyModifier(true, true);
            }
    }

    static inline void SDuree(Unit* u, uint32 spellId, ObjectGuid caster, int32 dur)
    {
        if (SpellAuraHolder* h = u->GetSpellAuraHolder(spellId, caster))
        {
            h->SetAuraMaxDuration(dur);
            h->SetAuraDuration(dur);
            h->UpdateAuraDuration();
        }
    }

    // recharge d'un sort ramenée à `ms` (0 : aucune)
    static inline void SRecharge(Player* p, uint32 sid, int32 ms)
    {
        SpellEntry const* e = sSpellTemplate.LookupEntry<SpellEntry>(sid);
        if (!e)
            return;
        p->RemoveSpellCooldown(*e, true);
        if (ms > 0)
            p->AddCooldown(*e, nullptr, false, uint32(ms));
    }
}
