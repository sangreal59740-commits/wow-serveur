// Sniper : Éclaireur (4e spé, soutien). Tir de soutien (la balle active du Sniper donne sa version soutien à des alliés),
// Désignation laser, Caisse de munitions, Couverture lourde, Drone blindé, Grenade lourde, Grappin de sauvetage, Caisse de
// ravitaillement, Perforation, Balise de repli et Opération Tempête. Appelé par Soutiens.cpp, sous le verrou du module.

#include "SoutiensUtil.h"

#include <cmath>

namespace cmangos_module
{
    namespace
    {
        struct ZoneE { uint32 map = 0; float x = 0, y = 0, z = 0; time_t fin = 0; };
        struct Tempete { time_t fin = 0; uint32 tick = 0; uint64 cible = 0; };
        std::unordered_map<uint64, uint64> lasers;                     // Sniper -> cible désignée
        std::unordered_map<uint64, ZoneE> caisses;                     // Sniper -> Caisse de ravitaillement
        std::unordered_map<uint64, ZoneE> balises;                     // Sniper -> Balise de repli posée
        std::unordered_map<uint64, Tempete> tempetes;                  // Sniper -> Opération Tempête
        std::unordered_map<uint64, std::pair<uint32, uint32>> dernier; // Sniper -> (sort, temps en ms)
    }

    // balle active du Sniper : 0 feu, 1 eau, 2 givre, 3 magique, -1 aucune
    static int BalleActive(Player* p)
    {
        const uint32_t* listes[4] = { SN_BALLE_FEU, SN_BALLE_EAU, SN_BALLE_GIVRE, SN_BALLE_MAGIE };
        const uint32 n[4] = { SN_BALLE_FEU_N, SN_BALLE_EAU_N, SN_BALLE_GIVRE_N, SN_BALLE_MAGIE_N };
        for (int i = 0; i < 4; ++i)
            for (uint32 j = 0; j < n[i]; ++j)
                if (p->HasAura(listes[i][j]))
                    return i;
        return -1;
    }

