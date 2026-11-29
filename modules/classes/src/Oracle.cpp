// Prêtre : Oracle (spé soutien, ex-Discipline). Expiation (les dégâts soignent l'allié le plus blessé), Pénitence (ennemi ou
// allié), règle des soutiens (Infusion, Suppression, Prophétie), Mot de pouvoir : Barrière, Voix du destin, Lumière jumelle,
// Grâce, Vision de l'oracle et Archange de jugement. Appelé par Soutiens.cpp, sous le verrou du module.

#include "SoutiensUtil.h"

#include <cmath>

namespace cmangos_module
{
    namespace
    {
        struct ZoneO { uint32 map = 0; float x = 0, y = 0, z = 0; time_t fin = 0; int32 val = 0; std::unordered_set<uint64> touches; };
        struct Archange { time_t fin = 0; uint32 total = 0; uint64 cible = 0; std::unordered_set<uint64> touches; };
        std::unordered_map<uint64, std::pair<uint32, uint32>> dernierSort;   // prêtre -> (sort, temps en ms)
        std::unordered_map<uint64, ZoneO> barrieres;                         // prêtre -> Mot de pouvoir : Barrière
        std::unordered_map<uint64, Archange> archanges;                      // prêtre -> Archange de jugement en cours
    }

    static int32 AuNiv(Unit const* u, float v60)
    {
        float L = float(std::min<uint32>(u->GetLevel(), 60));
        return std::max(1, int32(std::lround(v60 * (0.05f + 0.95f * std::pow(L / 60.0f, 1.4f)))));
    }

    static Unit* PlusBlesse(Player* p, float range)
    {
        std::vector<Player*> groupe;
        SGroupe(p, p, range, groupe);
        Unit* best = nullptr;
        float pct = 1.0f;
        for (Player* m : groupe)
        {
            float f = m->GetMaxHealth() ? float(m->GetHealth()) / float(m->GetMaxHealth()) : 1.0f;
            if (f < pct)
            {
                pct = f;
                best = m;
            }
        }
        return best;
    }

    static bool EstSoin(SpellEntry const* info)
    {
        if (!info)
            return false;
        for (int i = 0; i < 3; ++i)
            if (info->Effect[i] == SPELL_EFFECT_HEAL || (info->Effect[i] == SPELL_EFFECT_APPLY_AURA &&
                (info->EffectApplyAuraName[i] == SPELL_AURA_PERIODIC_HEAL || info->EffectApplyAuraName[i] == SPELL_AURA_SCHOOL_ABSORB)))
                return true;
        return false;
    }

