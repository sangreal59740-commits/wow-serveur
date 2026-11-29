// Chasseur : Pisteur (spé soutien, ex-Survie). Marque du traqueur (une seule cible), Appel du faucon (alliés liés),
// Trousse de survie, Fusée du pisteur (zone qui donne du toucher aux alliés), Leurre, Instinct de meute (le familier
// encaisse), Tir de la curée, Embuscade parfaite et La Grande Traque. Appelé par Soutiens.cpp, sous le verrou du module.

#include "SoutiensUtil.h"
#include "Entities/Pet.h"

#include <deque>

namespace cmangos_module
{
    namespace
    {
        struct ZoneP { uint32 map = 0; float x = 0, y = 0, z = 0; time_t fin = 0; std::unordered_set<uint64> touches; };
        struct Traque { uint64 proie = 0; time_t fin = 0; float x = 0, y = 0, z = 0; uint32 map = 0; };
        std::unordered_map<uint64, uint64> marques;                 // chasseur -> cible marquée
        std::unordered_map<uint64, std::deque<uint64>> faucons;     // chasseur -> alliés liés au faucon (ordre de pose)
        std::unordered_map<uint64, ZoneP> fusees;                   // chasseur -> Fusée du pisteur
        std::unordered_map<uint64, Traque> traques;                 // chasseur -> La Grande Traque en cours
        std::unordered_map<uint64, time_t> embuscadeLibre;          // chasseur -> dernière Embuscade relancée tout de suite
    }

    static int32 BonusMarque(Player* p, bool proie)
    {
        int32 base = proie ? 12 : 4;
        return base + int32(std::lround(0.4f * float(SRank(p, TP_OEIL, TP_OEIL_N)))) + int32(SRank(p, TP_IMPLACABLE, TP_IMPLACABLE_N));
    }

    static void Marquer(Player* p, Unit* cible, bool proie)
    {
        uint64 pg = SRaw(p);
        auto it = marques.find(pg);
        if (it != marques.end() && it->second != SRaw(cible))
            if (Unit* old = p->GetMap()->GetUnit(ObjectGuid(it->second)))
                old->RemoveAurasByCasterSpell(PS_H_MARQUE[0], p->GetObjectGuid());
        marques[pg] = SRaw(cible);
        int32 b0 = 0, b1 = BonusMarque(p, proie);
        cible->RemoveAurasByCasterSpell(PS_H_MARQUE[0], p->GetObjectGuid());
        p->CastCustomSpell(cible, PS_H_MARQUE[0], &b0, &b1, nullptr, TRIGGERED_OLD_TRIGGERED);
    }

    void ClassesModule::PisteurCast(Player* p, uint32 id, Spell* spell)
    {
        if (id == PS_FUSEE[0] && spell)
        {
            ZoneP& z = fusees[SRaw(p)];
            spell->m_targets.getDestination(z.x, z.y, z.z);
            z.map = p->GetMapId();
            z.fin = time(nullptr) + 20 + 5 * time_t(SRank(p, TP_FUSEE, TP_FUSEE_N));
        }
    }

    // coups des alliés sur la Proie : 20 % de chances que le familier du chasseur frappe aussi
    void ClassesModule::PisteurHitAllie(Player* p, uint32 /*id*/, Unit* victim, Spell* /*spell*/)
    {
        for (auto& kv : traques)
        {
            if (kv.second.proie != SRaw(victim) || urand(0, 99) >= 20)
                continue;
            Player* h = p->GetMap()->GetPlayer(ObjectGuid(kv.first));
            if (!h || (h != p && (!p->GetGroup() || h->GetGroup() != p->GetGroup())))
                continue;
            if (Pet* pet = h->GetPet())
                if (pet->IsAlive() && pet->IsWithinDistInMap(victim, 30.0f))
                    pet->CastSpell(victim, PS_H_COUP_FAM[0], TRIGGERED_OLD_TRIGGERED);
        }
    }