    static void DonneBalle(Player* p, Unit* u, int balle)
    {
        float mult = 1.0f + 0.1f * float(SRank(p, TE_BALLES, TE_BALLES_N));
        uint32 sid = EC_H_BALLES[balle];
        u->RemoveAurasByCasterSpell(sid, p->GetObjectGuid());
        switch (balle)
        {
            case 0: { int32 v = int32(std::lround(5.0f * mult)); p->CastCustomSpell(u, sid, &v, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED); break; }
            case 1:
            {
                int32 soin = int32(float(u->GetMaxHealth()) * 0.03f * mult);
                p->CastCustomSpell(u, EC_H_EAU_I[0], &soin, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                int32 tick = std::max(1, int32(float(u->GetMaxHealth()) * 0.005f * mult));
                p->CastCustomSpell(u, sid, &tick, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                break;
            }
            case 2: { int32 v = -int32(std::lround(6.0f * mult)); p->CastCustomSpell(u, sid, &v, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED); break; }
            case 3: { int32 v = int32(std::lround(5.0f * mult)); p->CastCustomSpell(u, sid, &v, &v, &v, TRIGGERED_OLD_TRIGGERED); break; }
            default: break;
        }
    }

    static Unit* CibleDesignee(Player* p)
    {
        auto it = lasers.find(SRaw(p));
        if (it != lasers.end())
            if (Unit* u = p->GetMap()->GetUnit(ObjectGuid(it->second)))
                if (u->IsAlive() && u->GetSpellAuraHolder(EC_H_LASER[0], p->GetObjectGuid()))
                    return u;
        Unit* v = p->GetVictim();
        return v && v->IsAlive() ? v : nullptr;
    }

    void ClassesModule::EclaireurCast(Player* p, uint32 id, Spell* /*spell*/)
    {
        dernier[SRaw(p)] = { id, WorldTimer::getMSTime() };
    }

    void ClassesModule::EclaireurHit(Player* p, uint32 id, Unit* victim, Spell* /*spell*/)
    {
        uint64 pg = SRaw(p);
        bool ennemi = victim != p && p->CanAttack(victim);
        auto tp = tempetes.find(pg);
        // Opération Tempête : chaque tir sur la cible l'affaiblit et donne la balle active aux alliés à 20 m
        if (tp != tempetes.end() && ennemi)
        {
            p->CastSpell(victim, EC_H_TEMPETE_M[0], TRIGGERED_OLD_TRIGGERED);
            int balle = BalleActive(p);
            if (balle >= 0)
            {
                std::vector<Player*> groupe;
                SGroupe(p, p, 20.0f, groupe);
                for (Player* m : groupe)
                    DonneBalle(p, m, balle);
            }
        }
        if (id == EC_SOUTIEN[0] && victim != p)
        {
            int balle = BalleActive(p);
            if (balle < 0 || !p->HasAura(EC_ASPECT[0]))
                return;
            std::vector<Unit*> cibles = { victim, p };
            if (uint32 r = SRank(p, TE_DOUBLE, TE_DOUBLE_N))
            {
                std::vector<Player*> proches;
                SGroupe(p, victim, 10.0f, proches);
                for (Player* m : proches)
                    if (m != victim && m != p && cibles.size() < 2 + r)
                        cibles.push_back(m);
            }
            for (Unit* u : cibles)
                DonneBalle(p, u, balle);
            if (uint32 r = SRank(p, TE_RAPIDE, TE_RAPIDE_N))
                SRecharge(p, EC_SOUTIEN[0], 6000 - 1000 * int32(r));
        }
        else if (id == EC_LASER[0] && ennemi)
        {
            auto it = lasers.find(pg);
            if (it != lasers.end() && it->second != SRaw(victim))
                if (Unit* old = p->GetMap()->GetUnit(ObjectGuid(it->second)))
                    old->RemoveAurasByCasterSpell(EC_H_LASER[0], p->GetObjectGuid());
            lasers[pg] = SRaw(victim);
            int32 bp = 5 + int32(std::lround(0.4f * float(SRank(p, TE_OEIL, TE_OEIL_N))));
            victim->RemoveAurasByCasterSpell(EC_H_LASER[0], p->GetObjectGuid());
            p->CastCustomSpell(victim, EC_H_LASER[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            if (tp != tempetes.end())
                tp->second.cible = SRaw(victim);
        }
        else if (id == EC_MUNITIONS[0] && victim == p)
        {
            std::vector<Player*> groupe;
            SGroupe(p, p, 30.0f, groupe);
            for (Player* m : groupe)
                p->CastSpell(m, EC_H_MUNITIONS[0], TRIGGERED_OLD_TRIGGERED);
        }
        else if (id == EC_COUVERTURE[0] && ennemi)
            SAjuste(victim, EC_COUVERTURE[0], p->GetObjectGuid(), 2, -int32(SRank(p, TE_COUVERTURE, TE_COUVERTURE_N)));
        else if (id == EC_DRONE[0] && ennemi)
            SAjuste(victim, EC_DRONE[0], p->GetObjectGuid(), 1, -int32(SRank(p, TE_DRONE, TE_DRONE_N)));
        else if (id == EC_FLASH[0] && ennemi)
        {
            if (uint32 r = SRank(p, TE_GRENADE, TE_GRENADE_N))
                SDuree(victim, EC_FLASH[0], p->GetObjectGuid(), 3000 + 500 * int32(r));
        }
        else if (id == EC_GRAPPIN[0] && victim != p)
        {
            float x, y, z;
            p->GetClosePoint(x, y, z, victim->GetObjectBoundingRadius(), 1.5f, p->GetOrientation());
            victim->NearTeleportTo(x, y, z, victim->GetAngle(p), true);
            if (uint32 r = SRank(p, TE_GRAPPIN, TE_GRAPPIN_N))
                SRecharge(p, EC_GRAPPIN[0], 30000 - 5000 * int32(r));
        }
        else if (id == EC_RAVIT[0] && victim == p)
        {
            ZoneE& z = caisses[pg];
            z.map = p->GetMapId();
            z.x = p->GetPositionX(); z.y = p->GetPositionY(); z.z = p->GetPositionZ();
            z.fin = time(nullptr) + 10 + 2 * time_t(SRank(p, TE_CAISSE, TE_CAISSE_N));
        }
        else if (id == EC_BALISE[0] && victim == p)
        {
            time_t now = time(nullptr);
            auto bz = balises.find(pg);
            if (bz == balises.end() || now > bz->second.fin || p->GetMapId() != bz->second.map)
            {
                // première pose : la balise reste 15 s, la recharge ne part qu'au retour (ou si la balise expire)
                ZoneE& z = balises[pg];
                z.map = p->GetMapId();
                z.x = p->GetPositionX(); z.y = p->GetPositionY(); z.z = p->GetPositionZ();
                z.fin = now + 15;
                SRecharge(p, EC_BALISE[0], 0);
            }
            else
            {
                ZoneE z = bz->second;
                balises.erase(bz);
                bool organise = SRank(p, TE_REPLI, TE_REPLI_N) > 0;
                std::vector<Player*> groupe;
                SGroupe(p, p, 20.0f, groupe);
                for (Player* m : groupe)
                {
                    m->NearTeleportTo(z.x, z.y, z.z, m->GetOrientation(), true);
                    if (organise)
                        p->CastSpell(m, EC_H_REPLI[0], TRIGGERED_OLD_TRIGGERED);
                }
            }
        }
        else if (id == EC_TEMPETE[0] && victim == p)
        {
            uint32 r = SRank(p, TE_PROLONGEE, TE_PROLONGEE_N);
            int32 dur = 20000 + 2500 * int32(r);
            SDuree(p, EC_TEMPETE[0], p->GetObjectGuid(), dur);
            if (r)
                SRecharge(p, EC_TEMPETE[0], 300000 - 30000 * int32(r));
            Tempete& t = tempetes[pg];
            t.fin = time(nullptr) + dur / 1000;
            t.tick = 0;
            Unit* c = CibleDesignee(p);
            t.cible = c ? SRaw(c) : 0;
        }
    }

    void ClassesModule::EclaireurDamage(Unit* unit, Unit* victim, uint32 health, uint32 damage)
    {
        // Perforation : Tir perforant inflige 10 % de dégâts en plus par rang
        if (!unit || unit == victim || !damage || damage >= health || unit->GetTypeId() != TYPEID_PLAYER || unit->getClass() != 10)
            return;
        Player* p = static_cast<Player*>(unit);
        auto it = dernier.find(SRaw(p));
        if (it == dernier.end() || it->second.first != EC_PERFORANT[0] ||
            WorldTimer::getMSTimeDiff(it->second.second, WorldTimer::getMSTime()) > 1500)
            return;
        it->second.first = 0;
        if (uint32 r = SRank(p, TE_PERFO, TE_PERFO_N))
        {
            int32 bp = int32(damage) * int32(10 * r) / 100;
            if (bp > 0)
                p->CastCustomSpell(victim, EC_H_PERFO[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
        }
    }

    void ClassesModule::EclaireurUpkeep(Player* p)
    {
        uint64 pg = SRaw(p);
        time_t now = time(nullptr);
        // Caisse de ravitaillement : 2 % des points de vie et du mana par seconde aux alliés à 8 m
        auto cz = caisses.find(pg);
        if (cz != caisses.end())
        {
            ZoneE& z = cz->second;
            if (now < z.fin && p->GetMapId() == z.map)
            {
                std::vector<Player*> groupe;
                SGroupe(p, p, 200.0f, groupe);
                for (Player* m : groupe)
                    if (m->GetDistance(z.x, z.y, z.z) <= 8.0f)
                    {
                        int32 soin = int32(m->GetMaxHealth()) / 50;
                        if (m->GetHealth() < m->GetMaxHealth() && soin > 0)
                            p->CastCustomSpell(m, EC_H_RAVIT[0], &soin, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                        int32 mana = int32(m->GetMaxPower(POWER_MANA)) / 50;
                        if (m->GetPowerType() == POWER_MANA && mana > 0)
                            p->CastCustomSpell(m, EC_H_RAVIT_M[0], &mana, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                    }
            }
            else
                caisses.erase(cz);
        }
        // Balise de repli jamais reprise : la recharge part à l'expiration
        auto bz = balises.find(pg);
        if (bz != balises.end() && now > bz->second.fin)
        {
            balises.erase(bz);
            SRecharge(p, EC_BALISE[0], 180000);
        }
        // Opération Tempête : obus toutes les 2 s sur la cible désignée, Barrage final à la fin
        auto tp = tempetes.find(pg);
        if (tp == tempetes.end())
            return;
        Tempete& t = tp->second;
        Unit* cible = p->GetMap()->GetUnit(ObjectGuid(t.cible));
        if (!cible || !cible->IsAlive())
        {
            cible = CibleDesignee(p);
            t.cible = cible ? SRaw(cible) : 0;
        }
        ++t.tick;
        bool fin = now >= t.fin || !p->IsAlive();
        if (cible && p->IsWithinDistInMap(cible, 60.0f))
        {
            std::vector<Unit*> ennemis;
            if (fin)
            {
                int32 bp = 3000;
                SEnnemis(cible, p, 10.0f, ennemis);
                for (Unit* u : ennemis)
                {
                    p->CastCustomSpell(u, EC_H_OBUS[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                    p->CastSpell(u, EC_H_ETOURDI[0], TRIGGERED_OLD_TRIGGERED);
                }
            }
            else if (t.tick % 2 == 0)
            {
                int32 bp = 500;
                SEnnemis(cible, p, 6.0f, ennemis);
                for (Unit* u : ennemis)
                    p->CastCustomSpell(u, EC_H_OBUS[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
        }
        if (fin)
            tempetes.erase(tp);
    }

    void ClassesModule::EclaireurLogOut(Player* p)
    {
        uint64 pg = SRaw(p);
        lasers.erase(pg);
        caisses.erase(pg);
        balises.erase(pg);
        tempetes.erase(pg);
        dernier.erase(pg);
    }
}