    // Vision de l'oracle : chaque critique d'un allié sous la Vision lui rend 1 % de mana (2 % avec Vision partagée)
    void ClassesModule::OracleHitAllie(Player* p, Unit* victim, Spell* spell)
    {
        if (!SCritique(spell, victim) || p->GetPowerType() != POWER_MANA)
            return;
        SpellAuraHolder* h = p->GetSpellAuraHolder(OR_VISION[0]);
        if (!h)
            return;
        Player* pr = p->GetMap()->GetPlayer(h->GetCasterGuid());
        int32 bp = int32(p->GetMaxPower(POWER_MANA)) * ((pr && SRank(pr, TO_VISION, TO_VISION_N)) ? 2 : 1) / 100;
        if (bp > 0)
            p->CastCustomSpell(p, OR_H_MANA[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
    }

    void ClassesModule::OracleCast(Player* p, uint32 id, Spell* /*spell*/)
    {
        dernierSort[SRaw(p)] = { id, WorldTimer::getMSTime() };
    }

    void ClassesModule::OracleHit(Player* p, uint32 id, Unit* victim, Spell* spell)
    {
        uint64 pg = SRaw(p);
        SpellEntry const* info = spell ? spell->m_spellInfo : nullptr;
        auto ar = archanges.find(pg);
        bool archange = ar != archanges.end();
        bool ennemi = victim != p && p->CanAttack(victim);
        // Archange de jugement : chaque sort pose une Marque divine sur la cible
        if (archange && ennemi)
        {
            p->CastSpell(victim, OR_H_MARQUE[0], TRIGGERED_OLD_TRIGGERED);
            ar->second.cible = SRaw(victim);
        }
        // Grâce : cibles des boucliers et des soins
        if (!ennemi && EstSoin(info))
            if (uint32 r = SRank(p, TO_GRACE, TO_GRACE_N))
            {
                int32 bp = 2 * int32(r);
                p->CastCustomSpell(victim, OR_H_GRACE[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
        if (id == OR_PENITENCE[0])
        {
            if (ennemi)
            {
                p->CastSpell(victim, OR_H_PEN_D[0], TRIGGERED_OLD_TRIGGERED);
                if (archange)
                {
                    std::vector<Unit*> ennemis;
                    SEnnemis(victim, p, 10.0f, ennemis);
                    int n = 0;
                    for (Unit* u : ennemis)
                        if (u != victim && n < 2)
                        {
                            p->CastSpell(u, OR_H_PEN_D[0], TRIGGERED_OLD_TRIGGERED);
                            ++n;
                        }
                    if (SpellEntry const* e = sSpellTemplate.LookupEntry<SpellEntry>(OR_PENITENCE[0]))
                        p->RemoveSpellCooldown(*e, true);
                }
            }
            else if (!archange)
                p->CastSpell(victim, OR_H_PEN_H[0], TRIGGERED_OLD_TRIGGERED);
        }
        else if ((id == OR_INFUSION[0] || id == OR_SUPPRESSION[0]) && victim != p)
            p->CastSpell(p, id, TRIGGERED_OLD_TRIGGERED);                  // règle des soutiens : le prêtre en profite aussi
        else if (id == OR_PROPHETIE[0])
        {
            p->CastSpell(victim, OR_H_PROPHETIE[0], TRIGGERED_OLD_TRIGGERED);
            if (victim != p)
                p->CastSpell(p, OR_H_PROPHETIE[0], TRIGGERED_OLD_TRIGGERED);
        }
        else if (id == OR_BARRIERE[0] && victim == p)
        {
            ZoneO& z = barrieres[pg];
            z.map = p->GetMapId();
            z.x = p->GetPositionX(); z.y = p->GetPositionY(); z.z = p->GetPositionZ();
            z.fin = time(nullptr) + 10;
            z.val = -(20 + int32(std::lround(2.5f * float(SRank(p, TO_BARRIERE, TO_BARRIERE_N)) - 0.01f)));
        }
        else if (id == OR_DESTIN[0] && victim == p)
        {
            std::vector<Player*> groupe;
            SGroupe(p, p, 30.0f, groupe);
            for (Player* m : groupe)
            {
                std::vector<uint32> aRetirer;
                for (auto const& kv : m->GetSpellAuraHolderMap())
                {
                    SpellAuraHolder* h = kv.second;
                    SpellEntry const* sp = h ? h->GetSpellProto() : nullptr;
                    if (sp && !h->IsPositive() && !h->IsPassive() && sp->Dispel && h->GetAuraDuration() > 0 &&
                        std::find(aRetirer.begin(), aRetirer.end(), sp->Id) == aRetirer.end())
                        aRetirer.push_back(sp->Id);
                    if (aRetirer.size() >= 2)
                        break;
                }
                for (uint32 sid : aRetirer)
                    m->RemoveAurasDueToSpell(sid);
            }
        }
        else if (id == OR_JUMELLE[0] && ennemi)
        {
            if (Unit* allie = PlusBlesse(p, 30.0f))
            {
                int32 bp = AuNiv(p, 600.0f);
                p->CastCustomSpell(allie, OR_H_SOIN[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
        }
        else if (id == OR_CHATIMENT[0] && ennemi)
        {
            if (uint32 r = SRank(p, TO_PURIF, TO_PURIF_N))
                if (urand(0, 99) < 10 * r)
                    if (SpellEntry const* e = sSpellTemplate.LookupEntry<SpellEntry>(OR_PENITENCE[0]))
                        p->RemoveSpellCooldown(*e, true);
        }
        else if (id == OR_ARCHANGE[0] && victim == p)
        {
            Archange& a = archanges[pg];
            a.fin = time(nullptr) + 20 + (5 * time_t(SRank(p, TO_AILES, TO_AILES_N)) + 1) / 2;
            a.total = 0;
            a.cible = p->GetVictim() ? SRaw(p->GetVictim()) : 0;
        }
    }

    void ClassesModule::OracleDamage(Unit* unit, Unit* victim, uint32 health, uint32 damage)
    {
        // Prophétie : sous 30 % de vie, un bouclier de 30 % (+5 % par rang de Prophétie certaine) des points de vie maximum
        if (victim->GetTypeId() == TYPEID_PLAYER && victim->IsAlive() && damage && damage < health &&
            health - damage < victim->GetMaxHealth() * 3 / 10)
            if (SpellAuraHolder* h = victim->GetSpellAuraHolder(OR_H_PROPHETIE[0]))
            {
                Player* pr = victim->GetMap()->GetPlayer(h->GetCasterGuid());
                int32 pct = 30 + 5 * int32(pr ? SRank(pr, TO_PROPHETIE, TO_PROPHETIE_N) : 0);
                int32 bp = int32(victim->GetMaxHealth()) * pct / 100;
                victim->RemoveAurasDueToSpell(OR_H_PROPHETIE[0]);
                (pr ? static_cast<Unit*>(pr) : victim)->CastCustomSpell(victim, OR_H_PROPH_B[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
        if (!unit || unit == victim || !damage || unit->GetTypeId() != TYPEID_PLAYER || unit->getClass() != CLASS_PRIEST)
            return;
        Player* p = static_cast<Player*>(unit);
        uint64 pg = SRaw(p);
        auto ar = archanges.find(pg);
        if (ar != archanges.end())
        {
            ar->second.total += damage;
            return;                                                     // aucun soin pendant l'ultime
        }
        // Expiation : 40 % (+5 % par rang) des dégâts soignent l'allié le plus blessé à 30 m, le double avec Châtiment ardent
        if (!p->HasSpell(OR_EXPIATION[0]) || !p->CanAttack(victim))
            return;
        int32 pct = 40 + 5 * int32(SRank(p, TO_EXPIATION, TO_EXPIATION_N));
        auto ds = dernierSort.find(pg);
        if (ds != dernierSort.end() && ds->second.first == OR_CHATIMENT[0] &&
            WorldTimer::getMSTimeDiff(ds->second.second, WorldTimer::getMSTime()) < 1500)
            pct *= 2;
        if (Unit* allie = PlusBlesse(p, 30.0f))
        {
            int32 bp = int32(damage) * pct / 100;
            if (bp > 0)
                p->CastCustomSpell(allie, OR_H_SOIN[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
        }
    }

    void ClassesModule::OracleUpkeep(Player* p)
    {
        uint64 pg = SRaw(p);
        time_t now = time(nullptr);
        auto bz = barrieres.find(pg);
        if (bz != barrieres.end())
        {
            ZoneO& z = bz->second;
            std::unordered_set<uint64> touches;
            if (now < z.fin && p->GetMapId() == z.map)
            {
                std::vector<Player*> groupe;
                SGroupe(p, p, 200.0f, groupe);
                for (Player* m : groupe)
                    if (m->GetDistance(z.x, z.y, z.z) <= 10.0f)
                    {
                        touches.insert(SRaw(m));
                        SPose(m, p, OR_H_BARRIERE[0], z.val);
                    }
            }
            for (uint64 g : z.touches)
                if (!touches.count(g))
                    if (Unit* u = p->GetMap()->GetUnit(ObjectGuid(g)))
                        u->RemoveAurasByCasterSpell(OR_H_BARRIERE[0], p->GetObjectGuid());
            z.touches.swap(touches);
            if (now >= z.fin)
                barrieres.erase(bz);
        }
        auto ar = archanges.find(pg);
        if (ar == archanges.end())
            return;
        Archange& a = ar->second;
        std::unordered_set<uint64> touches;
        if (now < a.fin && p->IsAlive())
        {
            std::vector<Player*> groupe;
            SGroupe(p, p, 30.0f, groupe);
            for (Player* m : groupe)
            {
                touches.insert(SRaw(m));
                SPose(m, p, OR_H_ARCHANGE[0], 10);
            }
        }
        for (uint64 g : a.touches)
            if (!touches.count(g))
                if (Unit* u = p->GetMap()->GetUnit(ObjectGuid(g)))
                    u->RemoveAurasByCasterSpell(OR_H_ARCHANGE[0], p->GetObjectGuid());
        a.touches.swap(touches);
        if (now < a.fin && p->IsAlive())
            return;
        // fin : Jugement des cieux
        Unit* cible = p->GetMap()->GetUnit(ObjectGuid(a.cible));
        if (!cible || !cible->IsAlive() || !p->CanAttack(cible))
            cible = p->GetVictim();
        if (cible && cible->IsAlive() && p->IsWithinDistInMap(cible, 40.0f))
        {
            int32 bp = 2500 + int32(uint64(a.total) * (30 + 10 * SRank(p, TO_AILES, TO_AILES_N)) / 100);
            p->CastCustomSpell(cible, OR_H_JUGEMENT[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            p->CastSpell(cible, OR_H_ETOURDI[0], TRIGGERED_OLD_TRIGGERED);
            std::vector<Unit*> ennemis;
            SEnnemis(cible, p, 8.0f, ennemis);
            int32 moitie = bp / 2;
            for (Unit* u : ennemis)
                if (u != cible)
                    p->CastCustomSpell(u, OR_H_JUGEMENT[0], &moitie, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
        }
        archanges.erase(ar);
    }

    void ClassesModule::OracleLogOut(Player* p)
    {
        uint64 pg = SRaw(p);
        dernierSort.erase(pg);
        barrieres.erase(pg);
        archanges.erase(pg);
    }
}
