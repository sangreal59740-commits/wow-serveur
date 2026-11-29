#include "ClassesModule.h"
#include "ClassesData.h"

#include "AI/BaseAI/UnitAI.h"
#include "Chat/Chat.h"
#include "Entities/Creature.h"
#include "Entities/Pet.h"
#include "Entities/Player.h"
#include "Entities/Totem.h"
#include "Entities/Unit.h"
#include "Globals/ObjectAccessor.h"
#include "Groups/Group.h"
#include "Log/Log.h"
#include "Maps/Map.h"
#include "Server/WorldSession.h"
#include "Database/DatabaseEnv.h"
#include "Server/DBCStores.h"
#include "Spells/Spell.h"
#include "Spells/SpellAuras.h"
#include "Spells/SpellMgr.h"
#include "World/World.h"
#include "Maps/GridDefines.h"
#include "Grids/GridNotifiers.h"
#include "Grids/GridNotifiersImpl.h"
#include "Grids/CellImpl.h"

#include <algorithm>
#include <functional>
#include <mutex>
#include <unordered_map>
#include <cmath>

using namespace classes_data;

#ifdef ENABLE_PLAYERBOTS
// rôle imposé aux bots, lu par playerbot (AiFactory) : -1 aucun, 0 tank, 1 soin, 2 DPS corps à corps, 3 DPS distance
extern std::function<int(Player const*)> gRoleCustom;
extern bool (*gCpgEstCompagnon)(Player const*);            // module compagnons (patches/07-compagnons.patch)
#endif

namespace cmangos_module
{
    static const uint8 C_NECRO = 6;
    static const uint8 C_SNIPER = 10;
    static const uint8 C_META = 11;

    static ClassesModule* instance = nullptr;
    // profondeur d'appel : nos propres sorts déclenchés ne doivent pas relancer la logique (boucle infinie)
    static thread_local int s_depth = 0;
    struct DepthGuard { DepthGuard() { ++s_depth; } ~DepthGuard() { --s_depth; } };

    // ------------------------------------------------------------------ outils
    static bool In(const uint32_t* arr, uint32 n, uint32 id)
    {
        for (uint32 i = 0; i < n; ++i)
            if (arr[i] == id)
                return true;
        return false;
    }

    // rang le plus élevé connu (0 si aucun)
    static uint32 Best(Player* player, const uint32_t* arr, uint32 n)
    {
        for (int32 i = int32(n) - 1; i >= 0; --i)
            if (arr[i] && player->HasSpell(arr[i]))
                return arr[i];
        return 0;
    }

    // rang de talent appris (0 si aucun) ; les talents à plusieurs arbres sont rangés par blocs de `ranks`
    static uint32 TalentRank(Player* player, const uint32_t* arr, uint32 n, uint32 ranks)
    {
        uint32 best = 0;
        for (uint32 i = 0; i < n; ++i)
            if (arr[i] && player->HasSpell(arr[i]))
                best = std::max(best, (i % ranks) + 1);
        return best;
    }

    static uint32 TRank(Player* player, const uint32_t* arr, uint32 n)
    {
        return TalentRank(player, arr, n, n ? n : 1);
    }

    static bool Roll(float pct)
    {
        return pct > 0.0f && frand(0.0f, 100.0f) < pct;
    }

    // remplace l'aura cachée si sa valeur a changé (bp0 sur l'effet 1, bp1 sur l'effet 2)
    static void SetHiddenAura(Unit* u, uint32 spellId, int32 bp0, int32 bp1, Unit* source = nullptr)
    {
        int32 current = INT32_MIN;
        if (Aura* a = u->GetAura(spellId, EFFECT_INDEX_0))
            current = a->GetModifier()->m_amount;
        if (bp0 == 0 && bp1 == 0)
        {
            if (current != INT32_MIN)
                u->RemoveAurasDueToSpell(spellId);
            return;
        }
        if (current == bp0)
            return;
        u->RemoveAurasDueToSpell(spellId);
        u->CastCustomSpell(u, spellId, &bp0, &bp1, nullptr, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr,
                           source ? source->GetObjectGuid() : ObjectGuid());
    }

    static bool IsBot(Player* player)
    {
        return player->GetSession() && player->GetSession()->GetRemoteAddress() == "disconnected/bot";
    }

    // arbre de talents imposé aux bots (table custom_bot_arbre, remplie par le module vagues ; relue toutes les 30 s)
    static std::mutex arbreLock;
    static std::unordered_map<uint32, uint8> arbreBots;

    static void ChargerArbres()
    {
        std::unordered_map<uint32, uint8> m;
        if (auto r = CharacterDatabase.Query("SELECT `guid`, `arbre` FROM `custom_bot_arbre`"))
        {
            do
            {
                Field* f = r->Fetch();
                m[f[0].GetUInt32()] = f[1].GetUInt8();
            }
            while (r->NextRow());
        }
        std::lock_guard<std::mutex> g(arbreLock);
        arbreBots.swap(m);
    }

    // onglet (0 à 3) que le bot doit remplir, -1 si les talents sont laissés à playerbot (spé pré-faite)
    static int BotTab(Player* player)
    {
        uint8 cls = player->getClass();
        {
            std::lock_guard<std::mutex> g(arbreLock);
            auto it = arbreBots.find(player->GetGUIDLow());
            if (it != arbreBots.end())
                return it->second;
        }
        if (cls == C_NECRO || cls == C_SNIPER || cls == C_META)
            return int(player->GetGUIDLow() % 3);           // bots custom hors vague : un des 3 arbres, fixe
        if (cls >= 12)
            return int(player->GetGUIDLow() % 4);           // Tisserand, Fossoyeur, Martyr : un des 4 arbres, fixe
        return -1;
    }

    // bots de classe vanilla qui jouent la 4e spé (imposée par la vague)
    static bool Is4thBot(Player* player)
    {
        uint8 cls = player->getClass();
        return IsBot(player) && cls < 12 && cls != C_NECRO && cls != C_SNIPER && cls != C_META && BotTab(player) == 3;
    }

    static bool EnGroupe(Player* p)
    {
        return p->GetGroup() && p->GetGroup()->GetMembersCount() > 1;
    }

    // rôle d'un bot qui joue une 4e spé ou une classe custom : -1 (laissé à playerbot), 0 tank, 1 soin, 2 DPS cac, 3 DPS distance
    static int RoleBot(Player* player)
    {
        if (!player || !IsBot(player))
            return -1;
        uint8 cls = player->getClass();
        if (cls == C_NECRO || cls == C_SNIPER)
            return 3;
        int tab = BotTab(player);
        if (cls == C_META)
            return tab == 0 ? 1 : tab == 2 ? 0 : 2;     // Totémique soin, Druidique cac, Angélique tank
        if (cls >= 12 && tab >= 0 && tab <= 3)
        {
            // Tisserand : Trame soin, Lien soutien, Fil tranchant distance, Moire cac
            // Fossoyeur : Profanateur cac, Requiem distance, Charnier cac (le chien), Passeur soutien
            // Martyr : Bastion tank, Saignée cac, Offrande soin, Hémophage cac
            static const int ROLES[3][4] = { { 1, 3, 3, 2 }, { 2, 3, 2, 3 }, { 0, 2, 1, 2 } };
            return ROLES[cls - 12][tab];
        }
        if (tab != 3)
            return -1;
        switch (cls)
        {
            case 1: return 2;   // Berserker
            case 2: return 3;   // Soleil
            case 3: return 1;   // Infirmier
            case 4: return 2;   // Fantôme
            case 5: return 1;   // Corrompu
            case 7: return 0;   // Ruines
            case 8: return 1;   // Nature
            case 9: return 0;   // Transfuge
        }
        return -1;
    }

    static int32 SpellValue(SpellEntry const* info, uint32 eff = 0)
    {
        return info ? info->CalculateSimpleValue(SpellEffectIndex(eff)) : 0;
    }

    static void Say(Player* player, const char* text)
    {
        if (!IsBot(player))
            ChatHandler(player).SendSysMessage(text);
    }

    // membres du groupe (ou le joueur seul) à moins de `range` mètres de `center`
    // cible de combat d'un bot : sa cible de mêlée, sinon celle qu'il a sélectionnée, sinon le monstre que tape
    // un membre du groupe (le tank) ou qui l'attaque lui. Les lanceurs de sorts n'ont souvent pas de cible de mêlée.
    static Unit* CibleCombat(Player* bot)
    {
        auto ok = [&](Unit* u) { return u && u->IsAlive() && bot->CanAttack(u) && u->IsInMap(bot) && bot->IsWithinDistInMap(u, 40.0f); };
        Unit* v = bot->GetVictim();
        if (ok(v))
            return v;
        if (ObjectGuid sel = bot->GetSelectionGuid())
            if (Unit* u = bot->GetMap()->GetUnit(sel))
                if (ok(u) && u->IsInCombat())
                    return u;
        if (Group* g = bot->GetGroup())
            for (GroupReference* ref = g->GetFirstMember(); ref; ref = ref->next())
                if (Player* m = ref->getSource())
                    if (m != bot && m->IsAlive() && m->IsInMap(bot))
                        if (Unit* u = m->GetVictim())
                            if (ok(u) && u->IsInCombat())
                                return u;
        for (Unit* a : bot->getAttackers())
            if (ok(a))
                return a;
        return nullptr;
    }

    static void GroupAround(Player* p, Unit* center, float range, std::vector<Unit*>& out)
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

    static float HpPct(Unit* u)
    {
        return u->GetMaxHealth() ? float(u->GetHealth()) / float(u->GetMaxHealth()) : 1.0f;
    }

    ClassesModule::ClassesModule() : Module("Classes", nullptr)
    {
        instance = this;
    }

    void ClassesModule::OnInitialize()
    {
        CharacterDatabase.Execute("CREATE TABLE IF NOT EXISTS `custom_bot_arbre` (`guid` INT UNSIGNED NOT NULL, `arbre` TINYINT UNSIGNED NOT NULL,"
                                  " PRIMARY KEY (`guid`)) ENGINE=InnoDB DEFAULT CHARSET=utf8");
        ChargerArbres();
        gEviteMort = [](Player const* p)
        {
            if (!instance)
                return false;
            if (instance->NouvEviteMort(p))
                return true;
            std::lock_guard<std::recursive_mutex> guard(instance->lock);
            return instance->SoutEviteMort(p);
        };
#ifdef ENABLE_PLAYERBOTS
        gRoleCustom = [](Player const* cp) -> int { return RoleBot(const_cast<Player*>(cp)); };
#endif   // Fil du destin, Refus du trépas
        sLog.outString("Classes custom : %u invocations du Nécromancien, IA des bots active, %u bot(s) à arbre imposé", INVOCATIONS_N, uint32(arbreBots.size()));
    }

    // ------------------------------------------------------------------ Nécromancien : armée
    uint32 ClassesModule::MaxPoints(Player* player) const
    {
        uint32 lvl = player->GetLevel();
        uint32 pts = 1 + (lvl >= 20 ? 1 : 0) + (lvl >= 40 ? 1 : 0) + (lvl >= 60 ? 1 : 0);
        if (T_HORDE[0] && player->HasSpell(T_HORDE[0])) ++pts;
        if (T_ARMEE[0] && player->HasSpell(T_ARMEE[0])) ++pts;
        if (T_LEGION[0] && player->HasSpell(T_LEGION[0])) ++pts;
        if (T_NEC_PACTE[0] && player->HasSpell(T_NEC_PACTE[0])) ++pts;        // Nécropole : Pacte des colosses
        if (T_NEC_HORDE[0] && player->HasSpell(T_NEC_HORDE[0])) ++pts;        // Nécropole : Horde des tombes
        return pts;
    }

    void ClassesModule::CleanArmy(Player* player)
    {
        auto it = armies.find(player->GetObjectGuid().GetRawValue());
        if (it == armies.end())
            return;
        // seules les invocations encore dans la liste des gardiens du joueur comptent
        // (un gardien renvoyé quitte cette liste tout de suite, même s'il reste un instant sur la carte)
        std::vector<uint64> alive;
        player->CallForAllControlledUnits([&](Unit* u) { if (u && u->IsAlive()) alive.push_back(u->GetObjectGuid().GetRawValue()); },
                                          CONTROLLED_GUARDIANS);
        auto& dq = it->second;
        dq.erase(std::remove_if(dq.begin(), dq.end(), [&](const ArmyEntry& e)
        {
            return std::find(alive.begin(), alive.end(), e.guid) == alive.end();
        }), dq.end());
    }

    template<typename F> void ClassesModule::ForArmy(Player* player, bool withPet, F f)
    {
        std::vector<Unit*> units;
        player->CallForAllControlledUnits([&](Unit* u) { if (u && u->IsAlive()) units.push_back(u); },
                                          CONTROLLED_GUARDIANS | (withPet ? CONTROLLED_PET : 0));
        for (Unit* u : units)
            f(u);
    }

    void ClassesModule::Summon(Player* player, uint32 index)
    {
        const Invocation& inv = INVOCATIONS[index];
        CleanArmy(player);
        auto& dq = armies[player->GetObjectGuid().GetRawValue()];
        uint32 maxPts = MaxPoints(player);
        if (inv.cost > maxPts)
        {
            Say(player, "Pas assez de points d'invocation pour cette créature.");
            return;
        }
        uint32 used = 0;
        for (auto const& e : dq)
            used += e.cost;
        Map* map = player->GetMap();
        while (!dq.empty() && used + inv.cost > maxPts)
        {
            ArmyEntry old = dq.front();
            dq.pop_front();
            used -= old.cost;
            if (Pet* pet = map->GetPet(ObjectGuid(old.guid)))
                pet->Unsummon(PET_SAVE_AS_DELETED, player);
        }

        // invocations déjà présentes, pour retrouver la nouvelle
        std::vector<uint64> before;
        ForArmy(player, false, [&](Unit* u) { before.push_back(u->GetObjectGuid().GetRawValue()); });
        player->CastSpell(player, inv.hidden, TRIGGERED_OLD_TRIGGERED);
        ForArmy(player, false, [&](Unit* u)
        {
            uint64 g = u->GetObjectGuid().GetRawValue();
            if (u->GetEntry() == inv.entry && std::find(before.begin(), before.end(), g) == before.end())
            {
                dq.push_back({ g, inv.cost });
                if (u->AI())
                    u->AI()->SetReactState(REACT_DEFENSIVE);
            }
        });
    }

