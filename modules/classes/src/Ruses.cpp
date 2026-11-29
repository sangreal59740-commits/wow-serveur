// Voleur : Maître des ruses (spé soutien, ex-Finesse). Ficelles du métier (menace rendue au tank ou dégâts pour un allié),
// Partage des ombres (coup de grâce sur un allié), Bombe fumigène, Croc-en-jambe, Ombre complice, Larcin, Évasion parfaite,
// Relance, Présence trouble et Nuée d'ombres. Appelé par Soutiens.cpp, sous le verrou du module.

#include "SoutiensUtil.h"

namespace cmangos_module
{
    namespace
    {
        struct ZoneR { uint32 map = 0; float x = 0, y = 0, z = 0; time_t fin = 0; std::unordered_set<uint64> touches; };
        struct Croc { uint64 voleur = 0; time_t fin = 0; std::unordered_set<uint64> servis; };
        std::unordered_map<uint64, uint64> ficellesTank;      // voleur -> tank qui reçoit sa menace
        std::unordered_map<uint64, uint8> comboAvant;         // voleur -> points de combo avant le dernier sort
        std::unordered_map<uint64, ZoneR> fumees;             // voleur -> Bombe fumigène
        std::unordered_map<uint64, Croc> crocs;               // cible -> Croc-en-jambe en cours
        std::unordered_set<uint64> nuees;                     // voleurs sous Nuée d'ombres
        std::unordered_map<uint64, std::pair<uint64, uint8>> aRendre;   // voleur -> (cible, points de combo à rendre après le sort)
    }

    static bool EstTank(Player* p, Unit* allie)
    {
        if (Unit* cible = p->GetVictim())
            if (cible->GetVictim() == allie)
                return true;
        if (allie->GetTypeId() != TYPEID_PLAYER)
            return false;
        ShapeshiftForm f = allie->GetShapeshiftForm();
        return f == FORM_DEFENSIVESTANCE || f == FORM_BEAR || f == FORM_DIREBEAR || allie->HasAura(25780);
    }

    static bool CoupDeGrace(SpellEntry const* info)
    {
        return info && NeedsComboPoints(info);
    }

    static void PoseDuree(Unit* u, Player* p, uint32 sid, int32 b0, int32 b1, int32 dur)
    {
        u->RemoveAurasByCasterSpell(sid, p->GetObjectGuid());
        p->CastCustomSpell(u, sid, &b0, &b1, nullptr, TRIGGERED_OLD_TRIGGERED);
        if (SpellAuraHolder* h = u->GetSpellAuraHolder(sid, p->GetObjectGuid()))
        {
            h->SetAuraMaxDuration(dur);
            h->SetAuraDuration(dur);
            h->UpdateAuraDuration();
        }
    }

    void ClassesModule::RusesCast(Player* p, uint32 /*id*/, Spell* /*spell*/)
    {
        comboAvant[SRaw(p)] = p->GetComboPoints();
    }

