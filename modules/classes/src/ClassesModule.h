#ifndef CMANGOS_MODULE_CLASSES_H
#define CMANGOS_MODULE_CLASSES_H

#include "Module.h"
#include "Entities/Player.h"
#include <deque>
#include <mutex>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <ctime>

// Classes custom : mécaniques qui ne peuvent pas être décrites par les seules données de sorts.
//  - Nécromancien : points d'invocation, armée (Explosion de peste, Berserk, Rénovation, Sang enflammé, Annihilation...),
//    Trait de la mort, Maléfice, talents (Horde grandissante, Récolte d'âme, Maîtrise de l'invocation)
//  - Sniper : Recul, Appel animal, Ordre, Balle magique
//  - Métamorphe : Appel / Renvoi totémique, Jugement selon la spé, Esprit guérisseur, Force de l'esprit
//  - Bots des classes custom : rotation simple (invocations, buffs, DoT, sorts de dégâts, soins)

class Player;
class Unit;

namespace cmangos_module
{
    void BoutiqueLivrer();                                  // Boutique.cpp : achats du portail envoyés par courrier

    struct ArmyEntry
    {
        uint64 guid;
        uint32 cost;
    };

    class ClassesModule : public Module
    {
    public:
        ClassesModule();

        void OnInitialize() override;
        void OnCast(Spell* spell, Unit* caster, Unit* victim) override;
        void OnHit(Spell* spell, Unit* caster, Unit* victim) override;
        bool OnPeriodicTick(Aura* aura) override;
        void OnKill(Unit* unit, Unit* victim) override;
        void OnLearnTalent(Player* player, uint32 spellId) override;
        void OnLogOut(Player* player) override;
        void OnLoadFromDB(Player* player) override;
        void OnUpdate(uint32 elapsed) override;

        void BotThink(Player* bot);
        void NouvIA(Player* bot, uint32 lo = 40000, uint32 hi = 43000, bool castOnly = false);
        void Upkeep(Player* player);
        void OnDealDamage(Unit* unit, Unit* victim, uint32 health, uint32 damage) override;
        void OnDealHeal(Unit* unit, Unit* victim, int32 gain, uint32 addHealth) override;
        bool OnLoadActionButtons(Player* player, ActionButtonList& actionButtons) override;
        bool OnCalculateEffectiveCritChance(const Unit* unit, const Unit* victim, uint8 attType, const SpellEntry* ability, float& outChance) override;