    void ClassesModule::PisteurHit(Player* p, uint32 id, Unit* victim, Spell* /*spell*/)
    {
        uint64 pg = SRaw(p);
        if (id == PS_MARQUE[0] && victim != p)
            Marquer(p, victim, false);
        else if (id == PS_TRAQUE[0] && victim != p)
        {
            Traque& t = traques[pg];
            t.proie = SRaw(victim);
            t.fin = time(nullptr) + 20 + (5 * time_t(SRank(p, TP_PROLONGEE, TP_PROLONGEE_N)) + 1) / 2;
            Marquer(p, victim, true);
            p->CastSpell(victim, PS_H_PROIE[0], TRIGGERED_OLD_TRIGGERED);
        }
        else if (id == PS_TROUSSE[0])
        {
            int32 pct = 15 + 5 * int32(SRank(p, TP_TROUSSE, TP_TROUSSE_N));
            std::vector<Unit*> cibles = { victim };
            if (victim != p)
                cibles.push_back(p);                     // règle des soutiens : le chasseur en profite aussi
            for (Unit* u : cibles)
            {
                int32 bp = int32(u->GetMaxHealth()) * pct / 100;
                p->CastCustomSpell(u, PS_H_SOIN[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
        }
        else if (id == PS_FAUCON[0] && victim != p)
        {
            auto& lst = faucons[pg];
            lst.erase(std::remove(lst.begin(), lst.end(), SRaw(victim)), lst.end());
            lst.push_back(SRaw(victim));
            size_t max = 1 + SRank(p, TP_VOLEE, TP_VOLEE_N);
            while (lst.size() > max)
            {
                if (Unit* old = p->GetMap()->GetUnit(ObjectGuid(lst.front())))
                    old->RemoveAurasByCasterSpell(PS_FAUCON[0], p->GetObjectGuid());
                lst.pop_front();
            }
            // Faucon aguerri : hâte en plus ; règle des soutiens : le chasseur a aussi son faucon
            int32 b0 = 2, b1 = 2, b2 = int32(SRank(p, TP_FAUCON, TP_FAUCON_N));
            for (Unit* u : { victim, static_cast<Unit*>(p) })
            {
                u->RemoveAurasByCasterSpell(PS_FAUCON[0], p->GetObjectGuid());
                p->CastCustomSpell(u, PS_FAUCON[0], &b0, &b1, &b2, TRIGGERED_OLD_TRIGGERED);
            }
        }
        else if (id == PS_LEURRE[0])
        {
            Unit* appat = p->GetPet() && p->GetPet()->IsAlive() ? static_cast<Unit*>(p->GetPet()) : static_cast<Unit*>(p);
            std::vector<Unit*> ennemis;
            SEnnemis(p, p, 20.0f, ennemis);
            std::sort(ennemis.begin(), ennemis.end(), [p](Unit* a, Unit* b) { return p->GetDistance(a) < p->GetDistance(b); });
            for (size_t i = 0; i < ennemis.size() && i < 3; ++i)
                appat->CastSpell(ennemis[i], PS_H_LEURRE[0], TRIGGERED_OLD_TRIGGERED);
        }
        else if (id == PS_INSTINCT[0] && victim != p)
            p->CastSpell(victim, PS_H_INSTINCT[0], TRIGGERED_OLD_TRIGGERED);
        else if (id == PS_CUREE[0] && victim != p)
        {
            if (victim->GetSpellAuraHolder(PS_H_MARQUE[0], p->GetObjectGuid()) && victim->GetHealthPercent() < 25.0f)
            {
                int32 dur = 8000 + 1000 * int32(SRank(p, TP_MISE, TP_MISE_N));
                std::vector<Player*> groupe;
                SGroupe(p, p, 30.0f, groupe);
                for (Player* m : groupe)
                {
                    p->CastSpell(m, PS_H_CUREE[0], TRIGGERED_OLD_TRIGGERED);
                    if (SpellAuraHolder* h = m->GetSpellAuraHolder(PS_H_CUREE[0], p->GetObjectGuid()))
                    {
                        h->SetAuraMaxDuration(dur);
                        h->SetAuraDuration(dur);
                        h->UpdateAuraDuration();
                    }
                }
            }
        }
        else if (id == PS_EMBUSCADE[0] && SRank(p, TP_PARFAITE, TP_PARFAITE_N))
        {
            // Embuscade parfaite : une deuxième charge, rendue une fois par minute
            time_t now = time(nullptr);
            time_t& last = embuscadeLibre[pg];
            if (now - last >= 60)
            {
                last = now;
                if (SpellEntry const* e = sSpellTemplate.LookupEntry<SpellEntry>(PS_EMBUSCADE[0]))
                    p->RemoveSpellCooldown(*e, true);
            }
        }
    }

    void ClassesModule::PisteurDamage(Unit* /*unit*/, Unit* victim, uint32 health, uint32 damage)
    {
        // Instinct de meute : 20 % (+5 % par rang de Familier gardien) des dégâts subis par l'allié passent sur le familier
        if (victim->GetTypeId() != TYPEID_PLAYER || !victim->IsAlive() || !damage || damage >= health)
            return;
        SpellAuraHolder* h = victim->GetSpellAuraHolder(PS_H_INSTINCT[0]);
        if (!h)
            return;
        Player* hp = victim->GetMap()->GetPlayer(h->GetCasterGuid());
        Pet* pet = hp ? hp->GetPet() : nullptr;
        if (!pet || !pet->IsAlive() || pet == victim)
            return;
        uint32 part = damage * (20 + 5 * SRank(hp, TP_GARDIEN, TP_GARDIEN_N)) / 100;
        uint32 hpet = pet->GetHealth();
        uint32 pris = std::min(part, hpet > 1 ? hpet - 1 : 0);
        victim->ModifyHealth(int32(part));
        if (pris)
            pet->ModifyHealth(-int32(pris));
    }

    void ClassesModule::PisteurUpkeep(Player* p)
    {
        uint64 pg = SRaw(p);
        time_t now = time(nullptr);
        // Instinct de survie : les points de vie du familier aussi
        if (Pet* pet = p->GetPet())
        {
            int32 v = 2 * int32(SRank(p, TP_SURVIE, TP_SURVIE_N));
            if (v)
                SPose(pet, p, PS_H_PET_PV[0], v);
            else if (pet->HasAura(PS_H_PET_PV[0]))
                pet->RemoveAurasDueToSpell(PS_H_PET_PV[0]);
        }
        // Fusée du pisteur : les membres du groupe dans la zone gagnent du toucher
        auto fz = fusees.find(pg);
        if (fz != fusees.end())
        {
            ZoneP& z = fz->second;
            std::unordered_set<uint64> touches;
            if (now < z.fin && p->GetMapId() == z.map)
            {
                std::vector<Player*> groupe;
                SGroupe(p, p, 200.0f, groupe);
                for (Player* m : groupe)
                    if (m->GetDistance(z.x, z.y, z.z) <= 10.0f)
                    {
                        touches.insert(SRaw(m));
                        SPose(m, p, PS_H_FUSEE[0], 2, 2);
                    }
            }
            for (uint64 g : z.touches)
                if (!touches.count(g))
                    if (Unit* u = p->GetMap()->GetUnit(ObjectGuid(g)))
                        u->RemoveAurasByCasterSpell(PS_H_FUSEE[0], p->GetObjectGuid());
            z.touches.swap(touches);
            if (now >= z.fin)
                fusees.erase(fz);
        }
        // La Grande Traque
        auto tq = traques.find(pg);
        if (tq != traques.end())
        {
            Traque& t = tq->second;
            Unit* proie = p->GetMap()->GetUnit(ObjectGuid(t.proie));
            if (proie && proie->IsAlive())
            {
                t.x = proie->GetPositionX(); t.y = proie->GetPositionY(); t.z = proie->GetPositionZ();
                if (now >= t.fin)
                {
                    // Curée : 1 500 points de dégâts à la Proie, doublés sous 25 % de vie
                    int32 bp = proie->GetHealthPercent() < 25.0f ? 3000 : 1500;
                    p->CastCustomSpell(proie, PS_H_CUREE_FIN[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                    proie->RemoveAurasByCasterSpell(PS_H_PROIE[0], p->GetObjectGuid());
                    if (proie->IsAlive())
                        Marquer(p, proie, false);
                    traques.erase(tq);
                }
            }
            else
            {
                // la Proie est morte : la marque saute sur l'ennemi le plus proche, le groupe est soigné de 10 %
                std::vector<Player*> groupe;
                SGroupe(p, p, 40.0f, groupe);
                for (Player* m : groupe)
                {
                    int32 bp = int32(m->GetMaxHealth()) / 10;
                    p->CastCustomSpell(m, PS_H_SOIN[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                }
                Unit* proche = nullptr;
                if (now < t.fin)
                {
                    std::vector<Unit*> ennemis;
                    SEnnemis(p, p, 40.0f, ennemis);
                    float best = 30.0f;
                    for (Unit* u : ennemis)
                    {
                        float d = u->GetDistance(t.x, t.y, t.z);
                        if (d < best && u->IsInCombat())
                        {
                            best = d;
                            proche = u;
                        }
                    }
                }
                if (proche)
                {
                    t.proie = SRaw(proche);
                    Marquer(p, proche, true);
                    p->CastSpell(proche, PS_H_PROIE[0], TRIGGERED_OLD_TRIGGERED);
                }
                else
                    traques.erase(tq);
            }
        }
    }

    void ClassesModule::PisteurLogOut(Player* p)
    {
        uint64 pg = SRaw(p);
        marques.erase(pg);
        faucons.erase(pg);
        fusees.erase(pg);
        traques.erase(pg);
        embuscadeLibre.erase(pg);
    }
}
