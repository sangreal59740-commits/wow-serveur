// Métamorphe : Animiste (4e spé, soutien). Totems de soutien (auras recalculées chaque seconde : Voix des anciens, Grand cercle,
// Totems robustes), Totem de sérénité, Esprit protecteur, Hurlement amélioré, Griffes spectrales, Totem de rappel, Rugissement
// apaisant, Jugement des esprits et Cerf des Anciens. Appelé par Soutiens.cpp, sous le verrou du module.

#include "SoutiensUtil.h"

#include <cmath>
#include <deque>

namespace cmangos_module
{
    namespace
    {
        struct Anim
        {
            std::unordered_set<uint64> touches[4];      // alliés sous l'aura de chaque totem
            std::unordered_set<uint64> vus;             // totems déjà prolongés (Totems robustes)
            std::deque<uint64> esprits;                 // alliés liés à l'Esprit protecteur
            uint32 tick = 0;
            bool cerf = false;
        };
        std::unordered_map<uint64, Anim> anims;
    }

    static int32 AuNivA(Unit const* u, float v60)
    {
        float L = float(std::min<uint32>(u->GetLevel(), 60));
        return std::max(1, int32(std::lround(v60 * (0.05f + 0.95f * std::pow(L / 60.0f, 1.4f)))));
    }

    static void Recharge(Player* p, uint32 sid, int32 ms)
    {
        SpellEntry const* e = sSpellTemplate.LookupEntry<SpellEntry>(sid);
        if (!e)
            return;
        p->RemoveSpellCooldown(*e, true);
        if (ms > 0)
            p->AddCooldown(*e, nullptr, false, uint32(ms));
    }