    void ClassesModule::RusesHit(Player* p, uint32 id, Unit* victim, Spell* spell)
    {
        uint64 pg = SRaw(p);
        SpellEntry const* info = spell ? spell->m_spellInfo : nullptr;
        bool nuee = nuees.count(pg) && p->HasAura(MR_H_NUEE[0]);
        uint8 cpAvant = comboAvant[pg];
        if (CoupDeGrace(info) && victim != p && cpAvant)
        {
            // Nuée d'ombres : les coups de grâce ne coûtent pas de points de combo ; sinon Relance
            uint32 rendus = 0;
            if (nuee)
                rendus = cpAvant;
            else if (uint32 r = SRank(p, TR_RELANCE, TR_RELANCE_N))
                for (uint8 i = 0; i < cpAvant; ++i)
                    if (urand(0, 99) < 4 * r)
                        ++rendus;
            if (rendus)
                aRendre[pg] = { SRaw(victim), uint8(rendus) };     // rendus après le sort (le coeur vide les points à la fin)
            // Nuée d'ombres : Briser la garde touche aussi les ennemis à 8 m
            if (nuee && id == MR_BRISER[0])
            {
                std::vector<Unit*> ennemis;
                SEnnemis(victim, p, 8.0f, ennemis);
                int32 bp = -3 * int32(cpAvant);
                for (Unit* u : ennemis)
                    if (u != victim)
                        p->CastCustomSpell(u, MR_BRISER[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
        }
        if (id == MR_FICELLES[0] && victim != p)
        {
            if (EstTank(p, victim))
            {
                ficellesTank[pg] = SRaw(victim);
                p->CastSpell(p, MR_H_MENACE[0], TRIGGERED_OLD_TRIGGERED);
            }
            else
            {
                int32 bp = 8 + 2 * int32(SRank(p, TR_DOUBLES, TR_DOUBLES_N));
                for (Unit* u : { victim, static_cast<Unit*>(p) })
                    p->CastCustomSpell(u, MR_H_FICELLES[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
        }
        else if (id == MR_PARTAGE[0])
        {
            uint8 cp = p->GetComboPoints();
            if (!cp)
                return;
            int32 bp = 2 * int32(cp);
            int32 dur = 10000 + 2000 * int32(SRank(p, TR_PARTAGE, TR_PARTAGE_N));
            std::vector<Unit*> cibles = { victim };
            if (victim != p)
                cibles.push_back(p);                                         // règle des soutiens
            if (nuee)
            {
                std::vector<Player*> groupe;
                SGroupe(p, p, 40.0f, groupe);
                cibles.assign(groupe.begin(), groupe.end());
            }
            for (Unit* u : cibles)
                PoseDuree(u, p, MR_H_PARTAGE[0], bp, bp, dur);
            if (!nuee)
            {
                Unit* ct = p->GetMap()->GetUnit(p->GetComboTargetGuid());
                p->ClearComboPoints();
                if (uint32 r = SRank(p, TR_RELANCE, TR_RELANCE_N))
                {
                    uint32 rendus = 0;
                    for (uint8 i = 0; i < cp; ++i)
                        if (urand(0, 99) < 4 * r)
                            ++rendus;
                    if (rendus && ct)
                        p->AddComboPoints(ct, int8(rendus));
                }
            }
        }
        else if (id == MR_FUMEE[0])
        {
            ZoneR& z = fumees[pg];
            z.map = p->GetMapId();
            z.x = p->GetPositionX(); z.y = p->GetPositionY(); z.z = p->GetPositionZ();
            z.fin = time(nullptr) + 8 + 2 * time_t(SRank(p, TR_FUMEE, TR_FUMEE_N));
        }
        else if (id == MR_CROC[0] && victim != p)
        {
            p->CastSpell(victim, MR_H_CROC[0], TRIGGERED_OLD_TRIGGERED);
            Croc& c = crocs[SRaw(victim)];
            c.voleur = pg;
            c.fin = time(nullptr) + 6;
            c.servis.clear();
        }
        else if (id == MR_OMBRE[0])
        {
            std::vector<Unit*> cibles = { victim };
            if (victim != p)
                cibles.push_back(p);
            for (Unit* u : cibles)
            {
                u->getHostileRefManager().deleteReferences();
                p->CastSpell(u, MR_H_OMBRE[0], TRIGGERED_OLD_TRIGGERED);
            }
        }
        else if (id == MR_LARCIN[0] && victim != p)
        {
            uint32 vole = 0;
            for (auto const& kv : victim->GetSpellAuraHolderMap())
            {
                SpellAuraHolder* h = kv.second;
                SpellEntry const* sp = h ? h->GetSpellProto() : nullptr;
                if (sp && h->IsPositive() && !h->IsPassive() && sp->Dispel == DISPEL_MAGIC && h->GetAuraDuration() > 0)
                {
                    vole = sp->Id;
                    break;
                }
            }
            if (vole)
            {
                victim->RemoveAurasDueToSpell(vole);
                p->CastSpell(p, vole, TRIGGERED_OLD_TRIGGERED);
            }
        }
        else if (id == MR_EVASION[0] && victim == p && SRank(p, TR_PARFAITE, TR_PARFAITE_N))
        {
            std::vector<Player*> groupe;
            SGroupe(p, p, 10.0f, groupe);
            for (Player* m : groupe)
                m->RemoveAurasAtMechanicImmunity(1 << (MECHANIC_SNARE - 1), 0);
        }
        else if (id == MR_NUEE[0] && victim == p)
        {
            int32 dur = 20000 + 2500 * int32(SRank(p, TR_NUEE, TR_NUEE_N));
            PoseDuree(p, p, MR_H_NUEE[0], 1, 0, dur);
            nuees.insert(pg);
        }
    }

    void ClassesModule::RusesDamage(Unit* unit, Unit* victim, uint32 health, uint32 damage)
    {
        if (!unit || unit == victim || !damage || unit->GetTypeId() != TYPEID_PLAYER)
            return;
        Player* p = static_cast<Player*>(unit);
        // Croc-en-jambe : la prochaine attaque de chaque allié contre la cible inflige le double de dégâts
        auto cr = crocs.find(SRaw(victim));
        if (cr != crocs.end())
        {
            if (time(nullptr) > cr->second.fin)
                crocs.erase(cr);
            else if (damage < health && cr->second.servis.insert(SRaw(p)).second)
            {
                Player* v = p->GetMap()->GetPlayer(ObjectGuid(cr->second.voleur));
                if (v && (v == p || (p->GetGroup() && v->GetGroup() == p->GetGroup())))
                {
                    int32 bp = int32(damage);
                    p->CastCustomSpell(victim, MR_H_COUP[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                }
            }
        }
        if (p->getClass() != CLASS_ROGUE)
            return;
        uint64 pg = SRaw(p);
        // Ficelles du métier sur le tank : la menace du voleur lui revient
        if (victim->GetTypeId() == TYPEID_UNIT && p->HasAura(MR_H_MENACE[0]))
        {
            auto ft = ficellesTank.find(pg);
            if (ft != ficellesTank.end())
                if (Unit* tank = p->GetMap()->GetUnit(ObjectGuid(ft->second)))
                    if (tank->IsAlive() && tank != p)
                    {
                        victim->AddThreat(tank, float(damage));
                        victim->getThreatManager().addThreatDirectly(p, -float(damage), false);
                    }
        }
        // Nuée d'ombres : deux doubles d'ombre copient chaque attaque à 50 % (60 % puis 70 % avec Nuée prolongée)
        if (nuees.count(pg) && p->HasAura(MR_H_NUEE[0]) && victim->IsAlive() && damage < health)
        {
            int32 bp = int32(damage) * (50 + 10 * int32(SRank(p, TR_NUEE, TR_NUEE_N))) / 100;
            for (int i = 0; i < 2 && bp > 0; ++i)
                p->CastCustomSpell(victim, MR_H_COUP[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
        }
    }

    void ClassesModule::RusesUpkeep(Player* p)
    {
        uint64 pg = SRaw(p);
        time_t now = time(nullptr);
        auto ar = aRendre.find(pg);
        if (ar != aRendre.end())
        {
            if (Unit* c = p->GetMap()->GetUnit(ObjectGuid(ar->second.first)))
                if (c->IsAlive())
                    p->AddComboPoints(c, int8(ar->second.second));
            aRendre.erase(ar);
        }
        // Présence trouble : les ennemis à 10 m perdent du toucher
        if (uint32 r = SRank(p, TR_TROUBLE, TR_TROUBLE_N))
            if (p->IsInCombat())
            {
                std::vector<Unit*> ennemis;
                SEnnemis(p, p, 10.0f, ennemis);
                int32 v = -int32(r);
                for (Unit* u : ennemis)
                    p->CastCustomSpell(u, MR_H_TROUBLE[0], &v, &v, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
        // Bombe fumigène
        auto fz = fumees.find(pg);
        if (fz != fumees.end())
        {
            ZoneR& z = fz->second;
            std::unordered_set<uint64> touches;
            if (now < z.fin && p->GetMapId() == z.map)
            {
                std::vector<Player*> groupe;
                SGroupe(p, p, 200.0f, groupe);
                for (Player* m : groupe)
                    if (m->GetDistance(z.x, z.y, z.z) <= 8.0f)
                    {
                        touches.insert(SRaw(m));
                        SPose(m, p, MR_H_FUMEE[0], -15);
                    }
            }
            for (uint64 g : z.touches)
                if (!touches.count(g))
                    if (Unit* u = p->GetMap()->GetUnit(ObjectGuid(g)))
                        u->RemoveAurasByCasterSpell(MR_H_FUMEE[0], p->GetObjectGuid());
            z.touches.swap(touches);
            if (now >= z.fin)
                fumees.erase(fz);
        }
        // fin de Nuée d'ombres : Exécution (400 % de l'arme, +100 % par point de combo)
        if (nuees.count(pg) && !p->HasAura(MR_H_NUEE[0]))
        {
            nuees.erase(pg);
            Unit* cible = p->GetVictim();
            if (cible && cible->IsAlive() && p->CanAttack(cible) && p->IsWithinDistInMap(cible, 8.0f))
            {
                int32 bp = 400 + 100 * int32(p->GetComboPoints());
                p->CastCustomSpell(cible, MR_H_EXECUTION[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                p->ClearComboPoints();
            }
        }
    }

    void ClassesModule::RusesLogOut(Player* p)
    {
        uint64 pg = SRaw(p);
        ficellesTank.erase(pg);
        comboAvant.erase(pg);
        fumees.erase(pg);
        nuees.erase(pg);
        aRendre.erase(pg);
    }
}