    private:
        // Nécromancien
        uint32 MaxPoints(Player* player) const;
        void Summon(Player* player, uint32 index);
        void CleanArmy(Player* player);
        template<typename F> void ForArmy(Player* player, bool withPet, F f);
        void NecroCast(Player* player, uint32 spellId, Unit* victim, Spell* spell);
        // Nécromancien : Nécropole (4e spé, tank par les invocations)
        Unit* MainSummon(Player* player);
        bool NecropoleCast(Player* player, uint32 spellId, Unit* victim);
        void NecropoleUpkeep(Player* player, std::vector<Unit*> const& army);
        void NecropoleHit(Unit* caster, uint32 spellId, Unit* victim);
        void NecropoleDrain(Aura* aura);
        void NecropoleDamage(Unit* unit, Unit* victim, uint32 damage);
        bool NecropoleBot(Player* bot, Unit* victim);
        std::unordered_map<uint64, uint32> moelleTick;              // Nécromancien -> secondes depuis la dernière Moelle vivace
        // Sniper
        void SniperCast(Player* player, uint32 spellId, Unit* victim);
        // Métamorphe
        void MetaCast(Player* player, uint32 spellId, Unit* victim);
        void MetaPassives(Player* player);
        // 4e spé des classes vanilla
        void Spe4Cast(Player* player, uint32 spellId, Unit* victim);
        void Spe4Upkeep(Player* player);
        void SwapSpells(Player* player, const uint32_t* from, const uint32_t* to, uint32 n, bool active);
        // nouvelles classes (23/11) : Tisserand de vie, Fossoyeur, Martyr (NouvellesClasses.cpp)
    public:
        void NouvCast(Player* player, uint32 spellId, Unit* victim, Spell* spell);
        void NouvHit(Player* player, uint32 spellId, Unit* victim, Spell* spell);
        bool NouvTick(Aura* aura);
        void NouvDamage(Unit* unit, Unit* victim, uint32 health, uint32 damage);
        void NouvHeal(Unit* unit, Unit* victim, uint32 addHealth);
        void NouvUpkeep(Player* player);
        void NouvLogOut(Player* player);
        bool NouvEviteMort(Player const* player);
    private:
        std::unordered_map<uint64, std::vector<uint64>> lienForce;                   // Tisserand -> alliés liés (Lien de force)
        std::unordered_map<uint64, uint64> toileCaster;                              // cible de Toile protectrice -> Tisserand
        std::unordered_map<uint64, uint64> acierCible;                               // cible de Fil d'acier -> Tisserand
        std::unordered_map<uint64, uint32> vieSauts;                                 // Tisserand -> sauts restants du Fil de vie
        std::unordered_map<uint64, std::deque<std::pair<uint64, uint32>>> fantomes;  // Passeur -> (allié, sort du fantôme)
        std::unordered_map<uint64, time_t> trepasTime;                               // Tisserand -> dernier Refus du trépas
        std::unordered_map<uint64, uint8> mortEvitee;                                // joueur -> 1 Fil du destin, 2 Refus du trépas, 3 Dernier sacrifice
        std::unordered_map<uint64, std::vector<uint32>> malOrdre;                    // Fossoyeur -> malédictions d'arme (ordre de pose)
        std::unordered_set<uint64> legion;                                           // Passeurs sous Légion des trépassés
        std::unordered_map<uint64, uint32> ferveurConso;                             // Martyr -> Ferveur consommée par le dernier sort de sang
        struct Fontaine { float x = 0, y = 0, z = 0; int32 secondes = 0; int32 soin = 0; };
        std::unordered_map<uint64, Fontaine> fontaines;                              // Martyr -> Fontaine de sang
        std::unordered_map<uint64, uint32> festinCoups;                              // Martyr -> coups restants de Festin de lames
        std::unordered_map<uint64, std::pair<uint64, float>> marques;               // cible -> (Martyr, % des dégâts rendus)
        std::unordered_map<uint64, time_t> dernierTime;                              // Martyr -> dernier Dernier sacrifice
        std::unordered_map<uint64, time_t> reflexeTime;                              // Martyr -> dernier Caillot réflexe
        void MartyrUpkeep(Player* player);
        // spés soutien (Soutiens.cpp)
    public:
        void SoutHit(Player* player, uint32 spellId, Unit* victim, Spell* spell);
        void SoutDamage(Unit* unit, Unit* victim, uint32 health, uint32 damage);
        void SoutUpkeep(Player* player);
        void SoutLogOut(Player* player);
        bool SoutEviteMort(Player const* player);
    private:
        struct Banniere
        {
            std::unordered_set<uint64> touches;          // alliés sous les auras de l'étendard
            uint64 roi = 0;                              // Étendard du roi en cours
            float x = 0, y = 0, z = 0;
            uint32 prolonge = 0;                         // ms ajoutées par les critiques (5 s au plus)
            std::unordered_set<uint64> sauves;           // alliés déjà sauvés d'un coup mortel
        };
        std::unordered_map<uint64, Banniere> bannieres;  // guerrier -> étendard
        void SoutEtendards(Player* player);
    public:
        void SoutCast(Player* player, uint32 spellId, Unit* victim, Spell* spell);
    private:
        void SeigneurHit(Player* p, uint32 id, Unit* victim, Spell* spell);
        void PisteurHit(Player* p, uint32 id, Unit* victim, Spell* spell);
        void PisteurHitAllie(Player* p, uint32 id, Unit* victim, Spell* spell);
        void PisteurCast(Player* p, uint32 id, Spell* spell);
        void PisteurDamage(Unit* unit, Unit* victim, uint32 health, uint32 damage);
        void PisteurUpkeep(Player* p);
        void PisteurLogOut(Player* p);
        void RusesCast(Player* p, uint32 id, Spell* spell);
        void RusesHit(Player* p, uint32 id, Unit* victim, Spell* spell);
        void RusesDamage(Unit* unit, Unit* victim, uint32 health, uint32 damage);
        void RusesUpkeep(Player* p);
        void RusesLogOut(Player* p);
        void OracleHitAllie(Player* p, Unit* victim, Spell* spell);
        void OracleCast(Player* p, uint32 id, Spell* spell);
        void OracleHit(Player* p, uint32 id, Unit* victim, Spell* spell);
        void OracleDamage(Unit* unit, Unit* victim, uint32 health, uint32 damage);
        void OracleUpkeep(Player* p);
        void OracleLogOut(Player* p);
        void AnimisteHit(Player* p, uint32 id, Unit* victim, Spell* spell);
        void AnimisteDamage(Unit* unit, Unit* victim, uint32 health, uint32 damage);
        void AnimisteUpkeep(Player* p);
        void AnimisteLogOut(Player* p);
        void EclaireurCast(Player* p, uint32 id, Spell* spell);
        void EclaireurHit(Player* p, uint32 id, Unit* victim, Spell* spell);
        void EclaireurDamage(Unit* unit, Unit* victim, uint32 health, uint32 damage);
        void EclaireurUpkeep(Player* p);
        void EclaireurLogOut(Player* p);
        Banniere* RoiPour(Player const* member, Player** owner);
        // bots
        bool TryCast(Player* bot, Unit* target, uint32 spellId);
        bool TryCastAt(Player* bot, Unit* where, uint32 spellId);
        void BotTalents(Player* bot);
        bool ShamanTank(Player* bot, Unit* victim, bool combat);
        void Bot4Think(Player* bot);

        std::recursive_mutex lock;
        std::unordered_map<uint64, std::deque<ArmyEntry>> armies;   // joueur -> invocations permanentes (ordre d'arrivée)
        std::unordered_map<uint64, int32> forceValue;               // joueur -> Force donnée par Force de l'esprit
        std::unordered_map<uint64, uint32> formation;              // invocation -> place dans la formation (0 = à replacer)
        std::unordered_map<uint64, time_t> egideTime;               // joueur -> dernier déclenchement d'Égide angélique
        std::unordered_set<uint64> runique;                          // Chamans sous Appel runique (soin à la fin)
        std::unordered_map<uint64, uint64> lienTarget;              // Mage -> allié sous Lien de vie
        std::unordered_map<uint64, uint32> petHealTick;             // Chasseur -> secondes depuis le dernier soin du familier
        std::unordered_map<uint64, uint32> botTalentTick;           // bot -> secondes depuis la dernière vérification des talents
        std::unordered_map<uint64, ActionButtonList*> actionLists;  // joueur -> sa barre d'action (pour suivre les changements de sorts)
        uint32 botTimer = 0;
        uint32 arbreTimer = 0;
        uint32 boutiqueTimer = 0;
    };
}
#endif
