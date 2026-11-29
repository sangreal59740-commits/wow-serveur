// Spés soutien (29/11/2026) : Seigneur de guerre (Guerrier), et la suite (Pisteur, Maître des ruses, Oracle, Animiste, Éclaireur).
// Mécaniques que les données de sorts ne décrivent pas : étendards (auras de groupe recalculées chaque seconde), ordres,
// Interception, Cri de ralliement, Ordre : Charge !, Sang du meneur et l'Étendard du roi.
// Appelé par ClassesModule.cpp (crochets OnHit, OnDealDamage, Upkeep, mort évitée), sous son verrou.

#include "SoutiensUtil.h"



namespace cmangos_module
{
    // ------------------------------------------------------------------ Seigneur de guerre : étendards
    static Totem* Etendard(Player* p)
    {
        if (Totem* t = p->GetTotem(TOTEM_SLOT_FIRE))
            if (SDans(SG_BANNER, SG_BANNER_N, t->GetEntry()) && t->IsAlive())
                return t;
        return nullptr;
    }

    static float RayonEtendard(Player* p)
    {
        return 20.0f + 5.0f * float(std::min<uint32>(SRank(p, TS_PLANTE, TS_PLANTE_N), 2));
    }

    void ClassesModule::SoutEtendards(Player* p)
    {
        uint64 pg = SRaw(p);
        Banniere& b = bannieres[pg];
        Totem* t = Etendard(p);
        std::unordered_set<uint64> touches;
        if (t)
        {
            uint32 e = t->GetEntry();
            bool roi = e == SG_BANNER[3];
            if (p->GetTeam() == HORDE && t->GetDisplayId() != 14542)
                t->SetDisplayId(14542);
            // Étendard planté (rang 3) : l'étendard suit le guerrier
            if (SRank(p, TS_PLANTE, TS_PLANTE_N) >= 3 && !t->IsWithinDist(p, 3.0f))
                t->NearTeleportTo(p->GetPositionX(), p->GetPositionY(), p->GetPositionZ(), p->GetOrientation());
            if (roi)
            {
                b.roi = t->GetObjectGuid().GetRawValue();
                b.x = t->GetPositionX(); b.y = t->GetPositionY(); b.z = t->GetPositionZ();
            }
            float mult = (1.0f + 0.1f * float(SRank(p, TS_COMMANDANT, TS_COMMANDANT_N))) * (roi ? 2.0f : 1.0f);
            int32 dmg = int32(std::lround(5.0f * mult)), fer = -int32(std::lround(5.0f * mult));
            int32 hate = int32(std::lround(3.0f * mult)), vit = int32(std::lround(15.0f * mult));
            std::vector<Player*> groupe;
            SGroupe(p, t, RayonEtendard(p), groupe);
            for (Player* m : groupe)
            {
                touches.insert(SRaw(m));
                if (roi || e == SG_BANNER[0]) SPose(m, p, SG_H_GUERRE[0], dmg); else m->RemoveAurasByCasterSpell(SG_H_GUERRE[0], p->GetObjectGuid());
                if (roi || e == SG_BANNER[1]) SPose(m, p, SG_H_FER[0], fer); else m->RemoveAurasByCasterSpell(SG_H_FER[0], p->GetObjectGuid());
                if (roi || e == SG_BANNER[2])
                {
                    SPose(m, p, SG_H_VENT[0], hate, hate, hate);
                    SPose(m, p, SG_H_VENT2[0], vit);
                }
                else
                {
                    m->RemoveAurasByCasterSpell(SG_H_VENT[0], p->GetObjectGuid());
                    m->RemoveAurasByCasterSpell(SG_H_VENT2[0], p->GetObjectGuid());
                }
            }
        }
        // alliés sortis de la zone (ou étendard tombé) : leurs auras disparaissent
        for (uint64 g : b.touches)
            if (!touches.count(g))
                if (Unit* u = p->GetMap()->GetUnit(ObjectGuid(g)))
                    for (uint32 sid : { SG_H_GUERRE[0], SG_H_FER[0], SG_H_VENT[0], SG_H_VENT2[0] })
                        u->RemoveAurasByCasterSpell(sid, p->GetObjectGuid());
        b.touches.swap(touches);
        // fin de l'Étendard du roi : Cri de victoire (soin du groupe de 20 %, ennemis à 10 m étourdis 2 s)
        if (b.roi && (!t || t->GetEntry() != SG_BANNER[3]))
        {
            b.roi = 0;
            b.prolonge = 0;
            b.sauves.clear();
            std::vector<Player*> groupe;
            SGroupe(p, p, 40.0f, groupe);
            for (Player* m : groupe)
            {
                int32 bp = int32(m->GetMaxHealth()) / 5;
                p->CastCustomSpell(m, SG_H_SOIN[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
            std::vector<Unit*> ennemis;
            SEnnemis(p, p, 10.0f, ennemis);
            for (Unit* u : ennemis)
                p->CastSpell(u, SG_H_ETOURDI[0], TRIGGERED_OLD_TRIGGERED);
        }
    }

    // l'Étendard du roi d'un guerrier du groupe couvre-t-il ce joueur ?
    ClassesModule::Banniere* ClassesModule::RoiPour(Player const* m, Player** owner)
    {
        Group const* g = m->GetGroup();
        for (auto& kv : bannieres)
        {
            if (!kv.second.roi)
                continue;
            Player* w = m->GetMap() ? m->GetMap()->GetPlayer(ObjectGuid(kv.first)) : nullptr;
            if (!w || (w != m && (!g || w->GetGroup() != g)))
                continue;
            Totem* t = Etendard(w);
            if (!t || t->GetEntry() != SG_BANNER[3] || !t->IsWithinDistInMap(m, RayonEtendard(w)))
                continue;
            if (owner)
                *owner = w;
            return &kv.second;
        }
        return nullptr;
    }

    // ------------------------------------------------------------------ crochets
    void ClassesModule::SoutHit(Player* p, uint32 id, Unit* victim, Spell* spell)
    {
        // l'Étendard du roi : chaque critique d'un allié dans la zone rend 5 rage et prolonge l'étendard de 0,5 s (5 s au plus)
        if (SCritique(spell, victim))
        {
            Player* w = nullptr;
            if (Banniere* b = RoiPour(p, &w))
            {
                SRessource(w, p, 5, 0, 0);
                if (b->prolonge < 5000)
                    if (Totem* t = Etendard(w))
                    {
                        t->SetDuration(t->GetTotemDuration() + 500);
                        b->prolonge += 500;
                    }
            }
        }
        PisteurHitAllie(p, id, victim, spell);
        OracleHitAllie(p, victim, spell);
        switch (p->getClass())
        {
            case CLASS_WARRIOR: SeigneurHit(p, id, victim, spell); break;
            case CLASS_HUNTER: PisteurHit(p, id, victim, spell); break;
            case CLASS_ROGUE: RusesHit(p, id, victim, spell); break;
            case CLASS_PRIEST: OracleHit(p, id, victim, spell); break;
            case CLASS_DRUID: AnimisteHit(p, id, victim, spell); break;
            case 10: EclaireurHit(p, id, victim, spell); break;            // Sniper
            default: break;
        }
    }

    void ClassesModule::SeigneurHit(Player* p, uint32 id, Unit* victim, Spell* spell)
    {
        // Sang du meneur : les critiques peuvent remettre à zéro la recharge de Frappe d'ordre
        if (uint32 r = SRank(p, TS_MENEUR, TS_MENEUR_N))
            if (id != SG_FRAPPE[0] && SCritique(spell, victim) && urand(0, 99) < 10 * r)
                if (SpellEntry const* fe = sSpellTemplate.LookupEntry<SpellEntry>(SG_FRAPPE[0]))
                    p->RemoveSpellCooldown(*fe, true);
        if (id == SG_FRAPPE[0] && victim != p)
        {
            int32 h = 4 + int32(SRank(p, TS_FRAPPE_AM, TS_FRAPPE_AM_N));
            uint32 rc = SRank(p, TS_RAGE_CONT, TS_RAGE_CONT_N);
            std::vector<Player*> groupe;
            SGroupe(p, p, 20.0f, groupe);
            for (Player* m : groupe)
            {
                p->CastCustomSpell(m, SG_H_ORDRE[0], &h, &h, &h, TRIGGERED_OLD_TRIGGERED);
                if (rc && m != p)
                    SRessource(p, m, 3 * int32(rc), 3 * int32(rc), int32(rc));
            }
        }
        else if (id == SG_INTERCEPT[0] && victim != p)
        {
            float x, y, z;
            victim->GetClosePoint(x, y, z, p->GetObjectBoundingRadius(), 1.5f, victim->GetAngle(p));
            p->NearTeleportTo(x, y, z, p->GetAngle(victim), true);
            p->CastSpell(victim, SG_H_INTERCEPT[0], TRIGGERED_OLD_TRIGGERED);
        }
        else if (id == SG_ASSAUT[0] && victim != p)
        {
            SRessource(p, victim, 20, 20, 5);
            p->CastSpell(p, SG_ASSAUT[0], TRIGGERED_OLD_TRIGGERED);           // règle des soutiens : le guerrier en profite aussi
        }
        else if (id == SG_LIGNE[0] && victim != p)
            p->CastSpell(p, SG_LIGNE[0], TRIGGERED_OLD_TRIGGERED);
        else if (id == SG_RALLIEMENT[0] && victim == p)
        {
            int32 pct = 10 + 5 * int32(SRank(p, TS_RALLIEMENT_AM, TS_RALLIEMENT_AM_N));
            std::vector<Player*> groupe;
            SGroupe(p, p, 30.0f, groupe);
            for (Player* m : groupe)
            {
                int32 bp = int32(m->GetMaxHealth()) * pct / 100;
                p->CastCustomSpell(m, SG_H_SOIN[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                int32 tick = std::max(1, int32(m->GetMaxHealth()) / 100);      // 5 % en 10 s : 1 % toutes les 2 s
                p->CastCustomSpell(m, SG_H_HOT[0], &tick, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
        }
        else if (id == SG_CHARGE[0] && victim == p)
        {
            std::vector<Player*> groupe;
            SGroupe(p, p, 20.0f, groupe);
            for (Player* m : groupe)
                p->CastSpell(m, SG_H_CHARGE[0], TRIGGERED_OLD_TRIGGERED);
        }
    }

    void ClassesModule::SoutDamage(Unit* unit, Unit* victim, uint32 health, uint32 damage)
    {
        PisteurDamage(unit, victim, health, damage);
        RusesDamage(unit, victim, health, damage);
        OracleDamage(unit, victim, health, damage);
        AnimisteDamage(unit, victim, health, damage);
        EclaireurDamage(unit, victim, health, damage);
        // Ordre : Charge ! : le bonus de dégâts ne sert qu'une fois
        if (unit && unit != victim && damage && unit->HasAura(SG_H_CHARGE[0]))
            unit->RemoveAurasDueToSpell(SG_H_CHARGE[0]);
        // Interception : le guerrier encaisse 50 % des dégâts subis par l'allié
        if (unit != victim && victim->GetTypeId() == TYPEID_PLAYER && victim->IsAlive() && damage && damage < health)
            if (SpellAuraHolder* h = victim->GetSpellAuraHolder(SG_H_INTERCEPT[0]))
                if (Unit* wu = victim->GetMap()->GetUnit(h->GetCasterGuid()))
                    if (wu != victim && wu->IsAlive())
                    {
                        uint32 part = damage / 2;
                        uint32 hw = wu->GetHealth();
                        uint32 pris = std::min(part, hw > 1 ? hw - 1 : 0);
                        victim->ModifyHealth(int32(part));
                        if (pris)
                            wu->ModifyHealth(-int32(pris));
                    }
    }

    void ClassesModule::SoutUpkeep(Player* p)
    {
        if (p->getClass() == CLASS_WARRIOR || bannieres.count(SRaw(p)))
            SoutEtendards(p);
        if (p->getClass() == CLASS_HUNTER)
            PisteurUpkeep(p);
        else if (p->getClass() == CLASS_ROGUE)
            RusesUpkeep(p);
        else if (p->getClass() == CLASS_PRIEST)
            OracleUpkeep(p);
        else if (p->getClass() == CLASS_DRUID)
            AnimisteUpkeep(p);
        else if (p->getClass() == 10)
            EclaireurUpkeep(p);
    }

    void ClassesModule::SoutCast(Player* p, uint32 id, Unit* /*victim*/, Spell* spell)
    {
        if (p->getClass() == CLASS_HUNTER)
            PisteurCast(p, id, spell);
        else if (p->getClass() == CLASS_ROGUE)
            RusesCast(p, id, spell);
        else if (p->getClass() == CLASS_PRIEST)
            OracleCast(p, id, spell);
        else if (p->getClass() == 10)
            EclaireurCast(p, id, spell);
    }

    bool ClassesModule::SoutEviteMort(Player const* p)
    {
        // l'Étendard du roi : un allié dans la zone reste à 1 point de vie, une fois par allié
        if (Banniere* b = RoiPour(p, nullptr))
            if (b->sauves.insert(SRaw(p)).second)
                return true;
        return false;
    }

    void ClassesModule::SoutLogOut(Player* p)
    {
        auto it = bannieres.find(SRaw(p));
        if (it != bannieres.end())
        {
            for (uint64 g : it->second.touches)
                if (p->GetMap())
                    if (Unit* u = p->GetMap()->GetUnit(ObjectGuid(g)))
                        for (uint32 sid : { SG_H_GUERRE[0], SG_H_FER[0], SG_H_VENT[0], SG_H_VENT2[0] })
                            u->RemoveAurasByCasterSpell(sid, p->GetObjectGuid());
            bannieres.erase(it);
        }
        PisteurLogOut(p);
        RusesLogOut(p);
        OracleLogOut(p);
        AnimisteLogOut(p);
        EclaireurLogOut(p);
    }
}