    void ClassesModule::NecroCast(Player* player, uint32 id, Unit* victim, Spell* spell)
    {
        // invocations
        for (uint32 i = 0; i < INVOCATIONS_N; ++i)
        {
            if (INVOCATIONS[i].front == id)
            {
                Summon(player, i);
                return;
            }
        }

        if (NecropoleCast(player, id, victim))
            return;
        SpellEntry const* info = spell->m_spellInfo;
        if (In(N_PESTE_EXPLO, N_PESTE_EXPLO_N, id))
        {
            int32 bp = SpellValue(info) + int32(player->SpellBaseDamageBonusDone(SPELL_SCHOOL_MASK_NATURE) * 0.15f);
            ForArmy(player, false, [&](Unit* u) { u->CastCustomSpell(u, N_H_PESTE, &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED); });
        }
        else if (In(N_BERSERK, N_BERSERK_N, id))
            ForArmy(player, true, [&](Unit* u) { u->CastSpell(u, N_H_BERSERK, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, player->GetObjectGuid()); });
        else if (In(N_MORTEXPLO, N_MORTEXPLO_N, id))
        {
            ForArmy(player, false, [&](Unit* u)
            {
                int32 bp = int32(u->GetMaxHealth() / 10);
                u->CastCustomSpell(u, N_H_MORTEXPLO, &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                if (u->GetHealth() > uint32(bp))
                    u->SetHealth(u->GetHealth() - bp);
            });
        }
        else if (In(N_RENOVATION, N_RENOVATION_N, id))
        {
            int32 tick = std::max(1, (SpellValue(info) + int32(player->SpellBaseHealingBonusDone(SPELL_SCHOOL_MASK_NATURE) * 0.67f)) / 10);
            ForArmy(player, true, [&](Unit* u) { u->CastCustomSpell(u, N_H_RENOV, &tick, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, player->GetObjectGuid()); });
        }
        else if (In(N_SANG, N_SANG_N, id))
        {
            int32 bp0 = SpellValue(info) + int32(player->SpellBaseDamageBonusDone(SPELL_SCHOOL_MASK_FIRE) * 0.15f);
            int32 bp1 = std::max(1, bp0 * 2 / 5);
            ForArmy(player, false, [&](Unit* u) { u->CastCustomSpell(u, N_H_SANG, &bp0, &bp1, nullptr, TRIGGERED_OLD_TRIGGERED); });
        }
        else if (In(N_CHEVALIER_RENF, N_CHEVALIER_RENF_N, id))
        {
            Unit* knight = nullptr;
            ForArmy(player, false, [&](Unit* u) { if (u->GetEntry() == INVOCATIONS[5].entry) knight = u; });
            if (!knight)
            {
                Say(player, "Il vous faut un Chevalier de la mort.");
                return;
            }
            knight->CastSpell(knight, N_H_BULLE, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, player->GetObjectGuid());
            if (Group* group = player->GetGroup())
            {
                for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
                    if (Player* m = ref->getSource())
                        if (m->IsAlive() && m->IsWithinDistInMap(player, 40.0f))
                            m->CastSpell(m, N_H_ABSORBE, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, player->GetObjectGuid());
            }
            else
                player->CastSpell(player, N_H_ABSORBE, TRIGGERED_OLD_TRIGGERED);
        }
        else if (In(N_ANNIHILATION, N_ANNIHILATION_N, id))
        {
            std::vector<uint64> before;
            ForArmy(player, false, [&](Unit* u) { before.push_back(u->GetObjectGuid().GetRawValue()); });
            for (uint32 i = 0; i < INVOCATIONS_N; ++i)
                if (player->HasSpell(INVOCATIONS[i].front))
                    player->CastSpell(player, INVOCATIONS[i].anni, TRIGGERED_OLD_TRIGGERED);
            ForArmy(player, false, [&](Unit* u)
            {
                if (std::find(before.begin(), before.end(), u->GetObjectGuid().GetRawValue()) == before.end())
                {
                    u->CastSpell(u, N_H_AFFAIBLI, TRIGGERED_OLD_TRIGGERED);
                    u->SetHealth(u->GetMaxHealth() / 2);
                }
            });
        }
        else if (In(N_MORT, N_MORT_N, id))
        {
            if (!victim || !victim->IsAlive())
                return;
            const uint32_t* lists[] = { N_DOT_MOT, N_DOT_CORRUPTION, N_DOT_VOL, N_DOT_MALEDICTION, N_DOT_PESTE, N_DOT_MAUDIT };
            const uint32 sizes[] = { N_DOT_MOT_N, N_DOT_CORRUPTION_N, N_DOT_VOL_N, N_DOT_MALEDICTION_N, N_DOT_PESTE_N, N_DOT_MAUDIT_N };
            const uint32_t* dups[] = { N_DUP_MOT, N_DUP_CORRUPTION, N_DUP_VOL, N_DUP_MALEDICTION, N_DUP_PESTE, N_DUP_MAUDIT };
            const uint32 dsizes[] = { N_DUP_MOT_N, N_DUP_CORRUPTION_N, N_DUP_VOL_N, N_DUP_MALEDICTION_N, N_DUP_PESTE_N, N_DUP_MAUDIT_N };
            bool doubled = T_DOUBLE[0] && player->HasSpell(T_DOUBLE[0]);
            for (uint32 i = 0; i < 6; ++i)
            {
                uint32 r = Best(player, lists[i], sizes[i]);
                if (!r)
                    continue;
                // Fléau double : la copie (autre identifiant) se cumule avec la DoT d'origine
                if (doubled)
                    for (uint32 j = 0; j < sizes[i] && j < dsizes[i]; ++j)
                        if (lists[i][j] == r)
                            r = dups[i][j];
                player->CastSpell(victim, r, TRIGGERED_OLD_TRIGGERED);
            }
        }
        else if (In(N_CAMOUFLAGE, N_CAMOUFLAGE_N, id))
            ForArmy(player, true, [&](Unit* u) { u->CastSpell(u, N_H_CAMOU, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, player->GetObjectGuid()); });
    }

    // ------------------------------------------------------------------ Nécromancien : Nécropole (4e spé, tank par les invocations)
    static bool EstMineure(Unit* u)
    {
        uint32 e = u->GetEntry();
        return e == INVOCATIONS[0].entry || e == INVOCATIONS[1].entry || e == INVOCATIONS[3].entry || e == INVOCATIONS[4].entry;
    }

    // invocation principale : le géant, sinon l'abomination, sinon la plus ancienne
    Unit* ClassesModule::MainSummon(Player* player)
    {
        CleanArmy(player);
        Unit* geant = nullptr;
        Unit* abo = nullptr;
        Unit* first = nullptr;
        Map* map = player->GetMap();
        for (auto const& e : armies[player->GetObjectGuid().GetRawValue()])
            if (Pet* pet = map->GetPet(ObjectGuid(e.guid)))
            {
                if (!pet->IsAlive())
                    continue;
                if (!first) first = pet;
                if (pet->GetEntry() == C_GEANT && !geant) geant = pet;
                if (pet->GetEntry() == INVOCATIONS[2].entry && !abo) abo = pet;
            }
        return geant ? geant : abo ? abo : first;
    }

    // raccourcit la recharge d'un sort du joueur (talents Ordre rapide, Mur amélioré)
    static void Recharge(Player* player, uint32 spellId, uint32 ms)
    {
        if (SpellEntry const* info = sSpellTemplate.LookupEntry<SpellEntry>(spellId))
        {
            player->RemoveSpellCooldown(*info, true);
            player->AddCooldown(*info, nullptr, false, ms, true);
        }
    }

    bool ClassesModule::NecropoleCast(Player* player, uint32 id, Unit* victim)
    {
        if (id != NEC_ORDRE && id != NEC_CRI && id != NEC_MUR && id != NEC_SACRIFICE && id != NEC_RUGISSEMENT && id != NEC_TITAN)
            return false;
        Unit* main = MainSummon(player);
        if (!main)
        {
            Say(player, "Il vous faut une invocation.");
            return true;
        }
        if (id == NEC_ORDRE)
        {
            if (victim && victim->IsAlive())
                main->CastSpell(victim, NEC_H_TAUNT, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, player->GetObjectGuid());
            if (uint32 r = TRank(player, T_NEC_ORDRE, T_NEC_ORDRE_N))
                Recharge(player, NEC_ORDRE, 8000 - 2000 * r);
        }
        else if (id == NEC_CRI)
            ForArmy(player, false, [&](Unit* u) { u->CastSpell(u, NEC_H_CRI, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, player->GetObjectGuid()); });
        else if (id == NEC_MUR)
        {
            ForArmy(player, true, [&](Unit* u) { u->CastSpell(u, NEC_H_MUR, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, player->GetObjectGuid()); });
            if (uint32 r = TRank(player, T_NEC_MUR, T_NEC_MUR_N))
                Recharge(player, NEC_MUR, 180000 - 30000 * r);
        }
        else if (id == NEC_SACRIFICE)
        {
            Pet* mineure = nullptr;
            Map* map = player->GetMap();
            for (auto const& e : armies[player->GetObjectGuid().GetRawValue()])
                if (Pet* pet = map->GetPet(ObjectGuid(e.guid)))
                    if (pet != main && pet->IsAlive() && EstMineure(pet))
                    {
                        mineure = pet;
                        break;
                    }
            if (!mineure)
            {
                Say(player, "Il vous faut une invocation mineure (squelette, goule, chien, squelette de givre).");
                return true;
            }
            mineure->Unsummon(PET_SAVE_AS_DELETED, player);
            CleanArmy(player);
            main->SetHealth(std::min(main->GetMaxHealth(), main->GetHealth() + main->GetMaxHealth() * 15 / 100));
        }
        else
        {
            Unit* geant = main->GetEntry() == C_GEANT ? main : nullptr;
            if (!geant)
            {
                Say(player, "Il vous faut un géant mort-vivant.");
                return true;
            }
            if (id == NEC_RUGISSEMENT)
            {
                geant->CastSpell(geant, NEC_H_CRI15, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, player->GetObjectGuid());
                geant->CastSpell(geant, NEC_H_MENACE3, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, player->GetObjectGuid());
            }
            else
            {
                geant->CastSpell(geant, NEC_H_TITAN, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, player->GetObjectGuid());
                geant->CastSpell(geant, NEC_H_TITAN_TAILLE, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, player->GetObjectGuid());
                if (uint32 r = TRank(player, T_NEC_TITAN, T_NEC_TITAN_N))
                    for (uint32 sp : { NEC_H_TITAN, NEC_H_TITAN_TAILLE })
                        if (SpellAuraHolder* h = geant->GetSpellAuraHolder(sp))
                        {
                            h->SetAuraMaxDuration(20000 + 2500 * r);
                            h->SetAuraDuration(20000 + 2500 * r);
                            h->UpdateAuraDuration();
                        }
            }
        }
        return true;
    }

    // remplace une aura cachée à 3 effets si une de ses valeurs a changé
    static void SetHiddenAura3(Unit* u, uint32 spellId, int32 bp0, int32 bp1, int32 bp2, Unit* source)
    {
        int32 cur[3] = { INT32_MIN, INT32_MIN, INT32_MIN };
        for (int i = 0; i < 3; ++i)
            if (Aura* a = u->GetAura(spellId, SpellEffectIndex(i)))
                cur[i] = a->GetModifier()->m_amount;
        if (!bp0 && !bp1 && !bp2)
        {
            if (cur[0] != INT32_MIN || cur[1] != INT32_MIN || cur[2] != INT32_MIN)
                u->RemoveAurasDueToSpell(spellId);
            return;
        }
        if (cur[0] == bp0 && cur[1] == bp1 && cur[2] == bp2)
            return;
        u->RemoveAurasDueToSpell(spellId);
        u->CastCustomSpell(u, spellId, &bp0, &bp1, &bp2, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, source ? source->GetObjectGuid() : ObjectGuid());
    }

    void ClassesModule::NecropoleUpkeep(Player* player, std::vector<Unit*> const& army)
    {
        // Pacte des colosses : apprend le géant, sorts du Nécromancien -40 %
        uint32 rP = TRank(player, T_NEC_PACTE, T_NEC_PACTE_N);
        uint32 geantFront = INVOCATIONS[INVOCATIONS_N - 1].front;
        if (rP && !player->HasSpell(geantFront))
            player->learnSpell(geantFront, false);
        else if (!rP && player->HasSpell(geantFront))
            player->removeSpell(geantFront, false, false);
        SetHiddenAura(player, NEC_H_PACTE, rP ? -40 : 0, 0);

        uint32 rOs = TRank(player, T_NEC_OS, T_NEC_OS_N), rF = TRank(player, T_NEC_FUREUR, T_NEC_FUREUR_N);
        uint32 rC = TRank(player, T_NEC_CHAIR, T_NEC_CHAIR_N), rA = TRank(player, T_NEC_ANCRAGE, T_NEC_ANCRAGE_N);
        bool colosse = T_NEC_COLOSSE[0] && player->HasSpell(T_NEC_COLOSSE[0]);
        for (Unit* u : army)
        {
            bool gros = u->GetEntry() == C_GEANT || u->GetEntry() == INVOCATIONS[2].entry;
            int32 arm = int32(6 * rOs), men = gros ? int32(20 * rF) : 0, pv = int32(4 * rC + (gros ? 4 * rP : 0));
            if (u->GetEntry() == C_GEANT && colosse)
                pv += 20;
            SetHiddenAura3(u, NEC_H_OS, arm, men, pv, player);
            SetHiddenAura3(u, NEC_H_ANCRAGE, int32(2 * rA), int32(2 * rA), gros ? int32(4 * rP) : 0, player);
            if (u->GetEntry() == C_GEANT)
            {
                bool has = u->HasAura(NEC_H_COLOSSE);
                if (colosse && !has)
                    u->CastSpell(u, NEC_H_COLOSSE, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, player->GetObjectGuid());
                else if (!colosse && has)
                    u->RemoveAurasDueToSpell(NEC_H_COLOSSE);
            }
        }
        // Moelle vivace : 1 % des PV par rang toutes les 5 s
        if (uint32 rM = TRank(player, T_NEC_MOELLE, T_NEC_MOELLE_N))
        {
            uint32& t = moelleTick[player->GetObjectGuid().GetRawValue()];
            if (++t >= 5)
            {
                t = 0;
                for (Unit* u : army)
                    if (u->IsAlive() && u->GetHealth() < u->GetMaxHealth())
                        u->SetHealth(std::min(u->GetMaxHealth(), u->GetHealth() + u->GetMaxHealth() * rM / 100));
            }
        }
        // Lien d'os : 30 % des dégâts subis (+10 % par rang du talent) vont sur l'invocation principale
        Unit* main = MainSummon(player);
        bool lienOs = player->HasAura(NEC_LIEN) && main;
        if (lienOs)
        {
            int32 pct = int32(30 + 10 * TRank(player, T_NEC_LIEN, T_NEC_LIEN_N));
            SpellAuraHolder* held = player->GetSpellAuraHolder(N_H_LIEN);
            int32 cur = INT32_MIN;
            if (Aura* a = player->GetAura(N_H_LIEN, EFFECT_INDEX_0))
                cur = a->GetModifier()->m_amount;
            if (!held || held->GetCasterGuid() != main->GetObjectGuid() || cur != pct)
            {
                player->RemoveAurasDueToSpell(N_H_LIEN);
                main->CastCustomSpell(player, N_H_LIEN, &pct, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
        }
        // Aimant à haine : les ennemis qui attaquent le Nécromancien ou un soigneur du groupe se tournent vers l'invocation principale
        uint32 rAim = TRank(player, T_NEC_AIMANT, T_NEC_AIMANT_N);
        if (rAim && main && player->IsInCombat())
        {
            std::vector<Unit*> proteges;
            proteges.push_back(player);
            if (Group* g = player->GetGroup())
                for (GroupReference* ref = g->GetFirstMember(); ref; ref = ref->next())
                    if (Player* m = ref->getSource())
                        if (m != player && m->IsInMap(player) && (m->getClass() == CLASS_PRIEST || RoleBot(m) == 1))
                            proteges.push_back(m);
            float menace = float(player->GetLevel() * 5 * rAim);
            for (Unit* pr : proteges)
                for (Unit* att : pr->getAttackers())
                    if (att && att->IsAlive() && att->GetTypeId() == TYPEID_UNIT && att->CanHaveThreatList())
                        att->AddThreat(main, menace);
        }
    }

    // sorts des invocations : Haine viscérale ; sort du joueur : Carapace améliorée
    void ClassesModule::NecropoleHit(Unit* caster, uint32 id, Unit* victim)
    {
        if (caster->GetTypeId() == TYPEID_PLAYER)
        {
            if (id != NEC_CARAPACE)
                return;
            Player* p = static_cast<Player*>(caster);
            if (uint32 r = TRank(p, T_NEC_CARAPACE, T_NEC_CARAPACE_N))
                if (Aura* a = victim->GetAura(NEC_CARAPACE, EFFECT_INDEX_0))
                    a->GetModifier()->m_amount = a->GetModifier()->m_amount * int32(100 + 10 * r) / 100;
            return;
        }
        uint32 e = caster->GetEntry();
        if (e != C_GEANT && e != INVOCATIONS[2].entry)
            return;
        Unit* owner = caster->GetOwner();
        if (!owner || owner->GetTypeId() != TYPEID_PLAYER || !victim->CanHaveThreatList())
            return;
        Player* p = static_cast<Player*>(owner);
        if (uint32 r = TRank(p, T_NEC_HAINE, T_NEC_HAINE_N))
            victim->AddThreat(caster, float(caster->GetLevel() * 8 * r));
    }

    // Drain nécrotique : l'invocation principale est soignée des dégâts infligés
    void ClassesModule::NecropoleDrain(Aura* aura)
    {
        Unit* c = aura->GetCaster();
        if (!c || c->GetTypeId() != TYPEID_PLAYER)
            return;
        Player* p = static_cast<Player*>(c);
        Unit* main = MainSummon(p);
        if (!main || !main->IsAlive())
            return;
        int32 soin = aura->GetModifier()->m_amount * int32(100 + 10 * TRank(p, T_NEC_DRAIN, T_NEC_DRAIN_N)) / 100;
        if (soin > 0)
            main->SetHealth(std::min(main->GetMaxHealth(), main->GetHealth() + uint32(soin)));
    }

    // Aspect du gardien : la menace des dégâts du Nécromancien passe sur son invocation principale ;
    // Titan de la Nécropole : chaque coup du géant provoque sa cible
    void ClassesModule::NecropoleDamage(Unit* unit, Unit* victim, uint32 damage)
    {
        if (!victim->CanHaveThreatList() || !victim->IsAlive())
            return;
        if (unit->GetTypeId() == TYPEID_PLAYER)
        {
            Player* p = static_cast<Player*>(unit);
            if (p->getClass() != C_NECRO || !p->HasAura(NEC_ASPECT))
                return;
            if (Unit* main = MainSummon(p))
                victim->AddThreat(main, float(damage));
            return;
        }
        if (unit->GetEntry() == C_GEANT && unit->HasAura(NEC_H_TITAN))
            victim->AddThreat(unit, float(damage) * 2.0f);
    }

    // IA du bot Nécropole : protège et soigne ses invocations, garde l'aggro sur le géant
    bool ClassesModule::NecropoleBot(Player* bot, Unit* victim)
    {
        if (bot->HasSpell(NEC_ASPECT) && !bot->HasAura(NEC_ASPECT) && TryCast(bot, bot, NEC_ASPECT))
            return true;
        Unit* main = MainSummon(bot);
        if (bot->HasSpell(NEC_LIEN) && !bot->HasAura(NEC_LIEN) && main && TryCast(bot, bot, NEC_LIEN))
            return true;
        if (!victim || !main)
            return false;
        uint32 ennemis = 0;
        for (Unit* att : main->getAttackers())
            if (att && att->IsAlive())
                ++ennemis;
        for (Unit* att : bot->getAttackers())
            if (att && att->IsAlive())
                ++ennemis;
        float pv = main->GetHealthPercent();
        if (pv < 60.0f && TryCast(bot, bot, NEC_TITAN))
            return true;
        if (pv < 40.0f && TryCast(bot, bot, NEC_MUR))
            return true;
        if (pv < 45.0f && TryCast(bot, bot, NEC_SACRIFICE))
            return true;
        if (pv < 75.0f && !main->HasAura(NEC_CARAPACE) && TryCast(bot, main, NEC_CARAPACE))
            return true;
        if (victim->GetVictim() != main && TryCast(bot, victim, NEC_ORDRE))
            return true;
        if (ennemis >= 3 && (TryCast(bot, bot, NEC_RUGISSEMENT) || TryCast(bot, bot, NEC_CRI)))
            return true;
        if (pv < 90.0f && TryCast(bot, victim, NEC_DRAIN))
            return true;
        return false;
    }

    // ------------------------------------------------------------------ Sniper
    void ClassesModule::SniperCast(Player* player, uint32 id, Unit* /*victim*/)
    {
        // balles maîtrisées : recharge propre, hors recharge partagée
        struct Maitrise { const uint32_t* ranks; uint32 n; const uint32_t* talent; uint32 cd; };
        const Maitrise maitrises[] = { { S_BALLE2_FEU, S_BALLE2_FEU_N, T_B_FEU, 20000 }, { S_BALLE2_EAU, S_BALLE2_EAU_N, T_B_EAU, 15000 },
                                       { S_BALLE2_GIVRE, S_BALLE2_GIVRE_N, T_B_GIVRE, 15000 } };
        for (auto const& m : maitrises)
        {
            if (In(m.ranks, m.n, id) && m.talent[0] && player->HasSpell(m.talent[0]))
            {
                player->RemoveSpellCategoryCooldown(BULLET_CAT, true);
                if (SpellEntry const* info = sSpellTemplate.LookupEntry<SpellEntry>(id))
                    player->AddCooldown(*info, nullptr, false, m.cd, true);
                return;
            }
        }
        if (In(S_RECUL, S_RECUL_N, id))
            player->KnockBackWithAngle(player->GetOrientation() + 3.14159265f, 20.5f, 7.0f);   // environ 15 m (temps de vol 2 x 7 / 19,3 = 0,73 s)
        else if (In(S_APPEL, S_APPEL_N, id))
        {
            std::vector<uint64> before;
            ForArmy(player, false, [&](Unit* u) { before.push_back(u->GetObjectGuid().GetRawValue()); });
            for (uint32 i = 0; i < S_BEASTS_N && i < S_BEAST_HIDDEN_N; ++i)
                if (player->HasSpell(S_BEASTS[i]))
                    player->CastSpell(player, S_BEAST_HIDDEN[i], TRIGGERED_OLD_TRIGGERED);
            ForArmy(player, false, [&](Unit* u)
            {
                if (std::find(before.begin(), before.end(), u->GetObjectGuid().GetRawValue()) == before.end())
                    u->CastSpell(u, S_H_AFFAIBLI, TRIGGERED_OLD_TRIGGERED);
            });
        }
        else if (In(S_ORDRE, S_ORDRE_N, id))
            ForArmy(player, true, [&](Unit* u) { u->CastSpell(u, S_H_ENRAGE, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, player->GetObjectGuid()); });
    }

    // ------------------------------------------------------------------ Métamorphe
    void ClassesModule::MetaCast(Player* player, uint32 id, Unit* victim)
    {
        // Massacre : 2e frappe à 150 %, avec l'arme en main gauche ou, avec un bouclier, l'arme principale
        if (In(M_MASSACRE, M_MASSACRE_N, id))
        {
            if (victim && victim->IsAlive())
            {
                if (player->GetWeaponForAttack(OFF_ATTACK, true, true))
                    player->CastSpell(victim, M_H2_MASSACRE_G, TRIGGERED_OLD_TRIGGERED);
                else
                    player->CastSpell(victim, M_H2_MASSACRE_B, TRIGGERED_OLD_TRIGGERED);
            }
            return;
        }
        if (In(M_APPEL_TOT, M_APPEL_TOT_N, id))
        {
            const uint32_t* lists[] = { M_TOTEM_FEU, M_TOTEM_EAU, M_TOTEM_ROCHE, M_TOTEM_GIVRE };
            const uint32 sizes[] = { M_TOTEM_FEU_N, M_TOTEM_EAU_N, M_TOTEM_ROCHE_N, M_TOTEM_GIVRE_N };
            for (uint32 i = 0; i < 4; ++i)
                if (uint32 r = Best(player, lists[i], sizes[i]))
                    player->CastSpell(player, r, TRIGGERED_OLD_TRIGGERED);
        }
        else if (In(M_RENVOI_TOT, M_RENVOI_TOT_N, id))
        {
            int32 refund = 0;
            for (int i = 0; i < MAX_TOTEM_SLOT; ++i)
            {
                if (Totem* totem = player->GetTotem(TotemSlot(i)))
                {
                    if (SpellEntry const* s = sSpellTemplate.LookupEntry<SpellEntry>(totem->GetUInt32Value(UNIT_CREATED_BY_SPELL)))
                        refund += int32(s->manaCost) * 3 / 4;
                    totem->UnSummon();
                }
            }
            if (refund)
                player->ModifyPower(POWER_MANA, refund);
        }
        MetaPassives(player);
    }

    void ClassesModule::MetaPassives(Player* player)
    {
        // Esprit guérisseur : soins x2,5 et recharges -50 % sans buff de spé DPS ou tank
        bool talent = T_ESPRIT[0] && player->HasSpell(T_ESPRIT[0]);
        bool combat = (M_RENFO[0] && player->HasAura(M_RENFO[0])) || (M_MASSIVE[0] && player->HasAura(M_MASSIVE[0]));
        bool has = player->HasAura(M_H_ESPRIT);
        if (talent && !combat && !has)
            player->CastSpell(player, M_H_ESPRIT, TRIGGERED_OLD_TRIGGERED);
        else if ((!talent || combat) && has)
            player->RemoveAurasDueToSpell(M_H_ESPRIT);
        // Force de l'esprit : une partie de l'Intelligence convertie en Force
        uint32 rank = TalentRank(player, T_FORCE, T_FORCE_N, 3);
        int32 value = rank ? int32(player->GetStat(STAT_INTELLECT) * (rank >= 3 ? 1.0f : 0.33f * rank)) : 0;
        int32 current = -1;
        if (Aura* a = player->GetAura(M_H_FORCE, EFFECT_INDEX_0))
            current = a->GetModifier()->m_amount;
        if (value <= 0)
        {
            if (current >= 0)
                player->RemoveAurasDueToSpell(M_H_FORCE);
        }
        else if (value != current)
        {
            player->RemoveAurasDueToSpell(M_H_FORCE);
            player->CastCustomSpell(player, M_H_FORCE, &value, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
        }
    }

    // ------------------------------------------------------------------ 4e spé des classes vanilla
    // remplace chaque sort de `from` connu par son équivalent de `to` (et l'inverse quand `active` est faux), barre d'action comprise.
    // En deux temps : retirer un rang retire aussi les rangs suivants.
    void ClassesModule::SwapSpells(Player* player, const uint32_t* from, const uint32_t* to, uint32 n, bool active)
    {
        std::vector<std::pair<uint32, uint32>> swaps;
        std::vector<uint32> remove;
        for (uint32 i = 0; i < n; ++i)
        {
            uint32 a = active ? from[i] : to[i], b = active ? to[i] : from[i];
            if (player->HasSpell(a))
            {
                if (!player->HasSpell(b))
                    player->learnSpell(b, false);
                swaps.emplace_back(a, b);
                remove.push_back(a);
            }
        }
        for (uint32 a : remove)
            if (player->HasSpell(a))
                player->removeSpell(a, false, false);
        auto it = actionLists.find(player->GetObjectGuid().GetRawValue());
        if (swaps.empty() || it == actionLists.end() || !it->second)
            return;
        bool sent = false;
        ActionButtonList copy = *it->second;
        for (auto const& btn : copy)
            if (btn.second.GetType() == ACTION_BUTTON_SPELL && btn.second.uState != ACTIONBUTTON_DELETED)
                for (auto const& sw : swaps)
                    if (btn.second.GetAction() == sw.first)
                    {
                        player->addActionButton(btn.first, sw.second, ACTION_BUTTON_SPELL);
                        sent = true;
                    }
        if (sent)
            player->SendInitialActionButtons();
    }

    void ClassesModule::Spe4Cast(Player* player, uint32 id, Unit* victim)
    {
        uint8 cls = player->getClass();
        if (cls == CLASS_PALADIN)
        {
            // Sceau du soleil : le Jugement ne le consomme pas (on le remet après le retrait fait par le script du Jugement)
            if (In(P4_JUG_SOLEIL, P4_JUG_SOLEIL_N, id))
                player->CastSpell(player, P4_SCEAU[0], TRIGGERED_OLD_TRIGGERED);
            // Appel du Soleil : puissance des sorts du Sacré +25 %
            else if (In(P4_APPEL, P4_APPEL_N, id) && !player->HasAura(P4_APPEL_SP[0]))
            {
                int32 bp = player->SpellBaseDamageBonusDone(SPELL_SCHOOL_MASK_HOLY) / 4;
                if (bp > 0)
                    player->CastCustomSpell(player, P4_APPEL_SP[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
        }
        else if (cls == CLASS_WARLOCK)
        {
            // Double armure : 2e couche d'Armure démoniaque du même rang
            for (uint32 i = 0; i < K4_DA_N; ++i)
                if (id == K4_DA[i] && T4_DOUBLE[0] && player->HasSpell(T4_DOUBLE[0]))
                {
                    player->RemoveAurasDueToSpell(K4_DA2[i]);
                    player->CastSpell(player, K4_DA2[i], TRIGGERED_OLD_TRIGGERED);
                }
            // Absorption démoniaque : dégâts +25 %, dégâts subis -10 %
            if (In(K4_ABSORB, K4_ABSORB_N, id))
                player->CastSpell(player, K4_ABSORB2[0], TRIGGERED_OLD_TRIGGERED);
        }
        else if (cls == CLASS_HUNTER)
        {
            // Rafale : 3 Tirs multiples d'un coup sur tout le monde à 20 m (soins en Posture infirmier, dégâts sinon)
            if (In(I4_RAFALE, I4_RAFALE_N, id))
            {
                int32 bp = int32((float(player->CalculateDamage(RANGED_ATTACK, false)) + 150.0f) * (player->GetShapeshiftForm() == ShapeshiftForm(I4_FORM[0]) ? 1.2f : 1.0f));
                if (player->GetShapeshiftForm() == ShapeshiftForm(I4_FORM[0]))
                {
                    std::vector<Unit*> allies;
                    GroupAround(player, player, 20.0f, allies);
                    for (Unit* a : allies)
                        for (int k = 0; k < 3; ++k)
                            player->CastCustomSpell(a, I4_SOIN[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                }
                else
                {
                    UnitList enemies;
                    MaNGOS::AnyUnfriendlyUnitInObjectRangeCheck check(player, 20.0f);
                    MaNGOS::UnitListSearcher<MaNGOS::AnyUnfriendlyUnitInObjectRangeCheck> searcher(enemies, check);
                    Cell::VisitAllObjects(player, searcher, 20.0f);
                    for (Unit* e : enemies)
                        if (e->IsAlive() && player->CanAttack(e))
                            for (int k = 0; k < 3; ++k)
                                player->CastCustomSpell(e, I4_DEGATS[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                }
            }
        }
        else if (cls == CLASS_ROGUE)
        {
            // Forme spectrale : recharge de Spectre remise à zéro
            if (In(R4_FORME, R4_FORME_N, id))
                player->RemoveSpellCooldown(*sSpellTemplate.LookupEntry<SpellEntry>(R4_SPECTRE[0]), true);
        }
        else if (cls == CLASS_MAGE)
        {
            // Lien de vie : un seul allié lié à la fois
            if (In(A4_LIEN, A4_LIEN_N, id) && victim)
            {
                uint64 key = player->GetObjectGuid().GetRawValue();
                ObjectGuid old(lienTarget[key]);
                if (!old.IsEmpty() && old != victim->GetObjectGuid())
                    if (Unit* prev = player->GetMap()->GetUnit(old))
                        prev->RemoveAurasByCasterSpell(A4_LIEN[0], player->GetObjectGuid());
                lienTarget[key] = victim->GetObjectGuid().GetRawValue();
            }
        }
        else if (cls == CLASS_SHAMAN)
        {
            // Bouclier de terre et Bouclier de foudre s'excluent, sauf avec Bouclier double
            bool dbl = T4_DOUBLE_B[0] && player->HasSpell(T4_DOUBLE_B[0]);
            if (!dbl && In(H4_TERRE, H4_TERRE_N, id))
                for (uint32 i = 0; i < H4_FOUDRE_N; ++i)
                    player->RemoveAurasDueToSpell(H4_FOUDRE[i]);
            else if (!dbl && In(H4_FOUDRE, H4_FOUDRE_N, id))
                player->RemoveAurasDueToSpell(H4_TERRE[0]);
        }
        else if (cls == CLASS_WARRIOR)
        {
            // Soif de carnage : un coup critique rend 1 % des PV max par rang
            if (In(W4_SOIF, W4_SOIF_N, id))
                if (uint32 r = TRank(player, T4_SOIF, T4_SOIF_N))
                    player->DealHeal(player, player->GetMaxHealth() * r / 100, sSpellTemplate.LookupEntry<SpellEntry>(W4_SOIF[0]));
        }
    }

    void ClassesModule::Spe4Upkeep(Player* player)
    {
        uint8 cls = player->getClass();
        if (cls == CLASS_PALADIN)
        {
            if (!player->HasAura(P4_APPEL[0]) && player->HasAura(P4_APPEL_SP[0]))
                player->RemoveAurasDueToSpell(P4_APPEL_SP[0]);
        }
        else if (cls == CLASS_WARLOCK)
        {
            uint32 rA = TRank(player, T4_ARMURE, T4_ARMURE_N);
            // Armure démoniaque renforcée : maille, bouclier et blocage (retirés après un reset de talents)
            static const uint32 gear[] = { 8737, 9116, 107 };
            for (uint32 g : gear)
            {
                if (rA && !player->HasSpell(g))
                    player->learnSpell(g, false);
                else if (!rA && player->HasSpell(g))
                    player->removeSpell(g);
            }
            bool armor = false;
            for (uint32 i = 0; i < K4_DA_N; ++i)
                if (player->HasAura(K4_DA[i]))
                    armor = true;
            // menace +5 % par rang tant qu'Armure démoniaque est active
            SetHiddenAura(player, K4_MENACE[0], armor ? int32(5 * rA) : 0, 0);
            // Double armure : la 2e couche disparaît avec l'armure ou le talent
            bool dbl = T4_DOUBLE[0] && player->HasSpell(T4_DOUBLE[0]);
            if (!armor || !dbl)
                for (uint32 i = 0; i < K4_DA_N; ++i)
                    if (player->HasAura(K4_DA2[i]))
                        player->RemoveAurasDueToSpell(K4_DA2[i]);
            // Incantation démoniaque : dégâts d'Immolation et Corruption -25 % (le reste est sur le talent)
            bool incant = T4_INCANT[0] && player->HasSpell(T4_INCANT[0]);
            if (incant && !player->HasAura(K4_INCANT[0]))
                player->CastSpell(player, K4_INCANT[0], TRIGGERED_OLD_TRIGGERED);
            else if (!incant && player->HasAura(K4_INCANT[0]))
                player->RemoveAurasDueToSpell(K4_INCANT[0]);
        }
        else if (cls == CLASS_PRIEST)
        {
            bool corr = T4_CORRUPTION[0] && player->HasSpell(T4_CORRUPTION[0]);
            SwapSpells(player, Q4_SRC, Q4_HEAL, Q4_SRC_N, corr);
            // apparence d'ombre verte
            if (corr && !player->HasAura(Q4_APPARENCE[0]))
                player->CastSpell(player, Q4_APPARENCE[0], TRIGGERED_OLD_TRIGGERED);
            else if (!corr && player->HasAura(Q4_APPARENCE[0]))
                player->RemoveAurasDueToSpell(Q4_APPARENCE[0]);
            // Esprit de rédemption / de corruption : un démon au lieu d'un ange
            if (corr && player->HasAura(27827) && !player->HasAura(Q4_DEMON[0]))
                player->CastSpell(player, Q4_DEMON[0], TRIGGERED_OLD_TRIGGERED);
        }
        else if (cls == CLASS_HUNTER)
        {
            // Postures de campagne : un tir de soin pour chaque rang de tir connu
            bool postures = T4_POSTURES[0] && player->HasSpell(T4_POSTURES[0]);
            for (uint32 j = 0; j < I4_SHOT_N; ++j)
            {
                if (!I4_SRC[j])
                    continue;
                if (postures && player->HasSpell(I4_SRC[j]) && !player->HasSpell(I4_SHOT[j]))
                    player->learnSpell(I4_SHOT[j], false);
                else if (!postures && player->HasSpell(I4_SHOT[j]))
                    player->removeSpell(I4_SHOT[j], false, false);
            }
            // Familier infirmier : le familier soigne l'allié le plus blessé toutes les 6 s
            if (T4_FAMILIER[0] && player->HasSpell(T4_FAMILIER[0]))
            {
                uint32& tick = petHealTick[player->GetObjectGuid().GetRawValue()];
                if (++tick >= 6)
                {
                    tick = 0;
                    if (Pet* pet = player->GetPet())
                        if (pet->IsAlive() && pet->IsInWorld())
                        {
                            std::vector<Unit*> allies;
                            GroupAround(player, pet, 30.0f, allies);
                            Unit* best = nullptr;
                            for (Unit* a : allies)
                                if (HpPct(a) < 0.9f && (!best || HpPct(a) < HpPct(best)))
                                    best = a;
                            if (best)
                            {
                                int32 bp = int32(100.0f + player->GetTotalAttackPowerValue(RANGED_ATTACK) * 0.15f);
                                pet->CastCustomSpell(best, I4_SOIN[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                            }
                        }
                }
            }
        }
        else if (cls == CLASS_ROGUE)
        {
            // Pénombre : critique contre une cible qui ne vous attaque pas
            int32 crit = 0;
            if (uint32 r = TRank(player, T4_PENOMBRE, T4_PENOMBRE_N))
                if (Unit* v = player->GetVictim())
                    if (v->GetVictim() != player)
                        crit = int32(r);
            SetHiddenAura(player, R4_CRIT[0], crit, 0);
        }
        else if (cls == CLASS_MAGE)
        {
            // Cœur de la nature : sorts de Feu <-> soins de Nature (en deux temps : retirer un rang retire aussi les suivants)
            bool coeur = T4_COEUR[0] && player->HasSpell(T4_COEUR[0]);
            std::vector<std::pair<uint32, uint32>> swaps;
            if (coeur)
            {
                std::vector<uint32> remove;
                for (uint32 i = 0; i < A4_FIRE_N; ++i)
                    if (player->HasSpell(A4_FIRE[i]))
                    {
                        if (!player->HasSpell(A4_HEAL[i]))
                            player->learnSpell(A4_HEAL[i], false);
                        swaps.emplace_back(A4_FIRE[i], A4_HEAL[i]);
                        if (!In(A4_KEEP, A4_KEEP_N, A4_FIRE[i]))
                            remove.push_back(A4_FIRE[i]);
                    }
                for (uint32 f : remove)
                    if (player->HasSpell(f))
                        player->removeSpell(f, false, false);
            }
            else
            {
                std::vector<uint32> remove;
                for (uint32 i = 0; i < A4_FIRE_N; ++i)
                    if (player->HasSpell(A4_HEAL[i]))
                    {
                        if (!player->HasSpell(A4_FIRE[i]))
                            player->learnSpell(A4_FIRE[i], false);
                        swaps.emplace_back(A4_HEAL[i], A4_FIRE[i]);
                        remove.push_back(A4_HEAL[i]);
                    }
                for (uint32 h : remove)
                    if (player->HasSpell(h))
                        player->removeSpell(h, false, false);
            }
            // barre d'action : les boutons suivent le changement de sort
            auto it = actionLists.find(player->GetObjectGuid().GetRawValue());
            if (!swaps.empty() && it != actionLists.end() && it->second)
            {
                bool sent = false;
                ActionButtonList copy = *it->second;
                for (auto const& b : copy)
                    if (b.second.GetType() == ACTION_BUTTON_SPELL && b.second.uState != ACTIONBUTTON_DELETED)
                        for (auto const& sw : swaps)
                            if (b.second.GetAction() == sw.first)
                            {
                                player->addActionButton(b.first, sw.second, ACTION_BUTTON_SPELL);
                                sent = true;
                            }
                if (sent)
                    player->SendInitialActionButtons();
            }
            // Armure de nature : puissance des soins +20 %
            int32 sp = 0;
            if (player->HasAura(A4_ARMURE[0]))
            {
                int32 cur = 0;
                if (Aura* a = player->GetAura(A4_ARMURE_SP[0], EFFECT_INDEX_0))
                    cur = a->GetModifier()->m_amount;
                sp = (player->SpellBaseHealingBonusDone(SPELL_SCHOOL_MASK_ALL) - cur) / 5;
            }
            SetHiddenAura(player, A4_ARMURE_SP[0], std::max(0, sp), 0);
            // Intelligence sylvestre : Intelligence des arcanes +20 % et autant d'Esprit, sur le Mage seulement
            int32 ai = 0;
            if (T4_SYLV[0] && player->HasSpell(T4_SYLV[0]))
                for (uint32 i = 0; i < A4_INT_N; ++i)
                    if (Aura* a = player->GetAura(A4_INT[i], EFFECT_INDEX_0))
                        ai = std::max(ai, a->GetModifier()->m_amount);
            SetHiddenAura(player, A4_AI[0], ai / 5, ai * 6 / 5);
        }
        else if (cls == CLASS_SHAMAN)
        {
            // Appel runique : soin sur la durée quand le bouclier se termine
            uint64 key = player->GetObjectGuid().GetRawValue();
            if (player->HasAura(H4_RUNIQUE[0]))
                runique.insert(key);
            else if (runique.erase(key))
                player->CastSpell(player, H4_HOT[0], TRIGGERED_OLD_TRIGGERED);
        }
        else if (cls == CLASS_WARRIOR)
        {
            bool instinct = T4_INSTINCT[0] && player->HasSpell(T4_INSTINCT[0]);
            // Instinct du berserker : Posture berserker dès le niveau 10 (gardée après un reset de talents)
            if (instinct && !player->HasSpell(2458))
                player->learnSpell(2458, false);
            bool low = player->GetHealth() * 2 < player->GetMaxHealth();
            // critique : +3 % en Posture berserker avec Instinct, Fureur aveugle sous 50 % de vie
            int32 crit = 0;
            if (instinct && player->GetShapeshiftForm() == FORM_BERSERKERSTANCE)
                crit += 3;
            if (low)
                crit += 2 * int32(TRank(player, T4_FUREUR_AV, T4_FUREUR_AV_N));
            SetHiddenAura(player, W4_CRIT[0], crit, 0);
            // Endurci : dégâts subis réduits sous 50 % de vie
            int32 red = low ? -2 * int32(TRank(player, T4_ENDURCI, T4_ENDURCI_N)) : 0;
            SetHiddenAura(player, W4_ENDURCI[0], red, 0);
        }
    }

    // ------------------------------------------------------------------ crochets
    void ClassesModule::OnCast(Spell* spell, Unit* caster, Unit* victim)
    {
        if (!spell || !caster || caster->GetTypeId() != TYPEID_PLAYER || !spell->m_spellInfo)
            return;
        Player* player = static_cast<Player*>(caster);
        uint8 cls = player->getClass();
        if (s_depth == 0)
        {
            std::lock_guard<std::recursive_mutex> guard(lock);
            DepthGuard depth;
            SoutCast(player, spell->m_spellInfo->Id, victim, spell);      // spés soutien (Soutiens.cpp)
        }
        if (cls >= 12)                                       // nouvelles classes : Tisserand de vie, Fossoyeur, Martyr
        {
            if (s_depth == 0)
            {
                std::lock_guard<std::recursive_mutex> guard(lock);
                DepthGuard depth;
                NouvCast(player, spell->m_spellInfo->Id, victim, spell);
            }
            return;
        }
        if (cls != C_NECRO && cls != C_SNIPER && cls != C_META)
        {
            if (s_depth == 0)
            {
                std::lock_guard<std::recursive_mutex> guard(lock);
                DepthGuard depth;
                Spe4Cast(player, spell->m_spellInfo->Id, victim);
            }
            return;
        }
        if (s_depth > 0)
            return;
        std::lock_guard<std::recursive_mutex> guard(lock);
        DepthGuard depth;
        uint32 id = spell->m_spellInfo->Id;
        if (cls == C_NECRO)
            NecroCast(player, id, victim, spell);
        else if (cls == C_SNIPER)
            SniperCast(player, id, victim);
        else
            MetaCast(player, id, victim);
    }

    void ClassesModule::OnHit(Spell* spell, Unit* caster, Unit* victim)
    {
        if (spell && caster && victim && spell->m_spellInfo && s_depth == 0)
        {
            std::lock_guard<std::recursive_mutex> guard(lock);
            DepthGuard depth;
            NecropoleHit(caster, spell->m_spellInfo->Id, victim);
        }
        if (!spell || !caster || !victim || caster->GetTypeId() != TYPEID_PLAYER || !spell->m_spellInfo)
            return;
        if (s_depth > 0)
            return;
        DepthGuard depth;
        Player* player = static_cast<Player*>(caster);
        SpellEntry const* info = spell->m_spellInfo;
        uint32 id = info->Id;
        {
            std::lock_guard<std::recursive_mutex> guard(lock);
            SoutHit(player, id, victim, spell);              // spés soutien (Soutiens.cpp)
        }
        if (player->getClass() >= 12)
        {
            std::lock_guard<std::recursive_mutex> guard(lock);
            NouvHit(player, id, victim, spell);
            return;
        }
        if (player->getClass() == CLASS_HUNTER)
        {
            // tirs de soin de l'Infirmier : le module calcule le soin (arme, base du sort, puissance d'attaque à distance)
            for (uint32 j = 0; j < I4_SHOT_N; ++j)
                if (I4_SHOT[j] == id && I4_KIND[j] != 9)
                {
                    float amount = 0.0f;
                    int32 base = SpellValue(info, 0);
                    if (base <= 1)
                        base = 0;
                    if (I4_W[j])
                        amount += float(player->CalculateDamage(RANGED_ATTACK, false));
                    amount = (amount + float(base)) * float(I4_MULT[j]) / 100.0f;
                    amount += player->GetTotalAttackPowerValue(RANGED_ATTACK) * float(I4_APC[j]) / 100.0f;
                    uint32 rT = TRank(player, T4_TRIAGE, T4_TRIAGE_N);
                    std::vector<Unit*> targets;
                    if (I4_KIND[j] == 2)
                    {
                        // la cible + les 2 alliés les plus blessés à 10 m d'elle
                        std::vector<Unit*> nearby;
                        GroupAround(player, victim, 10.0f, nearby);
                        nearby.erase(std::remove(nearby.begin(), nearby.end(), victim), nearby.end());
                        std::sort(nearby.begin(), nearby.end(), [](Unit* a, Unit* b) { return HpPct(a) < HpPct(b); });
                        targets.push_back(victim);
                        for (uint32 k = 0; k < nearby.size() && k < 2; ++k)
                            targets.push_back(nearby[k]);
                    }
                    else if (I4_KIND[j] == 3)
                    {
                        GroupAround(player, victim, 8.0f, targets);
                        if (std::find(targets.begin(), targets.end(), victim) == targets.end())
                            targets.push_back(victim);
                    }
                    else
                        targets.push_back(victim);
                    for (Unit* t : targets)
                    {
                        float a = amount;
                        if (rT && HpPct(t) < 0.5f)
                            a *= 1.0f + 0.05f * rT;
                        if (I4_KIND[j] == 1)
                        {
                            int32 bp = int32(a / 5.0f);
                            if (bp > 0)
                                player->CastCustomSpell(t, I4_HOT[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                        }
                        else
                        {
                            int32 bp = int32(a);
                            if (bp > 0)
                                player->CastCustomSpell(t, I4_SOIN[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                        }
                    }
                    break;
                }
            return;
        }
        if (player->getClass() == CLASS_MAGE)
        {
            // Bouclier de nature : Âme affaiblie comme Mot de pouvoir : Bouclier
            if (In(A4_BOUCLIER, A4_BOUCLIER_N, id) && victim->IsAlive())
                player->CastSpell(victim, 6788, TRIGGERED_OLD_TRIGGERED);
            return;
        }
        if (player->getClass() == C_NECRO && victim->IsAlive())
        {
            if ((In(N_DOT_PESTE, N_DOT_PESTE_N, id) || In(N_DUP_PESTE, N_DUP_PESTE_N, id)) && T_FLEAU[0] && player->HasSpell(T_FLEAU[0]))
                player->CastSpell(victim, N_H_FLEAU, TRIGGERED_OLD_TRIGGERED);
            if (In(N_ECLAIR, N_ECLAIR_N, id))
                if (uint32 r = TRank(player, T_MORSURE, T_MORSURE_N))
                {
                    int32 bp = -int32(20 + 4 * r);
                    player->CastCustomSpell(victim, N_H_MORSURE, &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                }
            if (In(N_JAVELOT, N_JAVELOT_N, id))
                if (uint32 r = TRank(player, T_SYNERGIE, T_SYNERGIE_N))
                {
                    int32 bp = int32(15 * r);
                    player->CastCustomSpell(player, N_H_SYNERGIE, &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                }
            return;
        }
        if (player->getClass() == C_SNIPER && victim->IsAlive())
        {
            if (In(S_CRI, S_CRI_N, id))
                if (uint32 r = TRank(player, T_CRI, T_CRI_N))
                {
                    int32 bp = -int32(3 * r);
                    player->CastCustomSpell(victim, S_H2_CRI, &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                }
            if (In(S_BOMBE, S_BOMBE_N, id) || In(S_DYNAMITE, S_DYNAMITE_N, id))
                if (uint32 r = TRank(player, T_PIEGE, T_PIEGE_N))
                    if (Roll(5.0f * r))
                        player->CastSpell(victim, S_H2_PIEGE, TRIGGERED_OLD_TRIGGERED);
        }
        if (player->getClass() == C_META)
        {
            // Voie de la guérison : chaque Récupération renforce les suivantes sur la même cible
            if (In(M_RECUP, M_RECUP_N, id))
                if (uint32 r = TRank(player, T_VOIE, T_VOIE_N))
                {
                    uint32 stacks = 0;
                    if (SpellAuraHolder* hold = victim->GetSpellAuraHolder(M_H2_VOIE, player->GetObjectGuid()))
                        stacks = hold->GetStackAmount();
                    int32 extra = int32(SpellValue(info) * 0.06f * r * stacks);
                    if (extra > 0)
                        player->CastCustomSpell(victim, M_H2_VOIE_SOIN, &extra, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                    player->CastSpell(victim, M_H2_VOIE, TRIGGERED_OLD_TRIGGERED);
                }
            // Éclair lunaire : hâte cumulable (5 %, +1 % par rang de Fougue lunaire)
            if (In(M_LUNAIRE, M_LUNAIRE_N, id))
            {
                int32 bp = 5 + int32(TRank(player, T_FOUGUE, T_FOUGUE_N));
                player->CastCustomSpell(player, M_H2_LUNAIRE, &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
        }
        if (player->getClass() == C_SNIPER)
        {
            // Balle magique : chaque tir applique les 4 balles
            if (info->DmgClass == SPELL_DAMAGE_CLASS_RANGED && S_MAGIQUE[0] && player->HasAura(S_MAGIQUE[0]) && victim->IsAlive())
            {
                const uint32_t* lists[] = { S_BALLE_FEU, S_BALLE_EAU, S_BALLE_GIVRE, S_BALLE_ROCHE };
                const uint32 sizes[] = { S_BALLE_FEU_N, S_BALLE_EAU_N, S_BALLE_GIVRE_N, S_BALLE_ROCHE_N };
                for (uint32 i = 0; i < 4; ++i)
                {
                    uint32 r = Best(player, lists[i], sizes[i]);
                    SpellEntry const* b = r ? sSpellTemplate.LookupEntry<SpellEntry>(r) : nullptr;
                    if (b && b->EffectTriggerSpell[1])
                        player->CastSpell(victim, b->EffectTriggerSpell[1], TRIGGERED_OLD_TRIGGERED);
                }
            }
        }
        else if (player->getClass() == C_META && In(M_JUGEMENT, M_JUGEMENT_N, id))
        {
            if (M_BEAU[0] && player->HasAura(M_BEAU[0]))
            {
                player->ModifyPower(POWER_MANA, int32(info->manaCost));
                player->CastSpell(player, M_H_JUG_EAU, TRIGGERED_OLD_TRIGGERED);
            }
            else if (M_RENFO[0] && player->HasAura(M_RENFO[0]))
                player->CastSpell(victim, M_H_JUG_FEU, TRIGGERED_OLD_TRIGGERED);
            else if (M_MASSIVE[0] && player->HasAura(M_MASSIVE[0]))
            {
                // soin sur la durée : 30 par seconde au niveau 60, +25 % par rang de Jugement du gardien
                float lvl = std::min(60.0f, float(player->GetLevel()));
                int32 bp = std::max(1, int32(30.0f * (0.05f + 0.95f * lvl / 60.0f) * (1.0f + 0.25f * TRank(player, T_JUG_GARDIEN, T_JUG_GARDIEN_N))));
                player->CastCustomSpell(player, M_H_JUG_ANG, &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
        }
    }

    bool ClassesModule::OnPeriodicTick(Aura* aura)
    {
        if (aura && s_depth == 0 && aura->GetId() == NEC_DRAIN)
        {
            std::lock_guard<std::recursive_mutex> guard(lock);
            DepthGuard depth;
            NecropoleDrain(aura);
        }
        if (aura && s_depth == 0)
            if (Unit* c = aura->GetCaster())
                if (c->GetTypeId() == TYPEID_PLAYER && static_cast<Player*>(c)->getClass() >= 12)
                {
                    std::lock_guard<std::recursive_mutex> guard(lock);
                    DepthGuard depth;
                    return NouvTick(aura);
                }
        // Maléfice : les DoT du Nécromancien infligent un tick supplémentaire (dégâts doublés)
        if (!aura || !N_MALEFICE[0] || s_depth > 0)
            return false;
        Unit* caster = aura->GetCaster();
        Unit* target = aura->GetTarget();
        if (!caster || !target || caster->GetTypeId() != TYPEID_PLAYER || !target->IsAlive())
            return false;
        uint32 id = aura->GetSpellProto()->Id;
        Player* pc = static_cast<Player*>(caster);
        // Prêtre Corrompu : Sangsue, les DoT soignent l'allié le plus blessé à 20 m
        if (pc->getClass() == CLASS_PRIEST && T4_SANGSUE[0] && pc->HasSpell(T4_SANGSUE[0]) &&
            (aura->GetModifier()->m_auraname == SPELL_AURA_PERIODIC_DAMAGE || aura->GetModifier()->m_auraname == SPELL_AURA_PERIODIC_LEECH))
        {
            std::vector<Unit*> allies;
            GroupAround(pc, pc, 20.0f, allies);
            Unit* best = nullptr;
            for (Unit* a : allies)
                if (HpPct(a) < 1.0f && (!best || HpPct(a) < HpPct(best)))
                    best = a;
            int32 bp = aura->GetModifier()->m_amount * int32(20 + 5 * TRank(pc, T4_SANGSUE_AM, T4_SANGSUE_AM_N)) / 100;
            if (best && bp > 0)
            {
                DepthGuard depth;
                pc->CastCustomSpell(best, Q4_SOIN[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
            return false;
        }
        if (pc->getClass() == C_NECRO)
        {
            if (In(N_DOT_MOT, N_DOT_MOT_N, id) || In(N_DOT_CORRUPTION, N_DOT_CORRUPTION_N, id) ||
                In(N_DUP_MOT, N_DUP_MOT_N, id) || In(N_DUP_CORRUPTION, N_DUP_CORRUPTION_N, id))
                if (uint32 r = TRank(pc, T_CREPUSCULE, T_CREPUSCULE_N))
                    if (Roll(2.0f * r))
                    {
                        DepthGuard depth;
                        caster->CastSpell(caster, N_H_CREPUSCULE, TRIGGERED_OLD_TRIGGERED);
                    }
            if (In(N_METEORITE, N_METEORITE_N, id))
                if (uint32 r = TRank(pc, T_PYRO, T_PYRO_N))
                    if (Roll(13.0f * r))
                    {
                        DepthGuard depth;
                        caster->CastSpell(target, N_H_PYRO, TRIGGERED_OLD_TRIGGERED);
                    }
        }
        if (!caster->HasAura(N_MALEFICE[0]))
            return false;
        if (In(N_DOT_MOT, N_DOT_MOT_N, id) || In(N_DOT_CORRUPTION, N_DOT_CORRUPTION_N, id) || In(N_DOT_VOL, N_DOT_VOL_N, id) ||
            In(N_DOT_MALEDICTION, N_DOT_MALEDICTION_N, id) || In(N_DOT_PESTE, N_DOT_PESTE_N, id) || In(N_DOT_MAUDIT, N_DOT_MAUDIT_N, id) ||
            In(N_DUP_MOT, N_DUP_MOT_N, id) || In(N_DUP_CORRUPTION, N_DUP_CORRUPTION_N, id) || In(N_DUP_VOL, N_DUP_VOL_N, id) ||
            In(N_DUP_MALEDICTION, N_DUP_MALEDICTION_N, id) || In(N_DUP_PESTE, N_DUP_PESTE_N, id) || In(N_DUP_MAUDIT, N_DUP_MAUDIT_N, id))
        {
            int32 amount = std::max(1, aura->GetModifier()->m_amount);
            DepthGuard depth;
            caster->CastCustomSpell(target, N_H_MALEFICE_TICK, &amount, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
        }
        return false;
    }

    void ClassesModule::OnKill(Unit* unit, Unit* victim)
    {
        // Récolte d'âme : tuer une cible affectée par une DoT du Nécromancien rend du mana
        if (!unit || !victim || unit->GetTypeId() != TYPEID_PLAYER)
            return;
        Player* player = static_cast<Player*>(unit);
        if (player->getClass() != C_NECRO)
            return;
        const uint32_t* lists[] = { N_DOT_MOT, N_DOT_CORRUPTION, N_DOT_VOL, N_DOT_MALEDICTION, N_DOT_PESTE, N_DOT_MAUDIT,
                                    N_DUP_MOT, N_DUP_CORRUPTION, N_DUP_VOL, N_DUP_MALEDICTION, N_DUP_PESTE, N_DUP_MAUDIT };
        const uint32 sizes[] = { N_DOT_MOT_N, N_DOT_CORRUPTION_N, N_DOT_VOL_N, N_DOT_MALEDICTION_N, N_DOT_PESTE_N, N_DOT_MAUDIT_N,
                                 N_DUP_MOT_N, N_DUP_CORRUPTION_N, N_DUP_VOL_N, N_DUP_MALEDICTION_N, N_DUP_PESTE_N, N_DUP_MAUDIT_N };
        std::vector<uint32> dots;
        for (uint32 i = 0; i < 12; ++i)
            for (uint32 j = 0; j < sizes[i]; ++j)
                if (victim->GetSpellAuraHolder(lists[i][j], player->GetObjectGuid()))
                    dots.push_back(lists[i][j]);
        if (dots.empty())
            return;
        std::lock_guard<std::recursive_mutex> guard(lock);
        DepthGuard depth;
        // Récolte d'âme : mana
        if (uint32 rank = TalentRank(player, T_RECOLTE, T_RECOLTE_N, 2))
            player->ModifyPower(POWER_MANA, int32(player->GetMaxPower(POWER_MANA) * 5 * rank / 100));
        // Contagion : les DoT passent à un ennemi proche
        if (uint32 r = TRank(player, T_CONTAGION, T_CONTAGION_N))
            if (Roll(25.0f * r))
                if (Unit* next = player->SelectRandomUnfriendlyTarget(victim, 20.0f))
                    if (next->IsAlive() && next != victim)
                        for (uint32 d : dots)
                            player->CastSpell(next, d, TRIGGERED_OLD_TRIGGERED);
    }

    void ClassesModule::OnDealDamage(Unit* unit, Unit* victim, uint32 health, uint32 damage)
    {
        if (unit && victim && damage && s_depth == 0)
        {
            std::lock_guard<std::recursive_mutex> guard(lock);
            DepthGuard depth;
            NecropoleDamage(unit, victim, damage);
        }
        if (victim && s_depth == 0)
        {
            std::lock_guard<std::recursive_mutex> guard(lock);
            DepthGuard depth;
            NouvDamage(unit, victim, health, damage);
            SoutDamage(unit, victim, health, damage);
        }
        // Prêtre Corrompu : les dégâts des rats soignent les alliés blessés à 20 m du Prêtre
        if (unit && victim && damage && s_depth == 0 && unit->GetTypeId() == TYPEID_UNIT && unit->GetEntry() == Q4_RAT[0])
            if (Unit* owner = unit->GetOwner())
                if (owner->GetTypeId() == TYPEID_PLAYER && owner->IsAlive())
                {
                    Player* pr = static_cast<Player*>(owner);
                    int32 bp = int32(std::min(damage, health) * (100 + 15 * TRank(pr, T4_RATS_ENR, T4_RATS_ENR_N)) / 100);
                    std::vector<Unit*> allies;
                    GroupAround(pr, pr, 20.0f, allies);
                    DepthGuard depth;
                    for (Unit* a : allies)
                        if (HpPct(a) < 1.0f && bp > 0)
                            pr->CastCustomSpell(a, Q4_SOIN[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
                }
        // Chaman Ruines : Bouclier de terre, chaque coup reçu est absorbé à 10 % et consomme une charge
        if (victim && damage && damage < health && s_depth == 0 && victim->GetTypeId() == TYPEID_PLAYER && victim != unit &&
            static_cast<Player*>(victim)->getClass() == CLASS_SHAMAN && victim->IsAlive())
            if (SpellAuraHolder* hold = victim->GetSpellAuraHolder(H4_TERRE[0]))
            {
                if (uint32 back = damage / 10)
                    victim->ModifyHealth(int32(back));
                if (hold->DropAuraCharge() || hold->GetAuraCharges() == 0)
                    victim->RemoveAurasDueToSpell(H4_TERRE[0]);
            }
        // Démoniste Transfuge : Lien gangrené, les dégâts du démon soignent le Démoniste
        if (unit && victim && damage && s_depth == 0 && unit->GetTypeId() == TYPEID_UNIT && static_cast<Creature*>(unit)->IsPet())
            if (Unit* owner = unit->GetOwner())
                if (owner->GetTypeId() == TYPEID_PLAYER && owner != victim && owner->IsAlive() &&
                    static_cast<Player*>(owner)->getClass() == CLASS_WARLOCK && T4_LIEN[0] && static_cast<Player*>(owner)->HasSpell(T4_LIEN[0]))
                {
                    uint32 pct = 10 + 5 * TRank(static_cast<Player*>(owner), T4_LIEN_AM, T4_LIEN_AM_N);
                    if (uint32 h = std::min(damage, health) * pct / 100)
                        owner->ModifyHealth(int32(h));
                }
        // Guerrier Berserker : Carnage (vol de vie) et Fou de rage (rage +10 %)
        if (unit && victim && unit != victim && damage && s_depth == 0 && unit->GetTypeId() == TYPEID_PLAYER &&
            static_cast<Player*>(unit)->getClass() == CLASS_WARRIOR && unit->IsAlive())
        {
            Player* war = static_cast<Player*>(unit);
            uint32 dealt = std::min(damage, health);
            if (uint32 r = TRank(war, T4_CARNAGE, T4_CARNAGE_N))
                if (uint32 h = dealt * r / 100)
                    war->ModifyHealth(int32(h));
            if (W4_FOU[0] && war->HasAura(W4_FOU[0]))
            {
                float L = float(war->GetLevel());
                float conv = 0.0091107836f * L * L + 3.225598133f * L + 4.2652911f;
                int32 add = int32(float(dealt) / conv * 7.5f);     // 10 % de la rage d'un coup (rage interne x10)
                if (add > 0)
                    war->ModifyPower(POWER_RAGE, add);
            }
        }
        if (!victim || victim->GetTypeId() != TYPEID_PLAYER || !victim->IsAlive() || damage >= health)
            return;
        Player* player = static_cast<Player*>(victim);
        if (player->getClass() != C_META || s_depth > 0)
            return;
        uint32 r = TRank(player, T_EGIDE, T_EGIDE_N);
        if (!r)
            return;
        uint32 seuil = player->GetMaxHealth() * 35 / 100;
        if (health - damage >= seuil || health < seuil)
            return;
        std::lock_guard<std::recursive_mutex> guard(lock);
        time_t now = time(nullptr);
        time_t& last = egideTime[player->GetObjectGuid().GetRawValue()];
        if (now - last < 60)
            return;
        last = now;
        static const int32 pct[] = { 3, 6, 10 };
        int32 bp = int32(player->GetMaxHealth()) * pct[std::min<uint32>(r, 3) - 1] / 100;
        DepthGuard depth;
        player->CastCustomSpell(player, M_H2_EGIDE, &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
    }

    void ClassesModule::OnDealHeal(Unit* unit, Unit* victim, int32 /*gain*/, uint32 addHealth)
    {
        if (s_depth == 0)
        {
            std::lock_guard<std::recursive_mutex> guard(lock);
            DepthGuard depth;
            NouvHeal(unit, victim, addHealth);
        }
        if (!unit || !victim || !addHealth || s_depth > 0 || unit->GetTypeId() != TYPEID_PLAYER)
            return;
        Player* mage = static_cast<Player*>(unit);
        if (mage->getClass() != CLASS_MAGE)
            return;
        std::lock_guard<std::recursive_mutex> guard(lock);
        DepthGuard depth;
        // Écorce protectrice : armure de la cible +10 % pendant 5 s
        if (T4_ECORCE[0] && mage->HasSpell(T4_ECORCE[0]) && victim->IsAlive())
            mage->CastSpell(victim, A4_ECORCE[0], TRIGGERED_OLD_TRIGGERED);
        // Lien de vie : l'allié lié reçoit 10 % (20 % avec le talent) des soins faits sur les autres
        auto it = lienTarget.find(mage->GetObjectGuid().GetRawValue());
        if (it == lienTarget.end() || !it->second)
            return;
        ObjectGuid tg(it->second);
        if (tg == victim->GetObjectGuid())
            return;
        Unit* linked = mage->GetMap()->GetUnit(tg);
        if (!linked || !linked->IsAlive() || !linked->GetSpellAuraHolder(A4_LIEN[0], mage->GetObjectGuid()) ||
            !mage->IsWithinDistInMap(linked, 40.0f))
            return;
        int32 bp = int32(addHealth * (10 + 5 * TRank(mage, T4_LIEN_VAM, T4_LIEN_VAM_N)) / 100);
        if (bp > 0)
            mage->CastCustomSpell(linked, A4_LIEN_SOIN[0], &bp, nullptr, nullptr, TRIGGERED_OLD_TRIGGERED);
    }

    bool ClassesModule::OnLoadActionButtons(Player* player, ActionButtonList& actionButtons)
    {
        std::lock_guard<std::recursive_mutex> guard(lock);
        actionLists[player->GetObjectGuid().GetRawValue()] = &actionButtons;
        return false;
    }

    void ClassesModule::OnLearnTalent(Player* player, uint32 spellId)
    {
        // Maîtrise de l'invocation : toutes les armes
        if (player && T_MAITRISE_INV[0] && spellId == T_MAITRISE_INV[0])
        {
            static const uint32 weapons[] = { 196, 197, 198, 199, 200, 201, 202, 227, 264, 266, 1180, 5011, 15590 };
            for (uint32 w : weapons)
                if (!player->HasSpell(w))
                    player->learnSpell(w, false);
        }
    }

    // à chaque connexion (joueurs, pas les bots) : au moins 50 % de la barre d'expérience en repos
    void ClassesModule::OnLoadFromDB(Player* player)
    {
        if (!player || IsBot(player))
            return;
        float objectif = float(player->GetUInt32Value(PLAYER_NEXT_LEVEL_XP)) * 0.5f;
        if (player->GetRestBonus() < objectif)
            player->SetRestBonus(objectif);
    }

    void ClassesModule::OnLogOut(Player* player)
    {
        std::lock_guard<std::recursive_mutex> guard(lock);
        armies.erase(player->GetObjectGuid().GetRawValue());
        forceValue.erase(player->GetObjectGuid().GetRawValue());
        runique.erase(player->GetObjectGuid().GetRawValue());
        lienTarget.erase(player->GetObjectGuid().GetRawValue());
        petHealTick.erase(player->GetObjectGuid().GetRawValue());
        botTalentTick.erase(player->GetObjectGuid().GetRawValue());
        actionLists.erase(player->GetObjectGuid().GetRawValue());
        NouvLogOut(player);
        SoutLogOut(player);
    }

    // ------------------------------------------------------------------ IA des bots
    void ClassesModule::OnUpdate(uint32 elapsed)
    {
        botTimer += elapsed;
        if (botTimer < 1000)
            return;
        botTimer = 0;
        if (++arbreTimer >= 30)
        {
            arbreTimer = 0;
            ChargerArbres();
        }
        if (++boutiqueTimer >= 10)
        {
            boutiqueTimer = 0;
            BoutiqueLivrer();
        }

        std::vector<std::pair<Map*, ObjectGuid>> todo;
        {
            HashMapHolder<Player>::ReadGuard g(HashMapHolder<Player>::GetLock());
            for (auto const& kv : HashMapHolder<Player>::GetContainer())
            {
                Player* p = kv.second;
                if (!p || !p->IsInWorld() || !p->IsAlive())
                    continue;
                uint8 cls = p->getClass();
                // classes vanilla : les vrais joueurs et les bots qui jouent une 4e spé (un sur quatre)
                // (les compagnons aussi : leur 4e spé a besoin de l'entretien, comme pour un joueur)
                if (cls < 12 && cls != C_NECRO && cls != C_SNIPER && cls != C_META && IsBot(p) && !Is4thBot(p) && !(gCpgEstCompagnon && gCpgEstCompagnon(p)))
                    continue;
                if (Map* map = p->GetMap())
                    todo.emplace_back(map, p->GetObjectGuid());
            }
        }
        for (auto const& t : todo)
        {
            ObjectGuid guid = t.second;
            t.first->GetMessager().AddMessage([guid](Map* map)
            {
                if (Player* p = map->GetPlayer(guid))
                    if (instance && p->IsInWorld() && p->IsAlive())
                    {
                        instance->Upkeep(p);
                        if (IsBot(p))
                            instance->BotThink(p);
                    }
            });
        }
    }

    // effets permanents qui dépendent de l'armée, du familier ou des talents (toutes les secondes)
    void ClassesModule::Upkeep(Player* player)
    {
        std::lock_guard<std::recursive_mutex> guard(lock);
        DepthGuard depth;
        uint8 cls = player->getClass();
        if (cls >= 12)
            NouvUpkeep(player);
        SoutUpkeep(player);
        // invocations (armée, bêtes, fantômes, rats...) en mode défensif : elles n'attaquent que si le joueur attaque ou est attaqué
        player->CallForAllControlledUnits([](Unit* u)
        {
            if (u && u->AI() && !u->AI()->HasReactState(REACT_DEFENSIVE))
                u->AI()->SetReactState(REACT_DEFENSIVE);
        }, CONTROLLED_GUARDIANS);
        // formation : chaque invocation garde sa place derrière le joueur, au lieu de toutes se bousculer
        // au même point (même angle et même distance par défaut), ce qui les fait avancer par à-coups
        {
            std::vector<Unit*> suiveurs;
            player->CallForAllControlledUnits([&](Unit* u)
            {
                if (u && u->IsAlive() && u->GetTypeId() == TYPEID_UNIT && u->GetEntry() != 990514 && u->GetEntry() != 990515)
                    suiveurs.push_back(u);
            }, CONTROLLED_GUARDIANS);
            std::sort(suiveurs.begin(), suiveurs.end(), [](Unit* a, Unit* b) { return a->GetObjectGuid() < b->GetObjectGuid(); });
            for (size_t i = 0; i < suiveurs.size(); ++i)
            {
                Unit* u = suiveurs[i];
                uint64 key = u->GetObjectGuid().GetRawValue();
                MovementGeneratorType type = u->GetMotionMaster()->GetCurrentMovementGeneratorType();
                bool suit = type == FOLLOW_MOTION_TYPE;
                if (u->IsInCombat() || u->GetVictim())
                {
                    formation.erase(key);
                    continue;
                }
                if (!suit)
                {
                    formation.erase(key);
                    // après un combat, l'invocation revenait d'abord à l'endroit où le combat avait commencé : elle rejoint directement le joueur
                    if (type != HOME_MOTION_TYPE && type != IDLE_MOTION_TYPE)
                        continue;
                    u->GetMotionMaster()->Clear(false, true);
                }
                uint32 slot = uint32(i) + 1;
                if (formation[key] == slot)
                    continue;
                formation[key] = slot;
                // arc derrière le joueur : 5 places par rang, rangs de plus en plus éloignés
                float rang = float(i / 5), place = float(i % 5);
                float angle = float(M_PI) + (place - 2.0f) * 0.55f;
                float dist = 2.0f + rang * 1.8f;
                u->GetMotionMaster()->MoveFollow(player, dist, angle);
            }
        }
        if (IsBot(player) && BotTab(player) >= 0 && !(gCpgEstCompagnon && gCpgEstCompagnon(player)))
            BotTalents(player);         // les compagnons ont leurs propres talents (module compagnons)
        if (cls != C_NECRO && cls != C_SNIPER && cls != C_META)
        {
            Spe4Upkeep(player);
            return;
        }
        if (cls == C_NECRO)
        {
            CleanArmy(player);
            auto& dq = armies[player->GetObjectGuid().GetRawValue()];
            Map* map = player->GetMap();
            std::vector<Unit*> army;
            for (auto const& e : dq)
                if (Pet* pet = map->GetPet(ObjectGuid(e.guid)))
                    army.push_back(pet);
            // Rénovation des goules sur le joueur et son groupe : l'IA des créatures ne cherche ses cibles de soin
            // que parmi les créatures, jamais parmi les joueurs
            if (player->IsInCombat())
            {
                std::vector<Player*> blesses;
                blesses.push_back(player);
                if (Group* g = player->GetGroup())
                    for (GroupReference* ref = g->GetFirstMember(); ref; ref = ref->next())
                        if (Player* m = ref->getSource())
                            if (m != player && m->IsInWorld() && m->GetMap() == map)
                                blesses.push_back(m);
                for (Unit* u : army)
                {
                    if (u->GetEntry() != 990501 || !u->IsAlive() || u->IsNonMeleeSpellCasted(false))
                        continue;
                    Player* cible = nullptr;
                    for (Player* m : blesses)
                        if (m->IsAlive() && m->GetHealthPercent() < 75.0f && !m->HasAura(N_GH_RENOV)
                            && u->IsWithinDistInMap(m, 30.0f) && u->IsWithinLOSInMap(m)
                            && (!cible || m->GetHealthPercent() < cible->GetHealthPercent()))
                            cible = m;
                    if (cible)
                        u->CastSpell(cible, N_GH_RENOV, TRIGGERED_NONE);
                }
            }
            // Étreinte de la tombe + Chair putride : endurance et dégâts des invocations
            uint32 rE = TRank(player, T_ETREINTE, T_ETREINTE_N), rC = TRank(player, T_CHAIR, T_CHAIR_N);
            int32 sta = int32(2 * rE + 3 * rC), dmg = int32(rE * 3 / 2);
            for (Unit* u : army)
                if (!u->HasAura(N_H_TOMBE) && (sta || dmg))
                    u->CastCustomSpell(u, N_H_TOMBE, &sta, &dmg, nullptr, TRIGGERED_OLD_TRIGGERED);
            // Maître nécromancien : par type d'invocation différent
            uint32 rM = TRank(player, T_MAITRE, T_MAITRE_N);
            std::vector<uint32> types;
            for (Unit* u : army)
                if (std::find(types.begin(), types.end(), u->GetEntry()) == types.end())
                    types.push_back(u->GetEntry());
            int32 pct = int32(types.size() * 0.3f * rM + 0.5f);
            SetHiddenAura(player, N_H_MAITRE, pct, -pct);
            for (Unit* u : army)
                SetHiddenAura(u, N_H_MAITRE, pct, -pct);
            // Lien des morts : 20 % des dégâts subis vont à l'invocation principale
            bool lien = T_LIEN[0] && player->HasSpell(T_LIEN[0]) && !army.empty();
            SpellAuraHolder* held = player->GetSpellAuraHolder(N_H_LIEN);
            if (!lien && held && !player->HasAura(NEC_LIEN))
                player->RemoveAurasDueToSpell(N_H_LIEN);
            else if (lien && (!held || held->GetCasterGuid() != army.front()->GetObjectGuid()))
            {
                player->RemoveAurasDueToSpell(N_H_LIEN);
                army.front()->CastSpell(player, N_H_LIEN, TRIGGERED_OLD_TRIGGERED);
            }
            NecropoleUpkeep(player, army);
        }
        else if (cls == C_SNIPER)
        {
            // Aspect animal : familier et bêtes renforcés tant que l'aspect est actif
            bool animal = S_ANIMAL[0] && player->HasAura(S_ANIMAL[0]);
            ForArmy(player, true, [&](Unit* u)
            {
                bool has = u->HasAura(S_H_ANIMAL);
                if (animal && !has)
                    u->CastSpell(u, S_H_ANIMAL, TRIGGERED_OLD_TRIGGERED, nullptr, nullptr, player->GetObjectGuid());
                else if (!animal && has)
                    u->RemoveAurasDueToSpell(S_H_ANIMAL);
            });
            Pet* pet = player->GetPet();
            bool petOk = pet && pet->IsAlive();
            // Meute / Grande meute : compagnons tant que le familier est là
            uint32 wanted = petOk ? ((T_MEUTE[0] && player->HasSpell(T_MEUTE[0])) ? 1 : 0) + ((T_GRANDE_MEUTE[0] && player->HasSpell(T_GRANDE_MEUTE[0])) ? 1 : 0) : 0;
            std::vector<Pet*> pack, robots;
            ForArmy(player, false, [&](Unit* u)
            {
                if (u->GetEntry() == C_MEUTE) pack.push_back(static_cast<Pet*>(u));
                if (u->GetEntry() == C_ROBOT) robots.push_back(static_cast<Pet*>(u));
            });
            while (pack.size() > wanted)
            {
                pack.back()->Unsummon(PET_SAVE_AS_DELETED, player);
                pack.pop_back();
            }
            for (size_t i = pack.size(); i < wanted; ++i)
                player->CastSpell(player, S_H2_MEUTE, TRIGGERED_OLD_TRIGGERED);
            // Tireur solitaire : sans familier permanent
            uint32 rS = TRank(player, T_SOLITAIRE, T_SOLITAIRE_N);
            SetHiddenAura(player, S_H2_SOLITAIRE, (rS && !petOk) ? int32(4 * rS) : 0, 0);
            // Robots améliorés
            if (uint32 rR = TRank(player, T_ROBOTS, T_ROBOTS_N))
            {
                int32 v = int32(5 * rR);
                for (Pet* r : robots)
                    if (!r->HasAura(S_H2_ROBOT))
                        r->CastCustomSpell(r, S_H2_ROBOT, &v, &v, nullptr, TRIGGERED_OLD_TRIGGERED);
            }
            // Familier blindé
            if (petOk)
            {
                uint32 rB = TRank(player, T_BLINDE, T_BLINDE_N);
                SetHiddenAura(pet, S_H2_BLINDE, int32(10 * rB), int32(10 * rB));
            }
        }
        else if (cls == C_META)
            MetaPassives(player);
    }

    // ------------------------------------------------------------------ bots de 4e spé
    // tous les points vont dans le 4e arbre (dans l'ordre des paliers), le reste est laissé au système des bots
    // remplit l'arbre imposé (BotTab), rang par rang et palier par palier ; les points ailleurs sont remis à zéro
    void ClassesModule::BotTalents(Player* bot)
    {
        uint32& tick = botTalentTick[bot->GetObjectGuid().GetRawValue()];
        if (++tick < 10)
            return;
        tick = 0;
        int page = BotTab(bot);
        if (page < 0 || bot->GetLevel() < 10)
            return;
        const uint32 mask = bot->getClassMask();
        std::vector<TalentEntry const*> tree;
        uint32 ailleurs = 0;
        for (uint32 id = 0; id < sTalentStore.GetNumRows(); ++id)
        {
            TalentEntry const* te = sTalentStore.LookupEntry(id);
            if (!te)
                continue;
            TalentTabEntry const* tab = sTalentTabStore.LookupEntry(te->TalentTab);
            if (!tab || (tab->ClassMask & mask) == 0)
                continue;
            if (int(tab->tabpage) == page)
                tree.push_back(te);
            else
                for (int r = MAX_TALENT_RANK - 1; r >= 0; --r)
                    if (te->RankID[r] && bot->HasSpell(te->RankID[r]))
                    {
                        ailleurs += r + 1;
                        break;
                    }
        }
        if (tree.empty())
            return;
        if (ailleurs)
            bot->resetTalents(true);
        if (!bot->GetFreeTalentPoints())
            return;
        std::sort(tree.begin(), tree.end(), [](TalentEntry const* a, TalentEntry const* b)
        {
            return a->Row != b->Row ? a->Row < b->Row : a->Col < b->Col;
        });
        // plusieurs passes : un talent refusé (palier ou prérequis pas encore atteint) est repris à la passe suivante
        for (int pass = 0; pass < 4 && bot->GetFreeTalentPoints(); ++pass)
            for (TalentEntry const* te : tree)
                for (uint32 r = 0; r < MAX_TALENT_RANK && bot->GetFreeTalentPoints(); ++r)
                {
                    if (!te->RankID[r])
                        break;
                    if (bot->HasSpell(te->RankID[r]))
                        continue;
                    bot->LearnTalent(te->TalentID, r);
                    if (!bot->HasSpell(te->RankID[r]))
                        break;
                }
    }

    bool ClassesModule::TryCastAt(Player* bot, Unit* where, uint32 spellId)
    {
        if (!spellId || !where)
            return false;
        SpellEntry const* info = sSpellTemplate.LookupEntry<SpellEntry>(spellId);
        if (!info || !bot->IsSpellReady(*info))
            return false;
        if (info->manaCost && bot->GetPower(POWER_MANA) < info->manaCost)
            return false;
        return bot->CastSpell(where->GetPositionX(), where->GetPositionY(), where->GetPositionZ(), info, TRIGGERED_NONE) == SPELL_CAST_OK;
    }

    // Chaman Ruines (tank) : Arme croque-roc, attaques instantanées, totem de feu de zone
    static const uint32_t SH_ROCK[] = { 8017, 8018, 8019, 10399, 16314, 16315, 16316 };       // Arme croque-roc
    static const uint32_t SH_EARTH[] = { 8042, 8044, 8045, 8046, 10412, 10413, 10414 };       // Horion de terre
    static const uint32_t SH_FLAME[] = { 8050, 8052, 8053, 10447, 10448, 29228 };             // Horion de flammes
    static const uint32_t SH_CHAIN[] = { 421, 930, 2860, 10605 };                             // Chaîne d'éclairs
    static const uint32_t SH_MAGMA[] = { 8190, 10585, 10586, 10587 };                         // Totem de magma
    static const uint32_t SH_NOVA[] = { 1535, 8498, 8499, 11314, 11315 };                     // Totem Nova de feu
    static const uint32_t SH_SEARING[] = { 3599, 6363, 6364, 6365, 10437, 10438 };            // Totem incendiaire

    static bool CastOnItem(Player* bot, Item* item, uint32 spellId)
    {
        SpellEntry const* info = sSpellTemplate.LookupEntry<SpellEntry>(spellId);
        if (!info || !item || !bot->IsSpellReady(*info))
            return false;
        if (info->manaCost && bot->GetPower(POWER_MANA) < info->manaCost)
            return false;
        SpellCastTargets targets;
        targets.setItemTarget(item);
        Spell* spell = new Spell(bot, info, TRIGGERED_NONE);
        return spell->SpellStart(&targets) == SPELL_CAST_OK;
    }

    bool ClassesModule::ShamanTank(Player* bot, Unit* victim, bool combat)
    {
        // Arme croque-roc sur l'arme (remplace Furie-des-vents ou Langue de feu)
        if (Item* arme = bot->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND))
        {
            uint32 ench = arme->GetEnchantmentId(TEMP_ENCHANTMENT_SLOT);
            bool rock = false;
            for (uint32 id : SH_ROCK)
                if (SpellEntry const* i = sSpellTemplate.LookupEntry<SpellEntry>(id))
                    if (ench && uint32(i->EffectMiscValue[0]) == ench)
                        rock = true;
            if (!rock)
                if (uint32 r = Best(bot, SH_ROCK, 7))
                    if (CastOnItem(bot, arme, r))
                        return true;
        }
        if (!combat || !victim || !bot->IsWithinDistInMap(victim, 8.0f))
            return false;

        // totem de feu de zone dès qu'il y a plusieurs monstres : Magma, sinon Nova de feu
        uint32 adds = bot->getAttackers().size();
        Totem* feu = bot->GetTotem(TOTEM_SLOT_FIRE);
        bool zoneActif = false;
        if (feu)
            for (uint32 id : SH_MAGMA)
                if (feu->GetUInt32Value(UNIT_CREATED_BY_SPELL) == id)
                    zoneActif = true;
        if (adds >= 2 && !zoneActif)
        {
            uint32 t = Best(bot, SH_MAGMA, 4);
            if (!t)
                t = Best(bot, SH_NOVA, 5);
            if (t && TryCast(bot, bot, t))
                return true;
        }
        else if (!feu)
            if (uint32 t = Best(bot, SH_SEARING, 6))
                if (TryCast(bot, bot, t))
                    return true;

        // attaques instantanées : Chaîne d'éclairs (instantanée avec Chaîne tellurique) sur plusieurs monstres, puis les horions
        if (adds >= 2)
            if (uint32 c = Best(bot, SH_CHAIN, 4))
                if (SpellEntry const* ci = sSpellTemplate.LookupEntry<SpellEntry>(c))
                    if (GetSpellCastTime(ci, bot) == 0 && TryCast(bot, victim, c))
                        return true;
        uint32 flame = Best(bot, SH_FLAME, 6);
        if (flame && !victim->GetSpellAuraHolder(flame, bot->GetObjectGuid()) && TryCast(bot, victim, flame))
            return true;
        if (uint32 e = Best(bot, SH_EARTH, 7))
            if (TryCast(bot, victim, e))
                return true;
        return false;
    }

    void ClassesModule::Bot4Think(Player* bot)
    {
        DepthGuard depth;
        Unit* victim = CibleCombat(bot);
        bool combat = bot->IsInCombat() || victim != nullptr;
        if (victim && !bot->IsMoving())
            bot->SetFacingToObject(victim);
        ObjectGuid me = bot->GetObjectGuid();
        auto mine = [&](Unit* u, uint32 id) { return id && u->GetSpellAuraHolder(id, me) != nullptr; };
        auto self = [&](uint32 id) { return id && bot->HasSpell(id) && !bot->HasAura(id) && TryCast(bot, bot, id); };
        // allié le plus blessé du groupe (le bot compris) et nombre d'alliés blessés
        std::vector<Unit*> allies;
        GroupAround(bot, bot, 40.0f, allies);
        Unit* low = nullptr;
        uint32 hurt = 0, hurtBad = 0;
        for (Unit* a : allies)
        {
            if (HpPct(a) < 0.8f)
                ++hurt;
            if (HpPct(a) < 0.6f)
                ++hurtBad;
            if (!low || HpPct(a) < HpPct(low))
                low = a;
        }
        float lp = low ? HpPct(low) : 1.0f;
        switch (bot->getClass())
        {
            case CLASS_PALADIN:
                if (self(P4_SCEAU[0]))
                    return;
                if (combat && victim)
                {
                    if (victim->GetHealth() * 2 > victim->GetMaxHealth() && bot->HasSpell(P4_APPEL[0]) && TryCast(bot, bot, P4_APPEL[0]))
                        return;
                    if (bot->HasSpell(B4_JUGER[0]) && !mine(victim, B4_JUGER[0]) && TryCast(bot, victim, B4_JUGER[0]))
                        return;
                    if (bot->HasSpell(B4_FEU[0]) && TryCastAt(bot, victim, B4_FEU[0]))
                        return;
                    if (uint32 t = Best(bot, B4_TRAIT, B4_TRAIT_N))
                        TryCast(bot, victim, t);
                }
                break;
            case CLASS_WARRIOR:
                if (self(B4_FOU[0]))
                    return;
                if (combat && victim && bot->IsWithinDistInMap(victim, 8.0f))
                {
                    if (bot->HasSpell(B4_FRAPPE[0]) && TryCast(bot, victim, B4_FRAPPE[0]))
                        return;
                    if (bot->HasSpell(B4_CRACHAT[0]) && bot->HasInArc(victim) && TryCast(bot, victim, B4_CRACHAT[0]))
                        return;
                }
                break;
            case CLASS_WARLOCK:
                if (combat && victim)
                {
                    if (bot->GetHealth() * 5 < bot->GetMaxHealth() * 2 && bot->GetPet() && bot->HasSpell(K4_ABSORB[0]) && TryCast(bot, bot, K4_ABSORB[0]))
                        return;
                    if (victim->GetVictim() != bot && bot->HasSpell(B4_CRI[0]) && TryCast(bot, victim, B4_CRI[0]))
                        return;
                    if (bot->IsWithinDistInMap(victim, 8.0f) && bot->HasSpell(B4_SOL[0]) && TryCast(bot, bot, B4_SOL[0]))
                        return;
                }
                break;
            case CLASS_SHAMAN:
                if (self(B4_TERRE[0]))
                    return;
                if (RoleBot(bot) == 0 && ShamanTank(bot, victim, combat))
                    return;
                if (combat && victim)
                {
                    if (bot->GetHealth() * 5 < bot->GetMaxHealth() * 2 && bot->HasSpell(H4_RUNIQUE[0]) && TryCast(bot, bot, H4_RUNIQUE[0]))
                        return;
                    if (victim->GetVictim() != bot && bot->HasSpell(B4_DEFI[0]) && TryCast(bot, victim, B4_DEFI[0]))
                        return;
                    if (bot->getAttackers().size() >= 2 && bot->HasSpell(B4_FRACAS[0]) && TryCast(bot, bot, B4_FRACAS[0]))
                        return;
                }
                break;
            case CLASS_MAGE:
                if (self(A4_ARMURE[0]))
                    return;
                // Lien de vie sur l'allié que le monstre frappe (le tank en général)
                if (combat && victim && bot->HasSpell(A4_LIEN[0]))
                    if (Unit* cible = victim->GetVictim())
                        if (cible->GetTypeId() == TYPEID_PLAYER && cible != bot && !mine(cible, A4_LIEN[0])
                            && std::find(allies.begin(), allies.end(), cible) != allies.end() && TryCast(bot, cible, A4_LIEN[0]))
                            return;
                if (low && lp < 0.9f)
                {
                    if (lp < 0.6f && bot->HasSpell(A4_BOUCLIER[0]) && !low->HasAura(6788) && TryCast(bot, low, A4_BOUCLIER[0]))
                        return;
                    uint32 biome = Best(bot, B4_BIOME, B4_BIOME_N);
                    if (biome && !mine(low, biome) && TryCast(bot, low, biome))
                        return;
                    if (lp < 0.5f)
                    {
                        if (uint32 v = Best(bot, B4_VIF, B4_VIF_N))
                            if (TryCast(bot, low, v))
                                return;
                    }
                    else if (lp < 0.75f)
                        if (uint32 b = Best(bot, B4_BOULE, B4_BOULE_N))
                            if (TryCast(bot, low, b))
                                return;
                }
                break;
            case CLASS_ROGUE:
                if (self(B4_LAMES[0]))
                    return;
                if (combat && victim)
                {
                    if (bot->HasSpell(R4_FORME[0]) && victim->GetHealth() * 2 > victim->GetMaxHealth() && TryCast(bot, bot, R4_FORME[0]))
                        return;
                    if (bot->HasSpell(B4_HORDE[0]) && victim->GetHealth() * 2 > victim->GetMaxHealth() && TryCast(bot, bot, B4_HORDE[0]))
                        return;
                    if (bot->HasSpell(R4_SPECTRE[0]) && TryCast(bot, bot, R4_SPECTRE[0]))
                        return;
                    if (bot->GetComboPoints() >= 4 && bot->HasSpell(B4_SUPPLICE[0]) && TryCast(bot, victim, B4_SUPPLICE[0]))
                        return;
                    if (bot->HasSpell(B4_MURMURE[0]) && !mine(victim, B4_MURMURE[0]) && TryCast(bot, victim, B4_MURMURE[0]))
                        return;
                    if (bot->HasSpell(B4_ENTAILLE[0]) && !mine(victim, B4_ENTAILLE[0]) && TryCast(bot, victim, B4_ENTAILLE[0]))
                        return;
                }
                break;
            case CLASS_HUNTER:
                if (bot->HasSpell(I4_POSTURES[1]) && bot->GetShapeshiftForm() != ShapeshiftForm(I4_FORM[0]))
                {
                    TryCast(bot, bot, I4_POSTURES[1]);
                    return;
                }
                if (low && lp < 0.9f)
                {
                    if (hurtBad >= 3 && bot->HasSpell(I4_RAFALE[0]) && TryCast(bot, bot, I4_RAFALE[0]))
                        return;
                    if (hurt >= 3 && bot->HasSpell(I4_SHOT[I4_SHOT_N - 1]))
                        for (uint32 j = 0; j < I4_SHOT_N; ++j)
                            if (I4_KIND[j] == 3 && TryCast(bot, low, I4_SHOT[j]))
                                return;
                    uint32 hot = Best(bot, B4_APAISE, B4_APAISE_N);
                    if (hot && !mine(low, I4_HOT[0]) && TryCast(bot, low, hot))
                        return;
                    if (lp < 0.7f)
                        if (uint32 r = Best(bot, B4_REVIG, B4_REVIG_N))
                            if (TryCast(bot, low, r))
                                return;
                }
                break;
            case CLASS_PRIEST:
                if (combat && victim && hurtBad >= 3 && bot->HasSpell(B4_NUEE[0]) && TryCast(bot, bot, B4_NUEE[0]))
                    return;
                // soigneur en groupe : attaque seulement au-dessus de 60 % de mana
                if (combat && victim && (!EnGroupe(bot) || bot->GetPower(POWER_MANA) * 10 >= bot->GetMaxPower(POWER_MANA) * 6)
                    && bot->HasSpell(B4_RATS[0]) && TryCast(bot, bot, B4_RATS[0]))
                    return;
                if (low && lp < 0.9f)
                {
                    if (hurt >= 3)
                        if (uint32 p = Best(bot, B4_PRIERE, B4_PRIERE_N))
                            if (TryCast(bot, bot, p))
                                return;
                    uint32 ren = Best(bot, B4_RENOV, B4_RENOV_N);
                    if (ren && !mine(low, ren) && TryCast(bot, low, ren))
                        return;
                    if (lp < 0.45f)
                    {
                        if (uint32 f = Best(bot, B4_RAPIDE, B4_RAPIDE_N))
                            if (TryCast(bot, low, f))
                                return;
                    }
                    else if (lp < 0.7f)
                        if (uint32 g = Best(bot, B4_SUP, B4_SUP_N))
                            if (TryCast(bot, low, g))
                                return;
                }
                break;
            default:
                break;
        }
    }

    bool ClassesModule::TryCast(Player* bot, Unit* target, uint32 spellId)
    {
        if (!spellId || !target)
            return false;
        SpellEntry const* info = sSpellTemplate.LookupEntry<SpellEntry>(spellId);
        if (!info || !bot->IsSpellReady(*info))
            return false;
        if (info->manaCost && bot->GetPower(POWER_MANA) < info->manaCost)
            return false;
        return bot->CastSpell(target, info, TRIGGERED_NONE) == SPELL_CAST_OK;
    }

    // ------------------------------------------------------------------ bots du Tisserand, du Fossoyeur et du Martyr
    // IA simple : cible, attaque de base, invocations, puis un sort de la classe par seconde (soins, buffs, attaques)
    void ClassesModule::NouvIA(Player* bot, uint32 lo, uint32 hi, bool castOnly)
    {
        int role = RoleBot(bot);
        Unit* v = CibleCombat(bot);
        bool distance = role == 1 || role == 3;
        // sorts actifs connus du bot : par défaut 40000-42999 et talents 44000-44999 (nouvelles classes), sinon [lo, hi)
        bool defaut = lo == 40000 && hi == 43000;
        std::vector<SpellEntry const*> sorts;
        for (auto const& kv : bot->GetSpellMap())
        {
            uint32 id = kv.first;
            bool dans = (id >= lo && id < hi) || (defaut && id >= 44000 && id < 45000);
            if (kv.second.state == PLAYERSPELL_REMOVED || kv.second.disabled || !dans)
                continue;
            SpellEntry const* sp = sSpellTemplate.LookupEntry<SpellEntry>(id);
            if (sp && !IsPassiveSpell(sp) && bot->IsSpellReady(*sp))
                sorts.push_back(sp);
        }
        auto lancer = [&](Unit* cible, SpellEntry const* sp) { return cible && bot->CastSpell(cible, sp->Id, TRIGGERED_NONE) == SPELL_CAST_OK; };
        auto estAura = [](SpellEntry const* sp, uint32 aura) {
            for (int e = 0; e < 3; ++e)
                if (sp->Effect[e] == SPELL_EFFECT_APPLY_AURA && (!aura || sp->EffectApplyAuraName[e] == aura))
                    return true;
            return false;
        };
        // posture d'abord (Posture du profanateur...), seulement pour le rôle cac du Fossoyeur
        if (!v)
        {
            if (bot->IsInCombat())
                return;
            for (SpellEntry const* sp : sorts)       // buffs longs hors combat
                if (estAura(sp, 0) && IsPositiveSpell(sp, bot, bot) && !bot->HasAura(sp->Id) && GetSpellDuration(sp) > 60000
                    && !estAura(sp, SPELL_AURA_MOD_SHAPESHIFT) && lancer(bot, sp))
                    return;
            return;
        }
        if (!castOnly)
        {
            if (bot->GetSelectionGuid() != v->GetObjectGuid())
                bot->SetSelectionGuid(v->GetObjectGuid());
            if (bot->GetVictim() != v)
                bot->Attack(v, !distance);
            if (!distance && !bot->CanReachWithMeleeAttack(v))
                bot->GetMotionMaster()->MoveChase(v);
            else if (distance && (bot->GetDistance(v) > 30.0f || !bot->IsWithinLOSInMap(v)))
                bot->GetMotionMaster()->MoveChase(v, 20.0f);
            bot->CallForAllControlledUnits([v](Unit* u)
            {
                if (u && u->IsAlive() && u->GetVictim() != v && u->AI())
                    u->AI()->AttackStart(v);
            }, CONTROLLED_PET | CONTROLLED_GUARDIANS);
        }
        if (bot->IsNonMeleeSpellCasted(false, false, true))
            return;
        Player* blesse = nullptr;
        if (Group* g = bot->GetGroup())
        {
            for (GroupReference* ref = g->GetFirstMember(); ref; ref = ref->next())
                if (Player* m = ref->getSource())
                    if (m->IsAlive() && m->IsInMap(bot) && bot->IsWithinDistInMap(m, 40.0f) && m->GetHealthPercent() < 75.0f &&
                        (!blesse || m->GetHealthPercent() < blesse->GetHealthPercent()))
                        blesse = m;
        }
        else if (bot->GetHealthPercent() < 75.0f)
            blesse = bot;
        // soins (rôle soin, ou un allié en danger), buffs, puis attaques ; les sorts les plus chers d'abord
        std::sort(sorts.begin(), sorts.end(), [](SpellEntry const* a, SpellEntry const* b) { return a->Id > b->Id; });
        for (int passe = 0; passe < 3; ++passe)
            for (SpellEntry const* sp : sorts)
            {
                bool soin = false;
                for (int e = 0; e < 3; ++e)
                    soin |= sp->Effect[e] == SPELL_EFFECT_HEAL || (sp->Effect[e] == SPELL_EFFECT_APPLY_AURA && sp->EffectApplyAuraName[e] == SPELL_AURA_PERIODIC_HEAL);
                bool positif = IsPositiveSpell(sp, bot, bot);
                if (passe == 0 && soin && blesse && (role == 1 || blesse->GetHealthPercent() < 40.0f) && lancer(blesse, sp))
                    return;
                if (passe == 1 && positif && !soin && estAura(sp, 0) && !bot->HasAura(sp->Id) && lancer(bot, sp))
                    return;
                if (passe == 2 && !positif && !(estAura(sp, 0) && v->HasAura(sp->Id)) && lancer(v, sp))
                    return;
            }
    }

    void ClassesModule::BotThink(Player* bot)
    {
        if (!bot->IsAlive() || bot->IsNonMeleeSpellCasted(false) || bot->IsMounted())
            return;
        std::lock_guard<std::recursive_mutex> guard(lock);
        uint8 cls = bot->getClass();
        if (cls >= 12)
        {
            if (!(gCpgEstCompagnon && gCpgEstCompagnon(bot)))   // les compagnons ont l'IA de secours du module compagnons
                NouvIA(bot);
            return;
        }
        // spés soutien (sorts 47000-47599) : Seigneur de guerre, Pisteur, Maître des ruses, Oracle (arbre imposé), Animiste, Éclaireur
        {
            int tab = BotTab(bot);
            static const int SOUTIEN_TAB[12] = { -1, 1, -1, 2, 2, 0, -1, -1, -1, -1, 3, 3 };
            if (cls < 12 && tab >= 0 && tab == SOUTIEN_TAB[cls])
            {
                if (cls == C_SNIPER || cls == C_META)
                {
                    NouvIA(bot, 47000, 47600, false);
                    return;
                }
                NouvIA(bot, 47000, 47600, true);
            }
        }
        if (cls != C_NECRO && cls != C_SNIPER && cls != C_META)
        {
            Bot4Think(bot);
            return;
        }
        if (cls == C_META)
        {
            DepthGuard depth;
            MetaPassives(bot);
        }
        Unit* victim = CibleCombat(bot);
        bool combat = victim != nullptr;
        if (victim && !bot->IsMoving())
        {
            bot->SetFacingToObject(victim);
            if (bot->GetSelectionGuid() != victim->GetObjectGuid())
                bot->SetSelectionGuid(victim->GetObjectGuid());
        }

        auto selfBuff = [&](const uint32_t* arr, uint32 n) -> bool
        {
            uint32 r = Best(bot, arr, n);
            return r && !bot->HasAura(r) && TryCast(bot, bot, r);
        };
        auto dot = [&](const uint32_t* arr, uint32 n) -> bool
        {
            uint32 r = Best(bot, arr, n);
            return r && victim && !victim->HasAura(r) && TryCast(bot, victim, r);
        };
        auto nuke = [&](const uint32_t* arr, uint32 n) -> bool
        {
            uint32 r = Best(bot, arr, n);
            return r && victim && TryCast(bot, victim, r);
        };

        if (cls == C_NECRO)
        {
            if (selfBuff(BN_ARMURE, BN_ARMURE_N))
                return;
            if (BotTab(bot) == 3 && NecropoleBot(bot, victim))
                return;
            // armée : invoquer si des points sont libres (hors combat de préférence)
            CleanArmy(bot);
            uint32 used = 0;
            for (auto const& e : armies[bot->GetObjectGuid().GetRawValue()])
                used += e.cost;
            if (!combat && used < MaxPoints(bot))
            {
                for (int32 i = int32(INVOCATIONS_N) - 1; i >= 0; --i)
                    if (bot->HasSpell(INVOCATIONS[i].front) && used + INVOCATIONS[i].cost <= MaxPoints(bot) &&
                        TryCast(bot, bot, INVOCATIONS[i].front))
                        return;
            }
            if (!combat)
                return;
            if (dot(BN_MOT, BN_MOT_N) || dot(BN_CORRUPTION, BN_CORRUPTION_N) || dot(BN_MALEDICTION, BN_MALEDICTION_N) ||
                dot(BN_PESTE, BN_PESTE_N) || dot(BN_MAUDIT, BN_MAUDIT_N) || dot(BN_VOL, BN_VOL_N))
                return;
            if (nuke(BN_BOULE, BN_BOULE_N) || nuke(BN_TIROMBRE, BN_TIROMBRE_N) || nuke(BN_ECLAIR, BN_ECLAIR_N) ||
                nuke(BN_JAVELOT, BN_JAVELOT_N) || nuke(BN_TRAIT, BN_TRAIT_N))
                return;
        }
        else if (cls == C_SNIPER)
        {
            uint32 fauve = Best(bot, BS_FAUVE, BS_FAUVE_N);
            if (fauve && !bot->HasAura(fauve) && TryCast(bot, bot, fauve))
                return;
            if (!combat)
                return;
            if (bot->GetDistance(victim) > 8.0f && !bot->IsNonMeleeSpellCasted(false, false, true) && bot->HasSpell(75))
                bot->CastSpell(victim, 75, TRIGGERED_NONE);
            uint32 feu = Best(bot, S_BALLE_FEU, S_BALLE_FEU_N);
            if (feu && !bot->HasAura(feu) && TryCast(bot, bot, feu))
                return;
            if (dot(BS_MARQUE, BS_MARQUE_N) || dot(BS_SAIGNANT, BS_SAIGNANT_N))
                return;
            if (nuke(BS_EXPLOSIF, BS_EXPLOSIF_N) || nuke(BS_PRECISION, BS_PRECISION_N) || nuke(BS_MULTIPLE, BS_MULTIPLE_N) ||
                nuke(BS_BESTIAL, BS_BESTIAL_N) || nuke(BS_ARCANES, BS_ARCANES_N))
                return;
        }
        else if (cls == C_META)
        {
            if (selfBuff(BM_LIEN, BM_LIEN_N))
                return;
            // soins d'abord : membre du groupe sous 50 % (sous 85 % pour la spé Totémique, qui soigne)
            bool soigneur = BotTab(bot) == 0;
            float seuil = soigneur ? 85.0f : 50.0f;
            Unit* hurt = nullptr;
            if (Group* group = bot->GetGroup())
            {
                for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
                    if (Player* m = ref->getSource())
                        if (m->IsAlive() && m->IsInMap(bot) && m->IsWithinDistInMap(bot, 40.0f) && m->GetHealthPercent() < seuil)
                            if (!hurt || m->GetHealthPercent() < hurt->GetHealthPercent())
                                hurt = m;
            }
            else if (bot->GetHealthPercent() < seuil)
                hurt = bot;
            if (hurt)
            {
                uint32 remous = Best(bot, BM_REMOUS, BM_REMOUS_N);
                if (remous && !hurt->HasAura(remous) && TryCast(bot, hurt, remous))
                    return;
                if (TryCast(bot, hurt, Best(bot, BM_RECUP, BM_RECUP_N)) || TryCast(bot, hurt, Best(bot, BM_SALVE, BM_SALVE_N)))
                    return;
            }
            if (!combat)
                return;
            // soigneur en groupe : attaque seulement au-dessus de 60 % de mana
            if (soigneur && EnGroupe(bot) && bot->GetPower(POWER_MANA) * 10 < bot->GetMaxPower(POWER_MANA) * 6)
                return;
            if (dot(BM_TONNERRE, BM_TONNERRE_N))
                return;
            if (nuke(BM_MASSACRE, BM_MASSACRE_N) || nuke(BM_STELLAIRE, BM_STELLAIRE_N) || nuke(BM_COLERE, BM_COLERE_N) ||
                nuke(BM_HFEU, BM_HFEU_N) || nuke(BM_TERRE, BM_TERRE_N) || nuke(BM_LUNAIRE, BM_LUNAIRE_N))
                return;
        }
    }
}