    void ClassesModule::AnimisteHit(Player* p, uint32 id, Unit* victim, Spell* /*spell*/)
    {
        uint64 pg = SRaw(p);
        Anim& a = anims[pg];
        bool ennemi = victim != p && p->CanAttack(victim);
        if (id == AN_ESPRIT[0] && victim != p)
        {
            a.esprits.erase(std::remove(a.esprits.begin(), a.esprits.end(), SRaw(victim)), a.esprits.end());
            a.esprits.push_back(SRaw(victim));
            size_t max = 1 + SRank(p, TA_LIEN, TA_LIEN_N);
            while (a.esprits.size() > max)
            {
                if (Unit* old = p->GetMap()->GetUnit(ObjectGuid(a.esprits.front())))
                    old->RemoveAurasByCasterSpell(AN_H_ESPRIT[0], p->GetObjectGuid());
                a.esprits.pop_front();
            }
            p->CastSpell(victim, AN_H_ESPRIT[0], TRIGGERED_OLD_TRIGGERED);
            p->CastSpell(p, AN_H_ESPRIT[0], TRIGGERED_OLD_TRIGGERED);            // règle des soutiens
        }
        else if (id == AN_HURLEMENT[0])
        {
            if (uint32 r = SRank(p, TA_HURLEMENT, TA_HURLEMENT_N))
            {
                int32 bp = 12 + int32(r);
                victim->RemoveAurasByCasterSpell(AN_HURLEMENT[0], p->GetObjectGuid());
                p->CastCustomSpell(victim, AN_HURLEMENT[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
        }
        else if (id == AN_GRIFFES[0] && ennemi)
        {
            p->CastSpell(victim, AN_H_GRIFFES_N[0], TRIGGERED_OLD_TRIGGERED);
            int32 bp = -(10 + int32(SRank(p, TA_GRIFFES, TA_GRIFFES_N)));
            p->CastCustomSpell(victim, AN_H_AFFAIBLI[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
        }
        else if (id == AN_RAPPEL[0] && victim == p)
        {
            for (int s = 0; s < 4; ++s)
                if (Totem* t = p->GetTotem(TotemSlot(s)))
                {
                    float x, y, z;
                    p->GetClosePoint(x, y, z, t->GetObjectBoundingRadius(), 2.0f, float(s) * M_PI_F / 2.0f);
                    t->NearTeleportTo(x, y, z, t->GetOrientation());
                }
            if (uint32 r = SRank(p, TA_RAPPEL, TA_RAPPEL_N))
                Recharge(p, AN_RAPPEL[0], 10000 - 5000 * int32(r));
        }
        else if (id == AN_RUGISSEMENT[0] && victim != nullptr)
            victim->RemoveAurasAtMechanicImmunity((1 << (MECHANIC_FEAR - 1)) | (1 << (MECHANIC_CHARM - 1)) | (1 << (MECHANIC_SNARE - 1)), AN_RUGISSEMENT[0]);
        else if (ennemi && SDans(META_JUGEMENT, META_JUGEMENT_N, id) && p->HasAura(AN_VOIX[0]))
        {
            int32 bp = 5 + int32(SRank(p, TA_JUGEMENT, TA_JUGEMENT_N));
            p->CastCustomSpell(victim, AN_H_JUGEMENT[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
        }
        else if (id == AN_CERF[0] && victim == p)
        {
            uint32 r = SRank(p, TA_PROLONGES, TA_PROLONGES_N);
            if (r)
            {
                if (SpellAuraHolder* h = p->GetSpellAuraHolder(AN_CERF[0]))
                {
                    int32 dur = 20000 + 2500 * int32(r);
                    h->SetAuraMaxDuration(dur);
                    h->SetAuraDuration(dur);
                    h->UpdateAuraDuration();
                }
                Recharge(p, AN_CERF[0], 300000 - 30000 * int32(r));
            }
            a.cerf = true;
        }
    }

    void ClassesModule::AnimisteDamage(Unit* unit, Unit* victim, uint32 health, uint32 damage)
    {
        // Esprit protecteur : 10 % de chances d'absorber un coup (300 points au niveau 60, +10 % par rang)
        if (victim->GetTypeId() == TYPEID_PLAYER && victim->IsAlive() && damage && damage < health && unit != victim)
            if (SpellAuraHolder* h = victim->GetSpellAuraHolder(AN_H_ESPRIT[0]))
                if (urand(0, 99) < 10)
                {
                    Player* an = victim->GetMap()->GetPlayer(h->GetCasterGuid());
                    int32 abs = AuNivA(victim, 300.0f) * (10 + int32(an ? SRank(an, TA_ESPRIT, TA_ESPRIT_N) : 0)) / 10;
                    victim->ModifyHealth(std::min<int32>(abs, int32(damage)));
                }
        // Cerf des Anciens : chaque attaque rebondit sur 2 ennemis (50 % en Nature)
        if (!unit || unit == victim || !damage || unit->GetTypeId() != TYPEID_PLAYER || unit->getClass() != CLASS_DRUID)
            return;
        Player* p = static_cast<Player*>(unit);
        if (!p->HasAura(AN_CERF[0]) || !p->CanAttack(victim))
            return;
        std::vector<Unit*> ennemis;
        SEnnemis(victim, p, 8.0f, ennemis);
        int32 bp = int32(damage) / 2;
        int n = 0;
        for (Unit* u : ennemis)
            if (u != victim && n < 2 && bp > 0)
            {
                p->CastCustomSpell(u, AN_H_NATURE[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                ++n;
            }
    }

    void ClassesModule::AnimisteUpkeep(Player* p)
    {
        uint64 pg = SRaw(p);
        Anim& a = anims[pg];
        bool cerf = p->HasAura(AN_CERF[0]);
        float mult = (1.0f + 0.1f * float(SRank(p, TA_ANCIENS, TA_ANCIENS_N))) * (cerf ? 2.0f : 1.0f);
        float rayon = 30.0f + 5.0f * float(SRank(p, TA_CERCLE, TA_CERCLE_N));
        uint32 robustes = SRank(p, TA_ROBUSTES, TA_ROBUSTES_N);
        ++a.tick;
        for (int i = 0; i < 4; ++i)
        {
            std::unordered_set<uint64> touches;
            Totem* t = nullptr;
            for (int s = 0; s < 4 && !t; ++s)
                if (Totem* x = p->GetTotem(TotemSlot(s)))
                    if (x->IsAlive() && x->GetEntry() == AN_TOTEMS[i])
                        t = x;
            if (t)
            {
                uint64 tg = SRaw(t);
                if (robustes && a.vus.insert(tg).second)
                {
                    t->SetDuration(t->GetTotemDuration() + 60000 * robustes);
                    if (robustes >= 2)
                        t->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_UNTARGETABLE);
                }
                if (cerf && !t->IsWithinDist(p, 4.0f))
                {
                    float x, y, z;
                    p->GetClosePoint(x, y, z, t->GetObjectBoundingRadius(), 2.0f, float(i) * M_PI_F / 2.0f);
                    t->NearTeleportTo(x, y, z, t->GetOrientation());
                }
                std::vector<Player*> groupe;
                SGroupe(p, t, rayon, groupe);
                int32 v = int32(std::lround(4.0f * mult));
                bool serenite = i == 3 && a.tick % 3 == 0;
                for (Player* m : groupe)
                {
                    touches.insert(SRaw(m));
                    if (i == 0) SPose(m, p, AN_H_TOTEMS[0], v);
                    else if (i == 1) SPose(m, p, AN_H_TOTEMS[1], -v);
                    else if (i == 2) SPose(m, p, AN_H_TOTEMS[2], v, v, v);
                    else
                    {
                        SPose(m, p, AN_H_TOTEMS[3], 1);
                        if (serenite)
                        {
                            int32 bp = 0;
                            uint32 sid = 0;
                            switch (m->GetPowerType())
                            {
                                case POWER_RAGE: bp = int32(std::lround(20.0f * mult)); sid = AN_H_RAGE[0]; break;
                                case POWER_ENERGY: bp = int32(std::lround(2.0f * mult)); sid = AN_H_ENERGIE[0]; break;
                                case POWER_MANA:
                                    bp = int32(float(m->GetMaxPower(POWER_MANA)) * (1.0f + 0.5f * float(SRank(p, TA_SERENITE, TA_SERENITE_N))) * mult / 100.0f);
                                    sid = AN_H_MANA[0];
                                    break;
                                default: break;
                            }
                            if (sid && bp > 0)
                                p->CastCustomSpell(m, sid, &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                        }
                    }
                }
            }
            for (uint64 g : a.touches[i])
                if (!touches.count(g))
                    if (Unit* u = p->GetMap()->GetUnit(ObjectGuid(g)))
                        u->RemoveAurasByCasterSpell(AN_H_TOTEMS[i], p->GetObjectGuid());
            a.touches[i].swap(touches);
        }
        if (a.vus.size() > 64)
            a.vus.clear();
        // Cerf des Anciens : Ruée des esprits toutes les 4 s, Galop des Anciens à la fin
        if (cerf && a.tick % 4 == 0)
            if (Unit* cible = p->GetVictim())
                if (cible->IsAlive() && p->IsWithinDistInMap(cible, 30.0f))
                {
                    int32 bp = AuNivA(p, 600.0f);
                    std::vector<Unit*> ennemis;
                    SEnnemis(cible, p, 5.0f, ennemis);
                    p->CastCustomSpell(cible, AN_H_NATURE[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                    for (Unit* u : ennemis)
                        if (u != cible)
                            p->CastCustomSpell(u, AN_H_NATURE[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                }
        if (a.cerf && !cerf)
        {
            a.cerf = false;
            int32 bp = AuNivA(p, 2000.0f);
            std::vector<Unit*> ennemis;
            SEnnemis(p, p, 10.0f, ennemis);
            for (Unit* u : ennemis)
            {
                p->CastCustomSpell(u, AN_H_NATURE[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                p->CastSpell(u, AN_H_ETOURDI[0], TRIGGERED_OLD_TRIGGERED);
            }
        }
    }

    void ClassesModule::AnimisteLogOut(Player* p)
    {
        auto it = anims.find(SRaw(p));
        if (it == anims.end())
            return;
        if (p->GetMap())
            for (int i = 0; i < 4; ++i)
                for (uint64 g : it->second.touches[i])
                    if (Unit* u = p->GetMap()->GetUnit(ObjectGuid(g)))
                        u->RemoveAurasByCasterSpell(AN_H_TOTEMS[i], p->GetObjectGuid());
        anims.erase(it);
    }
}
