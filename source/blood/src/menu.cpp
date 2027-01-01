//-------------------------------------------------------------------------
/*
Copyright (C) 2010-2019 EDuke32 developers and contributors
Copyright (C) 2019 Nuke.YKT

This file is part of NBlood.

NBlood is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License version 2
as published by the Free Software Foundation.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
*/
//-------------------------------------------------------------------------
#include "compat.h"
#include "mmulti.h"
#include "common_game.h"
#include "fx_man.h"
#include "music.h"
#include "blood.h"
#include "demo.h"
#include "config.h"
#include "gamemenu.h"
#include "globals.h"
#include "loadsave.h"
#include "menu.h"
#include "messages.h"
#include "network.h"
#include "osdcmds.h"
#include "sfx.h"
#include "screen.h"
#include "sound.h"
#include "tile.h"
#include "view.h"
#include "weather.h"

void SaveGame(CGameMenuItemZEditBitmap *, CGameMenuEvent *);

void SaveGameProcess(CGameMenuItemChain *);
void ShowDifficulties();
void SetDifficultyAndStart(CGameMenuItemChain *);
void SetCustomDifficultyMenu(CGameMenuItemChain *);
void SetMonsters(CGameMenuItemZCycle *);
void SetCustomDifficultyAndStart(CGameMenuItemChain *);
void SetFirstLaunchOptions(CGameMenuItemChain *);
void SetMusicVol(CGameMenuItemSlider *);
void SetSoundVol(CGameMenuItemSlider *);
void SetCDVol(CGameMenuItemSlider *);
void SetMonoStereo(CGameMenuItemZBool *);
void SetCrosshair(CGameMenuItemZCycle *);

void SetQuadDamagePowerup(CGameMenuItemZBool*);
void SetBeastVisionReplacement(CGameMenuItemZCycle*);
void SetDamageInvul(CGameMenuItemZCycle*);
void SetProjectileBehavior(CGameMenuItemZCycle*);
void SetNapalmFalloff(CGameMenuItemZBool*);
void SetEnemyBehavior(CGameMenuItemZCycle*);
void SetEnemyRandomTNT(CGameMenuItemZBool*);
void SetWeaponsVer(CGameMenuItemZCycle*);
void SetWeaponImpulseLimit(CGameMenuItemZBool*);
void SetAmmoScale(CGameMenuItemZCycle*);
void SetSectorBehavior(CGameMenuItemZBool*);
void SetEnemyHitscanProjectiles(CGameMenuItemZCycle*);
void SetPlayerHitscanProjectiles(CGameMenuItemZCycle*);
void SetGoreBehavior(CGameMenuItemZCycle*);
void SetGoreCollision(CGameMenuItemZCycle*);
void SetPlayerSpeed(CGameMenuItemZCycle*);
void SetPlayerWater(CGameMenuItemZCycle*);
void SetRandomizerMode(CGameMenuItemZCycle*);
void SetRandomizerSeed(CGameMenuItemZEdit *pItem, CGameMenuEvent *pEvent);

void SetHudSize(CGameMenuItemSlider *);
void SetHudRatio(CGameMenuItemZCycle *);
void SetCenterHoriz(CGameMenuItemZBool *);
void SetSlopeTilting(CGameMenuItemZBool *);
void SetViewBobbing(CGameMenuItemZBool *);
void SetViewSwaying(CGameMenuItemZBool *);
void SetWeaponSwaying(CGameMenuItemZCycle *);
void SetWeaponInterpolate(CGameMenuItemZCycle *);
void SetViewInterpolate(CGameMenuItemZBool *);
void SetLevelCompleteTime(CGameMenuItemZBool *);
void SetMirrorMode(CGameMenuItemZCycle *);
void SetWeatherEffect(CGameMenuItemZBool *);
void SetSlowRoomFlicker(CGameMenuItemZBool *);
void SetMouseSensitivity(CGameMenuItemSliderFloat *);
void SetMouseAimFlipped(CGameMenuItemZBool *);
void SetTurnSpeed(CGameMenuItemSlider *);
void SetTurnAcceleration(CGameMenuItemZCycle *);
void SetCenterView(CGameMenuItemZBool *);
void SetJoystickTargetAimAssist(CGameMenuItemZBool *);
void SetRadialMenuToggle(CGameMenuItemZCycle *);
void SetRadialMenuPosition(CGameMenuItemSlider *);
void SetRadialMenuDimBackground(CGameMenuItemZBool *);
void SetRadialMenuDimHUD(CGameMenuItemZBool *);
void SetRadialMenuSlowDown(CGameMenuItemZBool *);
void SetRadialMenuSound(CGameMenuItemZCycle *);
void SetRadialMenuSoundVolume(CGameMenuItemZBool *);
void SetRadialMenuReticle(CGameMenuItemZCycle *);
void SetRadialMenuMouseSensitivity(CGameMenuItemSlider *);
void SetRadialMenuThreshold(CGameMenuItemSlider *);
void SetRadialMenuYaw(CGameMenuItemZCycle *);
void SetRadialMenuYawInvert(CGameMenuItemZBool *);
void SetRadialMenuPitch(CGameMenuItemZCycle *);
void SetRadialMenuPitchInvert(CGameMenuItemZBool *);
void SetJoystickRumble(CGameMenuItemZBool *);
void SetCrouchToggle(CGameMenuItemZBool *);
void SetCrouchAuto(CGameMenuItemZBool *);
void ResetKeys(CGameMenuItemChain *);
void ResetKeysClassic(CGameMenuItemChain *);
void SetMessages(CGameMenuItemZBool *);
void LoadGame(CGameMenuItemZEditBitmap *, CGameMenuEvent *);
void SetupNetLevels(CGameMenuItemZCycle *);
void NetLoadItemsConfig(void);
void NetLoadTestMap(void);
void NetClearUserMap(CGameMenuItemZCycle *);
void StartNetGame(CGameMenuItemChain *);
void SetupLevelMenuItem(int);
void SetupVideoModeMenu(CGameMenuItemChain *);
void SetupViewMenu(CGameMenuItemChain *);
void SetVideoMode(CGameMenuItemChain *);
void SetWidescreen(CGameMenuItemZBool *);
void SetWeaponSelectMode(CGameMenuItemZCycle *);
void SetDetail(CGameMenuItemSlider *);
void SetVoxels(CGameMenuItemZBool *);
void SetFOV(CGameMenuItemSlider *);
void SetOxygenSupply(CGameMenuItemZCycle*);
void SetDivingSuit(CGameMenuItemZBool*);
void UpdateVideoColorMenu(CGameMenuItemSliderFloat *);
void UpdateVideoPaletteCycleMenu(CGameMenuItemZCycle *);
void UpdateVideoPaletteBoolMenu(CGameMenuItemZBool *);
void ResetVideoColor(CGameMenuItemChain *);
#ifdef USE_OPENGL
void SetupVideoPolymostMenu(CGameMenuItemChain *);
#endif

char strRestoreGameStrings[kMaxLoadSaveSlot][16] = 
{
    "<Empty>",
    "<Empty>",
    "<Empty>",
    "<Empty>",
    "<Empty>",
    "<Empty>",
    "<Empty>",
    "<Empty>",
    "<Empty>",
    "<Empty>",

    "<Empty>",

    "<Empty>",
    "<Empty>",
};

int restoreGameDifficulty[kMaxLoadSaveSlot] = 
{
    -1,
    -1,
    -1,
    -1,
    -1,
    -1,
    -1,
    -1,
    -1,
    -1,

    -1,

    -1,
    -1,
};

const char *zNetStartGame = "LANCER LA PARTIE";
const char *zNetStartGameError = "CARTE PERSONNALISÉE INTROUVABLE !!";

const char *zNetGameTypes[] =
{
    "Coopération",
    "Bloodbath",
    "Équipes",
};

const char *zMonsterStrings[] =
{
    "Aucun",
    "Qu'ils viennent !",
    "Réapparition (15 s)",
    "Réapparition (30 s)",
    "Réapparition (60 s)",
    "Réapparition (90 s)",
    "Réapparition (120 s)",
};

const char *zWeaponStrings[] =
{
    "Ne réapparaissent pas",
    "Restent en permanence",
    "Réapparaissent",
    "Réapparaissent avec marqueurs",
};

const char *zItemStrings[] =
{
    "Ne réapparaissent pas",
    "Réapparaissent",
    "Réapparaissent avec marqueurs",
};

const char *zKeyStrings[] =
{
    "PERDU À LA MORT",
    "CONSERVÉ À LA RÉAPPARITION",
    "PARTAGÉ",
};

const char *zKeepItemWeaponStrings[] =
{
    "PERDU À LA MORT",
    "CONSERVÉ À LA MORT"
};

const char *zSpawnProtectStrings[] =
{
    "DÉSACTIVÉ",
    "1 S",
    "2 S",
    "3 S",
};

const char *zShowWeapon[] =
{
    "TOUJOURS AFFICHER",
    "MASQUER SOUS LA CAPE",
    "TOUJOURS MASQUER"
};

const char *zShowWeaponTeams[] =
{
    "TOUJOURS AFFICHER",
    "MASQUER SOUS LA CAPE",
    "AFFICHER LES ÉQUIPES",
    "TOUJOURS MASQUER"
};

const char *zSpawnWeaponStrings[] =
{
    "Fourche",
    "Pistolet à fusées",
    "Fusil à canons sciés",
    "Thompson",
    "Lance-napalm",
    "Dynamite",
    "Bombe aérosol",
    "Canon Tesla",
    "Voleur d'âmes",
    "Poupée vaudou",
    "TNT de proximité",
    "TNT télécommandée",
    "Arme aléatoire",
    "Toutes les armes"
};

const char *zRespawnStrings[] =
{
    "Aléatoire",
    "Aléatoire intelligent",
    "Le plus loin des ennemis",
};

const char *pzMirrorModeStrings[] = {
    "DÉSACTIVÉ",
    "HORIZONTAL",
    "VERTICAL",
    "HORIZONTAL + VERTICAL"
};

const char *zDiffStrings[] =
{
    "TOUJOURS DEBOUT",
    "UN PEU TENDRE",
    "À POINT",
    "BIEN CUIT",
    "BIEN GRILLÉ",
};

const char *pzBeastVisionReplacementStrings[] = {
    "PAR DÉFAUT",
    "RAYONS X",
    "ADRÉNALINE",
};

const char *pzDamageInvulBehaviorStrings[] = {
    "Désactivé",
    "La plus courte",
    "Courte",
    "Moyenne",
    "Longue",
    "La plus longue",
};

const char *pzProjectileBehaviorStrings[] = {
    "Original",
    "NotBlood",
    "Raze",
};

const char *pzEnemyBehaviorStrings[] = {
    "Original",
    "NBlood",
    "NotBlood",
};

const char *pzWeaponsVersionStrings[] = {
    "Original",
    "NotBlood",
    "V1.0x",
};

const char *pzAmmoScaleStrings[] = {
    "Original",
    "125%",
    "150%",
    "25%",
    "50%",
    "75%",
};

const char *pzHitscanProjectilesStrings[] = {
    "Désactivé",
    "Lent",
    "Moyenne",
    "Rapide",
    "Très rapide",
    "Démesuré",
};

const char *pzGoreBehaviorStrings[] = {
    "Original",
    "Étendu",
    "Excessif",
};

const char *pzGoreCollisionStrings[] = {
    "Par défaut",
    "Têtes de zombies uniquement",
    "Aucune collision",
};

const char *pzRandomizerModeStrings[] = {
    "Désactivé",
    "Ennemis",
    "Objets",
    "Ennemis + objets",
};

const char *pzEnemySpeeds[] = {
    "Par défaut",
    "1.5x",
    "2.0x",
    "2.5x",
    "3.0x",
};

const char *pzPlayerSpeeds[] = {
    "Par défaut",
    "1.25x",
    "1.50x",
    "1.75x",
    "2.00x",
};

const char *pzPlayerWater[] = {
    "Par défaut",
    "1.50x",
    "2.00x",
    "2.50x",
    "3.00x",
};

char zUserMapName[BMAX_PATH] = "";
const char *zEpisodeNames[6];
const char *zLevelNames[6][kMaxLevels];
static char szRandomizerSeedMenu[9];

static char MenuGameFuncs[NUMGAMEFUNCTIONS][MAXGAMEFUNCLEN];
static char const *MenuGameFuncNone = "  -Aucun-";
static char const *pzGamefuncsStrings[NUMGAMEFUNCTIONS + 1];
static int nGamefuncsValues[NUMGAMEFUNCTIONS + 1];
static int nGamefuncsNum;

CGameMenu menuMain;
CGameMenu menuMainWithSave;
CGameMenu menuFirstLaunch;
CGameMenu menuNetMain;
CGameMenu menuNetStart;
CGameMenu menuEpisode;
CGameMenu menuDifficulty;
CGameMenu menuCustomDifficulty;
CGameMenu menuBannedMonsters;
CGameMenu menuBannedItems;
CGameMenu menuControls;
CGameMenu menuMessages;
CGameMenu menuSaveGame;
CGameMenu menuLoadGame;
CGameMenu menuLoading;
CGameMenu menuQuit;
CGameMenu menuRestart;
CGameMenu menuCredits;
CGameMenu menuHelp;
CGameMenu menuNetwork;
CGameMenu menuNetworkHost;
CGameMenu menuNetworkJoin;
CGameMenu menuNetworkGameMode;
CGameMenu menuNetworkGameMonsters;
CGameMenu menuNetworkGameMutators;

CGameMenuItemQAV itemBloodQAV("", 3, 160, 100, "BDRIP", true);
CGameMenuItemQAV itemCreditsQAV("", 3, 160, 100, "CRÉDITS", false, true);
CGameMenuItemQAV itemHelp3QAV("", 3, 160, 100, "HELP3", false, false);
CGameMenuItemQAV itemHelp3BQAV("", 3, 160, 100, "HELP3B", false, false);
CGameMenuItemQAV itemHelp4QAV("", 3, 160, 100, "HELP4", false, true);
CGameMenuItemQAV itemHelp5QAV("", 3, 160, 100, "HELP5", false, true);

CGameMenuItemTitle itemMainTitle(gGameTitle, 1, 160, 20, 2038);
CGameMenuItemChain itemMain1("NOUVELLE PARTIE", 1, 0, 45, 320, 1, &menuEpisode, -1, NULL, 0);
CGameMenuItemChain itemMain2("MULTIJOUEUR", 1, 0, 65, 320, 1, &menuNetwork, -1, NULL, 0);
CGameMenuItemChain itemMain3("OPTIONS", 1, 0, 85, 320, 1, &menuOptions, -1, NULL, 0);
CGameMenuItemChain itemMain4("CHARGER", 1, 0, 105, 320, 1, &menuLoadGame, -1, NULL, 0);
CGameMenuItemChain itemMain5("AIDE", 1, 0, 125, 320, 1, &menuHelp, -1, NULL, 0);
CGameMenuItemChain itemMain6("CRÉDITS", 1, 0, 145, 320, 1, &menuCredits, -1, NULL, 0);
CGameMenuItemChain itemMain7("QUITTER", 1, 0, 165, 320, 1, &menuQuit, -1, NULL, 0);

CGameMenuItemTitle itemMainSaveTitle(gGameTitle, 1, 160, 20, 2038);
CGameMenuItemChain itemMainSave1("NOUVELLE PARTIE", 1, 0, 45, 320, 1, &menuEpisode, -1, NULL, 0);
CGameMenuItemChain itemMainSave2("OPTIONS", 1, 0, 60, 320, 1, &menuOptions, -1, NULL, 0);
CGameMenuItemChain itemMainSave3("SAUVEGARDER", 1, 0, 75, 320, 1, &menuSaveGame, -1, SaveGameProcess, 0);
CGameMenuItemChain itemMainSave4("CHARGER", 1, 0, 90, 320, 1, &menuLoadGame, -1, NULL, 0);
CGameMenuItemChain itemMainSave5("AIDE", 1, 0, 105, 320, 1, &menuHelp, -1, NULL, 0);
CGameMenuItemChain itemMainSave6("CRÉDITS", 1, 0, 120, 320, 1, &menuCredits, -1, NULL, 0);
CGameMenuItemChain itemMainSave7("TERMINER LA PARTIE", 1, 0, 135, 320, 1, &menuRestart, -1, NULL, 0);
CGameMenuItemChain itemMainSave8("QUITTER", 1, 0, 150, 320, 1, &menuQuit, -1, NULL, 0);

CGameMenuItemTitle itemFirstLaunchInfo1("C'EST VOTRE PREMIER LANCEMENT DE NOTBLOOD", 1, 160, 45, -1);
CGameMenuItemTitle itemFirstLaunchInfo2("CHOISISSEZ VOTRE EXPÉRIENCE DE JEU", 1, 160, 65, -1);
CGameMenuItemChain itemFirstLaunchVanilla("BLOOD (DOS)", 1, 0, 90, 320, 1, NULL, -1, SetFirstLaunchOptions, 0);
CGameMenuItemChain itemFirstLaunchNBlood("NBLOOD", 1, 0, 110, 320, 1, NULL, -1, SetFirstLaunchOptions, 0);
CGameMenuItemChain itemFirstLaunchNotBlood("NOTBLOOD", 1, 0, 130, 320, 1, NULL, -1, SetFirstLaunchOptions, 0);

CGameMenuItemTitle itemEpisodesTitle("ÉPISODES", 1, 160, 20, 2038);
CGameMenuItemChain7F2F0 itemEpisodes[kMaxEpisodes-1];

CGameMenu menuUserMap;
CGameMenuItemChain itemUserMap("< CARTE PERSONNALISÉE >", 1, 0, 60, 320, 1, &menuUserMap, 0, NULL, 0, 8);
CGameMenuItemTitle itemUserMapTitle("CARTE PERSONNALISÉE", 1, 160, 20, 2038);
CGameMenuFileSelect itemUserMapList("", 3, 0, 0, 0, "./", "*.map", gGameOptions.szUserMap, ShowDifficulties, 0);

CGameMenuItemTitle itemDifficultyTitle("DIFFICULTÉ", 1, 160, 20, 2038);
CGameMenuItemChain itemDifficulty1("TOUJOURS DEBOUT", 1, 0, 55, 320, 1, NULL, -1, SetDifficultyAndStart, 0);
CGameMenuItemChain itemDifficulty2("UN PEU TENDRE", 1, 0, 75, 320, 1, NULL, -1, SetDifficultyAndStart, 1);
CGameMenuItemChain itemDifficulty3("À POINT", 1, 0, 95, 320, 1, NULL, -1, SetDifficultyAndStart, 2);
CGameMenuItemChain itemDifficulty4("BIEN CUIT", 1, 0, 115, 320, 1, NULL, -1, SetDifficultyAndStart, 3);
CGameMenuItemChain itemDifficulty5("BIEN GRILLÉ", 1, 0, 135, 320, 1, 0, -1, SetDifficultyAndStart, 4);
CGameMenuItemChain itemDifficulty6("< PERSONNALISÉ >", 1, 0, 155, 320, 1, &menuCustomDifficulty, -1, SetCustomDifficultyMenu, 0, 8);

CGameMenuItemTitle itemCustomDifficultyTitle("PERSONNALISÉ", 1, 160, 20, 2038);
CGameMenuItemSlider itemCustomDifficultyStartLevel("NIVEAU :", 3, 66, 35, 180, 0, 0, kMaxLevels-1, 1, NULL, -1, -1, kMenuSliderValue, 1);
CGameMenuItemZCycle itemCustomDifficultyMonsterSettings("MONSTRES :", 3, 66, 45, 180, 0, SetMonsters, zMonsterStrings, ARRAY_SSIZE(zMonsterStrings), 1);
CGameMenuItemSlider itemCustomDifficultyEnemyQuantity("NOMBRE D'ENNEMIS :", 3, 66, 55, 180, 2, 0, 4, 1, NULL, -1, -1);
CGameMenuItemSlider itemCustomDifficultyEnemyHealth("SANTÉ DES ENNEMIS :", 3, 66, 65, 180, 2, 0, 4, 1, NULL, -1, -1);
CGameMenuItemSlider itemCustomDifficultyEnemyDifficulty("DIFFICULTÉ DES ENNEMIS :", 3, 66, 75, 180, 2, 0, 4, 1, NULL, -1, -1);
CGameMenuItemSlider itemCustomDifficultyPlayerDamage("DÉGÂTS SUBIS :", 3, 66, 85, 180, 2, 0, 4, 1, NULL, -1, -1);
CGameMenuItemZCycle itemCustomDifficultyEnemySpeed("VITESSE DES ENNEMIS :", 3, 66, 95, 180, 0, 0, pzEnemySpeeds, ARRAY_SSIZE(pzEnemySpeeds), 0);
CGameMenuItemZBool itemCustomDifficultyEnemyShuffle("POSITIONS ALÉATOIRES DES ENNEMIS :", 3, 66, 105, 180, false, NULL, NULL, NULL);
CGameMenuItemZBool itemCustomDifficultyPitchfork("COMMENCER AVEC LA FOURCHE :", 3, 66, 115, 180, false, NULL, NULL, NULL);
CGameMenuItemZBool itemCustomDifficultyPermaDeath("MORT PERMANENTE :", 3, 66, 125, 180, false, NULL, NULL, NULL);
static const char *pzDamageMultipliers[] = { "50%", "60%", "70%", "80%", "90%", "100%", "110%","120%", "130%", "140%", "150%", "160%", "170%", "180%","190%", "200%", "210%", "220%", "230%", "240%", "250%" };
CGameMenuItemZCycle itemCustomDifficultyDamageMul("MULTIPLICATEUR GLOBAL DE DÉGÂTS :", 3, 66, 125, 180, 0, 0, pzDamageMultipliers, ARRAY_SSIZE(pzDamageMultipliers), 5);
CGameMenuItemChain itemCustomDifficultyBannedMonsters("CHOISIR LES MONSTRES", 3, 66, 137, 180, 1, &menuBannedMonsters, -1, NULL, 0);
CGameMenuItemChain itemCustomDifficultyBannedItems("CHOISIR LES OBJETS", 3, 66, 148, 180, 1, &menuBannedItems, -1, NULL, 0);
CGameMenuItemChain itemCustomDifficultyStart("LANCER LA PARTIE", 1, 0, 161, 320, 1, NULL, -1, SetCustomDifficultyAndStart, 0);

CGameMenuItemTitle itemBannedMonstersTitle("CHOISIR LES MONSTRES", 1, 160, 20, 2038);
CGameMenuItemZBool itemBannedMonstersBats("CHAUVES-SOURIS :", 3, 75, 40, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedMonstersRats("RATS :", 3, 75, 48, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedMonstersFish("POISSONS :", 3, 75, 56, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedMonstersHands("MAINS :", 3, 75, 64, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedMonstersGhosts("FANTÔMES :", 3, 75, 72, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedMonstersSpiders("ARAIGNÉES :", 3, 75, 80, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedMonstersTinyCaleb("PETITS CALEB :", 3, 75, 88, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedMonstersHellHounds("CHIENS DE L'ENFER :", 3, 75, 96, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedMonstersRatsAttack("PORTÉE D'ATTAQUE DES RATS :", 3, 75, 112, 161, false, NULL, "PLUS COURTE", "PAR DÉFAUT");
CGameMenuItemZBool itemBannedMonstersMotherSpiderHealth("SANTÉ DE L'ARAIGNÉE-MÈRE :", 3, 75, 120, 161, false, NULL, "MOITIÉ", "PAR DÉFAUT");
CGameMenuItemZBool itemBannedMonstersTchernobogHealth("SANTÉ DE TCHERNOBOG :", 3, 75, 128, 161, false, NULL, "COMPLÈTE", "PAR DÉFAUT");

CGameMenuItemTitle itemBannedItemsTitle("CHOISIR LES OBJETS", 1, 160, 20, 2038);
CGameMenuItemZBool itemBannedItemsFlare("PISTOLET À FUSÉES :", 3, 75, 32, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsShotgun("FUSIL À CANONS SCIÉS :", 3, 75, 40, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsTommyGun("THOMPSON :", 3, 75, 48, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsNapalm("LANCE-NAPALM :", 3, 75, 56, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsTNT("DYNAMITE :", 3, 75, 64, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsSpray("BOMBE AÉROSOL :", 3, 75, 72, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsTesla("CANON TESLA :", 3, 75, 80, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsLifeLeech("VOLEUR D'ÂMES :", 3, 75, 88, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsVoodoo("POUPÉE VAUDOU :", 3, 75, 96, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsProxy("TNT DE PROXIMITÉ :", 3, 75, 104, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsRemote("TNT TÉLÉCOMMANDÉE :", 3, 75, 112, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsMedKit("SAC DE MÉDECIN :", 3, 75, 120, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsLifeEssence("ESSENCE VITALE / TROUSSE :", 3, 75, 128, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsLifeSeed("GRAINE DE VIE :", 3, 75, 136, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsSuperArmor("SUPER ARMURE :", 3, 75, 144, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsCrystalBall("BOULE DE CRISTAL :", 3, 75, 152, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsJumpBoots("BOTTES DE SAUT :", 3, 75, 160, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsCloak("CAPE D'INVISIBILITÉ :", 3, 75, 168, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsDeathMask("MASQUE D'INVULNÉRABILITÉ :", 3, 75, 176, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsAkimbo("DEUX ARMES :", 3, 75, 184, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemBannedItemsReflect("TIRS RÉFLÉCHIS :", 3, 75, 192, 161, false, NULL, "RETIRER", "GARDER");

CGameMenuItemTitle itemMessagesTitle("MESSAGES", 1, 160, 20, 2038);
CGameMenuItemZBool boolMessages("MESSAGES :", 3, 66, 70, 180, 0, SetMessages, NULL, NULL);
CGameMenuItemSlider sliderMsgCount("NOMBRE DE MESSAGES :", 3, 66, 80, 180, gMessageCount, 1, 16, 1, NULL, -1, -1);
CGameMenuItemSlider sliderMsgTime("DURÉE DES MESSAGES :", 3, 66, 90, 180, gMessageTime, 1, 8, 1, NULL, -1, -1);
CGameMenuItemZBool boolMsgFont("GRANDE POLICE :", 3, 66, 100, 180, 0, 0, NULL, NULL);
CGameMenuItemZBool boolMsgIncoming("REÇUS :", 3, 66, 110, 180, 0, 0, NULL, NULL);
CGameMenuItemZBool boolMsgSelf("OBJETS RAMASSÉS :", 3, 66, 120, 180, 0, 0, NULL, NULL);
CGameMenuItemZBool boolMsgOther("OBJETS RAMASSÉS PAR AUTRUI :", 3, 66, 130, 180, 0, 0, NULL, NULL);
CGameMenuItemZBool boolMsgRespawn("RÉAPPARITION :", 3, 66, 140, 180, 0, 0, NULL, NULL);

CGameMenuItemTitle itemSaveTitle("Sauvegarder", 1, 160, 20, 2038);
CGameMenuItemZEditBitmap itemSaveGame0(NULL, 3, 20, 60, 320, strRestoreGameStrings[kLoadSaveSlot0], 16, 1, SaveGame, kLoadSaveSlot0);
CGameMenuItemZEditBitmap itemSaveGame1(NULL, 3, 20, 70, 320, strRestoreGameStrings[kLoadSaveSlot1], 16, 1, SaveGame, kLoadSaveSlot1);
CGameMenuItemZEditBitmap itemSaveGame2(NULL, 3, 20, 80, 320, strRestoreGameStrings[kLoadSaveSlot2], 16, 1, SaveGame, kLoadSaveSlot2);
CGameMenuItemZEditBitmap itemSaveGame3(NULL, 3, 20, 90, 320, strRestoreGameStrings[kLoadSaveSlot3], 16, 1, SaveGame, kLoadSaveSlot3);
CGameMenuItemZEditBitmap itemSaveGame4(NULL, 3, 20, 100, 320, strRestoreGameStrings[kLoadSaveSlot4], 16, 1, SaveGame, kLoadSaveSlot4);
CGameMenuItemZEditBitmap itemSaveGame5(NULL, 3, 20, 110, 320, strRestoreGameStrings[kLoadSaveSlot5], 16, 1, SaveGame, kLoadSaveSlot5);
CGameMenuItemZEditBitmap itemSaveGame6(NULL, 3, 20, 120, 320, strRestoreGameStrings[kLoadSaveSlot6], 16, 1, SaveGame, kLoadSaveSlot6);
CGameMenuItemZEditBitmap itemSaveGame7(NULL, 3, 20, 130, 320, strRestoreGameStrings[kLoadSaveSlot7], 16, 1, SaveGame, kLoadSaveSlot7);
CGameMenuItemZEditBitmap itemSaveGame8(NULL, 3, 20, 140, 320, strRestoreGameStrings[kLoadSaveSlot8], 16, 1, SaveGame, kLoadSaveSlot8);
CGameMenuItemZEditBitmap itemSaveGame9(NULL, 3, 20, 150, 320, strRestoreGameStrings[kLoadSaveSlot9], 16, 1, SaveGame, kLoadSaveSlot9);
CGameMenuItemZEditBitmap itemSaveGameQuick(NULL, 3, 20, 163, 320, strRestoreGameStrings[kLoadSaveSlotQuick], 16, 1, SaveGame, kLoadSaveSlotQuick);
CGameMenuItemZEditBitmap itemSaveGameAutosaveStart(NULL, 3, 20, 176, 320, strRestoreGameStrings[kLoadSaveSlotSpawn], 16, 1, SaveGame, kLoadSaveSlotSpawn);
CGameMenuItemZEditBitmap itemSaveGameAutosaveKey(NULL, 3, 20, 186, 320, strRestoreGameStrings[kLoadSaveSlotKey], 16, 1, SaveGame, kLoadSaveSlotKey);
CGameMenuItemBitmapLS itemSaveGamePic(NULL, 3, 0, 0, 2050);

CGameMenuItemTitle itemLoadTitle("Charger une partie", 1, 160, 20, 2038);
CGameMenuItemZEditBitmap itemLoadGame0(NULL, 3, 20, 60, 320, strRestoreGameStrings[kLoadSaveSlot0], 16, 1, LoadGame, kLoadSaveSlot0);
CGameMenuItemZEditBitmap itemLoadGame1(NULL, 3, 20, 70, 320, strRestoreGameStrings[kLoadSaveSlot1], 16, 1, LoadGame, kLoadSaveSlot1);
CGameMenuItemZEditBitmap itemLoadGame2(NULL, 3, 20, 80, 320, strRestoreGameStrings[kLoadSaveSlot2], 16, 1, LoadGame, kLoadSaveSlot2);
CGameMenuItemZEditBitmap itemLoadGame3(NULL, 3, 20, 90, 320, strRestoreGameStrings[kLoadSaveSlot3], 16, 1, LoadGame, kLoadSaveSlot3);
CGameMenuItemZEditBitmap itemLoadGame4(NULL, 3, 20, 100, 320, strRestoreGameStrings[kLoadSaveSlot4], 16, 1, LoadGame, kLoadSaveSlot4);
CGameMenuItemZEditBitmap itemLoadGame5(NULL, 3, 20, 110, 320, strRestoreGameStrings[kLoadSaveSlot5], 16, 1, LoadGame, kLoadSaveSlot5);
CGameMenuItemZEditBitmap itemLoadGame6(NULL, 3, 20, 120, 320, strRestoreGameStrings[kLoadSaveSlot6], 16, 1, LoadGame, kLoadSaveSlot6);
CGameMenuItemZEditBitmap itemLoadGame7(NULL, 3, 20, 130, 320, strRestoreGameStrings[kLoadSaveSlot7], 16, 1, LoadGame, kLoadSaveSlot7);
CGameMenuItemZEditBitmap itemLoadGame8(NULL, 3, 20, 140, 320, strRestoreGameStrings[kLoadSaveSlot8], 16, 1, LoadGame, kLoadSaveSlot8);
CGameMenuItemZEditBitmap itemLoadGame9(NULL, 3, 20, 150, 320, strRestoreGameStrings[kLoadSaveSlot9], 16, 1, LoadGame, kLoadSaveSlot9);
CGameMenuItemZEditBitmap itemLoadGameQuick(NULL, 3, 20, 163, 320, strRestoreGameStrings[kLoadSaveSlotQuick], 16, 1, LoadGame, kLoadSaveSlotQuick);
CGameMenuItemZEditBitmap itemLoadGameAutosaveStart(NULL, 3, 20, 176, 320, strRestoreGameStrings[kLoadSaveSlotSpawn], 16, 1, LoadGame, kLoadSaveSlotSpawn);
CGameMenuItemZEditBitmap itemLoadGameAutosaveKey(NULL, 3, 20, 186, 320, strRestoreGameStrings[kLoadSaveSlotKey], 16, 1, LoadGame, kLoadSaveSlotKey);
CGameMenuItemBitmapLS itemLoadGamePic(NULL, 3, 0, 0, 2518);

CGameMenu menuMultiUserMaps;
CGameMenu menuMultiUserItems;

char zUserItemName[BMAX_PATH] = "";
CGameMenuItemTitle itemNetStartUserItemTitle("CONFIGURATION DES OBJETS", 1, 160, 20, 2038);
CGameMenuFileSelect menuMultiUserItem("", 3, 0, 0, 0, "./", "*.itm", zUserItemName, NetLoadItemsConfig);

CGameMenuItemTitle itemNetStartUserMapTitle("CARTE PERSONNALISÉE", 1, 160, 20, 2038);
CGameMenuFileSelect menuMultiUserMap("", 3, 0, 0, 0, "./", "*.map", zUserMapName, NetLoadTestMap);

void SetNetGameMode(CGameMenuItemZCycle *pItem);
void SetNetShowWeapon(CGameMenuItemZCycle *pItem);
void SetNetMonsterMenu(CGameMenuItemZCycle *pItem);

CGameMenuItemTitle itemNetStartTitle("MULTIJOUEUR", 1, 160, 20, 2038);
CGameMenuItemChain itemNetStart1("PARTIE :", 3, 66, 35, 180, 0, &menuNetworkGameMode, -1, NULL, 0);
CGameMenuItemZCycle itemNetStart2("ÉPISODE :", 3, 66, 45, 180, 0, SetupNetLevels, NULL, 0, 0);
CGameMenuItemZCycle itemNetStart3("NIVEAU :", 3, 66, 55, 180, 0, NetClearUserMap, NULL, 0, 0);
CGameMenuItemZCycle itemNetStart4("DIFFICULTÉ :", 3, 66, 65, 180, 0, SetNetMonsterMenu, zDiffStrings, ARRAY_SSIZE(zDiffStrings), 0);
CGameMenuItemChain itemNetStart5("RÉGLAGES DES MONSTRES :", 3, 66, 75, 180, 0, &menuNetworkGameMonsters, -1, NULL, 0);
CGameMenuItemZCycle itemNetStart6("ARMES :", 3, 66, 85, 180, 0, 0, zWeaponStrings, 4, 0);
CGameMenuItemZCycle itemNetStart7("OBJETS :", 3, 66, 95, 180, 0, 0, zItemStrings, 3, 0);
CGameMenuItemZBool itemNetStartBoolChaseView("VUE À LA TROISIÈME PERSONNE :", 3, 66, 105, 180, false, NULL, NULL, NULL);
CGameMenuItemZBool itemNetStartBoolHolstering("RANGEMENT DES ARMES :", 3, 66, 113, 180, false, NULL, NULL, NULL);
CGameMenuItemZBool itemNetStartBoolSecondWind("SECONDE CHANCE :", 3, 66, 121, 180, true, 0, NULL, NULL);
CGameMenuItemZBool itemNetStartBoolSpectatorMode("MODE SPECTATEUR :", 3, 66, 129, 180, false, 0, NULL, NULL);
CGameMenuItemZBool itemNetStartBoolLagCompensation("COMPENSATION DE LATENCE :", 3, 66, 137, 180, true, 0, NULL, NULL);
CGameMenuItemChain itemNetStart8("CHOISIR LES OBJETS", 3, 0, 146, 256, 1, &menuBannedItems, -1, NULL, 0);
CGameMenuItemChain itemNetStart8Load("CHARGER LES OBJETS", 3, 0, 146, 384, 1, &menuMultiUserItems, 0, NULL, 0);
CGameMenuItemChain itemNetStart9("RÉGLER LES MODIFICATEURS", 3, 0, 155, 320, 1, &menuNetworkGameMutators, -1, NULL, 0);
CGameMenuItemChain itemNetStart10("CARTE PERSONNALISÉE", 3, 0, 164, 320, 1, &menuMultiUserMaps, 0, NULL, 0);
CGameMenuItemChain itemNetStart11(zNetStartGame, 1, 0, 175, 320, 1, 0, -1, StartNetGame, 0);

CGameMenuItemTitle itemNetGameTitle("RÉGLAGES DE LA PARTIE", 1, 160, 20, 2038);
CGameMenuItemZCycle itemNetGameMode("PARTIE :", 3, 66, 35, 180, 0, SetNetGameMode, zNetGameTypes, ARRAY_SSIZE(zNetGameTypes), 0);
CGameMenuItemSlider itemNetGameSliderScoreLimit("LIMITE DE SCORE :", 3, 66, 44, 180, 0, 0, 255, 1, NULL, -1, -1, kMenuSliderValue);
CGameMenuItemSlider itemNetGameSliderLivesLimit("VIES :", 3, 66, 44, 180, 0, 0, 255, 1, NULL, -1, -1, kMenuSliderValue);
CGameMenuItemSlider itemNetGameSliderTimeLimit("LIMITE DE TEMPS :", 3, 66, 54, 180, 0, 0, 60, 1, NULL, -1, -1, kMenuSliderValue);
CGameMenuItemZBool itemNetGameBoolExit("SORTIE DU NIVEAU :", 3, 66, 65, 180, true, NULL, NULL, NULL);
CGameMenuItemZBool itemNetGameBoolTeleFrag("TÉLÉFRAGS :", 3, 66, 73, 180, true, NULL, NULL, NULL);
CGameMenuItemZBool itemNetGameBoolSkillOverride("HANDICAP DU JOUEUR :", 3, 66, 81, 180, true, NULL, "AUTORISÉ", "DÉSACTIVÉ");
CGameMenuItemZBool itemNetGameBoolModelOverride("MODÈLE DU JOUEUR :", 3, 66, 89, 180, true, NULL, "SECTAIRES / CALEB", "CALEB UNIQUEMENT");
CGameMenuItemZBool itemNetGameBoolPlayerColors("COULEURS DES JOUEURS :", 3, 66, 97, 180, true, 0, "ÉTENDUES", "ORIGINALES");
CGameMenuItemZBool itemNetGameBoolFriendlyFire("TIRS FRATRICIDES :", 3, 66, 105, 180, true, 0, NULL, NULL);
CGameMenuItemZCycle itemNetGameCycleKey("RÈGLES DES CLÉS :", 3, 66, 113, 180, 0, 0, zKeyStrings, ARRAY_SSIZE(zKeyStrings), 0);
CGameMenuItemZCycle itemNetGameCycleItemWeapon("RÈGLES DES OBJETS / ARMES :", 3, 66, 121, 180, 0, SetNetGameMode, zKeepItemWeaponStrings, ARRAY_SSIZE(zKeepItemWeaponStrings), 0);
CGameMenuItemZBool itemNetGameBoolTeamColors("COULEURS DES ÉQUIPES :", 3, 66, 97, 180, true, 0, NULL, NULL);
CGameMenuItemZBool itemNetGameBoolAutoTeams("ÉQUIPES AUTOMATIQUES :", 3, 66, 113, 180, true, 0, NULL, NULL);
CGameMenuItemZBool itemNetGameBoolTeamFlags("DRAPEAUX DES ÉQUIPES :", 3, 66, 121, 180, true, 0, NULL, NULL);
CGameMenuItemZBool itemNetGameBoolJuggernaut("MODE JUGGERNAUT :", 3, 66, 121, 180, false, 0, NULL, NULL);
CGameMenuItemZCycle itemNetGameCycleSpawnLocation("ZONE DE RÉAPPARITION :", 3, 66, 129, 180, 0, 0, zRespawnStrings, ARRAY_SSIZE(zRespawnStrings), 0);
CGameMenuItemZCycle itemNetGameCycleShowWeaponsOverride("ARMES DES ENNEMIS :", 3, 66, 137, 180, 0, SetNetShowWeapon, zShowWeapon, ARRAY_SSIZE(zShowWeapon), 0);
CGameMenuItemZCycle itemNetGameCycleShowWeaponsOverrideTeams("ARMES DES ENNEMIS :", 3, 66, 137, 180, 0, SetNetShowWeapon, zShowWeaponTeams, ARRAY_SSIZE(zShowWeaponTeams), 0);
CGameMenuItemZCycle itemNetGameCycleSpawnProtection("PROTECTION À LA RÉAPPARITION :", 3, 66, 145, 180, 0, 0, zSpawnProtectStrings, ARRAY_SSIZE(zSpawnProtectStrings), 0);
CGameMenuItemZCycle itemNetGameCycleSpawnWeapon("ARME AU DÉPART :", 3, 66, 153, 180, 0, SetNetGameMode, zSpawnWeaponStrings, ARRAY_SSIZE(zSpawnWeaponStrings), 0);
CGameMenuItemZCycle itemNetGameCycleMirrorModeOverride("MODE MIROIR :", 3, 66, 161, 180, 0, NULL, pzMirrorModeStrings, ARRAY_SSIZE(pzMirrorModeStrings), 0);

CGameMenuItemTitle itemNetMonsterTitle("MONSTRES", 1, 160, 20, 2038);
CGameMenuItemZCycle itemNetMonsterSettings("MONSTRES :", 3, 66, 40, 180, 0, SetNetMonsterMenu, zMonsterStrings, ARRAY_SSIZE(zMonsterStrings), 0);
CGameMenuItemSlider itemNetMonsterQuantity("NOMBRE DE MONSTRES :", 3, 66, 50, 180, 2, 0, 4, 1, NULL, -1, -1);
CGameMenuItemSlider itemNetMonsterHealth("SANTÉ DES MONSTRES :", 3, 66, 60, 180, 2, 0, 4, 1, NULL, -1, -1);
CGameMenuItemZCycle itemNetMonsterSpeed("VITESSE DES MONSTRES :", 3, 66, 70, 180, 0, 0, pzEnemySpeeds, ARRAY_SSIZE(pzEnemySpeeds), 0);
CGameMenuItemZBool itemNetMonsterBats("CHAUVES-SOURIS :", 3, 75, 90, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemNetMonsterRats("RATS :", 3, 75, 98, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemNetMonsterFish("POISSONS :", 3, 75, 106, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemNetMonsterHands("MAINS :", 3, 75, 114, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemNetMonsterGhosts("FANTÔMES :", 3, 75, 122, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemNetMonsterSpiders("ARAIGNÉES :", 3, 75, 130, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemNetMonsterTinyCaleb("PETITS CALEB :", 3, 75, 138, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemNetMonsterHellHounds("CHIENS DE L'ENFER :", 3, 75, 146, 161, false, NULL, "RETIRER", "GARDER");
CGameMenuItemZBool itemNetMonsterRatsAttack("PORTÉE D'ATTAQUE DES RATS :", 3, 75, 162, 161, false, NULL, "PLUS COURTE", "PAR DÉFAUT");
CGameMenuItemZBool itemNetMonsterMotherSpiderHealth("SANTÉ DE L'ARAIGNÉE-MÈRE :", 3, 75, 170, 161, false, NULL, "MOITIÉ", "PAR DÉFAUT");
CGameMenuItemZBool itemNetMonsterTchernobogHealth("SANTÉ DE TCHERNOBOG :", 3, 75, 178, 161, false, NULL, "COMPLÈTE", "PAR DÉFAUT");

///////////////
CGameMenuItemZBool itemNetMutatorBoolQuadDamagePowerup("REMPLACER DEUX ARMES PAR DÉGÂTS ×4 :", 3, 66, 32, 180, false, NULL, NULL, NULL);
CGameMenuItemZBool itemNetMutatorBoolBeastVision("REMPLACER LA VISION BESTIALE :", 3, 66, 32, 180, false, NULL, "RAYONS X", "D'ORIGINE");
CGameMenuItemZCycle itemNetMutatorDamageInvul("DURÉE DE L'INVULNÉRABILITÉ :", 3, 66, 42, 180, 0, NULL, pzDamageInvulBehaviorStrings, ARRAY_SSIZE(pzDamageInvulBehaviorStrings), 0);
CGameMenuItemZCycle itemNetMutatorProjectileBehavior("COMPORTEMENT DES PROJECTILES :", 3, 66, 52, 180, 0, NULL, pzProjectileBehaviorStrings, ARRAY_SSIZE(pzProjectileBehaviorStrings), 0);
CGameMenuItemZBool itemNetMutatorNapalmFalloff("GRAVITÉ DU NAPALM :", 3, 66, 62, 180, false, NULL, NULL, NULL);
CGameMenuItemZCycle itemNetMutatorEnemyBehavior("COMPORTEMENT DES ENNEMIS :", 3, 66, 72, 180, 0, NULL, pzEnemyBehaviorStrings, ARRAY_SSIZE(pzEnemyBehaviorStrings), 0);
CGameMenuItemZBool itemNetMutatorBoolEnemyRandomTNT("TNT ALÉATOIRE DES SECTAIRES :", 3, 66, 82, 180, false, NULL, NULL, NULL);
CGameMenuItemZCycle itemNetMutatorWeaponsVer("COMPORTEMENT DES ARMES :", 3, 66, 92, 180, 0, NULL, pzWeaponsVersionStrings, ARRAY_SSIZE(pzWeaponsVersionStrings), 0);
CGameMenuItemZBool itemNetMutatorBoolWeaponImpulseLimit("LIMITE DE L'IMPULSION DES ARMES :", 3, 66, 112, 180, false, NULL, "LIMITÉE", "D'ORIGINE");
CGameMenuItemZCycle itemNetMutatorAmmoScale("QUANTITÉ DE MUNITIONS RAMASSÉES :", 3, 66, 102, 180, 0, NULL, pzAmmoScaleStrings, ARRAY_SSIZE(pzAmmoScaleStrings), 0);
CGameMenuItemZBool itemNetMutatorSectorBehavior("COMPORTEMENT DES SECTEURS :", 3, 66, 112, 180, false, NULL, "NOTBLOOD", "D'ORIGINE");
CGameMenuItemZCycle itemNetMutatorEnemyHitscanProjectiles("PROJECTILES DES ENNEMIS À VISÉE INSTANTANÉE :", 3, 66, 122, 180, 0, NULL, pzHitscanProjectilesStrings, ARRAY_SSIZE(pzHitscanProjectilesStrings), 0);
CGameMenuItemZCycle itemNetMutatorPlayerHitscanProjectiles("PROJECTILES DU JOUEUR À VISÉE INSTANTANÉE :", 3, 66, 122, 180, 0, NULL, pzHitscanProjectilesStrings, ARRAY_SSIZE(pzHitscanProjectilesStrings), 0);
CGameMenuItemZCycle itemNetMutatorGoreBehavior("EFFETS SANGLANTS :", 3, 66, 132, 180, 0, NULL, pzGoreBehaviorStrings, ARRAY_SSIZE(pzGoreBehaviorStrings), 0);
CGameMenuItemZCycle itemNetMutatorGoreCollision("COLLISIONS DES MORCEAUX :", 3, 66, 132, 180, 0, NULL, pzGoreCollisionStrings, ARRAY_SSIZE(pzGoreCollisionStrings), 0);
CGameMenuItemZCycle itemNetMutatorPlayerSpeed("VITESSE DU JOUEUR :", 3, 66, 142, 180, 0, NULL, pzPlayerSpeeds, ARRAY_SSIZE(pzPlayerSpeeds), 0);
CGameMenuItemZCycle itemNetMutatorPlayerWater("RÉSERVE D'OXYGÈNE DU JOUEUR :", 3, 66, 142, 180, 0, NULL, pzPlayerWater, ARRAY_SSIZE(pzPlayerWater), 0);
CGameMenuItemZCycle itemNetMutatorRandomizerMode("MODE ALÉATOIRE :", 3, 66, 152, 180, 0, NULL, pzRandomizerModeStrings, ARRAY_SSIZE(pzRandomizerModeStrings), 0);
CGameMenuItemZEdit itemNetMutatorRandomizerSeed("GERME ALÉATOIRE :", 3, 66, 162, 180, szRandomizerSeedMenu, sizeof(szRandomizerSeedMenu), 0, SetRandomizerSeed, 0);
///////////////////

CGameMenuItemText itemLoadingText("CHARGEMENT...", 1, 160, 100, 1);

CGameMenuItemTitle itemQuitTitle("QUITTER", 1, 160, 20, 2038);
CGameMenuItemText itemQuitText1("Voulez-vous vraiment quitter ?", 0, 160, 100, 1);
CGameMenuItemYesNoQuit itemQuitYesNo("[O/N]", 0, 20, 110, 280, 1, 0);

CGameMenuItemTitle itemRestartTitle("RECOMMENCER LA PARTIE", 1, 160, 20, 2038);
CGameMenuItemText itemRestartText1("Voulez-vous vraiment recommencer la partie ?", 0, 160, 100, 1);
CGameMenuItemYesNoQuit itemRestartYesNo("[O/N]", 0, 20, 110, 280, 1, 1);

CGameMenuItemPicCycle itemCreditsPicCycle(0, 0, NULL, NULL, 0, 0);
CGameMenuItemPicCycle itemOrderPicCycle(0, 0, NULL, NULL, 0, 0);

enum resflags_t {
    RES_FS = 0x1,
    RES_WIN = 0x2,
};

#define MAXRESOLUTIONSTRINGLENGTH 19

struct resolution_t {
    int32_t xdim, ydim;
    int32_t flags;
    int32_t bppmax;
    char name[MAXRESOLUTIONSTRINGLENGTH];
};

resolution_t gResolution[MAXVALIDMODES];
int gResolutionNum;
const char *gResolutionName[MAXVALIDMODES];

CGameMenu menuOptions;
CGameMenu menuOptionsGame;
CGameMenu menuOptionsGameMutators;
CGameMenu menuOptionsDisplay;
CGameMenu menuOptionsDisplayView;
CGameMenu menuOptionsDisplayColor;
CGameMenu menuOptionsDisplayMode;
CGameMenu menuOptionsDisplayPowerup;
#ifdef USE_OPENGL
CGameMenu menuOptionsDisplayPolymost;
#endif
CGameMenu menuOptionsSound;
CGameMenu menuOptionsPlayer;
CGameMenu menuOptionsControl;

void SetupOptionsSound(CGameMenuItemChain *pItem);
void SetupPollJoystick(CGameMenuItemChain *pItem);

CGameMenuItemTitle itemOptionsTitle("OPTIONS", 1, 160, 20, 2038);
CGameMenuItemChain itemOptionsChainGame("RÉGLAGES DU JEU", 1, 0, 50, 320, 1, &menuOptionsGame, -1, NULL, 0);
CGameMenuItemChain itemOptionsChainDisplay("RÉGLAGES DE L'AFFICHAGE", 1, 0, 70, 320, 1, &menuOptionsDisplay, -1, NULL, 0);
CGameMenuItemChain itemOptionsChainSound("RÉGLAGES DU SON", 1, 0, 90, 320, 1, &menuOptionsSound, -1, SetupOptionsSound, 0);
CGameMenuItemChain itemOptionsChainPlayer("RÉGLAGES DU JOUEUR", 1, 0, 110, 320, 1, &menuOptionsPlayer, -1, NULL, 0);
CGameMenuItemChain itemOptionsChainControl("RÉGLAGES DES COMMANDES", 1, 0, 130, 320, 1, &menuOptionsControl, -1, SetupPollJoystick, 0);
CGameMenuItemChain itemOptionsChainMutators("MODIFICATEURS", 1, 0, 150, 320, 1, &menuOptionsGameMutators, -1, NULL, 0);

const char *pzAutoAimStrings[] = {
    "JAMAIS",
    "TOUJOURS",
    "VISÉE INSTANTANÉE UNIQUEMENT",
    "RATS / ANGUILLES UNIQUEMENT",
    "FOURCHE UNIQUEMENT"
};

const char *pzWeaponSwitchStrings[] = {
    "JAMAIS",
    "SELON LA PUISSANCE",
    "SI NOUVELLE",
    "SI LA FOURCHE EST EN MAIN"
};

const char *pzAutosaveModeStrings[] = {
    "DÉSACTIVÉ",
    "NOUVEAU NIVEAU",
    "CLÉS + NOUVEAU NIVEAU",
};

const char *pzVanillaModeStrings[] = {
    "DÉSACTIVÉ",
    "ACTIVÉ",
    "SOURIS DOS + ACTIVÉ",
};

const char *pzCrosshairStrings[] = {
    "DÉSACTIVÉ",
    "ACTIVÉ",
    "ACTIVÉ (VISÉE AUTO)"
};

const char *pzStatsPowerupRatioStrings[] = {
    "DÉSACTIVÉ",
    "ACTIVÉ",
    "ON (4:3)",
    "ON (16:10)",
    "ON (16:9)",
    "ON (21:9)",
};

const char *pzWeaponSelectStrings[] = {
    "DÉSACTIVÉ",
    "BAS",
    "HAUT"
};

const char *pzHudRatioStrings[] = {
    "NATIF",
    "4:3",
    "16:10",
    "16:9",
    "21:9",
};

const char *pzPowerupOxygenMeter[] = {
    "DÉSACTIVÉ",
    "BONUS",
    "JAUGE À L'ÉCRAN",
};

const char *pzWeaponHBobbingStrings[] = {
    "DÉSACTIVÉ",
    "D'ORIGINE",
    "V1.0X",
};

const char *pzWeaponInterpolateStrings[] = {
    "DÉSACTIVÉ",
    "BALANCEMENT UNIQUEMENT",
    "TOUTES LES ANIMATIONS"
};

const char *pzSecretStyleStrings[] = {
    "D'ORIGINE",
    "NOTBLOOD",
    "GZDoom"
};

void SetAutoAim(CGameMenuItemZCycle *pItem);
void SetAutoAimRange(CGameMenuItemSlider *pItem);
void SetAutoRun(CGameMenuItemZBool *pItem);
void SetLevelStats(CGameMenuItemZCycle *pItem);
void SetLevelStatsOnAutomap(CGameMenuItemZBool *pItem);
void SetPowerupDuration(CGameMenuItemZBool *pItem);
void SetPowerupPosition(CGameMenuItemZCycle *pItem);
void SetPowerupStyle(CGameMenuItemZBool *pItem);
void SetSecretStyle(CGameMenuItemZCycle *pItem);
void SetShowMapTitle(CGameMenuItemZBool *pItem);
void SetWeaponSwitch(CGameMenuItemZCycle *pItem);
void SetWeaponFastSwitch(CGameMenuItemZBool *pItem);
void SetAutosaveMode(CGameMenuItemZCycle *pItem);
void SetLockSaving(CGameMenuItemZBool *pItem);
void SetRestoreLastSave(CGameMenuItemZBool *pItem);
void SetVanillaMode(CGameMenuItemZCycle *pItem);

///////////////
CGameMenuItemZBool itemMutatorBoolQuadDamagePowerup("REMPLACER DEUX ARMES PAR DÉGÂTS ×4 :", 3, 66, 32, 180, false, SetQuadDamagePowerup, NULL, NULL);
CGameMenuItemZCycle itemMutatorCycleBeastVisionReplacement("REMPLACER LA VISION BESTIALE :", 3, 66, 32, 180, 0, SetBeastVisionReplacement, pzBeastVisionReplacementStrings, ARRAY_SSIZE(pzBeastVisionReplacementStrings), 0);
CGameMenuItemZCycle itemMutatorDamageInvul("DURÉE DE L'INVULNÉRABILITÉ :", 3, 66, 42, 180, 0, SetDamageInvul, pzDamageInvulBehaviorStrings, ARRAY_SSIZE(pzDamageInvulBehaviorStrings), 0);
CGameMenuItemZCycle itemMutatorProjectileBehavior("COMPORTEMENT DES PROJECTILES :", 3, 66, 52, 180, 0, SetProjectileBehavior, pzProjectileBehaviorStrings, ARRAY_SSIZE(pzProjectileBehaviorStrings), 0);
CGameMenuItemZBool itemMutatorNapalmFalloff("GRAVITÉ DU NAPALM :", 3, 66, 62, 180, false, SetNapalmFalloff, NULL, NULL);
CGameMenuItemZCycle itemMutatorEnemyBehavior("COMPORTEMENT DES ENNEMIS :", 3, 66, 72, 180, 0, SetEnemyBehavior, pzEnemyBehaviorStrings, ARRAY_SSIZE(pzEnemyBehaviorStrings), 0);
CGameMenuItemZBool itemMutatorBoolEnemyRandomTNT("TNT ALÉATOIRE DES SECTAIRES :", 3, 66, 82, 180, false, SetEnemyRandomTNT, NULL, NULL);
CGameMenuItemZCycle itemMutatorWeaponsVer("COMPORTEMENT DES ARMES :", 3, 66, 92, 180, 0, SetWeaponsVer, pzWeaponsVersionStrings, ARRAY_SSIZE(pzWeaponsVersionStrings), 0);
CGameMenuItemZBool itemMutatorBoolImpulseLimit("LIMITE DE L'IMPULSION DES ARMES :", 3, 66, 112, 180, false, SetWeaponImpulseLimit, "LIMITÉE", "D'ORIGINE");
CGameMenuItemZCycle itemMutatorAmmoScale("QUANTITÉ DE MUNITIONS RAMASSÉES :", 3, 66, 102, 180, 0, SetAmmoScale, pzAmmoScaleStrings, ARRAY_SSIZE(pzAmmoScaleStrings), 0);
CGameMenuItemZBool itemMutatorSectorBehavior("COMPORTEMENT DES SECTEURS :", 3, 66, 112, 180, false, SetSectorBehavior, "NOTBLOOD", "D'ORIGINE");
CGameMenuItemZCycle itemMutatorEnemyHitscanProjectiles("PROJECTILES DES ENNEMIS À VISÉE INSTANTANÉE :", 3, 66, 122, 180, 0, SetEnemyHitscanProjectiles, pzHitscanProjectilesStrings, ARRAY_SSIZE(pzHitscanProjectilesStrings), 0);
CGameMenuItemZCycle itemMutatorPlayerHitscanProjectiles("PROJECTILES DU JOUEUR À VISÉE INSTANTANÉE :", 3, 66, 122, 180, 0, SetPlayerHitscanProjectiles, pzHitscanProjectilesStrings, ARRAY_SSIZE(pzHitscanProjectilesStrings), 0);
CGameMenuItemZCycle itemMutatorGoreBehavior("EFFETS SANGLANTS :", 3, 66, 132, 180, 0, SetGoreBehavior, pzGoreBehaviorStrings, ARRAY_SSIZE(pzGoreBehaviorStrings), 0);
CGameMenuItemZCycle itemMutatorGoreCollision("COLLISIONS DES MORCEAUX :", 3, 66, 132, 180, 0, SetGoreCollision, pzGoreCollisionStrings, ARRAY_SSIZE(pzGoreCollisionStrings), 0);
CGameMenuItemZCycle itemMutatorPlayerSpeed("VITESSE DU JOUEUR :", 3, 66, 142, 180, 0, SetPlayerSpeed, pzPlayerSpeeds, ARRAY_SSIZE(pzPlayerSpeeds), 0);
CGameMenuItemZCycle itemMutatorPlayerWater("RÉSERVE D'OXYGÈNE DU JOUEUR :", 3, 66, 142, 180, 0, SetPlayerWater, pzPlayerWater, ARRAY_SSIZE(pzPlayerWater), 0);
CGameMenuItemZCycle itemMutatorRandomizerMode("MODE ALÉATOIRE :", 3, 66, 152, 180, 0, SetRandomizerMode, pzRandomizerModeStrings, ARRAY_SSIZE(pzRandomizerModeStrings), 0);
CGameMenuItemZEdit itemMutatorRandomizerSeed("GERME ALÉATOIRE :", 3, 66, 162, 180, szRandomizerSeedMenu, sizeof(szRandomizerSeedMenu), 0, SetRandomizerSeed, 0);
///////////////////

CGameMenuItemTitle itemOptionsGameTitle("RÉGLAGES DU JEU", 1, 160, 20, 2038);
CGameMenuItemZCycle itemOptionsGameCycleAutoAim("VISÉE AUTOMATIQUE :", 3, 66, 60, 180, 0, SetAutoAim, pzAutoAimStrings, ARRAY_SSIZE(pzAutoAimStrings), 0);
CGameMenuItemSlider itemOptionsGameSliderAutoAimRange("PORTÉE DE LA VISÉE AUTO :", 3, 66, 70, 180, &gAutoAimRange, 0, 9, 1, SetAutoAimRange, -1, -1, kMenuSliderPercent, 1, 2);
CGameMenuItemZBool itemOptionsGameBoolAutoRun("COURSE AUTOMATIQUE :", 3, 66, 80, 180, 0, SetAutoRun, NULL, NULL);
CGameMenuItemZCycle itemOptionsGameWeaponSwitch("ÉQUIPER LES ARMES RAMASSÉES :", 3, 66, 90, 180, 0, SetWeaponSwitch, pzWeaponSwitchStrings, ARRAY_SSIZE(pzWeaponSwitchStrings), 0);
CGameMenuItemZBool itemOptionsGameWeaponFastSwitch("CHANGEMENT RAPIDE D'ARME :", 3, 66, 100, 180, 0, SetWeaponFastSwitch, NULL, NULL);
CGameMenuItemZCycle itemOptionsGameAutosaveMode("DÉCLENCHEMENT DES SAUVEGARDES AUTO :", 3, 66, 120, 180, 0, SetAutosaveMode, pzAutosaveModeStrings, ARRAY_SSIZE(pzAutosaveModeStrings), 0);
CGameMenuItemZBool itemOptionsGameLockSaving("BLOQUER LES SAUVEGARDES MANUELLES :", 3, 66, 130, 180, 0, SetLockSaving, "SAUVEGARDES AUTO UNIQUEMENT", "JAMAIS");
CGameMenuItemZBool itemOptionsGameRestoreLastSave("PROPOSER LA DERNIÈRE SAUVEGARDE À LA MORT :", 3, 66, 140, 180, 0, SetRestoreLastSave, NULL, NULL);
CGameMenuItemZCycle itemOptionsGameBoolVanillaMode("MODE ORIGINAL :", 3, 66, 150, 180, 0, SetVanillaMode, pzVanillaModeStrings, ARRAY_SSIZE(pzVanillaModeStrings), 0);

CGameMenuItemTitle itemOptionsDisplayTitle("RÉGLAGES DE L'AFFICHAGE", 1, 160, 20, 2038);
CGameMenuItemChain itemOptionsDisplayColor("CORRECTION DES COULEURS", 3, 66, 40, 180, 0, &menuOptionsDisplayColor, -1, NULL, 0);
CGameMenuItemChain itemOptionsDisplayMode("MODE VIDÉO", 3, 66, 50, 180, 0, &menuOptionsDisplayMode, -1, SetupVideoModeMenu, 0);
CGameMenuItemChain itemOptionsDisplayView("RÉGLAGES DE LA VUE", 3, 66, 60, 180, 0, &menuOptionsDisplayView, -1, NULL, 0);
CGameMenuItemSlider itemOptionsDisplaySliderDetail("DÉTAIL :", 3, 66, 80, 180, &gDetail, 0, 4, 1, SetDetail, -1, -1);
CGameMenuItemZBool itemOptionsDisplayBoolVoxels("VOXELS :", 3, 66, 90, 180, 0, SetVoxels, NULL, NULL);
CGameMenuItemZCycle itemOptionsDisplayCrosshair("VISEUR :", 3, 66, 100, 180, 0, SetCrosshair, pzCrosshairStrings, ARRAY_SSIZE(pzCrosshairStrings), 0);
CGameMenuItemZCycle itemOptionsDisplayLevelStats("STATS DU NIVEAU :", 3, 66, 110, 180, 0, SetLevelStats, pzStatsPowerupRatioStrings, ARRAY_SSIZE(pzStatsPowerupRatioStrings), 0);
CGameMenuItemZBool itemOptionsDisplayLevelStatsOnAutomap("STATS UNIQUEMENT SUR LA CARTE :", 3, 66, 120, 180, gLevelStatsOnlyOnMap, SetLevelStatsOnAutomap, NULL, NULL);
CGameMenuItemChain itemOptionsDisplayPowerup("AFFICHAGE DES BONUS", 3, 66, 130, 180, 0, &menuOptionsDisplayPowerup, -1, SetupVideoModeMenu, 0);
CGameMenuItemZBool itemOptionsDisplayBoolShowMapTitle("TITRE DE LA CARTE :", 3, 66, 140, 180, gShowMapTitle, SetShowMapTitle, NULL, NULL);
CGameMenuItemZBool itemOptionsDisplayBoolMessages("MESSAGES :", 3, 66, 150, 180, gMessageState, SetMessages, NULL, NULL);
CGameMenuItemZBool itemOptionsDisplayBoolWidescreen("ÉCRAN LARGE :", 3, 66, 160, 180, r_usenewaspect, SetWidescreen, NULL, NULL);
CGameMenuItemZCycle itemOptionsDisplayWeaponSelect("AFFICHER LE SÉLECTEUR D'ARMES :", 3, 66, 170, 180, 0, SetWeaponSelectMode, pzWeaponSelectStrings, ARRAY_SSIZE(pzWeaponSelectStrings), 0);
CGameMenuItemSlider itemOptionsDisplayFOV("CHAMP DE VISION :", 3, 66, 180, 180, &gFov, 75, 140, 1, SetFOV, -1, -1, kMenuSliderValue);

CGameMenuItemTitle itemOptionsPowerupTitle("AFFICHAGE DES BONUS", 1, 160, 20, 2038);
CGameMenuItemZBool itemOptionsDisplayPowerupDuration("AFFICHER LA DURÉE DES BONUS :", 1, 18, 50, 280, 0, SetPowerupDuration, NULL, NULL);
CGameMenuItemZCycle itemOptionsDisplayPowerupPosition("POSITION DES BONUS :", 1, 18, 70, 280, 0, SetPowerupPosition, pzHudRatioStrings, ARRAY_SSIZE(pzHudRatioStrings), 0);
CGameMenuItemZBool itemOptionsDisplayBoolPowerupStyle("STYLE DES BONUS :", 1, 18, 90, 280, gPowerupStyle, SetPowerupStyle, "NOTBLOOD", "NBLOOD");
CGameMenuItemZBool itemOptionsDisplayBoolShowDivingSuit("AFFICHER L'USAGE DE LA COMBINAISON :", 1, 18, 110, 280, gPowerupShowDivingSuit, SetDivingSuit, NULL, NULL);
CGameMenuItemZCycle itemOptionsDisplayCycleShowOxygen("AFFICHER L'OXYGÈNE RESTANT :", 1, 18, 130, 280, 0, SetOxygenSupply, pzPowerupOxygenMeter, ARRAY_SSIZE(pzPowerupOxygenMeter), 0);

const char *pzRendererStrings[] = {
    "CLASSIQUE",
    "POLYMOST"
};

const int nRendererValues[] = {
    REND_CLASSIC,
    REND_POLYMOST
};

const char *pzVSyncStrings[] = {
    "ADAPTATIF",
    "DÉSACTIVÉ",
    "ACTIVÉ",
#if defined USE_OPENGL && defined _WIN32 && defined RENDERTYPESDL
    "KMT"
#endif
};

const int nVSyncValues[] = {
    -1,
    0,
    1,
#if defined USE_OPENGL && defined _WIN32 && defined RENDERTYPESDL
    2
#endif
};

const char *pzInvertPaletteStrings[] = {
    "DÉSACTIVÉ",
    "ACTIVÉ",
    "INVERSER DEUX FOIS",
};


void PreDrawVideoModeMenu(CGameMenuItem *);

CGameMenuItemTitle itemOptionsDisplayModeTitle("MODE VIDÉO", 1, 160, 20, 2038);
CGameMenuItemZCycle itemOptionsDisplayModeResolution("RÉSOLUTION :", 3, 66, 60, 180, 0, NULL, NULL, 0, 0, true);
CGameMenuItemZCycle itemOptionsDisplayModeRenderer("MOTEUR DE RENDU :", 3, 66, 70, 180, 0, NULL, pzRendererStrings, 2, 0);
#ifdef USE_OPENGL
CGameMenuItemChain itemOptionsDisplayModePolymost("RÉGLAGES POLYMOST", 3, 66, 80, 180, 0, &menuOptionsDisplayPolymost, -1, SetupVideoPolymostMenu, 0);
#endif
CGameMenuItemZBool itemOptionsDisplayModeFullscreen("PLEIN ÉCRAN :", 3, 66, 90, 180, 0, NULL, NULL, NULL);
CGameMenuItemZCycle itemOptionsDisplayModeVSync("SYNCHRONISATION VERTICALE :", 3, 66, 100, 180, 0, NULL, pzVSyncStrings, ARRAY_SSIZE(pzVSyncStrings), 0);
CGameMenuItemSlider itemOptionsDisplayModeFrameLimit("LIMITE D'IMAGES PAR SECONDE :", 3, 66, 110, 180, 0, 30, 500, 1, NULL, -1, -1, kMenuSliderValue);
CGameMenuItemChain itemOptionsDisplayModeApply("APPLIQUER", 3, 66, 125, 180, 0, NULL, 0, SetVideoMode, 0);

void PreDrawDisplayColor(CGameMenuItem *);

CGameMenuItemTitle itemOptionsDisplayColorTitle("CORRECTION DES COULEURS", 1, 160, 20, -1);
CGameMenuItemZCycle itemOptionsDisplayColorPaletteCustom("PALETTE :", 3, 66, 60, 180, 0, UpdateVideoPaletteCycleMenu, srcCustomPaletteStr, ARRAY_SSIZE(srcCustomPaletteStr), 0);
CGameMenuItemZBool itemOptionsDisplayColorPaletteCIEDE2000("COMPARAISON CIEDE2000 :", 3, 66, 70, 180, 0, UpdateVideoPaletteBoolMenu, NULL, NULL);
CGameMenuItemZBool itemOptionsDisplayColorPaletteGrayscale("PALETTE EN NIVEAUX DE GRIS :", 3, 66, 80, 180, 0, UpdateVideoPaletteBoolMenu, NULL, NULL);
CGameMenuItemZCycle itemOptionsDisplayColorPaletteInvert("INVERSER LA PALETTE :", 3, 66, 90, 180, 0, UpdateVideoPaletteCycleMenu, pzInvertPaletteStrings, ARRAY_SSIZE(pzInvertPaletteStrings), 0);
CGameMenuItemSliderFloat itemOptionsDisplayColorGamma("GAMMA :", 3, 66, 100, 180, &g_videoGamma, MIN_GAMMA, MAX_GAMMA, 0.1f, UpdateVideoColorMenu, -1, -1, kMenuSliderValue);
CGameMenuItemSliderFloat itemOptionsDisplayColorContrast("CONTRASTE :", 3, 66, 110, 180, &g_videoContrast, MIN_CONTRAST, MAX_CONTRAST, 0.05f, UpdateVideoColorMenu, -1, -1, kMenuSliderValue);
CGameMenuItemSliderFloat itemOptionsDisplayColorSaturation("SATURATION :", 3, 66, 120, 180, &g_videoSaturation, MIN_SATURATION, MAX_SATURATION, 0.05f, UpdateVideoColorMenu, -1, -1, kMenuSliderValue);
CGameMenuItemSliderFloat itemOptionsDisplayColorVisibility("VISIBILITÉ :", 3, 66, 130, 180, &r_ambientlight, 0.125f, 4.f, 0.125f, UpdateVideoColorMenu, -1, -1, kMenuSliderValue);
CGameMenuItemChain itemOptionsDisplayColorReset("RÉINITIALISER PAR DÉFAUT", 3, 66, 150, 180, 0, NULL, 0, ResetVideoColor, 0);

CGameMenuItemTitle itemOptionsDisplayViewTitle("RÉGLAGES DE LA VUE", 1, 160, 20, 2038);
CGameMenuItemSlider itemOptionsDisplayViewHudSize("TAILLE DE L'INTERFACE :", 3, 66, 40, 180, &gViewSize, 0, 9, 1, SetHudSize, -1, -1, kMenuSliderValue);
CGameMenuItemZCycle itemOptionsDisplayViewHudRatio("ALIGNEMENT DE L'INTERFACE :", 3, 66, 50, 180, 0, SetHudRatio, pzHudRatioStrings, ARRAY_SSIZE(pzHudRatioStrings), 0);
CGameMenuItemZBool itemOptionsDisplayViewBoolCenterHoriz("CENTRER LA LIGNE D'HORIZON :", 3, 66, 60, 180, gCenterHoriz, SetCenterHoriz, NULL, NULL);
CGameMenuItemZBool itemOptionsDisplayViewBoolSlopeTilting("INCLINAISON SUR LES PENTES :", 3, 66, 70, 180, gSlopeTilting, SetSlopeTilting, NULL, NULL);
CGameMenuItemZBool itemOptionsDisplayViewBoolViewBobbing("BALANCEMENT DE LA VUE :", 3, 66, 80, 180, gViewVBobbing, SetViewBobbing, NULL, NULL);
CGameMenuItemZBool itemOptionsDisplayViewBoolViewSwaying("OSCILLATION DE LA VUE :", 3, 66, 90, 180, gViewHBobbing, SetViewSwaying, NULL, NULL);
CGameMenuItemZCycle itemOptionsDisplayViewWeaponSwaying("OSCILLATION DE L'ARME :", 3, 66, 100, 180, 0, SetWeaponSwaying, pzWeaponHBobbingStrings, ARRAY_SSIZE(pzWeaponHBobbingStrings), 0);
CGameMenuItemZCycle itemOptionsDisplayViewWeaponInterpolation("LISSAGE DES ARMES :", 3, 66, 110, 180, 0, SetWeaponInterpolate, pzWeaponInterpolateStrings, ARRAY_SSIZE(pzWeaponInterpolateStrings), 0);
CGameMenuItemZBool itemOptionsDisplayViewBoolInterpolation("INTERPOLATION DE LA VUE :", 3, 66, 120, 180, gViewInterpolateMethod, SetViewInterpolate, "MODERNE", "D'ORIGINE");
CGameMenuItemZBool itemOptionsDisplayViewBoolLevelCompleteTime("TEMPS DU NIVEAU À L'INTERMISSION :", 3, 66, 130, 180, gShowCompleteTime, SetLevelCompleteTime, "AFFICHER", "MASQUER");
CGameMenuItemZCycle itemOptionsDisplayViewSecretMessageStyle("STYLE DES MESSAGES SECRETS :", 3, 66, 140, 180, 0, SetSecretStyle, pzSecretStyleStrings, ARRAY_SSIZE(pzSecretStyleStrings), 0);
CGameMenuItemZCycle itemOptionsDisplayViewMirrorMode("MODE MIROIR :", 3, 66, 150, 180, 0, SetMirrorMode, pzMirrorModeStrings, ARRAY_SSIZE(pzMirrorModeStrings), 0);
CGameMenuItemZBool itemOptionsDisplayViewWeatherEffect("EFFETS MÉTÉO :", 3, 66, 160, 180, gWeatherEffect, SetWeatherEffect, NULL, NULL);
CGameMenuItemZBool itemOptionsDisplayViewBoolSlowRoomFlicker("RALENTIR LE CLIGNOTEMENT DES LUMIÈRES :", 3, 66, 170, 180, gSlowRoomFlicker, SetSlowRoomFlicker, NULL, NULL);

#ifdef USE_OPENGL
const char *pzTextureModeStrings[] = {
    "CLASSIQUE",
    "FILTRÉ"
};

int nTextureModeValues[] = {
    TEXFILTER_OFF,
    TEXFILTER_ON
};
#endif

const char *pzAnisotropyStrings[] = {
    "MAXIMUM",
    "AUCUN",
    "2X",
    "4X",
    "8X",
    "16X"
};

int nAnisotropyValues[] = {
    0,
    1,
    2,
    4,
    8,
    16
};

const char *pzTexQualityStrings[] = {
    "COMPLÈTE",
    "MOITIÉ",
    "BARF"
};

const char *pzTexCacheStrings[] = {
    "DÉSACTIVÉ",
    "ACTIVÉ",
    "COMPRESSÉ"
};

void UpdateTextureMode(CGameMenuItemZCycle *pItem);
void UpdateAnisotropy(CGameMenuItemZCycle *pItem);
void UpdateTrueColorTextures(CGameMenuItemZBool *pItem);
void UpdateTexQuality(CGameMenuItemZCycle *pItem);
void UpdatePreloadCache(CGameMenuItemZBool *pItem);
void UpdateTexCache(CGameMenuItemZCycle *pItem);
void UpdateDetailTex(CGameMenuItemZBool *pItem);
void UpdateGlowTex(CGameMenuItemZBool *pItem);
void Update3DModels(CGameMenuItemZBool *pItem);
void UpdateDeliriumBlur(CGameMenuItemZBool *pItem);
void UpdateTexColorIndex(CGameMenuItemZBool *pItem);
void UpdateShadeInterpolation(CGameMenuItemZBool *pItem);
void UpdateYShrearing(CGameMenuItemZBool *pItem);
void UpdateRollAngle(CGameMenuItemSlider *pItem);
#ifdef USE_OPENGL
void PreDrawDisplayPolymost(CGameMenuItem *pItem);
CGameMenuItemTitle itemOptionsDisplayPolymostTitle("RÉGLAGES POLYMOST", 1, 160, 20, 2038);
CGameMenuItemZCycle itemOptionsDisplayPolymostTextureMode("MODE DES TEXTURES :", 3, 66, 40, 180, 0, UpdateTextureMode, pzTextureModeStrings, 2, 0);
CGameMenuItemZCycle itemOptionsDisplayPolymostAnisotropy("ANISOTROPIE :", 3, 66, 50, 180, 0, UpdateAnisotropy, pzAnisotropyStrings, 6, 0);
CGameMenuItemZBool itemOptionsDisplayPolymostTrueColorTextures("TEXTURES EN COULEURS RÉELLES :", 3, 66, 60, 180, 0, UpdateTrueColorTextures, NULL, NULL);
CGameMenuItemZCycle itemOptionsDisplayPolymostTexQuality("QUALITÉ DES TEXTURES GL :", 3, 66, 70, 180, 0, UpdateTexQuality, pzTexQualityStrings, 3, 0);
CGameMenuItemZBool itemOptionsDisplayPolymostPreloadCache("PRÉCHARGER LES TEXTURES :", 3, 66, 80, 180, 0, UpdatePreloadCache, NULL, NULL);
CGameMenuItemZCycle itemOptionsDisplayPolymostTexCache("CACHE DES TEXTURES SUR DISQUE :", 3, 66, 90, 180, 0, UpdateTexCache, pzTexCacheStrings, 3, 0);
CGameMenuItemZBool itemOptionsDisplayPolymostDetailTex("TEXTURES DE DÉTAIL :", 3, 66, 100, 180, 0, UpdateDetailTex, NULL, NULL);
CGameMenuItemZBool itemOptionsDisplayPolymostGlowTex("TEXTURES LUMINEUSES :", 3, 66, 110, 180, 0, UpdateGlowTex, NULL, NULL);
CGameMenuItemZBool itemOptionsDisplayPolymost3DModels("MODÈLES 3D :", 3, 66, 120, 180, 0, Update3DModels, NULL, NULL);
CGameMenuItemZBool itemOptionsDisplayPolymostDeliriumBlur("FLOU DE L'EFFET DE DÉLIRE :", 3, 66, 130, 180, 0, UpdateDeliriumBlur, NULL, NULL);
CGameMenuItemZBool itemOptionsDisplayPolymostUseColorIndexedTex("ÉMULATION DE PALETTE :", 3, 66, 140, 180, 0, UpdateTexColorIndex, NULL, NULL);
CGameMenuItemZBool itemOptionsDisplayPolymostShadeInterpolation("INTERPOLATION DE PALETTE :", 3, 66, 150, 180, 0, UpdateShadeInterpolation, NULL, NULL);
CGameMenuItemZBool itemOptionsDisplayPolymostYShearing("CISAILLEMENT VERTICAL :", 3, 66, 160, 180, 0, UpdateYShrearing, NULL, NULL);
CGameMenuItemSlider itemOptionsDisplayPolymostRollAngle("ROULIS DE LA VUE :", 3, 66, 170, 180, &gRollAngle, -5, 5, 1, UpdateRollAngle, -1, -1, kMenuSliderValue);
#endif

void UpdateSoundToggle(CGameMenuItemZBool *pItem);
void UpdateMusicToggle(CGameMenuItemZBool *pItem);
void UpdateCDToggle(CGameMenuItemZBool *pItem);
void SetDoppler(CGameMenuItemZBool *pItem);
void UpdateSoundVolume(CGameMenuItemSlider *pItem);
void UpdateMusicVolume(CGameMenuItemSlider *pItem);
void UpdateSoundRate(CGameMenuItemZCycle *pItem);
void UpdateNumVoices(CGameMenuItemSlider *pItem);
void UpdateSpeakerAngle(CGameMenuItemSlider *pItem);
void UpdateCalebTalk(CGameMenuItemZCycle *pItem);
void UpdateMusicDevice(CGameMenuItemZCycle *pItem);
void SetSound(CGameMenuItemChain *pItem);
void PreDrawSound(CGameMenuItem *pItem);
const char *pzSoundRateStrings[] = {
    "22050HZ",
    "44100HZ",
    "48000HZ"
};

int nSoundRateValues[] = {
    22050,
    44100,
    48000
};

const char *pzCalebTalkStrings[] = {
    "ACTIVÉ",
    "PAS DE PAROLES AU REPOS",
    "PAS DE PAROLES SUR LES MORCEAUX",
    "DÉSACTIVÉ",
};

int nMusicDeviceValues[] = {
    ASS_OPL3,
#ifdef _WIN32
    ASS_WinMM,
#endif
    ASS_SF2,
};

const char *pzMusicDeviceStrings[] = {
    "OPL3 (SB/ADLIB)",
#ifdef _WIN32
    "MIDI SYSTÈME",
#endif
    "SYNTHÉTISEUR SF2",
};
static char sf2bankfile[BMAX_PATH];

CGameMenu menuOptionsSoundSF2;

CGameMenuItemTitle itemOptionsSoundSF2Title("CHOISIR LA BANQUE SF2", 1, 160, 20, 2038);
CGameMenuFileSelect itemOptionsSoundSF2FS("", 3, 0, 0, 0, "./", "*.sf2", sf2bankfile);

CGameMenuItemTitle itemOptionsSoundTitle("RÉGLAGES DU SON", 1, 160, 20, 2038);
CGameMenuItemZBool itemOptionsSoundSoundToggle("SON :", 3, 66, 40, 180, false, UpdateSoundToggle, NULL, NULL);
CGameMenuItemZBool itemOptionsSoundMusicToggle("MUSIQUE :", 3, 66, 50, 180, false, UpdateMusicToggle, NULL, NULL);
CGameMenuItemZBool itemOptionsSoundMonoStereo("SON STÉRÉO :", 3, 66, 60, 180, false, SetMonoStereo, NULL, NULL);
CGameMenuItemZBool itemOptionsSoundDoppler("EFFET DOPPLER :", 3, 66, 70, 180, false, SetDoppler, NULL, NULL);
CGameMenuItemSlider itemOptionsSoundSoundVolume("VOLUME DES EFFETS :", 3, 66, 80, 180, &FXVolume, 0, 255, 17, UpdateSoundVolume, -1, -1, kMenuSliderPercent);
CGameMenuItemSlider itemOptionsSoundMusicVolume("VOLUME DE LA MUSIQUE :", 3, 66, 90, 180, &MusicVolume, 0, 255, 17, UpdateMusicVolume, -1, -1, kMenuSliderPercent);
CGameMenuItemZCycle itemOptionsSoundSampleRate("FRÉQUENCE D'ÉCHANTILLONNAGE :", 3, 66, 100, 180, 0, UpdateSoundRate, pzSoundRateStrings, ARRAY_SIZE(pzSoundRateStrings), 0);
CGameMenuItemSlider itemOptionsSoundNumVoices("VOIX :", 3, 66, 110, 180, NumVoices, 16, 255, 16, UpdateNumVoices, -1, -1, kMenuSliderValue);
CGameMenuItemSlider itemOptionsSoundSpeakerAngle("ANGLE DES HAUT-PARLEURS :", 3, 66, 120, 180, &gSoundEarAng, 15, 90, 5, UpdateSpeakerAngle, -1, -1, kMenuSliderValue);
CGameMenuItemZCycle itemOptionsSoundCalebTalk("VOIX DE CALEB :", 3, 66, 130, 180, 0, UpdateCalebTalk, pzCalebTalkStrings, ARRAY_SIZE(pzCalebTalkStrings), 0);
CGameMenuItemZBool itemOptionsSoundCDToggle("AUDIO RED BOOK :", 3, 66, 140, 180, false, UpdateCDToggle, NULL, NULL);
CGameMenuItemZCycle itemOptionsSoundMusicDevice("PILOTE MIDI :", 3, 66, 150, 180, 0, UpdateMusicDevice, pzMusicDeviceStrings, ARRAY_SIZE(pzMusicDeviceStrings), 0);
CGameMenuItemChain itemOptionsSoundSF2Bank("BANQUE SF2", 3, 66, 160, 180, 0, &menuOptionsSoundSF2, 0, NULL, 0);
CGameMenuItemChain itemOptionsSoundApplyChanges("APPLIQUER", 3, 66, 170, 180, 0, NULL, 0, SetSound, 0);


void UpdatePlayerName(CGameMenuItemZEdit *pItem, CGameMenuEvent *pEvent);
void UpdatePlayerSkill(CGameMenuItemZCycle *pItem);
void UpdatePlayerTeamPreference(CGameMenuItemZCycle *pItem);
void UpdatePlayerColorPreference(CGameMenuItemZCycle *pItem);
void UpdatePlayerModel(CGameMenuItemZBool *pItem);
void SetShowPlayerNames(CGameMenuItemZBool *);
void SetShowWeapons(CGameMenuItemZCycle *);
void UpdateTeamsScoreDisplay(CGameMenuItemZBool *pItem);
void UpdatePlayerChatMessageSound(CGameMenuItemZBool *pItem);
void UpdatePlayerMultiTimeLimitSound(CGameMenuItemZBool *pItem);
void UpdatePlayerColorMessages(CGameMenuItemZBool *pItem);
void UpdatePlayerKillObituaryMessages(CGameMenuItemZBool *pItem);
void UpdatePlayerKillMessage(CGameMenuItemZBool *pItem);
void UpdatePlayerMultiKill(CGameMenuItemZCycle *pItem);

const char *pzPlayerMultiKillStrings[] = {
    "DÉSACTIVÉ",
    "ACTIVÉ",
    "EFFETS + ACTIVÉS",
};

const char *pzPlayerSkillStrings[] = {
    "-2",
    "-1",
    "PAR DÉFAUT",
    "+1",
    "+2",
};

const char *pzPlayerTeamPreferenceStrings[] = {
    "AUCUN",
    "BLEU",
    "ROUGE"
};


const char *pzPlayerColorPreferenceStrings[] = {
    "AUCUN",
    "BLEU",
    "ROUGE",
    "BLEU CANARD",
    "GRIS",
    "JAUNE",
    "MARRON",
    "CUIVRE",
};

const char *pzShowWeaponStrings[] = {
    "DÉSACTIVÉ",
    "SPRITE",
    "VOXEL"
};

CGameMenuItemTitle itemOptionsPlayerTitle("RÉGLAGES DU JOUEUR", 1, 160, 20, 2038);
CGameMenuItemZEdit itemOptionsPlayerName("NOM DU JOUEUR :", 3, 66, 40, 180, szPlayerName, MAXPLAYERNAME, 0, UpdatePlayerName, 0);
CGameMenuItemZCycle itemOptionsPlayerSkill("HANDICAP DE SANTÉ :", 3, 66, 48, 180, 0, UpdatePlayerSkill, pzPlayerSkillStrings, ARRAY_SIZE(pzPlayerSkillStrings), 0);
CGameMenuItemZCycle itemOptionsPlayerTeamPreference("ÉQUIPE PRÉFÉRÉE :", 3, 66, 56, 180, 0, UpdatePlayerTeamPreference, pzPlayerTeamPreferenceStrings, ARRAY_SIZE(pzPlayerTeamPreferenceStrings), 0);
CGameMenuItemZCycle itemOptionsPlayerColorPreference("COULEUR PRÉFÉRÉE :", 3, 66, 64, 180, 0, UpdatePlayerColorPreference, pzPlayerColorPreferenceStrings, ARRAY_SIZE(pzPlayerColorPreferenceStrings), 0);
CGameMenuItemZBool itemOptionsPlayerModel("MODÈLE DU JOUEUR :", 3, 66, 72, 180, false, UpdatePlayerModel, "SECTAIRE", "CALEB");
CGameMenuItemZBool itemOptionsPlayerBoolShowPlayerNames("AFFICHER LES NOMS DES JOUEURS :", 3, 66, 90, 180, gShowPlayerNames, SetShowPlayerNames, NULL, NULL);
CGameMenuItemZCycle itemOptionsPlayerShowWeapons("AFFICHER LES ARMES :", 3, 66, 98, 180, 0, SetShowWeapons, pzShowWeaponStrings, ARRAY_SSIZE(pzShowWeaponStrings), 0);
CGameMenuItemZBool itemOptionsPlayerTeamsScoreStyle("AFFICHAGE DU SCORE DES ÉQUIPES :", 3, 66, 106, 180, true, UpdateTeamsScoreDisplay, "NBLOOD", "D'ORIGINE");
CGameMenuItemZBool itemOptionsPlayerChatSound("BIP DES MESSAGES :", 3, 66, 114, 180, true, UpdatePlayerChatMessageSound, NULL, NULL);
CGameMenuItemZBool itemOptionsMultiTimeLimitAlarm("ALARME DE FIN DE TEMPS :", 3, 66, 122, 180, true, UpdatePlayerMultiTimeLimitSound, NULL, NULL);
CGameMenuItemZBool itemOptionsPlayerColorMsg("MESSAGES EN COULEUR :", 3, 66, 130, 180, true, UpdatePlayerColorMessages, NULL, NULL);
CGameMenuItemZBool itemOptionsPlayerObituaryMsg("MESSAGES DE MORT :", 3, 66, 138, 180, true, UpdatePlayerKillObituaryMessages, NULL, NULL);
CGameMenuItemZBool itemOptionsPlayerKillMsg("AFFICHER LES ÉLIMINATIONS :", 3, 66, 146, 180, true, UpdatePlayerKillMessage, NULL, NULL);
CGameMenuItemZCycle itemOptionsPlayerMultiKill("MESSAGES DE MULTI-ÉLIMINATION :", 3, 66, 154, 180, 0, UpdatePlayerMultiKill, pzPlayerMultiKillStrings, ARRAY_SIZE(pzPlayerMultiKillStrings), 0);

#define JOYSTICKITEMSPERPAGE 16 // this must be an even value, as double tap inputs rely on odd index position
#define MAXJOYSTICKBUTTONPAGES (max(1, (MAXJOYBUTTONSANDHATS*2 / JOYSTICKITEMSPERPAGE))) // we double all buttons/hats so each input can be bind for double tap

CGameMenu menuOptionsControlKeyboard;
CGameMenu menuKeys;
CGameMenu menuOptionsControlMouse;
CGameMenu menuOptionsControlMouseButtonAssignment;
CGameMenu menuOptionsControlRadial;
CGameMenu menuOptionsControlJoystickButtonAssignment[MAXJOYSTICKBUTTONPAGES];
CGameMenu menuOptionsControlJoystickListAxes; // contains list of editable joystick axes
CGameMenu menuOptionsControlJoystickAxis[MAXJOYAXES]; // options menu for each joystick axis
CGameMenu menuOptionsControlJoystickMisc;

void SetupMouseMenu(CGameMenuItemChain *pItem);
void SetupJoystickButtonsMenu(CGameMenuItemChain *pItem);
void SetupJoystickAxesMenu(CGameMenuItemChain *pItem);
void SetupJoystickAxisHeatmap(CGameMenuItemChain *pItem);
void SetJoystickScale(CGameMenuItemSlider* pItem);
void SetJoystickAnalogue(CGameMenuItemZCycle* pItem);
void SetJoystickAnalogueInvert(CGameMenuItemZBool* pItem);
void SetJoystickDigitalPos(CGameMenuItemZCycle* pItem);
void SetJoystickDigitalNeg(CGameMenuItemZCycle* pItem);
void SetJoystickDeadzone(CGameMenuItemSlider* pItem);
void SetJoystickSaturate(CGameMenuItemSlider* pItem);
void SetJoystickSnapZone(CGameMenuItemSlider* pItem);

const char *pzTurnAccelerationStrings[] = {
    "DÉSACTIVÉ",
    "PENDANT LA COURSE",
    "TOUJOURS ACTIVÉ",
};

const char *zRadialMenuToggle[] =
{
    "Maintenir pour le menu radial",
    "Basculer le menu radial",
    "Changement d'arme",
    "Désactivé",
};

const char *pzRadileMenuSoundStrings[] =
{
    "DÉSACTIVÉ",
    "NET",
    "MOYEN",
    "DOUX",
};

const char *pzRadileMenuReticle[] =
{
    "DÉSACTIVÉ",
    "ACTIVÉ (PETIT)",
    "ACTIVÉ (MOYEN)",
    "ACTIVÉ (GRAND)",
};

const char *zRadialMenuAxes[] =
{
    "Déplacement latéral",
    "Déplacement",
    "Rotation",
    "Regarder haut / bas",
};

CGameMenuItemTitle itemOptionsControlTitle("RÉGLAGES DES COMMANDES", 1, 160, 20, 2038);
CGameMenuItemChain itemOptionsControlKeyboard("RÉGLAGES DU CLAVIER", 1, 0, 50, 320, 1, &menuOptionsControlKeyboard, -1, NULL, 0);
CGameMenuItemChain itemOptionsControlMouse("RÉGLAGES DE LA SOURIS", 1, 0, 70, 320, 1, &menuOptionsControlMouse, -1, SetupMouseMenu, 0);
CGameMenuItemChain itemOptionsControlRadial("RÉGLAGES DU MENU RADIAL", 1, 0, 90, 320, 1, &menuOptionsControlRadial, -1, NULL, 0);
CGameMenuItemChain itemOptionsControlJoystickButtons("RÉGLAGES DES BOUTONS DE LA MANETTE", 1, 0, 130, 320, 1, &menuOptionsControlJoystickButtonAssignment[0], -1, SetupJoystickButtonsMenu, 0);
CGameMenuItemChain itemOptionsControlJoystickAxes("RÉGLAGES DES AXES DE LA MANETTE", 1, 0, 150, 320, 1, &menuOptionsControlJoystickListAxes, -1, SetupJoystickAxesMenu, 0);
CGameMenuItemChain itemOptionsControlJoystickMisc("AUTRES RÉGLAGES DE LA MANETTE", 1, 0, 170, 320, 1, &menuOptionsControlJoystickMisc, -1, NULL, 0);

CGameMenuItemTitle itemOptionsControlKeyboardTitle("RÉGLAGES DU CLAVIER", 1, 160, 20, 2038);
CGameMenuItemSlider itemOptionsControlKeyboardSliderTurnSpeed("Vitesse de rotation au clavier :", 1, 18, 50, 280, &gTurnSpeed, 64, 128, 4, SetTurnSpeed, -1, -1);
CGameMenuItemZCycle itemOptionsControlKeyboardCycleTurnAcceleration("Accélération de rotation au clavier :", 1, 18, 70, 280, 0, SetTurnAcceleration, pzTurnAccelerationStrings, ARRAY_SIZE(pzTurnAccelerationStrings), 0);
CGameMenuItemZBool itemOptionsControlKeyboardBoolCrouchToggle("S'accroupir (bascule) :", 1, 18, 90, 280, gCrouchToggle, SetCrouchToggle, NULL, NULL);
CGameMenuItemZBool itemOptionsControlKeyboardBoolCrouchAuto("S'accroupir automatiquement :", 1, 18, 110, 280, gCrouchAuto, SetCrouchAuto, NULL, NULL);
CGameMenuItemChain itemOptionsControlKeyboardList("Configurer les touches...", 1, 0, 130, 320, 1, &menuKeys, -1, NULL, 0);
CGameMenuItemChain itemOptionsControlKeyboardReset("Réinitialiser les touches (défaut)...", 1, 0, 155, 320, 1, &menuKeys, -1, ResetKeys, 0);
CGameMenuItemChain itemOptionsControlKeyboardResetClassic("Réinitialiser les touches (classique)...", 1, 0, 175, 320, 1, &menuKeys, -1, ResetKeysClassic, 0);

CGameMenuItemTitle itemKeysTitle("CONFIGURATION DES TOUCHES", 1, 160, 20, 2038);
CGameMenuItemKeyList itemKeyList("", 3, 56, 40, 200, 16, NUMGAMEFUNCTIONS, 0);

void SetMouseAimMode(CGameMenuItemZBool *pItem);
void SetMouseVerticalAim(CGameMenuItemZBool *pItem);
void SetMouseXSensitivity(CGameMenuItemSliderFloat *pItem);
void SetMouseYSensitivity(CGameMenuItemSliderFloat*pItem);

void PreDrawControlMouse(CGameMenuItem *pItem);
void SetMouseButton(CGameMenuItemZCycle *pItem);
void SetJoyButton(CGameMenuItemZCycle *pItem);

void SetupMouseButtonMenu(CGameMenuItemChain *pItem);

CGameMenuItemTitle itemOptionsControlMouseTitle("RÉGLAGES DE LA SOURIS", 1, 160, 20, 2038);
CGameMenuItemChain itemOptionsControlMouseButton("AFFECTATION DES BOUTONS", 3, 66, 60, 180, 0, &menuOptionsControlMouseButtonAssignment, 0, SetupMouseButtonMenu, 0);
CGameMenuItemSliderFloat itemOptionsControlMouseSensitivity("SENSIBILITÉ :", 3, 66, 70, 180, &CONTROL_MouseSensitivity, 0.f, 100.f, 1.f, SetMouseSensitivity, -1, -1, kMenuSliderValue);
CGameMenuItemZBool itemOptionsControlMouseAimFlipped("INVERSER LA VISÉE :", 3, 66, 80, 180, false, SetMouseAimFlipped, NULL, NULL);
CGameMenuItemZBool itemOptionsControlMouseAimMode("TYPE DE VISÉE :", 3, 66, 90, 180, false, SetMouseAimMode, "MAINTENIR", "BASCULE");
CGameMenuItemZBool itemOptionsControlMouseVerticalAim("VISÉE VERTICALE :", 3, 66, 100, 180, false, SetMouseVerticalAim, NULL, NULL);
CGameMenuItemSliderFloat itemOptionsControlMouseXSensitivity("SENSIBILITÉ HORIZ. :", 3, 66, 110, 180, &CONTROL_MouseAxesSensitivity[0], 0.f, 100.f, 1.f, SetMouseXSensitivity, -1, -1, kMenuSliderValue);
CGameMenuItemSliderFloat itemOptionsControlMouseYSensitivity("SENSIBILITÉ VERT. :", 3, 66, 120, 180, &CONTROL_MouseAxesSensitivity[1], 0.f, 100.f, 1.f, SetMouseYSensitivity, -1, -1, kMenuSliderValue);

CGameMenuItemTitle itemOptionsControlRadialTitle("RÉGLAGES DU MENU RADIAL", 1, 160, 20, 2038);
CGameMenuItemZCycle itemOptionsControlRadialToggle("AFFICHER LE MENU RADIAL :", 3, 66, 40, 180, 0, SetRadialMenuToggle, zRadialMenuToggle, ARRAY_SIZE(zRadialMenuToggle), 0);
CGameMenuItemSlider itemOptionsControlRadialPosition("POSITION :", 3, 66, 50, 180, &gRadialMenuPosition, 0, 320, 16, SetRadialMenuPosition, -1, -1, kMenuSliderPercent);
CGameMenuItemZBool itemOptionsControlRadialDimBackground("ASSOMBRIR L'ARRIÈRE-PLAN :", 3, 66, 60, 180, 0, SetRadialMenuDimBackground, NULL, NULL);
CGameMenuItemZBool itemOptionsControlRadialDimHUD("MENU RADIAL TRANSPARENT :", 3, 66, 70, 180, 0, SetRadialMenuDimHUD, NULL, NULL);
CGameMenuItemZBool itemOptionsControlRadialSlowDown("RALENTIR LE JEU :", 3, 66, 80, 180, 0, SetRadialMenuSlowDown, NULL, NULL);
CGameMenuItemZCycle itemOptionsControlRadialSound("SON DE SÉLECTION :", 3, 66, 90, 180, 0, SetRadialMenuSound, pzRadileMenuSoundStrings, ARRAY_SIZE(pzRadileMenuSoundStrings), 0);
CGameMenuItemZBool itemOptionsControlRadialSoundVolume("VOLUME DES EFFETS :", 3, 66, 100, 180, 0, SetRadialMenuSoundVolume, "NORMAL", "DISCRET");
CGameMenuItemZCycle itemOptionsControlRadialReticle("AFFICHER LE RÉTICULE :", 3, 66, 110, 180, 0, SetRadialMenuReticle, pzRadileMenuReticle, ARRAY_SIZE(pzRadileMenuReticle), 0);
CGameMenuItemSlider itemOptionsControlRadialMouseSensitivity("SENSIBILITÉ DE LA SOURIS :", 3, 66, 120, 180, &gRadialMenuMouseSensitivity, 0, fix16_from_float(3.f), fix16_from_float(0.1f), SetRadialMenuMouseSensitivity, -1, -1, kMenuSliderQ16);
CGameMenuItemSlider itemOptionsControlRadialThresholdX("SEUIL JOYSTICK X :", 3, 66, 130, 180, &gRadialMenuThresholdX, 0, 1024, 128, SetRadialMenuThreshold, -1, -1, kMenuSliderPercent);
CGameMenuItemSlider itemOptionsControlRadialThresholdY("SEUIL JOYSTICK Y :", 3, 66, 140, 180, &gRadialMenuThresholdY, 0, 1024, 128, SetRadialMenuThreshold, -1, -1, kMenuSliderPercent);
CGameMenuItemZCycle itemOptionsControlRadialYaw("AXE JOYSTICK X :", 3, 66, 150, 180, 0, SetRadialMenuYaw, zRadialMenuAxes, ARRAY_SIZE(zRadialMenuAxes), 0);
CGameMenuItemZBool itemOptionsControlRadialYawInvert("INVERSER JOYSTICK X :", 3, 66, 160, 180, 0, SetRadialMenuPitchInvert, NULL, NULL);
CGameMenuItemZCycle itemOptionsControlRadialPitch("AXE JOYSTICK Y :", 3, 66, 170, 180, 0, SetRadialMenuPitch, zRadialMenuAxes, ARRAY_SIZE(zRadialMenuAxes), 0);
CGameMenuItemZBool itemOptionsControlRadialPitchInvert("INVERSER JOYSTICK Y :", 3, 66, 180, 180, 0, SetRadialMenuYawInvert, NULL, NULL);

void SetupNetworkMenu(void);
void SetupNetworkHostMenu(CGameMenuItemChain *pItem);
void SetupNetworkJoinMenu(CGameMenuItemChain *pItem);
void NetworkHostGame(CGameMenuItemChain *pItem);
void NetworkJoinGame(CGameMenuItemChain *pItem);

char zNetAddressBuffer[48] = "localhost";
char zNetPortBuffer[6] = "23513";

CGameMenuItemTitle itemNetworkTitle("MULTIJOUEUR", 1, 160, 20, 2038);
CGameMenuItemChain itemNetworkHost("HÉBERGER UNE PARTIE", 1, 0, 70, 320, 1, &menuNetworkHost, -1, SetupNetworkHostMenu, 0);
CGameMenuItemChain itemNetworkJoin("REJOINDRE UNE PARTIE", 1, 0, 90, 320, 1, &menuNetworkJoin, -1, SetupNetworkJoinMenu, 0);
CGameMenuItemChain itemNetworkPlayer("RÉGLAGES DU JOUEUR", 1, 0, 110, 320, 1, &menuOptionsPlayer, -1, NULL, 0);

CGameMenuItemTitle itemNetworkHostTitle("HÉBERGER UNE PARTIE", 1, 160, 20, 2038);
CGameMenuItemSlider itemNetworkHostPlayerNum("NUMÉRO DU JOUEUR :", 3, 66, 70, 180, 1, 2, kMaxPlayers, 1, NULL, -1, -1, kMenuSliderValue);
CGameMenuItemZEdit itemNetworkHostPort("PORT RÉSEAU :", 3, 66, 80, 180, zNetPortBuffer, 6, 0, NULL, 0);
CGameMenuItemChain itemNetworkHostHost("HÉBERGER UNE PARTIE", 3, 66, 100, 180, 1, NULL, -1, NetworkHostGame, 0);

CGameMenuItemTitle itemNetworkJoinTitle("REJOINDRE UNE PARTIE", 1, 160, 20, 2038);
CGameMenuItemZEdit itemNetworkJoinAddress("ADRESSE RÉSEAU :", 3, 66, 70, 180, zNetAddressBuffer, 48, 0, NULL, 0);
CGameMenuItemZEdit itemNetworkJoinPort("PORT RÉSEAU :", 3, 66, 80, 180, zNetPortBuffer, 6, 0, NULL, 0);
CGameMenuItemChain itemNetworkJoinJoin("REJOINDRE UNE PARTIE", 3, 66, 100, 180, 1, NULL, -1, NetworkJoinGame, 0);

// There is no better way to do this than manually.

#define MENUMOUSEFUNCTIONS 12

static char const *MenuMouseNames[MENUMOUSEFUNCTIONS] = {
    "Bouton 1",
    "Double bouton 1",
    "Bouton 2",
    "Double bouton 2",
    "Bouton 3",
    "Double bouton 3",

    "Molette haut",
    "Molette bas",

    "Bouton 4",
    "Double bouton 4",
    "Bouton 5",
    "Double bouton 5",
};

static int32_t MenuMouseDataIndex[MENUMOUSEFUNCTIONS][2] = {
    { 0, 0, },
    { 0, 1, },
    { 1, 0, },
    { 1, 1, },
    { 2, 0, },
    { 2, 1, },

    // note the mouse wheel
    { 4, 0, },
    { 5, 0, },

    { 3, 0, },
    { 3, 1, },
    { 6, 0, },
    { 6, 1, },
};

CGameMenuItemZCycle *pItemOptionsControlMouseButton[MENUMOUSEFUNCTIONS];

char MenuJoyButtonNames[MAXJOYBUTTONSANDHATS*2][64] = {""};

const char *zJoystickAnalogue[] =
{
    "-Aucun-",
    "Rotation",
    "Déplacement latéral",
    "Déplacement",
    "Regarder haut / bas",
};

CGameMenuItemTitle itemJoyButtonsTitle("RÉGLAGES DE LA MANETTE", 1, 160, 20, 2038);
CGameMenuItemZCycle *pItemOptionsControlJoyButton[MAXJOYSTICKBUTTONPAGES][JOYSTICKITEMSPERPAGE];
CGameMenuItemChain *pItemOptionsControlJoyButtonNextPage[MAXJOYSTICKBUTTONPAGES];

char MenuJoyAxisNames[MAXJOYAXES][64] = {""};

CGameMenuItemTitle itemJoyAxesTitle("AXES DE LA MANETTE", 1, 160, 20, 2038);
CGameMenuItemChain *pItemOptionsControlJoystickAxis[MAXJOYAXES]; // dynamic list for each axis

CGameMenuItemTitle *pItemOptionsControlJoystickAxisName[MAXJOYAXES];
CGameMenuItemSlider *pItemOptionsControlJoystickAxisScale[MAXJOYAXES];
CGameMenuItemZCycle *pItemOptionsControlJoystickAxisAnalogue[MAXJOYAXES];
CGameMenuItemZBool *pItemOptionsControlJoystickAxisAnalogueInvert[MAXJOYAXES];
CGameMenuItemZCycle *pItemOptionsControlJoystickAxisDigitalPos[MAXJOYAXES];
CGameMenuItemZCycle *pItemOptionsControlJoystickAxisDigitalNeg[MAXJOYAXES];
CGameMenuItemSlider *pItemOptionsControlJoystickAxisDeadzone[MAXJOYAXES];
CGameMenuItemSlider *pItemOptionsControlJoystickAxisSaturate[MAXJOYAXES];
CGameMenuItemSlider *pItemOptionsControlJoystickAxisSnapZone[MAXJOYAXES];
CGameMenuItemBitmap ItemOptionsControlJoystickAxisHeatmapPic(NULL, 3, 500, 290, kAxisHeatmapTile);

CGameMenuItemTitle itemOptionsControlJoystickMiscTitle("AUTRES RÉGLAGES DE LA MANETTE", 1, 160, 20, 2038);
CGameMenuItemZBool itemOptionsControlJoystickMiscCrouchToggle("ACCROUPISSEMENT (BASCULE) :", 1, 18, 60, 280, gCrouchToggle, SetCrouchToggle, NULL, NULL);
CGameMenuItemZBool itemOptionsControlJoystickMiscCrouchAuto("ACCROUPISSEMENT AUTOMATIQUE :", 1, 18, 80, 280, gCrouchAuto, SetCrouchAuto, NULL, NULL);
CGameMenuItemZBool itemOptionsControlJoystickMiscCenterView("RECENTRER LA VUE AU LÂCHER :", 1, 18, 100, 280, gCenterViewOnDrop, SetCenterView, NULL, NULL);
CGameMenuItemZBool itemOptionsControlJoystickMiscTargetAimAssist("AIDE À LA VISÉE :", 1, 18, 120, 280, 0, SetJoystickTargetAimAssist, NULL, NULL);
CGameMenuItemZBool itemOptionsControlJoystickMiscRumble("VIBRATION DE LA MANETTE :", 1, 18, 140, 280, 0, SetJoystickRumble, NULL, NULL);

void SetupLoadingScreen(void)
{
    menuLoading.Add(&itemLoadingText, true);
}

void SetupMessagesMenu(void)
{
    menuMessages.Add(&itemMessagesTitle, false);
    menuMessages.Add(&boolMessages, true);
    menuMessages.Add(&sliderMsgCount, false);
    menuMessages.Add(&sliderMsgTime, false);
    menuMessages.Add(&boolMsgFont, false);
    menuMessages.Add(&boolMsgIncoming, false);
    menuMessages.Add(&boolMsgSelf, false);
    menuMessages.Add(&boolMsgOther, false);
    menuMessages.Add(&boolMsgRespawn, false);
    menuMessages.Add(&itemBloodQAV, false);
}

void SetupDifficultyMenu(void)
{
    menuDifficulty.Add(&itemDifficultyTitle, false);
    menuDifficulty.Add(&itemDifficulty1, false);
    menuDifficulty.Add(&itemDifficulty2, false);
    menuDifficulty.Add(&itemDifficulty3, true);
    menuDifficulty.Add(&itemDifficulty4, false);
    menuDifficulty.Add(&itemDifficulty5, false);
    menuDifficulty.Add(&itemDifficulty6, false);
    menuDifficulty.Add(&itemBloodQAV, false);

    menuCustomDifficulty.Add(&itemCustomDifficultyTitle, false);
    menuCustomDifficulty.Add(&itemCustomDifficultyStartLevel, false);
    menuCustomDifficulty.Add(&itemCustomDifficultyMonsterSettings, true);
    menuCustomDifficulty.Add(&itemCustomDifficultyEnemyQuantity, false);
    menuCustomDifficulty.Add(&itemCustomDifficultyEnemyHealth, false);
    menuCustomDifficulty.Add(&itemCustomDifficultyEnemyDifficulty, false);
    menuCustomDifficulty.Add(&itemCustomDifficultyPlayerDamage, false);
    menuCustomDifficulty.Add(&itemCustomDifficultyEnemySpeed, false);
    menuCustomDifficulty.Add(&itemCustomDifficultyEnemyShuffle, false);
    menuCustomDifficulty.Add(&itemCustomDifficultyPitchfork, false);
    menuCustomDifficulty.Add(&itemCustomDifficultyPermaDeath, false);
    menuCustomDifficulty.Add(&itemCustomDifficultyDamageMul, false);
    menuCustomDifficulty.Add(&itemCustomDifficultyBannedMonsters, false);
    menuCustomDifficulty.Add(&itemCustomDifficultyBannedItems, false);
    menuCustomDifficulty.Add(&itemCustomDifficultyStart, false);
    menuCustomDifficulty.Add(&itemBloodQAV, false);
    menuCustomDifficulty.OrganizeItems(false, true, 0);
    itemCustomDifficultyStartLevel.tooltip_pzTextUpper = "";
    itemCustomDifficultyStartLevel.tooltip_pzTextLower = "Définit le niveau de départ de cet épisode";
    itemCustomDifficultyEnemyQuantity.tooltip_pzTextUpper = "";
    itemCustomDifficultyEnemyQuantity.tooltip_pzTextLower = "Définit le nombre d'ennemis présents dans le niveau";
    itemCustomDifficultyEnemyHealth.tooltip_pzTextUpper = "";
    itemCustomDifficultyEnemyHealth.tooltip_pzTextLower = "Définit la santé initiale des ennemis";
    itemCustomDifficultyEnemyDifficulty.tooltip_pzTextUpper = "";
    itemCustomDifficultyEnemyDifficulty.tooltip_pzTextLower = "Définit le niveau de difficulté du comportement des ennemis";
    itemCustomDifficultyPlayerDamage.tooltip_pzTextUpper = "";
    itemCustomDifficultyPlayerDamage.tooltip_pzTextLower = "Définit le multiplicateur des dégâts subis par le joueur";
    itemCustomDifficultyEnemySpeed.tooltip_pzTextUpper = "";
    itemCustomDifficultyEnemySpeed.tooltip_pzTextLower = "Définit le multiplicateur de vitesse des ennemis";
    itemCustomDifficultyEnemyShuffle.tooltip_pzTextUpper = "";
    itemCustomDifficultyEnemyShuffle.tooltip_pzTextLower = "Mélange les positions d'apparition des ennemis";
    itemCustomDifficultyPitchfork.tooltip_pzTextUpper = "";
    itemCustomDifficultyPitchfork.tooltip_pzTextLower = "Le joueur perd tous ses objets au début d'un nouveau niveau";
    itemCustomDifficultyPermaDeath.tooltip_pzTextUpper = "";
    itemCustomDifficultyPermaDeath.tooltip_pzTextLower = "Aucune sauvegarde : une seule vie";
    itemCustomDifficultyDamageMul.tooltip_pzTextUpper = "";
    itemCustomDifficultyDamageMul.tooltip_pzTextLower = "Modifie les dégâts de toutes les sources";
    itemCustomDifficultyBannedMonsters.tooltip_pzTextUpper = "";
    itemCustomDifficultyBannedMonsters.tooltip_pzTextLower = "Définit les monstres qui apparaîtront";
    itemCustomDifficultyBannedItems.tooltip_pzTextUpper = "";
    itemCustomDifficultyBannedItems.tooltip_pzTextLower = "Définit les objets qui apparaîtront";

    menuBannedMonsters.Add(&itemBannedMonstersTitle, false);
    menuBannedMonsters.Add(&itemBannedMonstersBats, true);
    menuBannedMonsters.Add(&itemBannedMonstersRats, false);
    menuBannedMonsters.Add(&itemBannedMonstersFish, false);
    menuBannedMonsters.Add(&itemBannedMonstersHands, false);
    menuBannedMonsters.Add(&itemBannedMonstersGhosts, false);
    menuBannedMonsters.Add(&itemBannedMonstersSpiders, false);
    menuBannedMonsters.Add(&itemBannedMonstersTinyCaleb, false);
    menuBannedMonsters.Add(&itemBannedMonstersHellHounds, false);
    menuBannedMonsters.Add(&itemBannedMonstersRatsAttack, false);
    menuBannedMonsters.Add(&itemBannedMonstersMotherSpiderHealth, false);
    menuBannedMonsters.Add(&itemBannedMonstersTchernobogHealth, false);
    menuBannedMonsters.Add(&itemBloodQAV, false);
    itemBannedMonstersBats.tooltip_pzTextUpper = "Les ennemis faisant partie du niveau";
    itemBannedMonstersBats.tooltip_pzTextLower = " (scripts, boss, etc.) ne seront pas supprimés";
    itemBannedMonstersRats.tooltip_pzTextUpper = "Les ennemis faisant partie du niveau";
    itemBannedMonstersRats.tooltip_pzTextLower = " (scripts, boss, etc.) ne seront pas supprimés";
    itemBannedMonstersFish.tooltip_pzTextUpper = "Les ennemis faisant partie du niveau";
    itemBannedMonstersFish.tooltip_pzTextLower = " (scripts, boss, etc.) ne seront pas supprimés";
    itemBannedMonstersHands.tooltip_pzTextUpper = "Les ennemis faisant partie du niveau";
    itemBannedMonstersHands.tooltip_pzTextLower = " (scripts, boss, etc.) ne seront pas supprimés";
    itemBannedMonstersGhosts.tooltip_pzTextUpper = "Les ennemis faisant partie du niveau";
    itemBannedMonstersGhosts.tooltip_pzTextLower = " (scripts, boss, etc.) ne seront pas supprimés";
    itemBannedMonstersSpiders.tooltip_pzTextUpper = "Les ennemis faisant partie du niveau";
    itemBannedMonstersSpiders.tooltip_pzTextLower = " (scripts, boss, etc.) ne seront pas supprimés";
    itemBannedMonstersTinyCaleb.tooltip_pzTextUpper = "Les ennemis faisant partie du niveau";
    itemBannedMonstersTinyCaleb.tooltip_pzTextLower = " (scripts, boss, etc.) ne seront pas supprimés";
    itemBannedMonstersHellHounds.tooltip_pzTextUpper = "Les ennemis faisant partie du niveau";
    itemBannedMonstersHellHounds.tooltip_pzTextLower = " (scripts, boss, etc.) ne seront pas supprimés";
    itemBannedMonstersTchernobogHealth.tooltip_pzTextUpper = "";
    itemBannedMonstersTchernobogHealth.tooltip_pzTextLower = "Corrige le bug de débordement de santé de Tchernobog";

    menuBannedItems.Add(&itemBannedItemsTitle, false);
    menuBannedItems.Add(&itemBannedItemsFlare, true);
    menuBannedItems.Add(&itemBannedItemsShotgun, false);
    menuBannedItems.Add(&itemBannedItemsTommyGun, false);
    menuBannedItems.Add(&itemBannedItemsNapalm, false);
    menuBannedItems.Add(&itemBannedItemsTNT, false);
    menuBannedItems.Add(&itemBannedItemsSpray, false);
    menuBannedItems.Add(&itemBannedItemsTesla, false);
    menuBannedItems.Add(&itemBannedItemsLifeLeech, false);
    menuBannedItems.Add(&itemBannedItemsVoodoo, false);
    menuBannedItems.Add(&itemBannedItemsProxy, false);
    menuBannedItems.Add(&itemBannedItemsRemote, false);
    menuBannedItems.Add(&itemBannedItemsMedKit, false);
    menuBannedItems.Add(&itemBannedItemsLifeEssence, false);
    menuBannedItems.Add(&itemBannedItemsLifeSeed, false);
    menuBannedItems.Add(&itemBannedItemsSuperArmor, false);
    menuBannedItems.Add(&itemBannedItemsCrystalBall, false);
    menuBannedItems.Add(&itemBannedItemsJumpBoots, false);
    menuBannedItems.Add(&itemBannedItemsCloak, false);
    menuBannedItems.Add(&itemBannedItemsDeathMask, false);
    menuBannedItems.Add(&itemBannedItemsAkimbo, false);
    menuBannedItems.Add(&itemBannedItemsReflect, false);
    menuBannedItems.Add(&itemBloodQAV, false);
}

void SetupEpisodeMenu(void)
{
    menuEpisode.Add(&itemEpisodesTitle, false);
    int height;
    gMenuTextMgr.GetFontInfo(1, NULL, NULL, &height);
    int nOffset = 100;
    for (int i = 0; i < gEpisodeCount; i++)
    {
        EPISODEINFO *pEpisode = &gEpisodeInfo[i];
        if (!pEpisode->bloodbath || gGameOptions.nGameType != kGameTypeSinglePlayer)
            nOffset -= 10;
    }
    nOffset = max(min(nOffset, 55), 35);
    int j = 0;
    for (int i = 0; i < gEpisodeCount; i++)
    {
        EPISODEINFO *pEpisode = &gEpisodeInfo[i];
        if (!pEpisode->bloodbath || gGameOptions.nGameType != kGameTypeSinglePlayer)
        {
            if (j >= ARRAY_SSIZE(itemEpisodes))
                ThrowError("Trop d'épisodes INI à afficher (maximum : %d).\n", ARRAY_SSIZE(itemEpisodes));
            CGameMenuItemChain7F2F0 *pEpisodeItem = &itemEpisodes[j];
            pEpisodeItem->m_nFont = 1;
            pEpisodeItem->m_nX = 0;
            pEpisodeItem->m_nWidth = 320;
            pEpisodeItem->at20 = 1;
            pEpisodeItem->m_pzText = pEpisode->title;
            pEpisodeItem->m_nY = nOffset+(height+8)*j;
            pEpisodeItem->at34 = i;
            pEpisodeItem = &itemEpisodes[j];
            pEpisodeItem->at24 = &menuDifficulty;
            pEpisodeItem->at28 = 3;
            pEpisodeItem = &itemEpisodes[j];
            pEpisodeItem->bCanSelect = 1;
            pEpisodeItem->bEnable = 1;
            bool first = j == 0;
            menuEpisode.Add(&itemEpisodes[j], first);
            if (first)
                SetupLevelMenuItem(j);
            j++;
        }
    }

    if (j < 5) // if menu slots are not all filled, add space for user maps item
        itemUserMap.m_nY = 50+(height+8)*5;
    else
        itemUserMap.m_nY = nOffset+(height+8)*j;
    menuEpisode.Add(&itemUserMap, false);
    menuEpisode.Add(&itemBloodQAV, false);

    menuUserMap.Add(&itemUserMapTitle, true);
    menuUserMap.Add(&itemUserMapList, true);
}

void SetupMainMenu(void)
{
    menuMain.Add(&itemMainTitle, false);
    menuMain.Add(&itemMain1, true);
    if (gGameOptions.nGameType != kGameTypeSinglePlayer)
    {
        itemMain1.at24 = &menuNetStart;
        itemMain1.at28 = 2;
    }
    else
    {
        itemMain1.at24 = &menuEpisode;
        itemMain1.at28 = -1;
    }
    menuMain.Add(&itemMain2, false);
    menuMain.Add(&itemMain3, false);
    menuMain.Add(&itemMain4, false);
    menuMain.Add(&itemMain5, false);
    menuMain.Add(&itemMain6, false);
    menuMain.Add(&itemMain7, false);
    menuMain.Add(&itemBloodQAV, false);

#ifdef NETCODE_DISABLE
    itemMain2.bEnable = 0; // disable multiplayer menu item for non-netcode build
#endif
}

void SetupMainMenuWithSave(void)
{
    menuMainWithSave.Add(&itemMainSaveTitle, false);
    menuMainWithSave.Add(&itemMainSave1, true);
    if (gGameOptions.nGameType != kGameTypeSinglePlayer)
    {
        itemMainSave1.at24 = &menuNetStart;
        itemMainSave1.at28 = 2;
    }
    else
    {
        itemMainSave1.at24 = &menuEpisode;
        itemMainSave1.at28 = -1;
    }
    menuMainWithSave.Add(&itemMainSave2, false);
    menuMainWithSave.Add(&itemMainSave3, false);
    menuMainWithSave.Add(&itemMainSave4, false);
    menuMainWithSave.Add(&itemMainSave5, false);
    menuMainWithSave.Add(&itemMainSave6, false);
    menuMainWithSave.Add(&itemMainSave7, false);
    menuMainWithSave.Add(&itemMainSave8, false);
    menuMainWithSave.Add(&itemBloodQAV, false);

    itemMainSave3.bDisableForNet = itemMainSave3.bDisableForPermaDeath = 1;
    itemMainSave4.bDisableForNet = 1;
    itemMainSave5.bDisableForNet = 1;
    itemMainSave6.bDisableForNet = 1;
    itemMainSave3.bEnable = !gLockManualSaving; // disable save option in main menu if lock saving mode is set
}

void SetupFirstLaunchMenu(void)
{
    menuFirstLaunch.Add(&itemFirstLaunchInfo1, false);
    menuFirstLaunch.Add(&itemFirstLaunchInfo2, false);
    menuFirstLaunch.Add(&itemFirstLaunchVanilla, true);
    menuFirstLaunch.Add(&itemFirstLaunchNBlood, false);
    menuFirstLaunch.Add(&itemFirstLaunchNotBlood, false);
    itemFirstLaunchVanilla.tooltip_pzTextUpper = "Configure les options comme dans Blood DOS v1.21 et active le mode original";
    itemFirstLaunchNBlood.tooltip_pzTextUpper = "Configure les options comme dans NBlood";
    itemFirstLaunchNotBlood.tooltip_pzTextUpper = "Conserve les options par défaut de NotBlood";
    itemFirstLaunchNotBlood.tooltip_pzTextLower = "(choisissez cette option en cas de doute)";
}

void SetupNetStartMenu(void)
{
    bool oneEpisode = false;
    menuNetStart.Add(&itemNetStartTitle, false);
    menuNetStart.Add(&itemNetStart1, false);
    for (int i = 0; i < (oneEpisode ? 1 : 6); i++)
    {
        EPISODEINFO *pEpisode = &gEpisodeInfo[i];
        if (i < gEpisodeCount)
            itemNetStart2.Add(pEpisode->title, i == 0);
    }
    menuNetStart.Add(&itemNetStart2, false);
    menuNetStart.Add(&itemNetStart3, false);
    menuNetStart.Add(&itemNetStart4, false);
    menuNetStart.Add(&itemNetStart5, false);
    menuNetStart.Add(&itemNetStart6, false);
    menuNetStart.Add(&itemNetStart7, false);
    menuNetStart.Add(&itemNetStartBoolChaseView, false);
    menuNetStart.Add(&itemNetStartBoolHolstering, false);
    menuNetStart.Add(&itemNetStartBoolSecondWind, false);
    menuNetStart.Add(&itemNetStartBoolSpectatorMode, false);
    menuNetStart.Add(&itemNetStartBoolLagCompensation, false);
    menuNetStart.Add(&itemNetStart8, false);
    menuNetStart.Add(&itemNetStart8Load, false);
    menuNetStart.Add(&itemNetStart9, false);
    menuNetStart.Add(&itemNetStart10, false);
    menuNetStart.Add(&itemNetStart11, false);
    menuMultiUserItems.Add(&itemNetStartUserItemTitle, true);
    menuMultiUserItems.Add(&menuMultiUserItem, true);
    menuMultiUserItem.tooltip_pzTextUpper = "Utilisez la commande console cl_banned_item_save <preset_name>";
    menuMultiUserItem.tooltip_pzTextLower = "pour enregistrer les objets interdits dans un préréglage";
    menuMultiUserMaps.Add(&itemNetStartUserMapTitle, true);
    menuMultiUserMaps.Add(&menuMultiUserMap, true);

    menuNetworkGameMode.Add(&itemNetGameTitle, false);
    menuNetworkGameMode.Add(&itemNetGameMode, true);
    menuNetworkGameMode.Add(&itemNetGameSliderScoreLimit, false);
    menuNetworkGameMode.Add(&itemNetGameSliderTimeLimit, false);
    menuNetworkGameMode.Add(&itemNetGameSliderLivesLimit, false);
    menuNetworkGameMode.Add(&itemNetGameBoolExit, false);
    menuNetworkGameMode.Add(&itemNetGameBoolTeleFrag, false);
    menuNetworkGameMode.Add(&itemNetGameBoolSkillOverride, false);
    menuNetworkGameMode.Add(&itemNetGameBoolModelOverride, false);
    menuNetworkGameMode.Add(&itemNetGameBoolPlayerColors, false);
    menuNetworkGameMode.Add(&itemNetGameBoolTeamColors, false);
    menuNetworkGameMode.Add(&itemNetGameBoolFriendlyFire, false);
    menuNetworkGameMode.Add(&itemNetGameCycleKey, false);
    menuNetworkGameMode.Add(&itemNetGameCycleItemWeapon, false);
    menuNetworkGameMode.Add(&itemNetGameBoolAutoTeams, false);
    menuNetworkGameMode.Add(&itemNetGameBoolTeamFlags, false);
    menuNetworkGameMode.Add(&itemNetGameBoolJuggernaut, false);
    menuNetworkGameMode.Add(&itemNetGameCycleSpawnLocation, false);
    menuNetworkGameMode.Add(&itemNetGameCycleShowWeaponsOverride, false);
    menuNetworkGameMode.Add(&itemNetGameCycleShowWeaponsOverrideTeams, false);
    menuNetworkGameMode.Add(&itemNetGameCycleSpawnProtection, false);
    menuNetworkGameMode.Add(&itemNetGameCycleSpawnWeapon, false);
    menuNetworkGameMode.Add(&itemNetGameCycleMirrorModeOverride, false);
    menuNetworkGameMode.Add(&itemBloodQAV, false);
    itemNetGameSliderScoreLimit.tooltip_pzTextUpper = "Définit la limite de score";
    itemNetGameSliderScoreLimit.tooltip_pzTextLower = "(0 = aucune limite)";
    itemNetGameSliderTimeLimit.tooltip_pzTextUpper = "Définit la durée de la manche (en minutes)";
    itemNetGameSliderTimeLimit.tooltip_pzTextLower = "(0 = aucune limite)";
    itemNetGameSliderLivesLimit.tooltip_pzTextUpper = "Définit le nombre de réapparitions autorisées";
    itemNetGameSliderLivesLimit.tooltip_pzTextLower = "(0 = aucune limite)";
    itemNetGameBoolExit.tooltip_pzTextUpper = "Active ou désactive les interrupteurs de sortie du niveau";
    itemNetGameBoolTeleFrag.tooltip_pzTextUpper = "Active ou désactive les téléfrags";
    itemNetGameBoolSkillOverride.tooltip_pzTextUpper = "Active ou désactive le handicap de santé des joueurs";
    itemNetGameBoolSkillOverride.tooltip_pzTextLower = "(désactivé : utilise le réglage de difficulté)";
    itemNetGameBoolModelOverride.tooltip_pzTextUpper = "Définit le modèle de joueur pour tous";
    itemNetGameBoolModelOverride.tooltip_pzTextLower = "(s'applique à tous les joueurs de la manche)";
    itemNetGameBoolAutoTeams.tooltip_pzTextUpper = "Répartit automatiquement les joueurs en équipes";
    itemNetGameBoolPlayerColors.tooltip_pzTextUpper = "Autorise les couleurs de joueur non originales";
    itemNetGameBoolTeamColors.tooltip_pzTextUpper = "Distingue les joueurs par la couleur de leur équipe";
    itemNetGameBoolTeamFlags.tooltip_pzTextUpper = "Active ou désactive les drapeaux en mode équipes";
    itemNetGameBoolJuggernaut.tooltip_pzTextUpper = "Active ou désactive le mode Juggernaut";
    itemNetGameBoolJuggernaut.tooltip_pzTextLower = "(le Juggernaut obtient deux armes / dégâts ×4)";
    itemNetGameCycleSpawnLocation.tooltip_pzTextUpper = "Définit le comportement des lieux de réapparition";
    itemNetGameCycleShowWeaponsOverride.tooltip_pzTextUpper = "Définit l'affichage des armes pour tous les joueurs";
    itemNetGameCycleShowWeaponsOverride.tooltip_pzTextLower = "(s'applique à tous les joueurs de la manche)";
    itemNetGameCycleShowWeaponsOverrideTeams.tooltip_pzTextUpper = "Définit l'affichage des armes pour tous les joueurs";
    itemNetGameCycleShowWeaponsOverrideTeams.tooltip_pzTextLower = "(s'applique à tous les joueurs de la manche)";
    itemNetGameCycleSpawnProtection.tooltip_pzTextUpper = "Rend les joueurs invulnérables à leur réapparition";
    itemNetGameCycleMirrorModeOverride.tooltip_pzTextUpper = "Définit le mode miroir pour tous les joueurs";
    itemNetGameCycleMirrorModeOverride.tooltip_pzTextLower = "(s'applique à tous les joueurs de la manche)";

    menuNetworkGameMonsters.Add(&itemNetMonsterTitle, false);
    menuNetworkGameMonsters.Add(&itemNetMonsterSettings, true);
    menuNetworkGameMonsters.Add(&itemNetMonsterQuantity, false);
    menuNetworkGameMonsters.Add(&itemNetMonsterHealth, false);
    menuNetworkGameMonsters.Add(&itemNetMonsterSpeed, false);
    menuNetworkGameMonsters.Add(&itemNetMonsterBats, false);
    menuNetworkGameMonsters.Add(&itemNetMonsterRats, false);
    menuNetworkGameMonsters.Add(&itemNetMonsterFish, false);
    menuNetworkGameMonsters.Add(&itemNetMonsterHands, false);
    menuNetworkGameMonsters.Add(&itemNetMonsterGhosts, false);
    menuNetworkGameMonsters.Add(&itemNetMonsterSpiders, false);
    menuNetworkGameMonsters.Add(&itemNetMonsterTinyCaleb, false);
    menuNetworkGameMonsters.Add(&itemNetMonsterHellHounds, false);
    menuNetworkGameMonsters.Add(&itemNetMonsterRatsAttack, false);
    menuNetworkGameMonsters.Add(&itemNetMonsterMotherSpiderHealth, false);
    menuNetworkGameMonsters.Add(&itemNetMonsterTchernobogHealth, false);
    menuNetworkGameMonsters.Add(&itemBloodQAV, false);

    //////////////////////
    menuNetworkGameMutators.Add(&itemNetMutatorBoolQuadDamagePowerup, true);
    menuNetworkGameMutators.Add(&itemNetMutatorBoolBeastVision, false);
    menuNetworkGameMutators.Add(&itemNetMutatorDamageInvul, false);
    menuNetworkGameMutators.Add(&itemNetMutatorProjectileBehavior, false);
    menuNetworkGameMutators.Add(&itemNetMutatorNapalmFalloff, false);
    menuNetworkGameMutators.Add(&itemNetMutatorEnemyBehavior, false);
    menuNetworkGameMutators.Add(&itemNetMutatorBoolEnemyRandomTNT, false);
    menuNetworkGameMutators.Add(&itemNetMutatorWeaponsVer, false);
    menuNetworkGameMutators.Add(&itemNetMutatorBoolWeaponImpulseLimit, false);
    menuNetworkGameMutators.Add(&itemNetMutatorAmmoScale, false);
    menuNetworkGameMutators.Add(&itemNetMutatorSectorBehavior, false);
    menuNetworkGameMutators.Add(&itemNetMutatorEnemyHitscanProjectiles, false);
    menuNetworkGameMutators.Add(&itemNetMutatorPlayerHitscanProjectiles, false);
    menuNetworkGameMutators.Add(&itemNetMutatorGoreBehavior, false);
    menuNetworkGameMutators.Add(&itemNetMutatorGoreCollision, false);
    menuNetworkGameMutators.Add(&itemNetMutatorPlayerSpeed, false);
    menuNetworkGameMutators.Add(&itemNetMutatorPlayerWater, false);
    menuNetworkGameMutators.Add(&itemNetMutatorRandomizerMode, false);
    menuNetworkGameMutators.Add(&itemNetMutatorRandomizerSeed, false);
    menuNetworkGameMutators.Add(&itemBloodQAV, false);
    menuNetworkGameMutators.OrganizeItems(true, true, 4, false);
    itemNetMutatorBoolQuadDamagePowerup.tooltip_pzTextUpper = "Remplace le bonus Deux armes";
    itemNetMutatorBoolQuadDamagePowerup.tooltip_pzTextLower = "par le bonus Dégâts ×4 de Quake";
    itemNetMutatorBoolBeastVision.tooltip_pzTextLower = "Remplace l'effet de l'objet Vision bestiale";
    itemNetMutatorDamageInvul.tooltip_pzTextUpper = "Accorde une brève invulnérabilité";
    itemNetMutatorDamageInvul.tooltip_pzTextLower = "après des dégâts par balle, esprit ou Tesla";
    itemNetMutatorProjectileBehavior.tooltip_pzTextUpper = "Réduit les volumes de collision et améliore la précision des collisions";
    itemNetMutatorProjectileBehavior.tooltip_pzTextLower = "des projectiles du joueur";
    itemNetMutatorNapalmFalloff.tooltip_pzTextUpper = "Détermine si les projectiles de napalm sont";
    itemNetMutatorNapalmFalloff.tooltip_pzTextLower = "affectés par la gravité";
    itemNetMutatorEnemyBehavior.tooltip_pzTextUpper = "Corrige divers bugs d'origine liés aux ennemis";
    itemNetMutatorBoolEnemyRandomTNT.tooltip_pzTextUpper = "Donne aux sectaires une chance de";
    itemNetMutatorBoolEnemyRandomTNT.tooltip_pzTextLower = "lancer des projectiles aléatoires";
    itemNetMutatorWeaponsVer.tooltip_pzTextUpper = "Consultez readme.txt pour la liste complète";
    itemNetMutatorWeaponsVer.tooltip_pzTextLower = "des modifications apportées aux armes";
    itemNetMutatorBoolWeaponImpulseLimit.tooltip_pzTextUpper = "Corrige l'exploitation de dégâts lors de tirs";
    itemNetMutatorBoolWeaponImpulseLimit.tooltip_pzTextLower = "vers le bas à bout portant";
    itemNetMutatorAmmoScale.tooltip_pzTextUpper = "Modifie la quantité de munitions ramassées";
    itemNetMutatorSectorBehavior.tooltip_pzTextUpper = "Améliore la gestion des secteurs superposés";
    itemNetMutatorEnemyHitscanProjectiles.tooltip_pzTextUpper = "Fait tirer des projectiles aux ennemis utilisant des tirs instantanés";
#ifdef NOONE_EXTENSIONS
    itemNetMutatorEnemyHitscanProjectiles.tooltip_pzTextLower = "(non compatible avec les ennemis de xmapedit)";
#endif
    itemNetMutatorPlayerHitscanProjectiles.tooltip_pzTextUpper = "Remplace les tirs instantanés des armes par des projectiles";
    itemNetMutatorGoreBehavior.tooltip_pzTextUpper = "Augmente fortement les morceaux de corps et les particules";
    itemNetMutatorGoreCollision.tooltip_pzTextUpper = "Active ou désactive les collisions des morceaux de corps";
    itemNetMutatorGoreCollision.tooltip_pzTextLower = "(ne s'applique pas aux morceaux déjà présents)";
    itemNetMutatorPlayerSpeed.tooltip_pzTextUpper = "Modifie la vitesse du joueur";
    itemNetMutatorPlayerWater.tooltip_pzTextUpper = "Modifie la réserve d'oxygène";
    itemNetMutatorRandomizerMode.tooltip_pzTextUpper = "Définit le mode du générateur aléatoire";
    itemNetMutatorRandomizerSeed.tooltip_pzTextUpper = "Définit la graine du générateur aléatoire";
    itemNetMutatorRandomizerSeed.tooltip_pzTextLower = "Aucune graine = graine aléatoire à chaque fois";
    //////////////////////

    itemNetStart2.SetTextIndex(gMultiEpisodeInit != -1 ? gMultiEpisodeInit : 0);
    SetupLevelMenuItem(gMultiEpisodeInit != -1 ? gMultiEpisodeInit : 0);
    itemNetStart3.SetTextIndex(gMultiLevelInit != -1 ? gMultiLevelInit : 0);
    itemNetStart4.SetTextIndex(gMultiDiffInit != -1 ? gMultiDiffInit : 2);
    itemNetStart6.SetTextIndex(gMultiWeapons != -1 ? gMultiWeapons : 1);
    itemNetStart7.SetTextIndex(gMultiItems != -1 ? gMultiItems : 1);
    if (gMultiChaseView)
        itemNetStartBoolChaseView.at20 = 1;
    if (gMultiHolstering)
        itemNetStartBoolHolstering.at20 = 1;
    if (gMultiSecondWind > -1)
        itemNetStartBoolSecondWind.at20 = !!gMultiSecondWind;
    if (gMultiSpectating)
        itemNetStartBoolSpectatorMode.at20 = 1;

    itemNetGameMode.SetTextIndex(gMultiModeInit != -1 ? gMultiModeInit : 1);
    itemNetGameSliderScoreLimit.nValue = gMultiScoreLimit != -1 ? gMultiScoreLimit : itemNetGameSliderScoreLimit.nValue;
    itemNetGameSliderLivesLimit.nValue = gMultiScoreLimit != -1 ? gMultiScoreLimit : itemNetGameSliderLivesLimit.nValue;
    itemNetGameSliderTimeLimit.nValue = gMultiTimeLimit != -1 ? gMultiTimeLimit : itemNetGameSliderTimeLimit.nValue;
    if (gMultiModeNoExit)
        itemNetGameBoolExit.at20 = 0;
    itemNetGameBoolAutoTeams.at20 = !gPlayerTeamPreference;
    if (gMultiModeNoFlag)
        itemNetGameBoolTeamFlags.at20 = 0;
    itemNetGameCycleSpawnLocation.SetTextIndex(gMultiSpawnLocation != -1 ? gMultiSpawnLocation : 1);
    itemNetGameCycleShowWeaponsOverride.SetTextIndex(1);
    itemNetGameCycleShowWeaponsOverrideTeams.SetTextIndex(1);
    itemNetGameCycleSpawnProtection.SetTextIndex(gMultiSpawnProtection != -1 ? gMultiSpawnProtection : 0);
    SetNetGameMode(&itemNetGameMode); // hide friendly fire/keys menu items depending on game mode

    itemNetMonsterSettings.SetTextIndex(gMultiMonsters != -1 ? gMultiMonsters : 0);
    SetNetMonsterMenu(NULL);

    ///////
    itemNetMutatorBoolQuadDamagePowerup.at20 = !!gQuadDamagePowerup;
    itemNetMutatorBoolBeastVision.at20 = !!gBeastVision;
    itemNetMutatorDamageInvul.m_nFocus = gDamageInvul % ARRAY_SSIZE(pzDamageInvulBehaviorStrings);
    itemNetMutatorProjectileBehavior.m_nFocus = gProjectileBehavior % ARRAY_SSIZE(pzProjectileBehaviorStrings);
    itemNetMutatorNapalmFalloff.at20 = !!gNapalmFalloff;
    itemNetMutatorEnemyBehavior.m_nFocus = gEnemyBehavior % ARRAY_SSIZE(pzEnemyBehaviorStrings);
    itemNetMutatorBoolEnemyRandomTNT.at20 = !!gEnemyRandomTNT;
    itemNetMutatorWeaponsVer.m_nFocus = gWeaponsVer % ARRAY_SSIZE(pzWeaponsVersionStrings);
    itemNetMutatorBoolWeaponImpulseLimit.at20 = !!gWeaponImpulseLimit;
    itemNetMutatorAmmoScale.m_nFocus = gAmmoScale % ARRAY_SSIZE(pzAmmoScaleStrings);
    itemNetMutatorSectorBehavior.at20 = !!gSectorBehavior;
    itemNetMutatorEnemyHitscanProjectiles.m_nFocus = gEnemyHitscanProjectiles % ARRAY_SSIZE(pzHitscanProjectilesStrings);
    itemNetMutatorPlayerHitscanProjectiles.m_nFocus = gPlayerHitscanProjectiles % ARRAY_SSIZE(pzHitscanProjectilesStrings);
    itemNetMutatorGoreBehavior.m_nFocus = gGoreBehavior % ARRAY_SSIZE(pzGoreBehaviorStrings);
    itemNetMutatorGoreCollision.m_nFocus = gGoreCollision % ARRAY_SSIZE(pzGoreCollisionStrings);
    itemNetMutatorPlayerSpeed.m_nFocus = gPlayerModSpeed % ARRAY_SSIZE(pzPlayerSpeeds);
    itemNetMutatorPlayerWater.m_nFocus = gPlayerModWaterOxygen % ARRAY_SSIZE(pzPlayerWater);
    itemNetMutatorRandomizerMode.m_nFocus = gRandomizerMode % ARRAY_SSIZE(pzRandomizerModeStrings);
    Bstrncpy(szRandomizerSeedMenu, gzRandomizerSeed, sizeof(gPacketStartGame.szRandomizerSeed));
    ///////

    menuNetStart.Add(&itemBloodQAV, false);
}

void SetupSaveGameMenu(void)
{
    menuSaveGame.Add(&itemSaveTitle, false);
    menuSaveGame.Add(&itemSaveGame0, true);
    menuSaveGame.Add(&itemSaveGame1, false);
    menuSaveGame.Add(&itemSaveGame2, false);
    menuSaveGame.Add(&itemSaveGame3, false);
    menuSaveGame.Add(&itemSaveGame4, false);
    menuSaveGame.Add(&itemSaveGame5, false);
    menuSaveGame.Add(&itemSaveGame6, false);
    menuSaveGame.Add(&itemSaveGame7, false);
    menuSaveGame.Add(&itemSaveGame8, false);
    menuSaveGame.Add(&itemSaveGame9, false);
    menuSaveGame.Add(&itemSaveGameQuick, false);
    menuSaveGame.Add(&itemSaveGameAutosaveStart, false);
    menuSaveGame.Add(&itemSaveGameAutosaveKey, false);
    menuSaveGame.Add(&itemSaveGamePic, false);
    menuSaveGame.Add(&itemBloodQAV, false);

    itemSaveGame0.at2c = &itemSaveGamePic;
    if (!strcmp(strRestoreGameStrings[kLoadSaveSlot0], "<Empty>"))
        itemSaveGame0.at37 = 1;

    itemSaveGame1.at2c = &itemSaveGamePic;
    if (!strcmp(strRestoreGameStrings[kLoadSaveSlot1], "<Empty>"))
        itemSaveGame1.at37 = 1;

    itemSaveGame2.at2c = &itemSaveGamePic;
    if (!strcmp(strRestoreGameStrings[kLoadSaveSlot2], "<Empty>"))
        itemSaveGame2.at37 = 1;

    itemSaveGame3.at2c = &itemSaveGamePic;
    if (!strcmp(strRestoreGameStrings[kLoadSaveSlot3], "<Empty>"))
        itemSaveGame3.at37 = 1;

    itemSaveGame4.at2c = &itemSaveGamePic;
    if (!strcmp(strRestoreGameStrings[kLoadSaveSlot4], "<Empty>"))
        itemSaveGame4.at37 = 1;

    itemSaveGame5.at2c = &itemSaveGamePic;
    if (!strcmp(strRestoreGameStrings[kLoadSaveSlot5], "<Empty>"))
        itemSaveGame5.at37 = 1;

    itemSaveGame6.at2c = &itemSaveGamePic;
    if (!strcmp(strRestoreGameStrings[kLoadSaveSlot6], "<Empty>"))
        itemSaveGame6.at37 = 1;

    itemSaveGame7.at2c = &itemSaveGamePic;
    if (!strcmp(strRestoreGameStrings[kLoadSaveSlot7], "<Empty>"))
        itemSaveGame7.at37 = 1;

    itemSaveGame8.at2c = &itemSaveGamePic;
    if (!strcmp(strRestoreGameStrings[kLoadSaveSlot8], "<Empty>"))
        itemSaveGame8.at37 = 1;

    itemSaveGame9.at2c = &itemSaveGamePic;
    if (!strcmp(strRestoreGameStrings[kLoadSaveSlot9], "<Empty>"))
        itemSaveGame9.at37 = 1;

    itemSaveGameQuick.at2c = &itemSaveGamePic;
    itemSaveGameAutosaveStart.at2c = &itemSaveGamePic;
    itemSaveGameAutosaveKey.at2c = &itemSaveGamePic;

    itemSaveGameQuick.bEnable = 0; // don't let these save slots be selectable
    itemSaveGameAutosaveStart.bEnable = 0;
    itemSaveGameAutosaveStart.bNoDraw = gAutosave == 0;
    itemSaveGameAutosaveKey.bEnable = 0;
    itemSaveGameAutosaveKey.bNoDraw = gAutosave != 2;
}

void SetupLoadGameMenu(void)
{
    menuLoadGame.Add(&itemLoadTitle, false);
    menuLoadGame.Add(&itemLoadGame0, true);
    menuLoadGame.Add(&itemLoadGame1, false);
    menuLoadGame.Add(&itemLoadGame2, false);
    menuLoadGame.Add(&itemLoadGame3, false);
    menuLoadGame.Add(&itemLoadGame4, false);
    menuLoadGame.Add(&itemLoadGame5, false);
    menuLoadGame.Add(&itemLoadGame6, false);
    menuLoadGame.Add(&itemLoadGame7, false);
    menuLoadGame.Add(&itemLoadGame8, false);
    menuLoadGame.Add(&itemLoadGame9, false);
    menuLoadGame.Add(&itemLoadGameQuick, false);
    menuLoadGame.Add(&itemLoadGameAutosaveStart, false);
    menuLoadGame.Add(&itemLoadGameAutosaveKey, false);
    menuLoadGame.Add(&itemLoadGamePic, false);
    itemLoadGamePic.at28 = gMenuPicnum;
    itemLoadGame0.at35 = 0;
    itemLoadGame1.at35 = 0;
    itemLoadGame2.at35 = 0;
    itemLoadGame3.at35 = 0;
    itemLoadGame4.at35 = 0;
    itemLoadGame5.at35 = 0;
    itemLoadGame6.at35 = 0;
    itemLoadGame7.at35 = 0;
    itemLoadGame8.at35 = 0;
    itemLoadGame9.at35 = 0;
    itemLoadGameQuick.at35 = 0;
    itemLoadGameAutosaveStart.at35 = 0;
    itemLoadGameAutosaveKey.at35 = 0;
    itemLoadGameAutosaveStart.bEnable = gAutosave != 0; // remove autosave slots if autosaves are disabled
    itemLoadGameAutosaveStart.bNoDraw = gAutosave == 0;
    itemLoadGameAutosaveKey.bEnable = gAutosave == 2;
    itemLoadGameAutosaveKey.bNoDraw = gAutosave != 2;
    itemLoadGame0.at2c = &itemLoadGamePic;
    itemLoadGame1.at2c = &itemLoadGamePic;
    itemLoadGame2.at2c = &itemLoadGamePic;
    itemLoadGame3.at2c = &itemLoadGamePic;
    itemLoadGame4.at2c = &itemLoadGamePic;
    itemLoadGame5.at2c = &itemLoadGamePic;
    itemLoadGame6.at2c = &itemLoadGamePic;
    itemLoadGame7.at2c = &itemLoadGamePic;
    itemLoadGame8.at2c = &itemLoadGamePic;
    itemLoadGame9.at2c = &itemLoadGamePic;
    itemLoadGameQuick.at2c = &itemLoadGamePic;
    itemLoadGameAutosaveStart.at2c = &itemLoadGamePic;
    itemLoadGameAutosaveKey.at2c = &itemLoadGamePic;
    menuLoadGame.Add(&itemBloodQAV, false);
}

void SetupQuitMenu(void)
{
    menuQuit.Add(&itemQuitTitle, false);
    menuQuit.Add(&itemQuitText1, false);
    menuQuit.Add(&itemQuitYesNo, true);
    menuQuit.Add(&itemBloodQAV, false);

    menuRestart.Add(&itemRestartTitle, false);
    menuRestart.Add(&itemRestartText1, false);
    menuRestart.Add(&itemRestartYesNo, true);
    menuRestart.Add(&itemBloodQAV, false);
}

void SetupHelpMenu(void)
{
    menuHelp.Add(&itemHelp4QAV, true);
    menuHelp.Add(&itemHelp5QAV, false);
    menuHelp.Add(&itemHelp3QAV, false);
    menuHelp.Add(&itemHelp3BQAV, false);
    itemHelp4QAV.bEnable = 1;
    itemHelp4QAV.bNoDraw = 1;
    itemHelp5QAV.bEnable = 1;
    itemHelp5QAV.bNoDraw = 1;
    itemHelp3QAV.bEnable = 1;
    itemHelp3QAV.bNoDraw = 1;
    itemHelp3BQAV.bEnable = 1;
    itemHelp3BQAV.bNoDraw = 1;
}

void SetupCreditsMenu(void)
{
    menuCredits.Add(&itemCreditsQAV, true);
    itemCreditsQAV.bEnable = 1;
    itemCreditsQAV.bNoDraw = 1;
}

void SetupOptionsMenu(void)
{
    menuOptions.Add(&itemOptionsTitle, false);
    menuOptions.Add(&itemOptionsChainGame, true);
    menuOptions.Add(&itemOptionsChainDisplay, false);
    menuOptions.Add(&itemOptionsChainSound, false);
    menuOptions.Add(&itemOptionsChainPlayer, false);
    menuOptions.Add(&itemOptionsChainControl, false);
    menuOptions.Add(&itemOptionsChainMutators, false);
    menuOptions.Add(&itemBloodQAV, false);

    menuOptionsGame.Add(&itemOptionsGameTitle, false);
    menuOptionsGame.Add(&itemOptionsGameCycleAutoAim, true);
    menuOptionsGame.Add(&itemOptionsGameSliderAutoAimRange, false);
    menuOptionsGame.Add(&itemOptionsGameBoolAutoRun, false);
    menuOptionsGame.Add(&itemOptionsGameWeaponSwitch, false);
    menuOptionsGame.Add(&itemOptionsGameWeaponFastSwitch, false);
    menuOptionsGame.Add(&itemOptionsGameAutosaveMode, false);
    menuOptionsGame.Add(&itemOptionsGameLockSaving, false);
    menuOptionsGame.Add(&itemOptionsGameRestoreLastSave, false);
    menuOptionsGame.Add(&itemOptionsGameBoolVanillaMode, false);
    itemOptionsGameSliderAutoAimRange.bDisableForNet = 1;
    itemOptionsGameLockSaving.bDisableForNet = 1;
    itemOptionsGameBoolVanillaMode.bDisableForNet = 1;
    itemOptionsGameSliderAutoAimRange.tooltip_pzTextUpper = "Définit le modificateur d'angle de la visée automatique";
    itemOptionsGameSliderAutoAimRange.tooltip_pzTextLower = "(solo uniquement)";
    itemOptionsGameWeaponFastSwitch.tooltip_pzTextUpper = "Autorise le changement d'arme pendant que";
    itemOptionsGameWeaponFastSwitch.tooltip_pzTextLower = "l'arme est abaissée ou relevée";
    itemOptionsGameAutosaveMode.tooltip_pzTextUpper = "Définit quand la sauvegarde automatique se déclenche";
    itemOptionsGameLockSaving.tooltip_pzTextUpper = "Désactive les sauvegardes manuelles et leur exploitation";
    itemOptionsGameRestoreLastSave.tooltip_pzTextUpper = "Propose de reprendre la dernière sauvegarde après la mort";
    itemOptionsGameBoolVanillaMode.tooltip_pzTextUpper = "Désactive toutes les fonctions et tous les modificateurs non originaux";
    itemOptionsGameBoolVanillaMode.tooltip_pzTextLower = "et rétablit les bugs (compatibilité Blood DOS v1.21)";

    //////////////////////
    menuOptionsGameMutators.Add(&itemMutatorBoolQuadDamagePowerup, true);
    menuOptionsGameMutators.Add(&itemMutatorCycleBeastVisionReplacement, false);
    menuOptionsGameMutators.Add(&itemMutatorDamageInvul, false);
    menuOptionsGameMutators.Add(&itemMutatorProjectileBehavior, false);
    menuOptionsGameMutators.Add(&itemMutatorNapalmFalloff, false);
    menuOptionsGameMutators.Add(&itemMutatorEnemyBehavior, false);
    menuOptionsGameMutators.Add(&itemMutatorBoolEnemyRandomTNT, false);
    menuOptionsGameMutators.Add(&itemMutatorWeaponsVer, false);
    menuOptionsGameMutators.Add(&itemMutatorBoolImpulseLimit, false);
    menuOptionsGameMutators.Add(&itemMutatorAmmoScale, false);
    menuOptionsGameMutators.Add(&itemMutatorSectorBehavior, false);
    menuOptionsGameMutators.Add(&itemMutatorEnemyHitscanProjectiles, false);
    menuOptionsGameMutators.Add(&itemMutatorPlayerHitscanProjectiles, false);
    menuOptionsGameMutators.Add(&itemMutatorGoreBehavior, false);
    menuOptionsGameMutators.Add(&itemMutatorGoreCollision, false);
    menuOptionsGameMutators.Add(&itemMutatorPlayerSpeed, false);
    menuOptionsGameMutators.Add(&itemMutatorPlayerWater, false);
    menuOptionsGameMutators.Add(&itemMutatorRandomizerMode, false);
    menuOptionsGameMutators.Add(&itemMutatorRandomizerSeed, false);
    menuOptionsGameMutators.Add(&itemBloodQAV, false);
    menuOptionsGameMutators.OrganizeItems(true, true, 4, false);
    itemOptionsChainMutators.bDisableForNet = 1;
    itemMutatorBoolQuadDamagePowerup.tooltip_pzTextUpper = "Remplace le bonus Deux armes";
    itemMutatorBoolQuadDamagePowerup.tooltip_pzTextLower = "par le bonus Dégâts ×4 de Quake";
    itemMutatorCycleBeastVisionReplacement.tooltip_pzTextUpper = "Remplace l'effet de l'objet Vision bestiale";
    itemMutatorDamageInvul.tooltip_pzTextUpper = "Accorde une brève invulnérabilité";
    itemMutatorDamageInvul.tooltip_pzTextLower = "après des dégâts par balle, esprit ou Tesla";
    itemMutatorProjectileBehavior.tooltip_pzTextUpper = "Réduit les volumes de collision et améliore la précision des collisions";
    itemMutatorProjectileBehavior.tooltip_pzTextLower = "des projectiles du joueur";
    itemMutatorNapalmFalloff.tooltip_pzTextUpper = "Détermine si les projectiles de napalm sont";
    itemMutatorNapalmFalloff.tooltip_pzTextLower = "affectés par la gravité";
    itemMutatorEnemyBehavior.tooltip_pzTextUpper = "Corrige divers bugs d'origine liés aux ennemis";
    itemMutatorBoolEnemyRandomTNT.tooltip_pzTextUpper = "Donne aux sectaires une chance de";
    itemMutatorBoolEnemyRandomTNT.tooltip_pzTextLower = "lancer des projectiles aléatoires";
    itemMutatorWeaponsVer.tooltip_pzTextUpper = "Consultez readme.txt pour la liste complète";
    itemMutatorWeaponsVer.tooltip_pzTextLower = "des modifications apportées aux armes";
    itemMutatorBoolImpulseLimit.tooltip_pzTextUpper = "Corrige l'exploitation de dégâts lors de tirs";
    itemMutatorBoolImpulseLimit.tooltip_pzTextLower = "vers le bas à bout portant";
    itemMutatorAmmoScale.tooltip_pzTextUpper = "Modifie la quantité de munitions ramassées";
    itemMutatorSectorBehavior.tooltip_pzTextUpper = "Améliore la gestion des secteurs superposés";
    itemMutatorEnemyHitscanProjectiles.tooltip_pzTextUpper = "Fait tirer des projectiles aux ennemis utilisant des tirs instantanés";
#ifdef NOONE_EXTENSIONS
    itemMutatorEnemyHitscanProjectiles.tooltip_pzTextLower = "(non compatible avec les ennemis de xmapedit)";
#endif
    itemMutatorPlayerHitscanProjectiles.tooltip_pzTextUpper = "Remplace les tirs instantanés des armes par des projectiles";
    itemMutatorGoreBehavior.tooltip_pzTextUpper = "Augmente fortement les morceaux de corps et les particules";
    itemMutatorGoreCollision.tooltip_pzTextUpper = "Active ou désactive les collisions des morceaux de corps";
    itemMutatorGoreCollision.tooltip_pzTextLower = "(ne s'applique pas aux morceaux déjà présents)";
    itemMutatorPlayerSpeed.tooltip_pzTextUpper = "Modifie la vitesse du joueur";
    itemMutatorPlayerWater.tooltip_pzTextUpper = "Modifie la réserve d'oxygène";
    itemMutatorRandomizerMode.tooltip_pzTextUpper = "Définit le mode du générateur aléatoire";
    itemMutatorRandomizerSeed.tooltip_pzTextUpper = "Définit la graine du générateur aléatoire";
    itemMutatorRandomizerSeed.tooltip_pzTextLower = "Aucune graine = graine aléatoire à chaque fois";
    /////////////////////

    menuOptionsGame.Add(&itemBloodQAV, false);
    itemOptionsGameCycleAutoAim.m_nFocus = gAutoAim;
    itemOptionsGameSliderAutoAimRange.nValue = gAutoAimRange;
    itemOptionsGameBoolAutoRun.at20 = !!gAutoRun;
    itemOptionsGameWeaponSwitch.m_nFocus = gWeaponSwitch % ARRAY_SSIZE(pzWeaponSwitchStrings);
    itemOptionsGameWeaponFastSwitch.at20 = !!gWeaponFastSwitch;
    itemOptionsGameAutosaveMode.m_nFocus = gAutosave % ARRAY_SSIZE(pzAutosaveModeStrings);
    itemOptionsGameLockSaving.at20 = !!gLockManualSaving;
    itemOptionsGameRestoreLastSave.at20 = !!gRestoreLastSave;
    itemOptionsGameBoolVanillaMode.m_nFocus = gVanilla % ARRAY_SSIZE(pzVanillaModeStrings);
    SetGameVanillaMode(gVanilla); // enable/disable menu items depending on current vanilla mode state

    ///////
    itemMutatorBoolQuadDamagePowerup.at20 = !!gQuadDamagePowerup;
    itemMutatorCycleBeastVisionReplacement.m_nFocus = gBeastVision % ARRAY_SSIZE(pzBeastVisionReplacementStrings);
    itemMutatorDamageInvul.m_nFocus = gDamageInvul % ARRAY_SSIZE(pzDamageInvulBehaviorStrings);
    itemMutatorProjectileBehavior.m_nFocus = gProjectileBehavior % ARRAY_SSIZE(pzProjectileBehaviorStrings);
    itemMutatorNapalmFalloff.at20 = !!gNapalmFalloff;
    itemMutatorEnemyBehavior.m_nFocus = gEnemyBehavior % ARRAY_SSIZE(pzEnemyBehaviorStrings);
    itemMutatorBoolEnemyRandomTNT.at20 = !!gEnemyRandomTNT;
    itemMutatorWeaponsVer.m_nFocus = gWeaponsVer % ARRAY_SSIZE(pzWeaponsVersionStrings);
    itemMutatorBoolImpulseLimit.at20 = !!gWeaponImpulseLimit;
    itemMutatorAmmoScale.m_nFocus = gAmmoScale % ARRAY_SSIZE(pzAmmoScaleStrings);
    itemMutatorSectorBehavior.at20 = !!gSectorBehavior;
    itemMutatorEnemyHitscanProjectiles.m_nFocus = gEnemyHitscanProjectiles % ARRAY_SSIZE(pzHitscanProjectilesStrings);
    itemMutatorPlayerHitscanProjectiles.m_nFocus = gPlayerHitscanProjectiles % ARRAY_SSIZE(pzHitscanProjectilesStrings);
    itemMutatorGoreBehavior.m_nFocus = gGoreBehavior % ARRAY_SSIZE(pzGoreBehaviorStrings);
    itemMutatorGoreCollision.m_nFocus = gGoreCollision % ARRAY_SSIZE(pzGoreCollisionStrings);
    itemMutatorPlayerSpeed.m_nFocus = gPlayerModSpeed % ARRAY_SSIZE(pzPlayerSpeeds);
    itemMutatorPlayerWater.m_nFocus = gPlayerModWaterOxygen % ARRAY_SSIZE(pzPlayerWater);
    itemMutatorRandomizerMode.m_nFocus = gRandomizerMode % ARRAY_SSIZE(pzRandomizerModeStrings);
    Bstrncpy(szRandomizerSeedMenu, gzRandomizerSeed, sizeof(szRandomizerSeedMenu));
    ///////

    menuOptionsDisplay.Add(&itemOptionsDisplayTitle, false);
    menuOptionsDisplay.Add(&itemOptionsDisplayColor, true);
    menuOptionsDisplay.Add(&itemOptionsDisplayMode, false);
    menuOptionsDisplay.Add(&itemOptionsDisplayView, false);
    menuOptionsDisplay.Add(&itemOptionsDisplaySliderDetail, false);
    menuOptionsDisplay.Add(&itemOptionsDisplayBoolVoxels, false);
    menuOptionsDisplay.Add(&itemOptionsDisplayCrosshair, false);
    menuOptionsDisplay.Add(&itemOptionsDisplayLevelStats, false);
    menuOptionsDisplay.Add(&itemOptionsDisplayLevelStatsOnAutomap, false);
    menuOptionsDisplay.Add(&itemOptionsDisplayPowerup, false);
    menuOptionsDisplay.Add(&itemOptionsDisplayBoolShowMapTitle, false);
    menuOptionsDisplay.Add(&itemOptionsDisplayBoolMessages, false);
    menuOptionsDisplay.Add(&itemOptionsDisplayBoolWidescreen, false);
    menuOptionsDisplay.Add(&itemOptionsDisplayWeaponSelect, false);
    menuOptionsDisplay.Add(&itemOptionsDisplayFOV, false);
    menuOptionsDisplay.Add(&itemBloodQAV, false);
    itemOptionsDisplayBoolVoxels.at20 = usevoxels;
    itemOptionsDisplayCrosshair.m_nFocus = gAimReticle % ARRAY_SSIZE(pzCrosshairStrings);
    itemOptionsDisplayLevelStats.m_nFocus = gLevelStats % ARRAY_SSIZE(pzStatsPowerupRatioStrings);
    itemOptionsDisplayLevelStatsOnAutomap.at20 = gLevelStatsOnlyOnMap;
    itemOptionsDisplayLevelStatsOnAutomap.bEnable = !!gLevelStats;
    itemOptionsDisplayBoolShowMapTitle.at20 = gShowMapTitle;
    itemOptionsDisplayBoolMessages.at20 = gMessageState;
    itemOptionsDisplayBoolWidescreen.at20 = r_usenewaspect;
    itemOptionsDisplayWeaponSelect.m_nFocus = gShowWeaponSelect % ARRAY_SSIZE(pzWeaponSelectStrings);

    menuOptionsDisplayMode.Add(&itemOptionsDisplayModeTitle, false);
    menuOptionsDisplayMode.Add(&itemOptionsDisplayModeResolution, true);
    // prepare video setup
    for (int i = 0; i < validmodecnt; ++i)
    {
        int j;
        for (j = 0; j < gResolutionNum; ++j)
        {
            if (validmode[i].xdim == gResolution[j].xdim && validmode[i].ydim == gResolution[j].ydim)
            {
                gResolution[j].flags |= validmode[i].fs ? RES_FS : RES_WIN;
                Bsnprintf(gResolution[j].name, MAXRESOLUTIONSTRINGLENGTH, "%d x %d%s", gResolution[j].xdim, gResolution[j].ydim, (gResolution[j].flags & RES_FS) ? "" : "Fenêtré");
                gResolutionName[j] = gResolution[j].name;
                if (validmode[i].bpp > gResolution[j].bppmax)
                    gResolution[j].bppmax = validmode[i].bpp;
                break;
            }
        }

        if (j == gResolutionNum) // no match found
        {
            gResolution[j].xdim = validmode[i].xdim;
            gResolution[j].ydim = validmode[i].ydim;
            gResolution[j].bppmax = validmode[i].bpp;
            gResolution[j].flags = validmode[i].fs ? RES_FS : RES_WIN;
            Bsnprintf(gResolution[j].name, MAXRESOLUTIONSTRINGLENGTH, "%d x %d%s", gResolution[j].xdim, gResolution[j].ydim, (gResolution[j].flags & RES_FS) ? "" : "Fenêtré");
            gResolutionName[j] = gResolution[j].name;
            ++gResolutionNum;
        }
    }
    SetupVideoModeMenu(NULL);
    itemOptionsDisplayModeResolution.SetTextArray(gResolutionName, gResolutionNum, 0);
#ifdef USE_OPENGL
    menuOptionsDisplayMode.Add(&itemOptionsDisplayModeRenderer, false);
    menuOptionsDisplayMode.Add(&itemOptionsDisplayModePolymost, false);
#endif
    menuOptionsDisplayMode.Add(&itemOptionsDisplayModeFullscreen, false);
#ifdef USE_OPENGL
    menuOptionsDisplayMode.Add(&itemOptionsDisplayModeVSync, false);
#endif
    menuOptionsDisplayMode.Add(&itemOptionsDisplayModeFrameLimit, false);
    menuOptionsDisplayMode.Add(&itemOptionsDisplayModeApply, false);
    menuOptionsDisplayMode.Add(&itemBloodQAV, false);

#ifdef USE_OPENGL
    itemOptionsDisplayModeRenderer.pPreDrawCallback = PreDrawVideoModeMenu;
    itemOptionsDisplayModePolymost.bEnable = videoGetRenderMode() == REND_POLYMOST;
#endif
    itemOptionsDisplayModeFullscreen.pPreDrawCallback = PreDrawVideoModeMenu;

    menuOptionsDisplayColor.Add(&itemOptionsDisplayColorTitle, false);
    menuOptionsDisplayColor.Add(&itemOptionsDisplayColorPaletteCustom, true);
    menuOptionsDisplayColor.Add(&itemOptionsDisplayColorPaletteCIEDE2000, false);
    menuOptionsDisplayColor.Add(&itemOptionsDisplayColorPaletteGrayscale, false);
    menuOptionsDisplayColor.Add(&itemOptionsDisplayColorPaletteInvert, false);
    menuOptionsDisplayColor.Add(&itemOptionsDisplayColorGamma, false);
    menuOptionsDisplayColor.Add(&itemOptionsDisplayColorContrast, false);
    menuOptionsDisplayColor.Add(&itemOptionsDisplayColorSaturation, false);
    menuOptionsDisplayColor.Add(&itemOptionsDisplayColorVisibility, false);
    menuOptionsDisplayColor.Add(&itemOptionsDisplayColorReset, false);
    menuOptionsDisplayColor.Add(&itemBloodQAV, false);

    itemOptionsDisplayColorPaletteCustom.m_nFocus = gCustomPalette % ARRAY_SSIZE(srcCustomPaletteStr);
    itemOptionsDisplayColorPaletteCIEDE2000.at20 = gCustomPaletteCIEDE2000;
    itemOptionsDisplayColorPaletteGrayscale.at20 = gCustomPaletteGrayscale;
    itemOptionsDisplayColorPaletteInvert.m_nFocus = gCustomPaletteInvert % ARRAY_SSIZE(pzInvertPaletteStrings);
    itemOptionsDisplayColorContrast.pPreDrawCallback = PreDrawDisplayColor;
    itemOptionsDisplayColorSaturation.pPreDrawCallback = PreDrawDisplayColor;

    menuOptionsDisplayView.Add(&itemOptionsDisplayViewTitle, false);
    menuOptionsDisplayView.Add(&itemOptionsDisplayViewHudSize, true);
    menuOptionsDisplayView.Add(&itemOptionsDisplayViewHudRatio, false);
    menuOptionsDisplayView.Add(&itemOptionsDisplayViewBoolCenterHoriz, false);
    menuOptionsDisplayView.Add(&itemOptionsDisplayViewBoolSlopeTilting, false);
    menuOptionsDisplayView.Add(&itemOptionsDisplayViewBoolViewBobbing, false);
    menuOptionsDisplayView.Add(&itemOptionsDisplayViewBoolViewSwaying, false);
    menuOptionsDisplayView.Add(&itemOptionsDisplayViewWeaponSwaying, false);
    menuOptionsDisplayView.Add(&itemOptionsDisplayViewWeaponInterpolation, false);
    menuOptionsDisplayView.Add(&itemOptionsDisplayViewBoolInterpolation, false);
    menuOptionsDisplayView.Add(&itemOptionsDisplayViewBoolLevelCompleteTime, false);
    menuOptionsDisplayView.Add(&itemOptionsDisplayViewSecretMessageStyle, false);
    menuOptionsDisplayView.Add(&itemOptionsDisplayViewMirrorMode, false);
    menuOptionsDisplayView.Add(&itemOptionsDisplayViewWeatherEffect, false);
    menuOptionsDisplayView.Add(&itemOptionsDisplayViewBoolSlowRoomFlicker, false);
    menuOptionsDisplayView.Add(&itemBloodQAV, false);
    itemOptionsDisplayViewMirrorMode.bDisableForNet = 1;
    itemOptionsDisplayViewBoolSlopeTilting.tooltip_pzTextUpper = "";
    itemOptionsDisplayViewBoolSlopeTilting.tooltip_pzTextLower = "Incline la vue lorsque vous regardez une pente";
    itemOptionsDisplayViewWeaponInterpolation.tooltip_pzTextUpper = "";
    itemOptionsDisplayViewWeaponInterpolation.tooltip_pzTextLower = "Interpole les animations d'armes QAV (expérimental)";
    itemOptionsDisplayViewWeaponSwaying.tooltip_pzTextUpper = "";
    itemOptionsDisplayViewWeaponSwaying.tooltip_pzTextLower = "Définit le balancement des armes (v1.0x modifie le comportement des sectaires à la Thompson)";
    itemOptionsDisplayViewBoolInterpolation.tooltip_pzTextUpper = "";
    itemOptionsDisplayViewBoolInterpolation.tooltip_pzTextLower = "Définit la méthode d'interpolation (originale/entiers ou moderne/flottants)";
    itemOptionsDisplayViewSecretMessageStyle.tooltip_pzTextUpper = "";
    itemOptionsDisplayViewSecretMessageStyle.tooltip_pzTextLower = "Définit le style d'affichage des secrets";
    itemOptionsDisplayViewWeatherEffect.tooltip_pzTextUpper = "";
    itemOptionsDisplayViewWeatherEffect.tooltip_pzTextLower = "Rétablit l'effet météo inutilisé";
    itemOptionsDisplayViewBoolSlowRoomFlicker.tooltip_pzTextUpper = "";
    itemOptionsDisplayViewBoolSlowRoomFlicker.tooltip_pzTextLower = "Réduit la vitesse de clignotement des secteurs (ex. : E1M4)";

    itemOptionsDisplayViewHudRatio.m_nFocus = gHudRatio % ARRAY_SSIZE(pzHudRatioStrings);
    itemOptionsDisplayViewBoolCenterHoriz.at20 = gCenterHoriz;
    itemOptionsDisplayViewBoolSlopeTilting.at20 = gSlopeTilting;
    itemOptionsDisplayViewBoolViewBobbing.at20 = gViewVBobbing;
    itemOptionsDisplayViewBoolViewSwaying.at20 = gViewHBobbing;
    itemOptionsDisplayViewWeaponSwaying.m_nFocus = gWeaponHBobbing % ARRAY_SSIZE(pzWeaponHBobbingStrings);
    itemOptionsDisplayViewWeaponInterpolation.m_nFocus = gWeaponInterpolate % ARRAY_SSIZE(pzWeaponInterpolateStrings);
    itemOptionsDisplayViewBoolInterpolation.at20 = gViewInterpolateMethod;
    itemOptionsDisplayViewBoolLevelCompleteTime.at20 = gShowCompleteTime;
    itemOptionsDisplayViewSecretMessageStyle.m_nFocus = gSecretStyle % ARRAY_SSIZE(pzSecretStyleStrings);
    itemOptionsDisplayViewMirrorMode.m_nFocus = r_mirrormode % ARRAY_SSIZE(pzMirrorModeStrings);
    itemOptionsDisplayViewWeatherEffect.at20 = gWeatherEffect;
    itemOptionsDisplayViewBoolSlowRoomFlicker.at20 = gSlowRoomFlicker;

    menuOptionsDisplayPowerup.Add(&itemOptionsPowerupTitle, false);
    menuOptionsDisplayPowerup.Add(&itemOptionsDisplayPowerupDuration, true);
    menuOptionsDisplayPowerup.Add(&itemOptionsDisplayPowerupPosition, false);
    menuOptionsDisplayPowerup.Add(&itemOptionsDisplayBoolPowerupStyle, false);
    menuOptionsDisplayPowerup.Add(&itemOptionsDisplayBoolShowDivingSuit, false);
    menuOptionsDisplayPowerup.Add(&itemOptionsDisplayCycleShowOxygen, false);
    menuOptionsDisplayPowerup.Add(&itemBloodQAV, false);
    itemOptionsDisplayBoolPowerupStyle.tooltip_pzTextUpper = "Définit le style d'affichage des bonus";
    itemOptionsDisplayBoolShowDivingSuit.tooltip_pzTextUpper = "Affiche l'utilisation de la combinaison de plongée sous l'eau";
    itemOptionsDisplayCycleShowOxygen.tooltip_pzTextUpper = "Affiche la réserve d'oxygène sous l'eau";
    itemOptionsDisplayCycleShowOxygen.tooltip_pzTextLower = "(sous forme de bonus ou de jauge à l'écran)";

    itemOptionsDisplayPowerupDuration.at20 = !!gPowerupDuration;
    itemOptionsDisplayPowerupPosition.m_nFocus = gPowerupDuration ? (gPowerupDuration-1) % ARRAY_SSIZE(pzHudRatioStrings) : 0;
    itemOptionsDisplayPowerupPosition.bEnable = !!gPowerupDuration;
    itemOptionsDisplayBoolPowerupStyle.at20 = gPowerupStyle;
    itemOptionsDisplayBoolPowerupStyle.bEnable = !!gPowerupDuration;
    itemOptionsDisplayBoolShowDivingSuit.at20 = gPowerupShowDivingSuit;
    itemOptionsDisplayBoolShowDivingSuit.bEnable = !!gPowerupDuration;
    itemOptionsDisplayCycleShowOxygen.m_nFocus = gPowerupShowOxygenSupply % ARRAY_SSIZE(pzHudRatioStrings);

#ifdef USE_OPENGL
    menuOptionsDisplayPolymost.Add(&itemOptionsDisplayPolymostTitle, false);
    //menuOptionsDisplayPolymost.Add(&itemOptionsDisplayPolymostTextureMode, true);
    //menuOptionsDisplayPolymost.Add(&itemOptionsDisplayPolymostAnisotropy, false);
    menuOptionsDisplayPolymost.Add(&itemOptionsDisplayPolymostTrueColorTextures, true);
    menuOptionsDisplayPolymost.Add(&itemOptionsDisplayPolymostTexQuality, false);
    menuOptionsDisplayPolymost.Add(&itemOptionsDisplayPolymostPreloadCache, false);
    menuOptionsDisplayPolymost.Add(&itemOptionsDisplayPolymostTexCache, false);
    menuOptionsDisplayPolymost.Add(&itemOptionsDisplayPolymostDetailTex, false);
    menuOptionsDisplayPolymost.Add(&itemOptionsDisplayPolymostGlowTex, false);
    menuOptionsDisplayPolymost.Add(&itemOptionsDisplayPolymost3DModels, false);
    menuOptionsDisplayPolymost.Add(&itemOptionsDisplayPolymostDeliriumBlur, false);
    menuOptionsDisplayPolymost.Add(&itemOptionsDisplayPolymostUseColorIndexedTex, false);
    menuOptionsDisplayPolymost.Add(&itemOptionsDisplayPolymostShadeInterpolation, false);
    menuOptionsDisplayPolymost.Add(&itemOptionsDisplayPolymostYShearing, false);
    menuOptionsDisplayPolymost.Add(&itemOptionsDisplayPolymostRollAngle, false);
    menuOptionsDisplayPolymost.Add(&itemBloodQAV, false);

    itemOptionsDisplayPolymostTexQuality.pPreDrawCallback = PreDrawDisplayPolymost;
    itemOptionsDisplayPolymostPreloadCache.pPreDrawCallback = PreDrawDisplayPolymost;
    itemOptionsDisplayPolymostTexCache.pPreDrawCallback = PreDrawDisplayPolymost;
    itemOptionsDisplayPolymostDetailTex.pPreDrawCallback = PreDrawDisplayPolymost;
    itemOptionsDisplayPolymostGlowTex.pPreDrawCallback = PreDrawDisplayPolymost;
#endif

    menuOptionsSound.Add(&itemOptionsSoundTitle, false);
    menuOptionsSound.Add(&itemOptionsSoundSoundToggle, true);
    menuOptionsSound.Add(&itemOptionsSoundMusicToggle, false);
    menuOptionsSound.Add(&itemOptionsSoundMonoStereo, false);
    menuOptionsSound.Add(&itemOptionsSoundDoppler, false);
    menuOptionsSound.Add(&itemOptionsSoundSoundVolume, false);
    menuOptionsSound.Add(&itemOptionsSoundMusicVolume, false);
    menuOptionsSound.Add(&itemOptionsSoundSampleRate, false);
    menuOptionsSound.Add(&itemOptionsSoundNumVoices, false);
    menuOptionsSound.Add(&itemOptionsSoundSpeakerAngle, false);
    menuOptionsSound.Add(&itemOptionsSoundCalebTalk, false);
    menuOptionsSound.Add(&itemOptionsSoundCDToggle, false);
    menuOptionsSound.Add(&itemOptionsSoundMusicDevice, false);
    menuOptionsSound.Add(&itemOptionsSoundSF2Bank, false);
    itemOptionsSoundSpeakerAngle.tooltip_pzTextUpper = "";
    itemOptionsSoundSpeakerAngle.tooltip_pzTextLower = "Définit l'angle de décalage des haut-parleurs gauche et droit (en degrés)";
    itemOptionsSoundCDToggle.tooltip_pzTextUpper = "";
    itemOptionsSoundCDToggle.tooltip_pzTextLower = "Utilise les fichiers blood##.ogg/flac du dossier principal comme pistes audio Red Book";
#ifdef _WIN32
    itemOptionsSoundMusicDevice.tooltip_pzTextUpper = "";
    itemOptionsSoundMusicDevice.tooltip_pzTextLower = "Pour le MIDI, utilisez la commande console mus_mme_device # pour choisir la sortie";
#endif

    menuOptionsSound.Add(&itemOptionsSoundApplyChanges, false);
    menuOptionsSound.Add(&itemBloodQAV, false);

    menuOptionsSoundSF2.Add(&itemOptionsSoundSF2Title, true);
    menuOptionsSoundSF2.Add(&itemOptionsSoundSF2FS, true);

    menuOptionsPlayer.Add(&itemOptionsPlayerTitle, false);
    menuOptionsPlayer.Add(&itemOptionsPlayerName, true);
    menuOptionsPlayer.Add(&itemOptionsPlayerSkill, false);
    menuOptionsPlayer.Add(&itemOptionsPlayerTeamPreference, false);
    menuOptionsPlayer.Add(&itemOptionsPlayerColorPreference, false);
    menuOptionsPlayer.Add(&itemOptionsPlayerModel, false);
    menuOptionsPlayer.Add(&itemOptionsPlayerBoolShowPlayerNames, false);
    menuOptionsPlayer.Add(&itemOptionsPlayerShowWeapons, false);
    menuOptionsPlayer.Add(&itemOptionsPlayerTeamsScoreStyle, false);
    menuOptionsPlayer.Add(&itemOptionsPlayerChatSound, false);
    menuOptionsPlayer.Add(&itemOptionsMultiTimeLimitAlarm, false);
    menuOptionsPlayer.Add(&itemOptionsPlayerColorMsg, false);
    menuOptionsPlayer.Add(&itemOptionsPlayerObituaryMsg, false);
    menuOptionsPlayer.Add(&itemOptionsPlayerKillMsg, false);
    menuOptionsPlayer.Add(&itemOptionsPlayerMultiKill, false);
    menuOptionsPlayer.Add(&itemBloodQAV, false);
    itemOptionsPlayerSkill.tooltip_pzTextUpper = "Définit le multiplicateur de dégâts du joueur";
    itemOptionsPlayerSkill.tooltip_pzTextLower = "(plus la valeur est élevée, plus les dégâts sont importants)";
    itemOptionsPlayerTeamPreference.tooltip_pzTextUpper = "Définit l'équipe préférée du joueur";
    itemOptionsPlayerColorPreference.tooltip_pzTextUpper = "Définit la couleur préférée du joueur";
    itemOptionsPlayerColorPreference.tooltip_pzTextLower = "(en mode Bloodbath / coopératif)";
    itemOptionsPlayerModel.tooltip_pzTextUpper = "Définit le modèle 2D du joueur";
    itemOptionsPlayerBoolShowPlayerNames.tooltip_pzTextUpper = "Affiche le nom du joueur";
    itemOptionsPlayerBoolShowPlayerNames.tooltip_pzTextLower = "au-dessus du viseur";
    itemOptionsPlayerShowWeapons.tooltip_pzTextUpper = "Affiche l'arme du joueur";
    itemOptionsPlayerShowWeapons.tooltip_pzTextLower = "au-dessus de sa tête";
    itemOptionsPlayerChatSound.tooltip_pzTextUpper = "Émet un bip à la réception des messages";
    itemOptionsMultiTimeLimitAlarm.tooltip_pzTextUpper = "Déclenche une alarme peu avant la fin du temps imparti";
    itemOptionsPlayerColorMsg.tooltip_pzTextUpper = "Colore les noms des joueurs dans les messages";
    itemOptionsPlayerObituaryMsg.tooltip_pzTextUpper = "Utilise des messages de mort aléatoires";
    itemOptionsPlayerKillMsg.tooltip_pzTextUpper = "Affiche le joueur éliminé à l'écran";
    itemOptionsPlayerKillMsg.tooltip_pzTextLower = "(en mode Bloodbath / équipes)";
    itemOptionsPlayerMultiKill.tooltip_pzTextUpper = "Affiche les annonces de multi-élimination à l'écran";
    itemOptionsPlayerMultiKill.tooltip_pzTextLower = "(en mode Bloodbath / équipes)";

    itemOptionsPlayerSkill.m_nFocus = gSkill % ARRAY_SSIZE(pzPlayerSkillStrings);
    itemOptionsPlayerTeamPreference.m_nFocus = gPlayerTeamPreference % ARRAY_SSIZE(pzPlayerTeamPreferenceStrings);
    itemOptionsPlayerColorPreference.m_nFocus = gPlayerColorPreference % ARRAY_SSIZE(pzPlayerColorPreferenceStrings);
    itemOptionsPlayerModel.at20 = gPlayerModel;
    itemOptionsPlayerBoolShowPlayerNames.at20 = gShowPlayerNames;
    itemOptionsPlayerShowWeapons.m_nFocus = gShowWeapon;
    itemOptionsPlayerTeamsScoreStyle.at20 = gTeamsScoreStyle;
    itemOptionsPlayerChatSound.at20 = gChatSnd;
    itemOptionsMultiTimeLimitAlarm.at20 = gMultiTimeAlarm;
    itemOptionsPlayerColorMsg.at20 = gColorMsg;
    itemOptionsPlayerObituaryMsg.at20 = gKillObituary;
    itemOptionsPlayerKillMsg.at20 = gKillMsg;
    itemOptionsPlayerMultiKill.m_nFocus = gMultiKill % ARRAY_SSIZE(pzPlayerMultiKillStrings);
}

void SetupControlsMenu(void)
{
    menuOptionsControl.Add(&itemOptionsControlTitle, false);
    menuOptionsControl.Add(&itemOptionsControlKeyboard, true);
    menuOptionsControl.Add(&itemOptionsControlMouse, false);
    menuOptionsControl.Add(&itemOptionsControlRadial, false);
    menuOptionsControl.Add(&itemOptionsControlJoystickButtons, false);
    menuOptionsControl.Add(&itemOptionsControlJoystickAxes, false);
    menuOptionsControl.Add(&itemOptionsControlJoystickMisc, false);
    menuOptionsControl.Add(&itemBloodQAV, false);

    menuOptionsControlKeyboard.Add(&itemOptionsControlKeyboardTitle, false);
    menuOptionsControlKeyboard.Add(&itemOptionsControlKeyboardSliderTurnSpeed, true);
    menuOptionsControlKeyboard.Add(&itemOptionsControlKeyboardCycleTurnAcceleration, false);
    menuOptionsControlKeyboard.Add(&itemOptionsControlKeyboardBoolCrouchToggle, false);
    menuOptionsControlKeyboard.Add(&itemOptionsControlKeyboardBoolCrouchAuto, false);
    menuOptionsControlKeyboard.Add(&itemOptionsControlKeyboardList, false);
    menuOptionsControlKeyboard.Add(&itemOptionsControlKeyboardReset, false);
    menuOptionsControlKeyboard.Add(&itemOptionsControlKeyboardResetClassic, false);
    menuOptionsControlKeyboard.Add(&itemBloodQAV, false);

    itemOptionsControlKeyboardSliderTurnSpeed.nValue = gTurnSpeed;
    itemOptionsControlKeyboardCycleTurnAcceleration.m_nFocus = gTurnAcceleration % ARRAY_SSIZE(pzTurnAccelerationStrings);
    itemOptionsControlKeyboardBoolCrouchToggle.at20 = gCrouchToggle;
    itemOptionsControlKeyboardBoolCrouchAuto.at20 = gCrouchAuto;

    menuKeys.Add(&itemKeysTitle, false);
    menuKeys.Add(&itemKeyList, true);
    menuKeys.Add(&itemBloodQAV, false);

    menuOptionsControlMouse.Add(&itemOptionsControlMouseTitle, false);
    menuOptionsControlMouse.Add(&itemOptionsControlMouseButton, true);
    menuOptionsControlMouse.Add(&itemOptionsControlMouseSensitivity, false);
    menuOptionsControlMouse.Add(&itemOptionsControlMouseAimFlipped, false);
    menuOptionsControlMouse.Add(&itemOptionsControlMouseAimMode, false);
    menuOptionsControlMouse.Add(&itemOptionsControlMouseVerticalAim, false);
    menuOptionsControlMouse.Add(&itemOptionsControlMouseXSensitivity, false);
    menuOptionsControlMouse.Add(&itemOptionsControlMouseYSensitivity, false);
    menuOptionsControlMouse.Add(&itemBloodQAV, false);

    itemOptionsControlMouseVerticalAim.pPreDrawCallback = PreDrawControlMouse;

    menuOptionsControlMouseButtonAssignment.Add(&itemOptionsControlMouseTitle, false);
    for (int i = 0, y = 60; i < MENUMOUSEFUNCTIONS; i++)
    {
        pItemOptionsControlMouseButton[i] = new CGameMenuItemZCycle(MenuMouseNames[i], 3, 66, y, 180, 0, SetMouseButton, pzGamefuncsStrings, NUMGAMEFUNCTIONS+1, 0, true);
        dassert(pItemOptionsControlMouseButton[i] != NULL);
        menuOptionsControlMouseButtonAssignment.Add(pItemOptionsControlMouseButton[i], i == 0);
        y += 10;
    }
    menuOptionsControlMouseButtonAssignment.Add(&itemBloodQAV, false);

    menuOptionsControlRadial.Add(&itemOptionsControlRadialTitle, false);
    menuOptionsControlRadial.Add(&itemOptionsControlRadialToggle, true);
    menuOptionsControlRadial.Add(&itemOptionsControlRadialPosition, false);
    menuOptionsControlRadial.Add(&itemOptionsControlRadialDimBackground, false);
    menuOptionsControlRadial.Add(&itemOptionsControlRadialDimHUD, false);
    menuOptionsControlRadial.Add(&itemOptionsControlRadialSlowDown, false);
    menuOptionsControlRadial.Add(&itemOptionsControlRadialSound, false);
    menuOptionsControlRadial.Add(&itemOptionsControlRadialSoundVolume, false);
    menuOptionsControlRadial.Add(&itemOptionsControlRadialReticle, false);
    menuOptionsControlRadial.Add(&itemOptionsControlRadialMouseSensitivity, false);
    menuOptionsControlRadial.Add(&itemOptionsControlRadialThresholdX, false);
    menuOptionsControlRadial.Add(&itemOptionsControlRadialThresholdY, false);
    menuOptionsControlRadial.Add(&itemOptionsControlRadialYaw, false);
    menuOptionsControlRadial.Add(&itemOptionsControlRadialYawInvert, false);
    menuOptionsControlRadial.Add(&itemOptionsControlRadialPitch, false);
    menuOptionsControlRadial.Add(&itemOptionsControlRadialPitchInvert, false);
    menuOptionsControlRadial.Add(&itemBloodQAV, false);

    itemOptionsControlRadialToggle.m_nFocus = gRadialMenuToggle % ARRAY_SSIZE(zRadialMenuToggle);
    itemOptionsControlRadialPosition.nValue = gRadialMenuPosition;
    itemOptionsControlRadialDimBackground.at20 = gRadialMenuDimBackground;
    itemOptionsControlRadialDimHUD.at20 = gRadialMenuDimHud;
    itemOptionsControlRadialSlowDown.at20 = gRadialMenuSlowDown;
    itemOptionsControlRadialSound.m_nFocus = gRadialMenuSfx % ARRAY_SSIZE(pzRadileMenuSoundStrings);
    itemOptionsControlRadialSoundVolume.at20 = gRadialMenuSfxVol;
    itemOptionsControlRadialReticle.m_nFocus = gRadialMenuReticle % ARRAY_SSIZE(pzRadileMenuReticle);
    itemOptionsControlRadialMouseSensitivity.nValue = gRadialMenuMouseSensitivity;
    itemOptionsControlRadialThresholdX.nValue = gRadialMenuThresholdX;
    itemOptionsControlRadialThresholdY.nValue = gRadialMenuThresholdY;
    itemOptionsControlRadialYaw.m_nFocus = gRadialMenuYaw % ARRAY_SSIZE(zRadialMenuAxes);
    itemOptionsControlRadialYawInvert.at20 = gRadialMenuYawInvert;
    itemOptionsControlRadialPitch.m_nFocus = gRadialMenuPitch % ARRAY_SSIZE(zRadialMenuAxes);
    itemOptionsControlRadialPitchInvert.at20 = gRadialMenuPitchInvert;
}

void SetupJoystickMenu(void)
{
    if (!CONTROL_JoystickEnabled) // joystick disabled, don't bother populating joystick menus
    {
        itemOptionsControlJoystickButtons.bEnable = 0;
        itemOptionsControlJoystickAxes.bEnable = 0;
        itemOptionsControlJoystickMisc.bEnable = 0;
        return;
    }

    menuOptionsControlJoystickMisc.Add(&itemOptionsControlJoystickMiscTitle, false);
    menuOptionsControlJoystickMisc.Add(&itemOptionsControlJoystickMiscCrouchToggle, true);
    menuOptionsControlJoystickMisc.Add(&itemOptionsControlJoystickMiscCrouchAuto, false);
    menuOptionsControlJoystickMisc.Add(&itemOptionsControlJoystickMiscCenterView, false);
    menuOptionsControlJoystickMisc.Add(&itemOptionsControlJoystickMiscTargetAimAssist, false);
    menuOptionsControlJoystickMisc.Add(&itemOptionsControlJoystickMiscRumble, false);
    menuOptionsControlJoystickMisc.Add(&itemBloodQAV, false);
    itemOptionsControlJoystickMiscTargetAimAssist.tooltip_pzTextUpper = "Ralentit le mouvement de la caméra lorsque le";
    itemOptionsControlJoystickMiscTargetAimAssist.tooltip_pzTextLower = "viseur se trouve sur un ennemi";

    itemOptionsControlJoystickMiscCrouchToggle.at20 = gCrouchToggle;
    itemOptionsControlJoystickMiscCrouchAuto.at20 = gCrouchAuto;
    itemOptionsControlJoystickMiscCenterView.at20 = gCenterViewOnDrop;
    itemOptionsControlJoystickMiscTargetAimAssist.at20 = gTargetAimAssist;
    itemOptionsControlJoystickMiscRumble.at20 = gSetup.joystickrumble;

    int i = 0, y = 0;
    for (int nButton = 0; nButton < joystick.numButtons; nButton++) // store every joystick button/hat name for button list at launch
    {
        const char *pzButtonName = joyGetName(1, nButton);
        if (pzButtonName == NULL) // if we've ran out of button names, store joystick hat names
        {
            for (int nHats = 0; nHats < (joystick.numHats > 0) * 4; nHats++)
            {
                const char *pzHatName = joyGetName(2, nHats);
                if (pzHatName == NULL)
                    break;
                Bsnprintf(MenuJoyButtonNames[i++], 64, "%s", pzHatName);
                Bsnprintf(MenuJoyButtonNames[i++], 64, "Double %s", pzHatName);
            }
            break;
        }
        Bsnprintf(MenuJoyButtonNames[i++], 64, "%s", pzButtonName);
        Bsnprintf(MenuJoyButtonNames[i++], 64, "Double %s", pzButtonName);
    }
    const int nMaxJoyButtons = i;

    i = 0;
    for (int nAxis = 0; nAxis < joystick.numAxes; nAxis++) // store every joystick axes for axes list at launch
    {
        const char *pzAxisName = joyGetName(0, nAxis);
        if (pzAxisName == NULL) // if we've ran out of axes names, stop
            break;
        Bsnprintf(MenuJoyAxisNames[i++], 64, "%s", pzAxisName);
    }
    const int nMaxJoyAxes = i;

    if (nMaxJoyButtons <= 0) // joystick has no buttons, disable button menu
    {
        itemOptionsControlJoystickButtons.bEnable = 0;
    }
    else
    {
        i = 0;
        for (int nPage = 0; nPage < MAXJOYSTICKBUTTONPAGES; nPage++) // create lists of joystick button items
        {
            y = 35;
            menuOptionsControlJoystickButtonAssignment[nPage].Add(&itemJoyButtonsTitle, false);
            for (int nButton = 0; nButton < JOYSTICKITEMSPERPAGE; nButton++) // populate button list
            {
                pItemOptionsControlJoyButton[nPage][nButton] = new CGameMenuItemZCycle(MenuJoyButtonNames[i], 3, 66, y, 180, 0, SetJoyButton, pzGamefuncsStrings, NUMGAMEFUNCTIONS+1, 0, true);
                dassert(pItemOptionsControlJoyButton[nPage][nButton] != NULL);
                menuOptionsControlJoystickButtonAssignment[nPage].Add(pItemOptionsControlJoyButton[nPage][nButton], nButton == 0);
                y += 9;
                i++;
                if (i >= nMaxJoyButtons) // if we've reached the total number of buttons, stop populating list
                    break;
            }
            if (i < nMaxJoyButtons) // if we still have more buttons to list, add next page menu item at bottom of page
            {
                pItemOptionsControlJoyButtonNextPage[nPage] = new CGameMenuItemChain("PAGE SUIVANTE", 3, 0, 182, 320, 1, &menuOptionsControlJoystickButtonAssignment[nPage+1], -1, NULL, 0);
                dassert(pItemOptionsControlJoyButtonNextPage[nPage] != NULL);
                menuOptionsControlJoystickButtonAssignment[nPage].Add(pItemOptionsControlJoyButtonNextPage[nPage], false);
            }
            menuOptionsControlJoystickButtonAssignment[nPage].Add(&itemBloodQAV, false);
        }
    }

    if (nMaxJoyAxes <= 0) // joystick has no axes, disable axis menu
    {
        itemOptionsControlJoystickAxes.bEnable = 0;
        return;
    }

    for (int nAxis = 0; nAxis < (int)ARRAY_SIZE(pItemOptionsControlJoystickAxis); nAxis++) // set all possible axis items to null (used for button setup)
        pItemOptionsControlJoystickAxis[nAxis] = NULL;

    y = 40;
    const char bUseBigFont = nMaxJoyAxes <= 6;
    menuOptionsControlJoystickListAxes.Add(&itemJoyAxesTitle, false);
    for (int nAxis = 0; nAxis < nMaxJoyAxes; nAxis++) // create list of axes for joystick axis menu
    {
        pItemOptionsControlJoystickAxis[nAxis] = new CGameMenuItemChain(MenuJoyAxisNames[nAxis], bUseBigFont ? 1 : 3, 66, y, 180, 0, &menuOptionsControlJoystickAxis[nAxis], -1, SetupJoystickAxisHeatmap, 0);
        dassert(pItemOptionsControlJoystickAxis[nAxis] != NULL);
        menuOptionsControlJoystickListAxes.Add(pItemOptionsControlJoystickAxis[nAxis], nAxis == 0);
        y += bUseBigFont ? 20 : 10;
    }
    menuOptionsControlJoystickListAxes.Add(&itemBloodQAV, false);

    for (int nAxis = 0; nAxis < nMaxJoyAxes; nAxis++) // create settings for each listed joystick axis
    {
        y = 40;
        menuOptionsControlJoystickAxis[nAxis].Add(&itemJoyAxesTitle, false);
        pItemOptionsControlJoystickAxisName[nAxis] = new CGameMenuItemTitle(MenuJoyAxisNames[nAxis], 3, 160, y, -1); // get axis name
        dassert(pItemOptionsControlJoystickAxisName[nAxis] != NULL);
        menuOptionsControlJoystickAxis[nAxis].Add(pItemOptionsControlJoystickAxisName[nAxis], false);
        y += 10;
        pItemOptionsControlJoystickAxisScale[nAxis] = new CGameMenuItemSlider("ÉCHELLE DE L'AXE :", 1, 18, y, 280, &JoystickAnalogueScale[nAxis], fix16_from_int(0), fix16_from_float(2.f), fix16_from_float(0.025f), SetJoystickScale, -1, -1, kMenuSliderQ16); // get axis scale
        dassert(pItemOptionsControlJoystickAxisScale[nAxis] != NULL);
        menuOptionsControlJoystickAxis[nAxis].Add(pItemOptionsControlJoystickAxisScale[nAxis], true);
        y += 22;
        pItemOptionsControlJoystickAxisAnalogue[nAxis] = new CGameMenuItemZCycle("ANALOGIQUE :", 1, 18, y, 280, 0, SetJoystickAnalogue, zJoystickAnalogue, ARRAY_SSIZE(zJoystickAnalogue), 0); // get analog function
        dassert(pItemOptionsControlJoystickAxisAnalogue[nAxis] != NULL);
        menuOptionsControlJoystickAxis[nAxis].Add(pItemOptionsControlJoystickAxisAnalogue[nAxis], false);
        y += 17;
        pItemOptionsControlJoystickAxisAnalogueInvert[nAxis] = new CGameMenuItemZBool("INVERSION ANALOGIQUE :", 1, 18, y, 280, false, SetJoystickAnalogueInvert, NULL, NULL); // get analog function
        dassert(pItemOptionsControlJoystickAxisAnalogueInvert[nAxis] != NULL);
        menuOptionsControlJoystickAxis[nAxis].Add(pItemOptionsControlJoystickAxisAnalogueInvert[nAxis], false);
        y += 17;
        pItemOptionsControlJoystickAxisDigitalPos[nAxis] = new CGameMenuItemZCycle("NUMÉRIQUE + :", 1, 18, y, 280, 0, SetJoystickDigitalPos, pzGamefuncsStrings, NUMGAMEFUNCTIONS+1, 0, true); // get digital function
        dassert(pItemOptionsControlJoystickAxisDigitalPos[nAxis] != NULL);
        menuOptionsControlJoystickAxis[nAxis].Add(pItemOptionsControlJoystickAxisDigitalPos[nAxis], false);
        y += 17;
        pItemOptionsControlJoystickAxisDigitalNeg[nAxis] = new CGameMenuItemZCycle("NUMÉRIQUE - :", 1, 18, y, 280, 0, SetJoystickDigitalNeg, pzGamefuncsStrings, NUMGAMEFUNCTIONS+1, 0, true); // get digital function
        dassert(pItemOptionsControlJoystickAxisDigitalNeg[nAxis] != NULL);
        menuOptionsControlJoystickAxis[nAxis].Add(pItemOptionsControlJoystickAxisDigitalNeg[nAxis], false);
        y += 22;
        pItemOptionsControlJoystickAxisDeadzone[nAxis] = new CGameMenuItemSlider("ZONE MORTE :", 1, 18, y, 220, &JoystickAnalogueDead[nAxis], fix16_from_int(0), fix16_from_float(0.5f), fix16_from_float(0.025f), SetJoystickDeadzone, -1, -1, kMenuSliderPercent); // get dead size
        dassert(pItemOptionsControlJoystickAxisDeadzone[nAxis] != NULL);
        menuOptionsControlJoystickAxis[nAxis].Add(pItemOptionsControlJoystickAxisDeadzone[nAxis], false);
        y += 17;
        pItemOptionsControlJoystickAxisSaturate[nAxis] = new CGameMenuItemSlider("SATURATION :", 1, 18, y, 220, &JoystickAnalogueSaturate[nAxis], fix16_from_int(0), fix16_from_float(0.5f), fix16_from_float(0.025f), SetJoystickSaturate, -1, -1, kMenuSliderPercent); // get saturate
        dassert(pItemOptionsControlJoystickAxisSaturate[nAxis] != NULL);
        menuOptionsControlJoystickAxis[nAxis].Add(pItemOptionsControlJoystickAxisSaturate[nAxis], false);
        y += 17;
        pItemOptionsControlJoystickAxisSnapZone[nAxis] = new CGameMenuItemSlider("ZONE D'ACCROCHE :", 1, 18, y, 220, &JoystickAnalogueSnap[nAxis], fix16_from_int(0), fix16_from_float(0.5f), fix16_from_float(0.05f), SetJoystickSnapZone, -1, -1, kMenuSliderPercent); // get snap axis zone
        dassert(pItemOptionsControlJoystickAxisSnapZone[nAxis] != NULL);
        if (CONTROL_GetControllerAxisIsTwinAxisStick(nAxis)) // only add for analog stick axis
            menuOptionsControlJoystickAxis[nAxis].Add(pItemOptionsControlJoystickAxisSnapZone[nAxis], false);
        menuOptionsControlJoystickAxis[nAxis].Add(&ItemOptionsControlJoystickAxisHeatmapPic, false);
        menuOptionsControlJoystickAxis[nAxis].Add(&itemBloodQAV, false);
    }
    ItemOptionsControlJoystickAxisHeatmapPic.bEnable = 0;
}

void SetupMenus(void)
{
    // prepare gamefuncs and keys
    pzGamefuncsStrings[0] = MenuGameFuncNone;
    nGamefuncsValues[0] = -1;
    int k = 1;
    for (int i = 0; i < NUMGAMEFUNCTIONS; ++i)
    {
        Bstrcpy(MenuGameFuncs[i], gamefunctions[i]);

        for (int j = 0; j < MAXGAMEFUNCLEN; ++j)
            if (MenuGameFuncs[i][j] == '_')
                MenuGameFuncs[i][j] = ' ';

        if (gamefunctions[i][0] != '\0')
        {
            pzGamefuncsStrings[k] = MenuGameFuncs[i];
            nGamefuncsValues[k] = i;
            ++k;
        }
    }

    nGamefuncsNum = k;

    SetupLoadingScreen();
    SetupMessagesMenu();
    SetupSaveGameMenu();
    SetupLoadGameMenu();
    SetupCreditsMenu();
    SetupHelpMenu();
    SetupDifficultyMenu();
    SetupEpisodeMenu();
    SetupMainMenu();
    SetupMainMenuWithSave();
    SetupFirstLaunchMenu();
    SetupNetStartMenu();
    SetupQuitMenu();

    SetupOptionsMenu();
    SetupControlsMenu();
    SetupJoystickMenu();
    SetupNetworkMenu();
}

void UpdateNetworkMenus(void)
{
    if (gGameOptions.nGameType != kGameTypeSinglePlayer)
    {
        itemMain1.at24 = &menuNetStart;
        itemMain1.at28 = 2;
    }
    else
    {
        itemMain1.at24 = &menuEpisode;
        itemMain1.at28 = -1;
    }
    if (gGameOptions.nGameType != kGameTypeSinglePlayer)
    {
        itemMainSave1.at24 = &menuNetStart;
        itemMainSave1.at28 = 2;
    }
    else
    {
        itemMainSave1.at24 = &menuEpisode;
        itemMainSave1.at28 = -1;
    }
}

void SetMonoStereo(CGameMenuItemZBool *pItem)
{
    gStereo = pItem->at20;
    itemOptionsSoundDoppler.bEnable = gStereo;
}

void SetVoxels(CGameMenuItemZBool *pItem)
{
    usevoxels = pItem->at20;
}

void SetCrosshair(CGameMenuItemZCycle *pItem)
{
    gAimReticle = pItem->m_nFocus % ARRAY_SSIZE(pzCrosshairStrings);
}

void ResetKeys(CGameMenuItemChain *)
{
    CONFIG_SetDefaultKeys(keydefaults);
}

void ResetKeysClassic(CGameMenuItemChain *)
{
    CONFIG_SetDefaultKeys(oldkeydefaults);
}

////
void SetQuadDamagePowerup(CGameMenuItemZBool* pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gQuadDamagePowerup = pItem->at20;
        gGameOptions.bQuadDamagePowerup = gQuadDamagePowerup;
    } else {
        pItem->at20 = gQuadDamagePowerup;
    }
}

void SetBeastVisionReplacement(CGameMenuItemZCycle *pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gBeastVision = pItem->m_nFocus % ARRAY_SSIZE(pzBeastVisionReplacementStrings);
        gGameOptions.nBeastVision = gBeastVision;
    } else {
        pItem->m_nFocus = gBeastVision % ARRAY_SSIZE(pzBeastVisionReplacementStrings);
    }
}

void SetDamageInvul(CGameMenuItemZCycle* pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gDamageInvul = pItem->m_nFocus % ARRAY_SSIZE(pzDamageInvulBehaviorStrings);
        gGameOptions.nDamageInvul = gDamageInvul;
    } else {
        pItem->m_nFocus = gDamageInvul % ARRAY_SSIZE(pzDamageInvulBehaviorStrings);
    }
}

void SetProjectileBehavior(CGameMenuItemZCycle *pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gProjectileBehavior = pItem->m_nFocus % ARRAY_SSIZE(pzProjectileBehaviorStrings);
        gGameOptions.nProjectileBehavior = gProjectileBehavior;
    } else {
        pItem->m_nFocus = gProjectileBehavior % ARRAY_SSIZE(pzProjectileBehaviorStrings);
    }
}

void SetNapalmFalloff(CGameMenuItemZBool *pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gNapalmFalloff = pItem->at20;
        gGameOptions.bNapalmFalloff = gNapalmFalloff;
    } else {
        pItem->at20 = !!gNapalmFalloff;
    }
}

void SetEnemyBehavior(CGameMenuItemZCycle *pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gEnemyBehavior = pItem->m_nFocus % ARRAY_SSIZE(pzEnemyBehaviorStrings);
        gGameOptions.nEnemyBehavior = gEnemyBehavior;
    } else {
        pItem->m_nFocus = gEnemyBehavior % ARRAY_SSIZE(pzEnemyBehaviorStrings);
    }
}

void SetEnemyRandomTNT(CGameMenuItemZBool* pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gEnemyRandomTNT = pItem->at20;
        gGameOptions.bEnemyRandomTNT = gEnemyRandomTNT;
    } else {
        pItem->at20 = !!gEnemyRandomTNT;
    }
}

void SetWeaponsVer(CGameMenuItemZCycle* pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gWeaponsVer = pItem->m_nFocus % ARRAY_SSIZE(pzWeaponsVersionStrings);
        gGameOptions.nWeaponsVer = gWeaponsVer;
    } else {
        pItem->m_nFocus = gWeaponsVer % ARRAY_SSIZE(pzWeaponsVersionStrings);
    }
}

void SetWeaponImpulseLimit(CGameMenuItemZBool *pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gWeaponImpulseLimit = pItem->at20;
        gGameOptions.bWeaponImpulseLimit = gWeaponImpulseLimit;
    } else {
        pItem->at20 = !!gWeaponImpulseLimit;
    }
}

void SetAmmoScale(CGameMenuItemZCycle *pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gAmmoScale = pItem->m_nFocus % ARRAY_SSIZE(pzAmmoScaleStrings);
        gGameOptions.nAmmoScale = gAmmoScale;
    } else {
        pItem->m_nFocus = gAmmoScale % ARRAY_SSIZE(pzAmmoScaleStrings);
    }
}

void SetSectorBehavior(CGameMenuItemZBool *pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gSectorBehavior = pItem->at20;
        gGameOptions.bSectorBehavior = gSectorBehavior;
    } else {
        pItem->at20 = !!gSectorBehavior;
    }
}

void SetEnemyHitscanProjectiles(CGameMenuItemZCycle *pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gEnemyHitscanProjectiles = pItem->m_nFocus % ARRAY_SSIZE(pzHitscanProjectilesStrings);
        gGameOptions.nEnemyHitscanProjectiles = gEnemyHitscanProjectiles;
    } else {
        pItem->m_nFocus = gEnemyHitscanProjectiles % ARRAY_SSIZE(pzHitscanProjectilesStrings);
    }
}

void SetPlayerHitscanProjectiles(CGameMenuItemZCycle *pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gPlayerHitscanProjectiles = pItem->m_nFocus % ARRAY_SSIZE(pzHitscanProjectilesStrings);
        gGameOptions.nPlayerHitscanProjectiles = gPlayerHitscanProjectiles;
    } else {
        pItem->m_nFocus = gPlayerHitscanProjectiles % ARRAY_SSIZE(pzHitscanProjectilesStrings);
    }
}

void SetGoreBehavior(CGameMenuItemZCycle *pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gGoreBehavior = pItem->m_nFocus % ARRAY_SSIZE(pzGoreBehaviorStrings);
        gGameOptions.nGoreBehavior = gGoreBehavior;
    } else {
        pItem->m_nFocus = gGoreBehavior % ARRAY_SSIZE(pzGoreBehaviorStrings);
    }
}

void SetGoreCollision(CGameMenuItemZCycle *pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gGoreCollision = pItem->m_nFocus % ARRAY_SSIZE(pzGoreCollisionStrings);
        gGameOptions.nGoreCollision = gGoreCollision;
    } else {
        pItem->m_nFocus = gGoreCollision % ARRAY_SSIZE(pzGoreCollisionStrings);
    }
}

void SetPlayerSpeed(CGameMenuItemZCycle *pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gPlayerModSpeed = pItem->m_nFocus % ARRAY_SSIZE(pzPlayerSpeeds);
        gGameOptions.nPlayerSpeed = gPlayerModSpeed;
    } else {
        pItem->m_nFocus = gPlayerModSpeed % ARRAY_SSIZE(pzPlayerSpeeds);
    }
}

void SetPlayerWater(CGameMenuItemZCycle *pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gPlayerModWaterOxygen = pItem->m_nFocus % ARRAY_SSIZE(pzPlayerSpeeds);
        gGameOptions.nPlayerWater = gPlayerModWaterOxygen;
    } else {
        pItem->m_nFocus = gPlayerModWaterOxygen % ARRAY_SSIZE(pzPlayerWater);
    }
}

void SetRandomizerMode(CGameMenuItemZCycle *pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1)) {
        gRandomizerMode = pItem->m_nFocus % ARRAY_SSIZE(pzRandomizerModeStrings);
        gGameOptions.nRandomizerMode = gRandomizerMode;
    } else {
        pItem->m_nFocus = gRandomizerMode % ARRAY_SSIZE(pzRandomizerModeStrings);
    }
}

void SetRandomizerSeed(CGameMenuItemZEdit *pItem, CGameMenuEvent *pEvent)
{
    UNREFERENCED_PARAMETER(pItem);
    UNREFERENCED_PARAMETER(pEvent);
    Bstrncpy(gzRandomizerSeed, szRandomizerSeedMenu, sizeof(gzRandomizerSeed));
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1))
        Bstrncpy(gGameOptions.szRandomizerSeed, gzRandomizerSeed, sizeof(gGameOptions.szRandomizerSeed));
}
////

void SetHudSize(CGameMenuItemSlider *pItem)
{
    gViewSize = pItem->nValue;
    viewResizeView(gViewSize);
}

void SetHudRatio(CGameMenuItemZCycle *pItem)
{
    gHudRatio = pItem->m_nFocus % ARRAY_SSIZE(pzHudRatioStrings);
    viewResizeView(gViewSize);
}

void SetCenterHoriz(CGameMenuItemZBool *pItem)
{
    gCenterHoriz = pItem->at20;
}

void SetSlopeTilting(CGameMenuItemZBool *pItem)
{
    gSlopeTilting = pItem->at20;
}

void SetViewBobbing(CGameMenuItemZBool *pItem)
{
    gViewVBobbing = pItem->at20;
}

void SetViewSwaying(CGameMenuItemZBool *pItem)
{
    gViewHBobbing = pItem->at20;
}

void SetWeaponSwaying(CGameMenuItemZCycle *pItem)
{
    gWeaponHBobbing = pItem->m_nFocus % ARRAY_SSIZE(pzWeaponHBobbingStrings);
    if (!gDemo.bRecording && !gDemo.bPlaying)
    {
        if ((numplayers > 1) || (gGameOptions.nGameType != kGameTypeSinglePlayer)) // if multiplayer session is active
        {
            netBroadcastPlayerInfoUpdate(myconnectindex);
            return;
        }
        gProfile[myconnectindex].nWeaponHBobbing = gWeaponHBobbing;
        netBroadcastPlayerInfo(myconnectindex);
    }
}

void SetWeaponInterpolate(CGameMenuItemZCycle *pItem)
{
    gWeaponInterpolate = pItem->m_nFocus % ARRAY_SSIZE(pzWeaponInterpolateStrings);
}

void SetViewInterpolate(CGameMenuItemZBool *pItem)
{
    gViewInterpolateMethod = pItem->at20;
}

void SetLevelCompleteTime(CGameMenuItemZBool *pItem)
{
    gShowCompleteTime = pItem->at20;
}

void SetMirrorMode(CGameMenuItemZCycle *pItem)
{
    r_mirrormode = pItem->m_nFocus % ARRAY_SSIZE(pzMirrorModeStrings);
}

void SetWeatherEffect(CGameMenuItemZBool *pItem)
{
    gWeatherEffect = pItem->at20;
}

void SetSlowRoomFlicker(CGameMenuItemZBool *pItem)
{
    gSlowRoomFlicker = pItem->at20;
}

void SetMusicVol(CGameMenuItemSlider *pItem)
{
    sndSetMusicVolume(pItem->nValue);
}

void SetSoundVol(CGameMenuItemSlider *pItem)
{
    sndSetFXVolume(pItem->nValue);
}

void SetCDVol(CGameMenuItemSlider *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    // NUKE-TODO:
}

void SetMessages(CGameMenuItemZBool *pItem)
{
    gMessageState = pItem->at20;
    gGameMessageMgr.SetState(gMessageState);
}

void SetMouseSensitivity(CGameMenuItemSliderFloat *pItem)
{
    CONTROL_MouseSensitivity = pItem->fValue;
}

void SetMouseAimFlipped(CGameMenuItemZBool *pItem)
{
    gMouseAimingFlipped = pItem->at20;
}

void SetTurnSpeed(CGameMenuItemSlider *pItem)
{
    gTurnSpeed = pItem->nValue;
}

void SetTurnAcceleration(CGameMenuItemZCycle *pItem)
{
    gTurnAcceleration = pItem->m_nFocus % ARRAY_SSIZE(pzTurnAccelerationStrings);
}

void SetCenterView(CGameMenuItemZBool *pItem)
{
    gCenterViewOnDrop = pItem->at20;
}

void SetJoystickTargetAimAssist(CGameMenuItemZBool *pItem)
{
    gTargetAimAssist = pItem->at20;
}

void SetRadialMenuToggle(CGameMenuItemZCycle *pItem)
{
    gRadialMenuToggle = pItem->m_nFocus % ARRAY_SSIZE(zRadialMenuToggle);
}

void SetRadialMenuPosition(CGameMenuItemSlider *pItem)
{
    gRadialMenuPosition = pItem->nValue;
}

void SetRadialMenuDimBackground(CGameMenuItemZBool *pItem)
{
    gRadialMenuDimBackground = pItem->at20;
}

void SetRadialMenuDimHUD(CGameMenuItemZBool *pItem)
{
    gRadialMenuDimHud = pItem->at20;
}

void SetRadialMenuSlowDown(CGameMenuItemZBool *pItem)
{
    gRadialMenuSlowDown = pItem->at20;
}

void SetRadialMenuSound(CGameMenuItemZCycle *pItem)
{
    gRadialMenuSfx = pItem->m_nFocus % ARRAY_SIZE(pzRadileMenuSoundStrings);
}

void SetRadialMenuSoundVolume(CGameMenuItemZBool *pItem)
{
    gRadialMenuSfxVol = pItem->at20;
}

void SetRadialMenuReticle(CGameMenuItemZCycle *pItem)
{
    gRadialMenuReticle = pItem->m_nFocus % ARRAY_SIZE(pzRadileMenuReticle);
}

void SetRadialMenuMouseSensitivity(CGameMenuItemSlider *pItem)
{
    gRadialMenuMouseSensitivity = pItem->nValue;
}

void SetRadialMenuThreshold(CGameMenuItemSlider *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    gRadialMenuThresholdX = itemOptionsControlRadialThresholdX.nValue;
    gRadialMenuThresholdY = itemOptionsControlRadialThresholdY.nValue;
}

void SetRadialMenuYaw(CGameMenuItemZCycle *pItem)
{
    gRadialMenuYaw = pItem->m_nFocus % ARRAY_SIZE(zRadialMenuAxes);
}

void SetRadialMenuYawInvert(CGameMenuItemZBool *pItem)
{
    gRadialMenuYawInvert = pItem->at20;
}

void SetRadialMenuPitch(CGameMenuItemZCycle *pItem)
{
    gRadialMenuPitch = pItem->m_nFocus % ARRAY_SIZE(zRadialMenuAxes);
}

void SetRadialMenuPitchInvert(CGameMenuItemZBool *pItem)
{
    gRadialMenuPitchInvert = pItem->at20;
}

void SetJoystickRumble(CGameMenuItemZBool *pItem)
{
    gSetup.joystickrumble = pItem->at20;
}

void SetCrouchToggle(CGameMenuItemZBool *pItem)
{
    gCrouchToggle = itemOptionsControlKeyboardBoolCrouchToggle.at20 = itemOptionsControlJoystickMiscCrouchToggle.at20 = pItem->at20;
}

void SetCrouchAuto(CGameMenuItemZBool *pItem)
{
    gCrouchAuto = itemOptionsControlKeyboardBoolCrouchAuto.at20 = itemOptionsControlJoystickMiscCrouchAuto.at20 = pItem->at20;
}

void SetAutoAim(CGameMenuItemZCycle *pItem)
{
    gAutoAim = pItem->m_nFocus;
    if (!gDemo.bRecording && !gDemo.bPlaying)
    {
        if ((numplayers > 1) || (gGameOptions.nGameType != kGameTypeSinglePlayer)) // if multiplayer session is active
        {
            netBroadcastPlayerInfoUpdate(myconnectindex);
            return;
        }
        gProfile[myconnectindex].nAutoAim = gAutoAim;
        netBroadcastPlayerInfo(myconnectindex);
    }
}

void SetAutoAimRange(CGameMenuItemSlider *pItem)
{
    gAutoAimRange = pItem->nValue;
}

void SetAutoRun(CGameMenuItemZBool *pItem)
{
    gAutoRun = pItem->at20;
}

void SetLevelStats(CGameMenuItemZCycle *pItem)
{
    gLevelStats = pItem->m_nFocus % ARRAY_SSIZE(pzStatsPowerupRatioStrings);
    itemOptionsDisplayLevelStatsOnAutomap.bEnable = !!gLevelStats;
    viewResizeView(gViewSize);
}

void SetLevelStatsOnAutomap(CGameMenuItemZBool *pItem)
{
    gLevelStatsOnlyOnMap = pItem->at20;
}

void SetPowerupDuration(CGameMenuItemZBool *pItem)
{
    gPowerupDuration = pItem->at20;
    if (gPowerupDuration)
        gPowerupDuration = (itemOptionsDisplayPowerupPosition.m_nFocus % ARRAY_SSIZE(pzHudRatioStrings))+1;
    itemOptionsDisplayPowerupPosition.bEnable = !!gPowerupDuration;
    itemOptionsDisplayBoolPowerupStyle.bEnable = !!gPowerupDuration;
    itemOptionsDisplayBoolShowDivingSuit.bEnable = !!gPowerupDuration;
    viewResizeView(gViewSize);
}

void SetPowerupPosition(CGameMenuItemZCycle *pItem)
{
    gPowerupDuration = (pItem->m_nFocus % ARRAY_SSIZE(pzHudRatioStrings))+1;
    viewResizeView(gViewSize);
}

void SetPowerupStyle(CGameMenuItemZBool* pItem)
{
    gPowerupStyle = pItem->at20;
}

void SetSecretStyle(CGameMenuItemZCycle *pItem)
{
    gSecretStyle = pItem->m_nFocus % ARRAY_SSIZE(pzSecretStyleStrings);
}

void SetShowMapTitle(CGameMenuItemZBool* pItem)
{
    gShowMapTitle = pItem->at20;
}

void SetWeaponSwitch(CGameMenuItemZCycle *pItem)
{
    gWeaponSwitch = pItem->m_nFocus % ARRAY_SSIZE(pzWeaponSwitchStrings);
    if (!gDemo.bRecording && !gDemo.bPlaying)
    {
        if ((numplayers > 1) || (gGameOptions.nGameType != kGameTypeSinglePlayer)) // if multiplayer session is active
        {
            netBroadcastPlayerInfoUpdate(myconnectindex);
            return;
        }
        gProfile[myconnectindex].nWeaponSwitch = gWeaponSwitch;
        netBroadcastPlayerInfo(myconnectindex);
    }
}

void SetWeaponFastSwitch(CGameMenuItemZBool *pItem)
{
    gWeaponFastSwitch = pItem->at20;
    if (!gDemo.bRecording && !gDemo.bPlaying)
    {
        if ((numplayers > 1) || (gGameOptions.nGameType != kGameTypeSinglePlayer)) // if multiplayer session is active
        {
            netBroadcastPlayerInfoUpdate(myconnectindex);
            return;
        }
        gProfile[myconnectindex].bWeaponFastSwitch = gWeaponFastSwitch;
        netBroadcastPlayerInfo(myconnectindex);
    }
}

void SetAutosaveMode(CGameMenuItemZCycle *pItem)
{
    gAutosave = pItem->m_nFocus % ARRAY_SSIZE(pzAutosaveModeStrings);

    itemLoadGameAutosaveStart.bEnable = gAutosave != 0; // remove autosave slots if autosaves are disabled
    itemLoadGameAutosaveStart.bNoDraw = gAutosave == 0;
    itemSaveGameAutosaveStart.bNoDraw = gAutosave == 0;
    itemLoadGameAutosaveKey.bEnable = gAutosave == 2;
    itemLoadGameAutosaveKey.bNoDraw = gAutosave != 2;
    itemSaveGameAutosaveKey.bNoDraw = gAutosave != 2;
}

void SetLockSaving(CGameMenuItemZBool *pItem)
{
    gLockManualSaving = pItem->at20;

    itemMainSave3.bEnable = !gLockManualSaving; // hide save option in main menu if lock saving mode is set
}

void SetRestoreLastSave(CGameMenuItemZBool *pItem)
{
    gRestoreLastSave = pItem->at20;
}

void SetGameVanillaMode(char nState)
{
    gVanilla = nState % ARRAY_SSIZE(pzVanillaModeStrings);
    itemOptionsGameWeaponFastSwitch.bEnable = !gVanilla;
    itemOptionsGameBoolVanillaMode.m_nFocus = gVanilla % ARRAY_SSIZE(pzVanillaModeStrings);
    itemOptionsDisplayViewBoolInterpolation.bEnable = !gVanilla;
    itemOptionsDisplayViewSecretMessageStyle.bEnable = !gVanilla;
    itemOptionsDisplayWeaponSelect.bEnable = !gVanilla;
    itemOptionsChainMutators.bEnable = !gVanilla;
    VanillaModeUpdate();
}

void SetVanillaMode(CGameMenuItemZCycle *pItem)
{
    if ((gGameOptions.nGameType == kGameTypeSinglePlayer) && (numplayers == 1))
    {
        SetGameVanillaMode((char)pItem->m_nFocus);
        viewClearInterpolations();
        viewResizeView(gViewSize);
        gGameMessageMgr.Clear();
    }
    else
    {
        pItem->m_nFocus = gVanilla % ARRAY_SSIZE(pzVanillaModeStrings);
        viewSetMessage("Le mode original est désactivé en multijoueur");
    }
}

unsigned int SetBannedSprites(char bSinglePlayer)
{
    unsigned int uSpriteBannedFlags = BANNED_NONE;

    if (bSinglePlayer)
    {
        // monsters
        if (itemBannedMonstersBats.at20)
            uSpriteBannedFlags |= BANNED_BATS;
        if (itemBannedMonstersRats.at20)
            uSpriteBannedFlags |= BANNED_RATS;
        if (itemBannedMonstersFish.at20)
            uSpriteBannedFlags |= BANNED_FISH;
        if (itemBannedMonstersHands.at20)
            uSpriteBannedFlags |= BANNED_HANDS;
        if (itemBannedMonstersGhosts.at20)
            uSpriteBannedFlags |= BANNED_GHOSTS;
        if (itemBannedMonstersSpiders.at20)
            uSpriteBannedFlags |= BANNED_SPIDERS;
        if (itemBannedMonstersTinyCaleb.at20)
            uSpriteBannedFlags |= BANNED_TCALEBS;
        if (itemBannedMonstersHellHounds.at20)
            uSpriteBannedFlags |= BANNED_HHOUNDS;

        // monster behavior tweaks
        if (itemBannedMonstersRatsAttack.at20)
            uSpriteBannedFlags |= BANNED_RATS_BITE;
        if (itemBannedMonstersMotherSpiderHealth.at20)
            uSpriteBannedFlags |= BANNED_MSPIDERS_HP;
        if (itemBannedMonstersTchernobogHealth.at20)
            uSpriteBannedFlags |= BANNED_TCHERNOBOG_HP;
    }
    else // load from network monster menu
    {
        // monsters
        if (itemNetMonsterBats.at20)
            uSpriteBannedFlags |= BANNED_BATS;
        if (itemNetMonsterRats.at20)
            uSpriteBannedFlags |= BANNED_RATS;
        if (itemNetMonsterFish.at20)
            uSpriteBannedFlags |= BANNED_FISH;
        if (itemNetMonsterHands.at20)
            uSpriteBannedFlags |= BANNED_HANDS;
        if (itemNetMonsterGhosts.at20)
            uSpriteBannedFlags |= BANNED_GHOSTS;
        if (itemNetMonsterSpiders.at20)
            uSpriteBannedFlags |= BANNED_SPIDERS;
        if (itemNetMonsterTinyCaleb.at20)
            uSpriteBannedFlags |= BANNED_TCALEBS;
        if (itemNetMonsterHellHounds.at20)
            uSpriteBannedFlags |= BANNED_HHOUNDS;

        // monster behavior tweaks
        if (itemNetMonsterRatsAttack.at20)
            uSpriteBannedFlags |= BANNED_RATS_BITE;
        if (itemNetMonsterMotherSpiderHealth.at20)
            uSpriteBannedFlags |= BANNED_MSPIDERS_HP;
        if (itemNetMonsterTchernobogHealth.at20)
            uSpriteBannedFlags |= BANNED_TCHERNOBOG_HP;
    }

    // weapons
    if (itemBannedItemsFlare.at20)
        uSpriteBannedFlags |= BANNED_FLARE;
    if (itemBannedItemsShotgun.at20)
        uSpriteBannedFlags |= BANNED_SHOTGUN;
    if (itemBannedItemsTommyGun.at20)
        uSpriteBannedFlags |= BANNED_TOMMYGUN;
    if (itemBannedItemsNapalm.at20)
        uSpriteBannedFlags |= BANNED_NAPALM;
    if (itemBannedItemsTNT.at20)
        uSpriteBannedFlags |= BANNED_TNT;
    if (itemBannedItemsSpray.at20)
        uSpriteBannedFlags |= BANNED_SPRAYCAN;
    if (itemBannedItemsTesla.at20)
        uSpriteBannedFlags |= BANNED_TESLA;
    if (itemBannedItemsLifeLeech.at20)
        uSpriteBannedFlags |= BANNED_LIFELEECH;
    if (itemBannedItemsVoodoo.at20)
        uSpriteBannedFlags |= BANNED_VOODOO;
    if (itemBannedItemsProxy.at20)
        uSpriteBannedFlags |= BANNED_PROXY;
    if (itemBannedItemsRemote.at20)
        uSpriteBannedFlags |= BANNED_REMOTE;

    // items
    if (itemBannedItemsMedKit.at20)
        uSpriteBannedFlags |= BANNED_MEDKIT;
    if (itemBannedItemsLifeEssence.at20)
        uSpriteBannedFlags |= BANNED_LIFEESSENCE;
    if (itemBannedItemsLifeSeed.at20)
        uSpriteBannedFlags |= BANNED_LIFESEED;
    if (itemBannedItemsSuperArmor.at20)
        uSpriteBannedFlags |= BANNED_SUPERARMOR;
    if (itemBannedItemsCrystalBall.at20)
        uSpriteBannedFlags |= BANNED_CRYSTALBALL;

    // powerups
    if (itemBannedItemsJumpBoots.at20)
        uSpriteBannedFlags |= BANNED_JUMPBOOTS;
    if (itemBannedItemsCloak.at20)
        uSpriteBannedFlags |= BANNED_CLOAK;
    if (itemBannedItemsDeathMask.at20)
        uSpriteBannedFlags |= BANNED_DEATHMASK;
    if (itemBannedItemsAkimbo.at20)
        uSpriteBannedFlags |= BANNED_AKIMBO;
    if (itemBannedItemsReflect.at20)
        uSpriteBannedFlags |= BANNED_REFLECT;

    return uSpriteBannedFlags;
}

short gQuickLoadSlot = kLoadSaveSlotQuick;

void ShowDifficulties()
{
    gGameMenuMgr.Push(&menuDifficulty, 3);
}

void SetMonsters(CGameMenuItemZCycle *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    const char bEnable = itemCustomDifficultyMonsterSettings.m_nFocus > 0;
    itemCustomDifficultyEnemyDifficulty.bEnable = bEnable;
    itemCustomDifficultyEnemyQuantity.bEnable = bEnable;
    itemCustomDifficultyEnemyHealth.bEnable = bEnable;
    itemCustomDifficultyEnemySpeed.bEnable = bEnable;
    itemCustomDifficultyEnemyShuffle.bEnable = bEnable;
    itemCustomDifficultyBannedMonsters.bEnable = bEnable;
}

void SetDifficultyAndStart(CGameMenuItemChain *pItem)
{
    gGameOptions.nDifficulty = pItem->at30;
    gGameOptions.nMonsterSettings = 1;
    gGameOptions.nMonsterRespawnTime = 3600; // default (30 secs)
    gGameOptions.nEnemyQuantity = gGameOptions.nDifficulty;
    gGameOptions.nEnemyHealth = gGameOptions.nDifficulty;
    playerSetSkill(gGameOptions.nDifficulty); // set skill to same value as current difficulty
    gGameOptions.nEnemySpeed = 0;
    gGameOptions.bEnemyShuffle = false;
    gGameOptions.bPitchforkOnly = false;
    gGameOptions.bPermaDeath = 0;
    gGameOptions.nDamageMul = 0;
    gGameOptions.uSpriteBannedFlags = BANNED_NONE;
    gGameOptions.nLevel = 0;
    if (!gVanilla) // don't reset gameflags for vanilla mode
        gGameOptions.uGameFlags = kGameFlagNone;
    gGameOptions.uNetGameFlags = kNetGameFlagNone;
    if (gDemo.bPlaying)
        gDemo.StopPlayback();
    else if (gDemo.bRecording)
        gDemo.Close();
    gStartNewGame = true;
    gAutosaveInCurLevel = false;
    gQuickLoadSlot = kLoadSaveNull;
    gCheatMgr.ResetCheats();
    if (Bstrlen(gGameOptions.szUserMap))
    {
        levelAddUserMap(gGameOptions.szUserMap);
        levelSetupOptions(gGameOptions.nEpisode, gGameOptions.nLevel);
        StartLevel(&gGameOptions);
        viewResizeView(gViewSize);
    }
    gGameMenuMgr.Deactivate();
}

void SetCustomDifficultyMenu(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    itemCustomDifficultyStartLevel.nValue = 0;
    if (Bstrlen(gGameOptions.szUserMap)) // custom map selected, disable level select cycle item
    {
        itemCustomDifficultyStartLevel.bEnable = 0;
    }
    else
    {
        dassert(gGameOptions.nEpisode >= 0 && gGameOptions.nEpisode < gEpisodeCount);
        EPISODEINFO *pEpisodeInfo = &gEpisodeInfo[gGameOptions.nEpisode];
        if (pEpisodeInfo->nLevels <= 1)
        {
            itemCustomDifficultyStartLevel.bEnable = 0;
            itemCustomDifficultyStartLevel.nRangeHigh = 0;
        }
        else
        {
            itemCustomDifficultyStartLevel.bEnable = 1;
            itemCustomDifficultyStartLevel.nRangeHigh = pEpisodeInfo->nLevels-1;
        }
    }
    itemCustomDifficultyStartLevel.bNoDraw = !itemCustomDifficultyStartLevel.bEnable;
}

void SetCustomDifficultyAndStart(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    gGameOptions.nDifficulty = ClipRange(itemCustomDifficultyEnemyDifficulty.nValue, 0, 4);
    gGameOptions.nMonsterSettings = ClipRange(itemCustomDifficultyMonsterSettings.m_nFocus, 0, ARRAY_SSIZE(zMonsterStrings)-1);
    if (gGameOptions.nMonsterSettings <= 1)
        gGameOptions.nMonsterRespawnTime = 3600; // default (30 secs)
    else if (gGameOptions.nMonsterSettings == 2)
        gGameOptions.nMonsterRespawnTime = 15 * kTicRate; // 15 secs
    else
        gGameOptions.nMonsterRespawnTime = (gGameOptions.nMonsterSettings - 2) * 30 * kTicRate, gGameOptions.nMonsterSettings = ClipRange(gGameOptions.nMonsterSettings, 0, 2);
    gGameOptions.nEnemyQuantity = ClipRange(itemCustomDifficultyEnemyQuantity.nValue, 0, 4);
    gGameOptions.nEnemyHealth = ClipRange(itemCustomDifficultyEnemyHealth.nValue, 0, 4);
    playerSetSkill(itemCustomDifficultyPlayerDamage.nValue);
    gGameOptions.nEnemySpeed = ClipRange(itemCustomDifficultyEnemySpeed.m_nFocus, 0, 4);
    gGameOptions.bEnemyShuffle = !!itemCustomDifficultyEnemyShuffle.at20;
    gGameOptions.bPitchforkOnly = !!itemCustomDifficultyPitchfork.at20;
    gGameOptions.bPermaDeath = !!itemCustomDifficultyPermaDeath.at20;
    gGameOptions.nDamageMul = ClipRange(itemCustomDifficultyDamageMul.m_nFocus, 0, 20) - 5;
    gGameOptions.uSpriteBannedFlags = SetBannedSprites(1);
    gGameOptions.nLevel = 0;
    if (!gVanilla) // don't reset gameflags for vanilla mode
        gGameOptions.uGameFlags = kGameFlagNone;
    gGameOptions.uNetGameFlags = kNetGameFlagNone;
    if (gDemo.bPlaying)
        gDemo.StopPlayback();
    else if (gDemo.bRecording)
        gDemo.Close();
    gStartNewGame = true;
    gAutosaveInCurLevel = false;
    gQuickLoadSlot = kLoadSaveNull;
    gCheatMgr.ResetCheats();
    if (Bstrlen(gGameOptions.szUserMap))
    {
        levelAddUserMap(gGameOptions.szUserMap);
        levelSetupOptions(gGameOptions.nEpisode, gGameOptions.nLevel);
        StartLevel(&gGameOptions);
        viewResizeView(gViewSize);
    }
    else if (itemCustomDifficultyStartLevel.nValue > 0)
        gGameOptions.nLevel = itemCustomDifficultyStartLevel.nValue;
    gGameMenuMgr.Deactivate();
}

void SetFirstLaunchOptions(CGameMenuItemChain *pItem)
{
    gSetup.firstlaunch = 0;
    if (pItem == &itemFirstLaunchNotBlood)
    {
        gGameMenuMgr.Pop(); // close menu
        return;
    }
    if (pItem == &itemFirstLaunchVanilla)
    {
        gSlopeTilting = 1;
        gAimReticle = 0;
        gAutoAim = 1;
        gAutoRun = 0;
        gShowWeapon = 0;
        gWeaponSwitch = 1;
        SetGameVanillaMode(1);
        gAutosave = 0;
        gRestoreLastSave = 0;
        gPowerupDuration = 0;
        gPowerupStyle = 0;
        gPowerupShowOxygenSupply = gPowerupShowDivingSuit = 0;
        gSecretStyle = 0;
        gShowCompleteTime = 0;
        gHudRatio = 1;
        gViewSize = 5;
        viewResizeView(gViewSize);
        gShowMapTitle = 0;
        gWeaponInterpolate = 0;
        gCenterHoriz = 0;
        gWeatherEffect = 0;
        gRadialMenuToggle = 3;
    }
    else if (pItem == &itemFirstLaunchNBlood)
    {
        gAimReticle = 0;
        gAutoAim = 1;
        gAutoRun = 0;
        gShowWeapon = 0;
        gWeaponSwitch = 1;
        gAutosave = 0;
        gRestoreLastSave = 0;
        gPowerupStyle = 0;
        gPowerupShowOxygenSupply = gPowerupShowDivingSuit = 0;
        gSecretStyle = 0;
        gShowCompleteTime = 0;
        gHudRatio = 0;
        gViewSize = 2;
        viewResizeView(gViewSize);
        gCenterHoriz = 0;
        gWeatherEffect = 0;
        gRadialMenuToggle = 3;
    }
    itemOptionsDisplayViewBoolSlopeTilting.at20 = gSlopeTilting;
    itemOptionsDisplayCrosshair.m_nFocus = gAimReticle;
    itemOptionsGameCycleAutoAim.m_nFocus = gAutoAim;
    itemOptionsGameBoolAutoRun.at20 = !!gAutoRun;
    itemOptionsGameWeaponSwitch.m_nFocus = gWeaponSwitch;
    itemOptionsGameAutosaveMode.m_nFocus = gAutosave;
    itemOptionsGameRestoreLastSave.at20 = gRestoreLastSave;
    itemOptionsDisplayPowerupDuration.at20 = gPowerupDuration;
    itemOptionsDisplayBoolPowerupStyle.at20 = gPowerupStyle;
    itemOptionsDisplayBoolPowerupStyle.bEnable = !!gPowerupDuration;
    itemOptionsDisplayPowerupPosition.bEnable = !!gPowerupDuration;
    itemOptionsDisplayCycleShowOxygen.m_nFocus = gPowerupShowOxygenSupply;
    itemOptionsDisplayBoolShowDivingSuit.at20 = gPowerupShowDivingSuit;
    itemOptionsDisplayBoolShowDivingSuit.bEnable = !!gPowerupDuration;
    itemOptionsDisplayViewSecretMessageStyle.m_nFocus = gSecretStyle;
    itemOptionsDisplayViewBoolLevelCompleteTime.at20 = gShowCompleteTime;
    itemOptionsDisplayViewHudRatio.m_nFocus = gHudRatio;
    itemOptionsDisplayViewHudSize.nValue = gViewSize;
    itemOptionsDisplayBoolShowMapTitle.at20 = gShowMapTitle;
    itemOptionsDisplayViewWeaponInterpolation.m_nFocus = gWeaponInterpolate;
    itemOptionsDisplayViewBoolCenterHoriz.at20 = gCenterHoriz;
    itemOptionsDisplayViewWeatherEffect.at20 = gWeatherEffect;
    itemOptionsControlRadialToggle.m_nFocus = gRadialMenuToggle;
    gGameMenuMgr.Pop(); // close menu
}

void SetVideoMode(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    resolution_t p = { xres, yres, fullscreen, bpp, 0 };
    int32_t prend = videoGetRenderMode();
    int32_t pvsync = vsync;

    int32_t nResolution = itemOptionsDisplayModeResolution.m_nFocus;
    resolution_t n = { gResolution[nResolution].xdim, gResolution[nResolution].ydim,
                       (gResolution[nResolution].flags & RES_FS) ? itemOptionsDisplayModeFullscreen.at20 : 0,
                       (nRendererValues[itemOptionsDisplayModeRenderer.m_nFocus] == REND_CLASSIC) ? 8 : gResolution[nResolution].bppmax, 0 };
    int32_t UNUSED(nrend) = nRendererValues[itemOptionsDisplayModeRenderer.m_nFocus];
    int32_t nvsync = nVSyncValues[itemOptionsDisplayModeVSync.m_nFocus];
    r_maxfps = itemOptionsDisplayModeFrameLimit.nValue;
    g_frameDelay = calcFrameDelay(r_maxfps);

    if (videoSetGameMode(n.flags, n.xdim, n.ydim, n.bppmax, upscalefactor) < 0)
    {
        if (videoSetGameMode(p.flags, p.xdim, p.ydim, p.bppmax, upscalefactor) < 0)
        {
            videoSetRenderMode(prend);
            ThrowError("Échec de la restauration de l'ancien mode vidéo.");
        }
        else
        {
            onvideomodechange(p.bppmax > 8);
            vsync = videoSetVsync(pvsync);
        }
    }
    else onvideomodechange(n.bppmax > 8);

    viewResizeView(gViewSize);
    vsync = videoSetVsync(nvsync);
    gSetup.fullscreen = fullscreen;
    gSetup.xdim = xres;
    gSetup.ydim = yres;
    gSetup.bpp = bpp;

#ifdef USE_OPENGL
    itemOptionsDisplayModePolymost.bEnable = videoGetRenderMode() == REND_POLYMOST;
#endif
}

void SetWidescreen(CGameMenuItemZBool *pItem)
{
    r_usenewaspect = pItem->at20;
    viewUpdateSkyRatio();
    viewUpdateWeatherRatio();
}

void SetWeaponSelectMode(CGameMenuItemZCycle *pItem)
{
    gShowWeaponSelect = pItem->m_nFocus % ARRAY_SSIZE(pzRandomizerModeStrings);
}

void SetDetail(CGameMenuItemSlider *pItem)
{
    gDetail = pItem->nValue;
}

void SetFOV(CGameMenuItemSlider *pItem)
{
    gFov = pItem->nValue;
    viewUpdateSkyRatio();
    viewUpdateWeatherRatio();
}

void SetOxygenSupply(CGameMenuItemZCycle *pItem)
{
    gPowerupShowOxygenSupply = pItem->m_nFocus % ARRAY_SSIZE(pzPowerupOxygenMeter);
}

void SetDivingSuit(CGameMenuItemZBool *pItem)
{
    gPowerupShowDivingSuit = pItem->at20;
}

void SetupVideoModeMenu(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    for (int i = 0; i < gResolutionNum; i++)
    {
        if (gSetup.xdim == gResolution[i].xdim && gSetup.ydim == gResolution[i].ydim)
        {
            itemOptionsDisplayModeResolution.m_nFocus = i;
            break;
        }
    }
    itemOptionsDisplayModeFullscreen.at20 = gSetup.fullscreen;
#ifdef USE_OPENGL
    for (int i = 0; i < 2; i++)
    {
        if (videoGetRenderMode() == nRendererValues[i])
        {
            itemOptionsDisplayModeRenderer.m_nFocus = i;
            break;
        }
    }
#endif
    for (int i = 0; i < itemOptionsDisplayModeVSync.m_nItems; i++)
    {
        if (vsync == nVSyncValues[i])
        {
            itemOptionsDisplayModeVSync.m_nFocus = i;
            break;
        }
    }
    itemOptionsDisplayModeFrameLimit.nValue = ClipLow(r_maxfps, 30);
}

void PreDrawVideoModeMenu(CGameMenuItem *pItem)
{
    if (pItem == &itemOptionsDisplayModeFullscreen)
        pItem->bEnable = !!(gResolution[itemOptionsDisplayModeResolution.m_nFocus].flags & RES_FS);
#ifdef USE_OPENGL
    else if (pItem == &itemOptionsDisplayModeRenderer)
        pItem->bEnable = gResolution[itemOptionsDisplayModeResolution.m_nFocus].bppmax > 8;
#endif
}

void UpdateVideoColorMenu(CGameMenuItemSliderFloat *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    g_videoGamma = itemOptionsDisplayColorGamma.fValue;
    g_videoContrast = itemOptionsDisplayColorContrast.fValue;
    g_videoSaturation = itemOptionsDisplayColorSaturation.fValue;
    r_ambientlight = itemOptionsDisplayColorVisibility.fValue;
    r_ambientlightrecip = 1.f/r_ambientlight;
    gBrightness = GAMMA_CALC<<2;
    videoSetPalette(gBrightness>>2, gLastPal, 0);
}

void UpdateVideoPalette(void)
{
    scrCustomizePalette(gCustomPalette % ARRAY_SSIZE(srcCustomPaletteStr), gCustomPaletteCIEDE2000, gCustomPaletteGrayscale, gCustomPaletteInvert);
    videoSetPalette(gBrightness>>2, gLastPal, 0);
#ifdef USE_OPENGL
    if (!r_useindexedcolortextures && (videoGetRenderMode() != REND_CLASSIC))
    {
        videoResetMode();
        if (videoSetGameMode(fullscreen, xres, yres, bpp, upscalefactor))
            ThrowError("restartvid: Reset failed...\n");
        onvideomodechange(gSetup.bpp>8);
    }
#endif
}

void UpdateVideoPaletteCycleMenu(CGameMenuItemZCycle *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    gCustomPalette = itemOptionsDisplayColorPaletteCustom.m_nFocus % ARRAY_SSIZE(srcCustomPaletteStr);
    gCustomPaletteInvert = itemOptionsDisplayColorPaletteInvert.m_nFocus % ARRAY_SSIZE(pzInvertPaletteStrings);
    UpdateVideoPalette();
}

void UpdateVideoPaletteBoolMenu(CGameMenuItemZBool *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    gCustomPaletteCIEDE2000 = itemOptionsDisplayColorPaletteCIEDE2000.at20;
    gCustomPaletteGrayscale = itemOptionsDisplayColorPaletteGrayscale.at20;
    UpdateVideoPalette();
}

void PreDrawDisplayColor(CGameMenuItem *pItem)
{
    if (pItem == &itemOptionsDisplayColorContrast)
        pItem->bEnable = gammabrightness;
    else if (pItem == &itemOptionsDisplayColorSaturation)
        pItem->bEnable = gammabrightness;
}

void ResetVideoColor(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    g_videoGamma = DEFAULT_GAMMA;
    g_videoContrast = DEFAULT_CONTRAST;
    g_videoSaturation = DEFAULT_SATURATION;
    gBrightness = 0;
    r_ambientlight = r_ambientlightrecip = 1.f;
    gCustomPalette = itemOptionsDisplayColorPaletteCustom.m_nFocus = 0;
    gCustomPaletteCIEDE2000 = itemOptionsDisplayColorPaletteCIEDE2000.at20 = 0;
    gCustomPaletteGrayscale = itemOptionsDisplayColorPaletteGrayscale.at20 = 0;
    gCustomPaletteInvert = itemOptionsDisplayColorPaletteInvert.m_nFocus = 0;
    scrCustomizePalette(gCustomPalette % ARRAY_SSIZE(srcCustomPaletteStr), gCustomPaletteCIEDE2000, gCustomPaletteGrayscale, gCustomPaletteInvert);
    videoSetPalette(gBrightness>>2, gLastPal, 0);
#ifdef USE_OPENGL
    if (!r_useindexedcolortextures && (videoGetRenderMode() != REND_CLASSIC))
    {
        videoResetMode();
        if (videoSetGameMode(fullscreen, xres, yres, bpp, upscalefactor))
            ThrowError("restartvid: Reset failed...\n");
        onvideomodechange(gSetup.bpp>8);
    }
#endif
}

#ifdef USE_OPENGL
void SetupVideoPolymostMenu(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    itemOptionsDisplayPolymostTextureMode.m_nFocus = 0;
    for (int i = 0; i < 2; i++)
    {
        if (nTextureModeValues[i] == gltexfiltermode)
        {
            itemOptionsDisplayPolymostTextureMode.m_nFocus = i;
            break;
        }
    }
    itemOptionsDisplayPolymostAnisotropy.m_nFocus = 0;
    for (int i = 0; i < 6; i++)
    {
        if (nAnisotropyValues[i] == glanisotropy)
        {
            itemOptionsDisplayPolymostAnisotropy.m_nFocus = i;
            break;
        }
    }
    itemOptionsDisplayPolymostTrueColorTextures.at20 = usehightile;
    itemOptionsDisplayPolymostTexQuality.m_nFocus = r_downsize;
    itemOptionsDisplayPolymostPreloadCache.at20 = useprecache;
    itemOptionsDisplayPolymostTexCache.m_nFocus = glusetexcache;
    itemOptionsDisplayPolymostDetailTex.at20 = r_detailmapping;
    itemOptionsDisplayPolymostGlowTex.at20 = r_glowmapping;
    itemOptionsDisplayPolymost3DModels.at20 = usemodels;
    itemOptionsDisplayPolymostDeliriumBlur.at20 = gDeliriumBlur;
    itemOptionsDisplayPolymostUseColorIndexedTex.at20 = r_useindexedcolortextures;
    itemOptionsDisplayPolymostShadeInterpolation.at20 = r_shadeinterpolate;
    itemOptionsDisplayPolymostShadeInterpolation.bEnable = !!r_useindexedcolortextures;
    itemOptionsDisplayPolymostYShearing.at20 = r_yshearing;
}

void UpdateTextureMode(CGameMenuItemZCycle *pItem)
{
    gltexfiltermode = nTextureModeValues[pItem->m_nFocus];
    gltexapplyprops();
}

void UpdateAnisotropy(CGameMenuItemZCycle *pItem)
{
    glanisotropy = nAnisotropyValues[pItem->m_nFocus];
    gltexapplyprops();
}

void UpdateTrueColorTextures(CGameMenuItemZBool *pItem)
{
    usehightile = pItem->at20;
}
#endif

void DoModeChange(void)
{
    videoResetMode();
    if (videoSetGameMode(fullscreen, xres, yres, bpp, upscalefactor))
        OSD_Printf("restartvid: Reset failed...\n");
    onvideomodechange(gSetup.bpp > 8);
}

#ifdef USE_OPENGL
void UpdateTexQuality(CGameMenuItemZCycle *pItem)
{
    r_downsize = pItem->m_nFocus;
    texcache_invalidate();
    r_downsizevar = r_downsize;
    DoModeChange();
}

void UpdatePreloadCache(CGameMenuItemZBool *pItem)
{
    useprecache = pItem->at20;
}

void UpdateTexCache(CGameMenuItemZCycle *pItem)
{
    glusetexcache = pItem->m_nFocus;
}

void UpdateDetailTex(CGameMenuItemZBool *pItem)
{
    r_detailmapping = pItem->at20;
}

void UpdateGlowTex(CGameMenuItemZBool *pItem)
{
    r_glowmapping = pItem->at20;
}

void Update3DModels(CGameMenuItemZBool *pItem)
{
    usemodels = pItem->at20;
}

void UpdateDeliriumBlur(CGameMenuItemZBool *pItem)
{
    gDeliriumBlur = pItem->at20;
}

void UpdateTexColorIndex(CGameMenuItemZBool *pItem)
{
    r_useindexedcolortextures = pItem->at20;
    itemOptionsDisplayPolymostShadeInterpolation.bEnable = pItem->at20;
}

void UpdateShadeInterpolation(CGameMenuItemZBool *pItem)
{
    r_shadeinterpolate = pItem->at20;
}

void UpdateYShrearing(CGameMenuItemZBool *pItem)
{
    r_yshearing = pItem->at20;
}

void UpdateRollAngle(CGameMenuItemSlider *pItem)
{
    gRollAngle = pItem->nValue;
}

void PreDrawDisplayPolymost(CGameMenuItem *pItem)
{
    if (pItem == &itemOptionsDisplayPolymostTexQuality)
        pItem->bEnable = usehightile;
    else if (pItem == &itemOptionsDisplayPolymostPreloadCache)
        pItem->bEnable = usehightile;
    else if (pItem == &itemOptionsDisplayPolymostTexCache)
        pItem->bEnable = glusetexcompr && usehightile;
    else if (pItem == &itemOptionsDisplayPolymostDetailTex)
        pItem->bEnable = usehightile;
    else if (pItem == &itemOptionsDisplayPolymostGlowTex)
        pItem->bEnable = usehightile;
}
#endif

void SetNetGameMode(CGameMenuItemZCycle *pItem)
{
    if ((itemNetGameMode.m_nFocus+1) == kGameTypeCoop) // hide multiplayer game length settings
    {
        itemNetGameSliderTimeLimit.bEnable = 0;
        itemNetGameSliderTimeLimit.bNoDraw = !itemNetGameSliderTimeLimit.bEnable;
        itemNetGameSliderScoreLimit.bEnable = 0;
        itemNetGameSliderScoreLimit.bNoDraw = !itemNetGameSliderScoreLimit.bEnable;
        itemNetGameSliderLivesLimit.bEnable = 1;
        itemNetGameSliderLivesLimit.bNoDraw = !itemNetGameSliderLivesLimit.bEnable;
        itemNetStartBoolSecondWind.at20 = 0;
    }
    else // hide co-op game length settings
    {
        itemNetGameSliderTimeLimit.bEnable = 1;
        itemNetGameSliderTimeLimit.bNoDraw = !itemNetGameSliderTimeLimit.bEnable;
        itemNetGameSliderScoreLimit.bEnable = 1;
        itemNetGameSliderScoreLimit.bNoDraw = !itemNetGameSliderScoreLimit.bEnable;
        itemNetGameSliderLivesLimit.bEnable = 0;
        itemNetGameSliderLivesLimit.bNoDraw = !itemNetGameSliderLivesLimit.bEnable;
        itemNetStartBoolSecondWind.at20 = 1;
    }

    if (pItem == &itemNetGameMode)
    {
        const int nGameType = pItem->m_nFocus+1;
        itemNetStart1.m_pzText2 = zNetGameTypes[pItem->m_nFocus];
        itemNetGameBoolExit.bEnable = nGameType != kGameTypeCoop;
        itemNetGameBoolExit.bNoDraw = !itemNetGameBoolExit.bEnable;
        itemNetGameBoolPlayerColors.bEnable = nGameType != kGameTypeTeams;
        itemNetGameBoolPlayerColors.bNoDraw = !itemNetGameBoolPlayerColors.bEnable;
        itemNetGameBoolFriendlyFire.bEnable = nGameType != kGameTypeBloodBath;
        itemNetGameBoolFriendlyFire.bNoDraw = !itemNetGameBoolFriendlyFire.bEnable;
        itemNetGameCycleKey.bEnable = nGameType == kGameTypeCoop;
        itemNetGameCycleKey.bNoDraw = !itemNetGameCycleKey.bEnable;
        itemNetGameCycleItemWeapon.bEnable = nGameType == kGameTypeCoop;
        itemNetGameCycleItemWeapon.bNoDraw = !itemNetGameCycleItemWeapon.bEnable;
        itemNetGameBoolAutoTeams.bEnable = nGameType == kGameTypeTeams;
        itemNetGameBoolAutoTeams.bNoDraw = !itemNetGameBoolAutoTeams.bEnable;
        itemNetGameBoolTeamColors.bEnable = nGameType == kGameTypeTeams;
        itemNetGameBoolTeamColors.bNoDraw = !itemNetGameBoolTeamColors.bEnable;
        itemNetGameBoolTeamFlags.bEnable = nGameType == kGameTypeTeams;
        itemNetGameBoolTeamFlags.bNoDraw = !itemNetGameBoolTeamFlags.bEnable;
        itemNetGameBoolJuggernaut.bEnable = nGameType == kGameTypeBloodBath;
        itemNetGameBoolJuggernaut.bNoDraw = !itemNetGameBoolJuggernaut.bEnable;
        itemNetGameCycleShowWeaponsOverride.bEnable = nGameType != kGameTypeTeams;
        itemNetGameCycleShowWeaponsOverride.bNoDraw = !itemNetGameCycleShowWeaponsOverride.bEnable;
        itemNetGameCycleShowWeaponsOverrideTeams.bEnable = nGameType == kGameTypeTeams;
        itemNetGameCycleShowWeaponsOverrideTeams.bNoDraw = !itemNetGameCycleShowWeaponsOverrideTeams.bEnable;
        itemNetGameCycleSpawnLocation.bEnable = nGameType != kGameTypeCoop;
        itemNetGameCycleSpawnLocation.bNoDraw = !itemNetGameCycleSpawnLocation.bEnable;
        itemNetStartBoolSpectatorMode.bEnable = nGameType != kGameTypeCoop;
        itemNetStartBoolSpectatorMode.bNoDraw = !itemNetStartBoolSpectatorMode.bEnable;
        return;
    }

    if ((pItem == &itemNetGameCycleItemWeapon) && (pItem->m_nFocus > 0)) // if adjusted keep weapon/item settings, set spawn weapon to pitchfork
        itemNetGameCycleSpawnWeapon.m_nFocus = 0;
    else if ((pItem == &itemNetGameCycleSpawnWeapon) && (pItem->m_nFocus > 0)) // if adjusted spawn with weapon, turn off keep weapon/item settings as it will overwrite any weapon picked up after spawning
        itemNetGameCycleItemWeapon.m_nFocus = 0;
}

void SetNetShowWeapon(CGameMenuItemZCycle *pItem)
{
    if (pItem != &itemNetGameCycleShowWeaponsOverride)
        itemNetGameCycleShowWeaponsOverride.SetTextIndex(ClipHigh(pItem->m_nFocus, ARRAY_SIZE(zShowWeapon)-1));
    if (pItem != &itemNetGameCycleShowWeaponsOverrideTeams)
        itemNetGameCycleShowWeaponsOverrideTeams.SetTextIndex(ClipHigh(pItem->m_nFocus, ARRAY_SIZE(zShowWeaponTeams)-1));
}

void SetNetMonsterMenu(CGameMenuItemZCycle *pItem)
{
    itemNetStart5.m_pzText2 = zMonsterStrings[itemNetMonsterSettings.m_nFocus];

    if ((pItem == &itemNetStart4) || !pItem)
    {
        itemNetMonsterQuantity.nValue = itemNetStart4.m_nFocus;
        itemNetMonsterHealth.nValue = itemNetStart4.m_nFocus;
    }

    for (int i = 0; i < menuNetworkGameMonsters.m_nItems; i++)
    {
        if (menuNetworkGameMonsters.pItemList[i] == &itemNetMonsterTitle)
            continue;
        if (menuNetworkGameMonsters.pItemList[i] == &itemNetMonsterSettings)
            continue;
        if (menuNetworkGameMonsters.pItemList[i] == &itemBloodQAV)
            continue;
        menuNetworkGameMonsters.pItemList[i]->bEnable = itemNetMonsterSettings.m_nFocus != 0;
    }
}

void UpdateSoundToggle(CGameMenuItemZBool *pItem)
{
    SoundToggle = pItem->at20;
    if (!SoundToggle)
        FX_StopAllSounds();
}

void UpdateMusicToggle(CGameMenuItemZBool *pItem)
{
    MusicToggle = pItem->at20;
    if (!MusicToggle)
        sndStopSong();
    else
    {
        if (gGameStarted || gDemo.bPlaying)
            sndPlaySong(gGameOptions.zLevelSong, true);
    }
}

void UpdateCDToggle(CGameMenuItemZBool *pItem)
{
    CDAudioToggle = pItem->at20;
    if (gGameStarted || gDemo.bPlaying)
        levelTryPlayMusicOrNothing(gGameOptions.nEpisode, gGameOptions.nLevel);
}

void SetDoppler(CGameMenuItemZBool *pItem)
{
    DopplerToggle = pItem->at20;
}

void UpdateSoundVolume(CGameMenuItemSlider *pItem)
{
    sndSetFXVolume(pItem->nValue);
}

void UpdateMusicVolume(CGameMenuItemSlider *pItem)
{
    sndSetMusicVolume(pItem->nValue);
}

void UpdateSoundRate(CGameMenuItemZCycle *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
}

void UpdateNumVoices(CGameMenuItemSlider *pItem)
{
    NumVoices = ClipRange(pItem->nValue, 16, 255);
}

void UpdateSpeakerAngle(CGameMenuItemSlider *pItem)
{
    gSoundEarAng = ClipRange(pItem->nValue, 15, 90);
}

void UpdateCalebTalk(CGameMenuItemZCycle *pItem)
{
    gCalebTalk = pItem->m_nFocus % ARRAY_SIZE(pzCalebTalkStrings);
}

void UpdateMusicDevice(CGameMenuItemZCycle *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    itemOptionsSoundSF2Bank.bEnable = 0;
    itemOptionsSoundSF2Bank.bNoDraw = 1;
    switch (nMusicDeviceValues[itemOptionsSoundMusicDevice.m_nFocus])
    {
    case ASS_SF2:
        itemOptionsSoundSF2Bank.bEnable = 1;
        itemOptionsSoundSF2Bank.bNoDraw = 0;
        break;
    }
}

void SetSound(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    MixRate = nSoundRateValues[itemOptionsSoundSampleRate.m_nFocus];
    NumVoices = itemOptionsSoundNumVoices.nValue;
    MusicDevice = nMusicDeviceValues[itemOptionsSoundMusicDevice.m_nFocus];
    Bstrcpy(SF2_BankFile, sf2bankfile);
    sfxTerm();
    sndTerm();

    sndInit();
    sfxInit();

    if (MusicToggle && (gGameStarted || gDemo.bPlaying))
        sndPlaySong(gGameOptions.zLevelSong, true);
}

void PreDrawSound(CGameMenuItem *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
}

void SetupOptionsSound(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    itemOptionsSoundSoundToggle.at20 = SoundToggle;
    itemOptionsSoundMusicToggle.at20 = MusicToggle;
    itemOptionsSoundMonoStereo.at20 = gStereo;
    itemOptionsSoundCDToggle.at20 = CDAudioToggle;
    itemOptionsSoundDoppler.at20 = DopplerToggle;
    itemOptionsSoundDoppler.bEnable = gStereo;
    itemOptionsSoundSampleRate.m_nFocus = 0;
    for (int i = 0; i < 3; i++)
    {
        if (nSoundRateValues[i] == MixRate)
        {
            itemOptionsSoundSampleRate.m_nFocus = i;
            break;
        }
    }
    itemOptionsSoundNumVoices.nValue = NumVoices;
    itemOptionsSoundSpeakerAngle.nValue = gSoundEarAng;
    itemOptionsSoundCalebTalk.m_nFocus = gCalebTalk % ARRAY_SIZE(pzCalebTalkStrings);
    itemOptionsSoundMusicDevice.m_nFocus = 0;
    for (int i = 0; i < (int)ARRAY_SIZE(nMusicDeviceValues); i++)
    {
        if (nMusicDeviceValues[i] == MusicDevice)
        {
            itemOptionsSoundMusicDevice.m_nFocus = i;
            break;
        }
    }

    UpdateMusicDevice(NULL);
}

void SetupPollJoystick(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    if (CONTROL_JoyPresent && CONTROL_JoystickEnabled && !itemOptionsControlJoystickButtons.bEnable) // if joysticks menu was never initialized, and a controller is now detected, setup the menu
    {
        itemOptionsControlJoystickButtons.bEnable = 1;
        itemOptionsControlJoystickAxes.bEnable = 1;
        itemOptionsControlJoystickMisc.bEnable = 1;
        SetupJoystickMenu();
    }
}

void UpdatePlayerName(CGameMenuItemZEdit *pItem, CGameMenuEvent *pEvent)
{
    UNREFERENCED_PARAMETER(pItem);
    if (pEvent->at0 == kMenuEventEnter)
        netBroadcastPlayerInfoUpdate(myconnectindex);
}

void UpdatePlayerSkill(CGameMenuItemZCycle *pItem)
{
    gSkill = pItem->m_nFocus % ARRAY_SIZE(pzPlayerSkillStrings);
    if ((numplayers > 1) || (gGameOptions.nGameType != kGameTypeSinglePlayer)) // if multiplayer session is active
        netBroadcastPlayerInfoUpdate(myconnectindex);
}

void UpdatePlayerTeamPreference(CGameMenuItemZCycle *pItem)
{
    gPlayerTeamPreference = pItem->m_nFocus % ARRAY_SIZE(pzPlayerTeamPreferenceStrings);
    if ((numplayers > 1) || (gGameOptions.nGameType != kGameTypeSinglePlayer)) // if multiplayer session is active
    {
        netBroadcastPlayerInfoUpdate(myconnectindex);
        if (gGameOptions.bAutoTeams && (gGameOptions.nGameType == kGameTypeTeams))
        {
            viewSetMessage("Les équipes automatiques sont activées : impossible de changer d'équipe.", 8, MESSAGE_PRIORITY_INI); // 8: gold
            gNetNotifyProfileUpdate = false;
        }
    }
}

void UpdatePlayerColorPreference(CGameMenuItemZCycle *pItem)
{
    gPlayerColorPreference = pItem->m_nFocus % ARRAY_SIZE(pzPlayerColorPreferenceStrings);
    if ((numplayers > 1) || (gGameOptions.nGameType != kGameTypeSinglePlayer)) // if multiplayer session is active
        netBroadcastPlayerInfoUpdate(myconnectindex);
}

void UpdatePlayerModel(CGameMenuItemZBool *pItem)
{
    gPlayerModel = pItem->at20;
    if ((numplayers > 1) || (gGameOptions.nGameType != kGameTypeSinglePlayer)) // if multiplayer session is active
        netBroadcastPlayerInfoUpdate(myconnectindex);
}

void SetShowPlayerNames(CGameMenuItemZBool *pItem)
{
    gShowPlayerNames = pItem->at20;
}

void SetShowWeapons(CGameMenuItemZCycle *pItem)
{
    gShowWeapon = pItem->m_nFocus;
}

void UpdateTeamsScoreDisplay(CGameMenuItemZBool *pItem)
{
    gTeamsScoreStyle = pItem->at20;
}

void UpdatePlayerChatMessageSound(CGameMenuItemZBool *pItem)
{
    gChatSnd = pItem->at20;
}

void UpdatePlayerMultiTimeLimitSound(CGameMenuItemZBool *pItem)
{
    gMultiTimeAlarm = pItem->at20;
}

void UpdatePlayerColorMessages(CGameMenuItemZBool *pItem)
{
    gColorMsg = pItem->at20;
}

void UpdatePlayerKillObituaryMessages(CGameMenuItemZBool *pItem)
{
    gKillObituary = pItem->at20;
}

void UpdatePlayerKillMessage(CGameMenuItemZBool *pItem)
{
    gKillMsg = pItem->at20;
}

void UpdatePlayerMultiKill(CGameMenuItemZCycle *pItem)
{
    gMultiKill = pItem->m_nFocus % ARRAY_SIZE(pzPlayerMultiKillStrings);
}

void SetMouseAimMode(CGameMenuItemZBool *pItem)
{
    gMouseAiming = pItem->at20;
}

void SetMouseVerticalAim(CGameMenuItemZBool *pItem)
{
    gMouseAim = pItem->at20;
}

void SetMouseXSensitivity(CGameMenuItemSliderFloat *pItem)
{
    CONTROL_MouseAxesSensitivity[0] = pItem->fValue;
}

void SetMouseYSensitivity(CGameMenuItemSliderFloat*pItem)
{
    CONTROL_MouseAxesSensitivity[1] = pItem->fValue;
}

void SetupMouseMenu(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    itemOptionsControlMouseAimFlipped.at20 = gMouseAimingFlipped;
    itemOptionsControlMouseAimMode.at20 = gMouseAiming;
    itemOptionsControlMouseVerticalAim.at20 = gMouseAim;
    // itemOptionsControlMouseXScale.nValue = CONTROL_MouseAxesScale[0];
    // itemOptionsControlMouseYScale.nValue = CONTROL_MouseAxesScale[1];
}

void SetupJoystickButtonsMenu(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    const int nMaxJoyButtons = (joystick.numButtons * 2) + ((joystick.numHats > 0) * 4);
    for (int nPage = 0; nPage < MAXJOYSTICKBUTTONPAGES; nPage++) // go through each axis and setup binds
    {
        for (int nButton = 0; nButton < JOYSTICKITEMSPERPAGE; nButton++)
        {
            if (nButton >= nMaxJoyButtons) // reached end of button list
                return;
            const char bDoubleTap = nButton & 1;
            const int nJoyButton = ((nPage * JOYSTICKITEMSPERPAGE)>>1) + (nButton>>1); // we halve the button index because button lists are listed in pairs of single tap/double tap inputs
            auto pButton = pItemOptionsControlJoyButton[nPage][nButton];
            if (!pButton)
                break;
            pButton->m_nFocus = 0;
            for (int j = 0; j < NUMGAMEFUNCTIONS+1; j++)
            {
                if (JoystickFunctions[nJoyButton][bDoubleTap] == nGamefuncsValues[j])
                {
                    pButton->m_nFocus = j;
                    break;
                }
            }
        }
    }
}

void SetupJoystickAxesMenu(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    for (int nAxis = 0; nAxis < MAXJOYAXES; nAxis++) // set settings for each listed joystick axis
    {
        if (pItemOptionsControlJoystickAxis[nAxis] == NULL) // reached end of list, stop
            return;
        pItemOptionsControlJoystickAxisScale[nAxis]->nValue = JoystickAnalogueScale[nAxis];
        switch (JoystickAnalogueAxes[nAxis])
        {
        case analog_lookingupanddown:
            pItemOptionsControlJoystickAxisAnalogue[nAxis]->m_nFocus = 4;
            break;
        case analog_moving:
            pItemOptionsControlJoystickAxisAnalogue[nAxis]->m_nFocus = 3;
            break;
        case analog_strafing:
            pItemOptionsControlJoystickAxisAnalogue[nAxis]->m_nFocus = 2;
            break;
        case analog_turning:
            pItemOptionsControlJoystickAxisAnalogue[nAxis]->m_nFocus = 1;
            break;
        default: // unsupported/none
            pItemOptionsControlJoystickAxisAnalogue[nAxis]->m_nFocus = 0;
            break;
        }
        pItemOptionsControlJoystickAxisAnalogueInvert[nAxis]->at20 = JoystickAnalogueInvert[nAxis];
        pItemOptionsControlJoystickAxisDigitalPos[nAxis]->m_nFocus = 0;
        for (int j = 0; j < NUMGAMEFUNCTIONS+1; j++)
        {
            if (JoystickDigitalFunctions[nAxis][0] == nGamefuncsValues[j])
            {
                pItemOptionsControlJoystickAxisDigitalPos[nAxis]->m_nFocus = j;
                break;
            }
        }
        pItemOptionsControlJoystickAxisDigitalNeg[nAxis]->m_nFocus = 0;
        for (int j = 0; j < NUMGAMEFUNCTIONS+1; j++)
        {
            if (JoystickDigitalFunctions[nAxis][1] == nGamefuncsValues[j])
            {
                pItemOptionsControlJoystickAxisDigitalNeg[nAxis]->m_nFocus = j;
                break;
            }
        }
        pItemOptionsControlJoystickAxisDeadzone[nAxis]->nValue = JoystickAnalogueDead[nAxis];
        pItemOptionsControlJoystickAxisSaturate[nAxis]->nValue = JoystickAnalogueSaturate[nAxis];
        pItemOptionsControlJoystickAxisSnapZone[nAxis]->nValue = JoystickAnalogueSnap[nAxis];
    }
}

inline void GenerateJoystickAxisHeatmap(const int nAxis)
{
    if (!waloff[kAxisHeatmapTile])
    {
        tileAllocTile(kAxisHeatmapTile, 48, 48, 0, 0);
        tileSetSize(kAxisHeatmapTile, 48, 48);
    }
    dassert(waloff[kAxisHeatmapTile] != 0);
    CONTROL_GetAxisHeatMap(nAxis, (uint8_t*)waloff[kAxisHeatmapTile], 48, 48, 0, 31, true);
    tileInvalidate(kAxisHeatmapTile, -1, -1);
}

void SetupJoystickAxisHeatmap(CGameMenuItemChain* pItem)
{
    for (int nAxis = 0; nAxis < MAXJOYAXES; nAxis++)
    {
        if (pItem == pItemOptionsControlJoystickAxis[nAxis])
        {
            GenerateJoystickAxisHeatmap(nAxis);
            break;
        }
    }
}

void SetJoystickScale(CGameMenuItemSlider* pItem)
{
    for (int nAxis = 0; nAxis < MAXJOYAXES; nAxis++)
    {
        if (pItem == pItemOptionsControlJoystickAxisScale[nAxis])
        {
            JoystickAnalogueScale[nAxis] = pItem->nValue;
            CONTROL_SetAnalogAxisScale(nAxis, JoystickAnalogueScale[nAxis], controldevice_joystick);
            break;
        }
    }
}

void SetJoystickAnalogue(CGameMenuItemZCycle* pItem)
{
    for (int nAxis = 0; nAxis < MAXJOYAXES; nAxis++)
    {
        if (pItem == pItemOptionsControlJoystickAxisAnalogue[nAxis])
        {
            switch (pItem->m_nFocus)
            {
            case 4: // looking up/down
                JoystickAnalogueAxes[nAxis] = analog_lookingupanddown;
                break;
            case 3: // moving
                JoystickAnalogueAxes[nAxis] = analog_moving;
                break;
            case 2: // strafing
                JoystickAnalogueAxes[nAxis] = analog_strafing;
                break;
            case 1: // turning
                JoystickAnalogueAxes[nAxis] = analog_turning;
                break;
            case 0: // none
            default:
                JoystickAnalogueAxes[nAxis] = -1;
                break;
            }
            CONTROL_MapAnalogAxis(nAxis, JoystickAnalogueAxes[nAxis]);
            break;
        }
    }
}

void SetJoystickAnalogueInvert(CGameMenuItemZBool* pItem)
{
    for (int nAxis = 0; nAxis < MAXJOYAXES; nAxis++)
    {
        if (pItem == pItemOptionsControlJoystickAxisAnalogueInvert[nAxis])
        {
            JoystickAnalogueInvert[nAxis] = pItem->at20;
            CONTROL_SetAnalogAxisInvert(nAxis, JoystickAnalogueInvert[nAxis]);
            break;
        }
    }
}

void SetJoystickDigitalPos(CGameMenuItemZCycle* pItem)
{
    for (int nAxis = 0; nAxis < MAXJOYAXES; nAxis++)
    {
        if (pItem == pItemOptionsControlJoystickAxisDigitalPos[nAxis])
        {
            for (int j = 0; j < NUMGAMEFUNCTIONS+1; j++)
            {
                if (JoystickDigitalFunctions[nAxis][0] == nGamefuncsValues[j])
                {
                    int nFunc = nGamefuncsValues[pItem->m_nFocus];
                    JoystickDigitalFunctions[nAxis][0] = nFunc;
                    CONTROL_MapDigitalAxis(nAxis, JoystickDigitalFunctions[nAxis][0], 0);
                    return;
                }
            }
        }
    }
}

void SetJoystickDigitalNeg(CGameMenuItemZCycle* pItem)
{
    for (int nAxis = 0; nAxis < MAXJOYAXES; nAxis++)
    {
        if (pItem == pItemOptionsControlJoystickAxisDigitalNeg[nAxis])
        {
            for (int j = 0; j < NUMGAMEFUNCTIONS+1; j++)
            {
                if (JoystickDigitalFunctions[nAxis][1] == nGamefuncsValues[j])
                {
                    int nFunc = nGamefuncsValues[pItem->m_nFocus];
                    JoystickDigitalFunctions[nAxis][1] = nFunc;
                    CONTROL_MapDigitalAxis(nAxis, JoystickDigitalFunctions[nAxis][1], 1);
                    return;
                }
            }
        }
    }
}

void SetJoystickDeadzone(CGameMenuItemSlider* pItem)
{
    for (int nAxis = 0; nAxis < MAXJOYAXES; nAxis++)
    {
        if (pItem == pItemOptionsControlJoystickAxisDeadzone[nAxis])
        {
            JoystickAnalogueDead[nAxis] = pItem->nValue;
            JOYSTICK_SetDeadZone(nAxis, JoystickAnalogueDead[nAxis], JoystickAnalogueSaturate[nAxis]);
            GenerateJoystickAxisHeatmap(nAxis);
            break;
        }
    }
}

void SetJoystickSaturate(CGameMenuItemSlider* pItem)
{
    for (int nAxis = 0; nAxis < MAXJOYAXES; nAxis++)
    {
        if (pItem == pItemOptionsControlJoystickAxisSaturate[nAxis])
        {
            JoystickAnalogueSaturate[nAxis] = pItem->nValue;
            JOYSTICK_SetDeadZone(nAxis, JoystickAnalogueDead[nAxis], JoystickAnalogueSaturate[nAxis]);
            GenerateJoystickAxisHeatmap(nAxis);
            break;
        }
    }
}

void SetJoystickSnapZone(CGameMenuItemSlider* pItem)
{
    for (int nAxis = 0; nAxis < MAXJOYAXES; nAxis++)
    {
        if (pItem == pItemOptionsControlJoystickAxisSnapZone[nAxis])
        {
            JoystickAnalogueSnap[nAxis] = pItem->nValue;
            JOYSTICK_SetSnapZone(nAxis, JoystickAnalogueSnap[nAxis]);
            GenerateJoystickAxisHeatmap(nAxis);
            break;
        }
    }
}

void PreDrawControlMouse(CGameMenuItem *pItem)
{
    if (pItem == &itemOptionsControlMouseVerticalAim)
        pItem->bEnable = !gMouseAiming;
}

void SetMouseButton(CGameMenuItemZCycle *pItem)
{
    for (int i = 0; i < MENUMOUSEFUNCTIONS; i++)
    {
        if (pItem == pItemOptionsControlMouseButton[i])
        {
            int nFunc = nGamefuncsValues[pItem->m_nFocus];
            MouseFunctions[MenuMouseDataIndex[i][0]][MenuMouseDataIndex[i][1]] = nFunc;
            CONTROL_MapButton(nFunc, MenuMouseDataIndex[i][0], MenuMouseDataIndex[i][1], controldevice_mouse);
            CONTROL_FreeMouseBind(MenuMouseDataIndex[i][0]);
            break;
        }
    }
}

void SetJoyButton(CGameMenuItemZCycle *pItem)
{
    for (int nPage = 0; nPage < MAXJOYSTICKBUTTONPAGES; nPage++) // find selected menu item used for this bind
    {
        for (int nButton = 0; nButton < JOYSTICKITEMSPERPAGE; nButton++)
        {
            if (pItem == pItemOptionsControlJoyButton[nPage][nButton]) // found menu item, now bind function to joystick button
            {
                const char bDoubleTap = nButton & 1;
                const int nJoyButton = ((nPage * JOYSTICKITEMSPERPAGE)>>1) + (nButton>>1); // we halve the button index because button lists are listed in pairs of single tap/double tap inputs
                int nFunc = nGamefuncsValues[pItem->m_nFocus];
                JoystickFunctions[nJoyButton][bDoubleTap] = nFunc;
                CONTROL_MapButton(nFunc, nJoyButton, bDoubleTap, controldevice_joystick);
                return;
            }
        }
    }
}

void SetupMouseButtonMenu(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    for (int i = 0; i < MENUMOUSEFUNCTIONS; i++)
    {
        auto pItem = pItemOptionsControlMouseButton[i];
        pItem->m_nFocus = 0;
        for (int j = 0; j < NUMGAMEFUNCTIONS+1; j++)
        {
            if (MouseFunctions[MenuMouseDataIndex[i][0]][MenuMouseDataIndex[i][1]] == nGamefuncsValues[j])
            {
                pItem->m_nFocus = j;
                break;
            }
        }
    }
}

void SetupNetworkMenu(void)
{
    if (strlen(gNetAddress) > 0)
        strncpy(zNetAddressBuffer, gNetAddress, sizeof(zNetAddressBuffer)-1);

    menuNetwork.Add(&itemNetworkTitle, false);
    menuNetwork.Add(&itemNetworkHost, true);
    menuNetwork.Add(&itemNetworkJoin, false);
    menuNetwork.Add(&itemNetworkPlayer, false);
    menuNetwork.Add(&itemBloodQAV, false);

    menuNetworkHost.Add(&itemNetworkHostTitle, false);
    menuNetworkHost.Add(&itemNetworkHostPlayerNum, true);
    menuNetworkHost.Add(&itemNetworkHostPort, false);
    menuNetworkHost.Add(&itemNetworkHostHost, false);
    menuNetworkHost.Add(&itemBloodQAV, false);

    menuNetworkJoin.Add(&itemNetworkJoinTitle, false);
    menuNetworkJoin.Add(&itemNetworkJoinAddress, true);
    menuNetworkJoin.Add(&itemNetworkJoinPort, false);
    menuNetworkJoin.Add(&itemNetworkJoinJoin, false);
    menuNetworkJoin.Add(&itemBloodQAV, false);
}

void SetupNetworkHostMenu(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
}

void SetupNetworkJoinMenu(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
}

void NetworkHostGame(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    sndStopSong();
    FX_StopAllSounds();
    UpdateDacs(0, true);
    gNetPlayers = itemNetworkHostPlayerNum.nValue;
    gNetPort = strtoul(zNetPortBuffer, NULL, 10);
    if (!gNetPort)
        gNetPort = kNetDefaultPort;
    gNetMode = NETWORK_SERVER;
    netInitialize(false);
    gGameMenuMgr.Deactivate();
    gQuitGame = gRestartGame = true;
}

void NetworkJoinGame(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    sndStopSong();
    FX_StopAllSounds();
    UpdateDacs(0, true);
    strcpy(gNetAddress, zNetAddressBuffer);
    gNetPort = strtoul(zNetPortBuffer, NULL, 10);
    if (!gNetPort)
        gNetPort = kNetDefaultPort;
    gNetMode = NETWORK_CLIENT;
    netInitialize(false);
    gGameMenuMgr.Deactivate();
    gQuitGame = gRestartGame = true;
}

void SaveGameProcess(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
}

inline void UpdateSaveGameItemText(int nSlot)
{
    switch (nSlot) // set save slot text flag
    {
    case kLoadSaveSlot0:
        itemSaveGame0.at37 = 0;
        break;
    case kLoadSaveSlot1:
        itemSaveGame1.at37 = 0;
        break;
    case kLoadSaveSlot2:
        itemSaveGame2.at37 = 0;
        break;
    case kLoadSaveSlot3:
        itemSaveGame3.at37 = 0;
        break;
    case kLoadSaveSlot4:
        itemSaveGame4.at37 = 0;
        break;
    case kLoadSaveSlot5:
        itemSaveGame5.at37 = 0;
        break;
    case kLoadSaveSlot6:
        itemSaveGame6.at37 = 0;
        break;
    case kLoadSaveSlot7:
        itemSaveGame7.at37 = 0;
        break;
    case kLoadSaveSlot8:
        itemSaveGame8.at37 = 0;
        break;
    case kLoadSaveSlot9:
        itemSaveGame9.at37 = 0;
        break;
    default:
        break;
    }
}

void SaveGame(CGameMenuItemZEditBitmap *pItem, CGameMenuEvent *event)
{
    char strSaveGameName[BMAX_PATH];
    int nSlot = pItem->at28;
    if (gGameOptions.nGameType != kGameTypeSinglePlayer || !gGameStarted)
        return;
    if (event->at0 != 6/* || strSaveGameName[0]*/)
    {
        gGameMenuMgr.Deactivate();
        return;
    }
    if (G_ModDirSnprintf(strSaveGameName, BMAX_PATH, "game00%02d.sav", nSlot))
        return;
    memset(gGameOptions.szUserGameName, 0, sizeof(gGameOptions.szSaveGameName));
    strcpy(gGameOptions.szUserGameName, strRestoreGameStrings[nSlot]);
    memset(gGameOptions.szSaveGameName, 0, sizeof(gGameOptions.szSaveGameName));
    sprintf(gGameOptions.szSaveGameName, "%s", strSaveGameName);
    gGameOptions.nSaveGameSlot = nSlot;
    if (gShowLoadingSavingBackground)
    {
        viewLoadingScreen(gMenuPicnum, "Sauvegarde", "Sauvegarde de la partie", strRestoreGameStrings[nSlot]);
        videoNextPage();
    }
    gSaveGameNum = nSlot;
    LoadSave::SaveGame(strSaveGameName);
    gGameOptions.picEntry = gSavedOffset;
    gSaveGameOptions[nSlot] = gGameOptions;
    LoadUpdateSaveGame(nSlot, gProfile[myconnectindex].skill);
    UpdateSaveGameItemText(nSlot);
    gQuickLoadSlot = nSlot;
    gGameMenuMgr.Deactivate();
    viewSetMessage("Partie sauvegardée");
}

void QuickSaveGame(void)
{
    char strSaveGameName[BMAX_PATH];
    if (gGameOptions.nGameType != kGameTypeSinglePlayer || !gGameStarted)
        return;
    /*if (strSaveGameName[0])
    {
        gGameMenuMgr.Deactivate();
        return;
    }*/
    if (G_ModDirSnprintf(strSaveGameName, BMAX_PATH, "game00%02d.sav", kLoadSaveSlotQuick))
        return;
    memset(gGameOptions.szUserGameName, 0, sizeof(gGameOptions.szSaveGameName));
    snprintf(gGameOptions.szUserGameName, sizeof(gGameOptions.szUserGameName), "%s rapide", gGameOptions.zLevelName);
    memset(gGameOptions.szSaveGameName, 0, sizeof(gGameOptions.szSaveGameName));
    sprintf(gGameOptions.szSaveGameName, "%s", strSaveGameName);
    gGameOptions.nSaveGameSlot = kLoadSaveSlotQuick;
    if (gShowLoadingSavingBackground)
    {
        viewLoadingScreen(gMenuPicnum, "Sauvegarde", "Sauvegarde de la partie", strRestoreGameStrings[kLoadSaveSlotQuick]);
        videoNextPage();
    }
    LoadSave::SaveGame(strSaveGameName);
    gGameOptions.picEntry = gSavedOffset;
    gSaveGameOptions[kLoadSaveSlotQuick] = gGameOptions;
    LoadUpdateSaveGame(kLoadSaveSlotQuick, gProfile[myconnectindex].skill);
    UpdateSaveGameItemText(kLoadSaveSlotQuick);
    gQuickLoadSlot = kLoadSaveSlotQuick;
    gGameMenuMgr.Deactivate();
    viewSetMessage("Partie sauvegardée");
}

void AutosaveGame(bool bLevelStartSave)
{
    char strSaveGameName[BMAX_PATH];
    int nSlot = bLevelStartSave ? kLoadSaveSlotSpawn : kLoadSaveSlotKey;
    if (gGameOptions.nGameType != kGameTypeSinglePlayer || !gGameStarted)
        return;
    if (G_ModDirSnprintf(strSaveGameName, BMAX_PATH, "gameautosave%1d.sav", nSlot - kLoadSaveSlotSpawn))
        return;
    snprintf(gGameOptions.szUserGameName, sizeof(gGameOptions.szUserGameName), "%s %s", gGameOptions.zLevelName, nSlot == kLoadSaveSlotSpawn ? "départ": "clé");
    snprintf(gGameOptions.szSaveGameName, sizeof(gGameOptions.szSaveGameName), "%s", strSaveGameName);
    gGameOptions.nSaveGameSlot = nSlot;
    const PLAYER playerTemp = *gMe; // temp player struct while we make autosaving a little more easier (blood is stressful enough already)
    if (!bLevelStartSave) // if key save, reset problematic weapon states
    {
        playerResetWeaponState(gMe, true);
        gMe->invulTime = (int)gFrameClock; // in case they get hitscanned right after loading
    }
    LoadSave::SaveGame(strSaveGameName);
    *gMe = playerTemp; // restore current player struct
    if (!bLevelStartSave) // don't print message on level start autosaves
        viewSetMessage("Sauvegarde automatique...");
    gGameOptions.picEntry = gSavedOffset;
    gSaveGameOptions[nSlot] = gGameOptions;
    LoadUpdateSaveGame(nSlot, gProfile[myconnectindex].skill);
    gQuickLoadSlot = nSlot;
    gAutosaveInCurLevel = true;
}

void LoadGame(CGameMenuItemZEditBitmap *pItem, CGameMenuEvent *event)
{
    UNREFERENCED_PARAMETER(event);
    char strLoadGameName[BMAX_PATH];
    int nSlot = pItem->at28;
    if (gGameOptions.nGameType != kGameTypeSinglePlayer)
        return;
    if (nSlot <= kLoadSaveSlot10)
    {
        if (G_ModDirSnprintf(strLoadGameName, BMAX_PATH, "game00%02d.sav", nSlot))
            return;
    }
    else
    {
        if (G_ModDirSnprintf(strLoadGameName, BMAX_PATH, "gameautosave%1d.sav", nSlot == kLoadSaveSlotSpawn ? 0 : 1))
            return;
    }
    int const bakpathsearchmode = pathsearchmode;
    pathsearchmode = 1;
    if (!testkopen(strLoadGameName, 0))
    {
        pathsearchmode = bakpathsearchmode;
        return;
    }
    if (!gGameStarted || LoadSavedInCurrentSession(nSlot)) // if save slot is from a different session, set autosave state to false
        gAutosaveInCurLevel = false;
    if (gShowLoadingSavingBackground)
    {
        viewLoadingScreen(gMenuPicnum, "Chargement", "Chargement de la sauvegarde", strRestoreGameStrings[nSlot]);
        videoNextPage();
    }
    LoadSave::LoadGame(strLoadGameName);
    gGameMenuMgr.Deactivate();
    gQuickLoadSlot = nSlot;
    pathsearchmode = bakpathsearchmode;
}

void QuickLoadGame(void)
{
    char strLoadGameName[BMAX_PATH];
    if (gGameOptions.nGameType != kGameTypeSinglePlayer)
        return;
    if (gQuickLoadSlot < kLoadSaveSlotAutosave)
    {
        if (G_ModDirSnprintf(strLoadGameName, BMAX_PATH, "game00%02d.sav", gQuickLoadSlot))
            return;
    }
    else
    {
        if (G_ModDirSnprintf(strLoadGameName, BMAX_PATH, "gameautosave%1d.sav", gQuickLoadSlot == kLoadSaveSlotSpawn ? 0 : 1))
            return;
    }
    int const bakpathsearchmode = pathsearchmode;
    pathsearchmode = 1;
    if (!testkopen(strLoadGameName, 0))
    {
        pathsearchmode = bakpathsearchmode;
        return;
    }
    if (!LoadSavedInCurrentSession(gQuickLoadSlot)) // if save slot is from a different session, set autosave state to false
        gAutosaveInCurLevel = false;
    if (gShowLoadingSavingBackground)
    {
        viewLoadingScreen(gMenuPicnum, "Chargement", "Chargement de la sauvegarde", strRestoreGameStrings[gQuickLoadSlot]);
        videoNextPage();
    }
    LoadSave::LoadGame(strLoadGameName);
    gGameMenuMgr.Deactivate();
    pathsearchmode = bakpathsearchmode;
}

void SetupLevelMenuItem(int nEpisode)
{
    dassert(nEpisode >= 0 && nEpisode < gEpisodeCount);
    itemNetStart3.SetTextArray(zLevelNames[nEpisode], gEpisodeInfo[nEpisode].nLevels, 0);
}

void SetupNetLevels(CGameMenuItemZCycle *pItem)
{
    SetupLevelMenuItem(pItem->m_nFocus);
    NetClearUserMap(pItem);
}

void NetLoadItemsConfig(void)
{
    int hFile = kopen4load(zUserItemName, 0);
    if (hFile == -1)
        return;
    uint32_t uBannedItems = 0;
    if ((uint32_t)kread(hFile, &uBannedItems, sizeof(uBannedItems)) != sizeof(uBannedItems))
    {
        kclose(hFile);
        return;
    }
    kclose(hFile);

    // weapons
    itemBannedItemsFlare.at20 = !!(uBannedItems&BANNED_FLARE);
    itemBannedItemsShotgun.at20 = !!(uBannedItems&BANNED_SHOTGUN);
    itemBannedItemsTommyGun.at20 = !!(uBannedItems&BANNED_TOMMYGUN);
    itemBannedItemsNapalm.at20 = !!(uBannedItems&BANNED_NAPALM);
    itemBannedItemsTNT.at20 = !!(uBannedItems&BANNED_TNT);
    itemBannedItemsSpray.at20 = !!(uBannedItems&BANNED_SPRAYCAN);
    itemBannedItemsTesla.at20 = !!(uBannedItems&BANNED_TESLA);
    itemBannedItemsLifeLeech.at20 = !!(uBannedItems&BANNED_LIFELEECH);
    itemBannedItemsVoodoo.at20 = !!(uBannedItems&BANNED_VOODOO);
    itemBannedItemsProxy.at20 = !!(uBannedItems&BANNED_PROXY);
    itemBannedItemsRemote.at20 = !!(uBannedItems&BANNED_REMOTE);

    // items
    itemBannedItemsMedKit.at20 = !!(uBannedItems&BANNED_MEDKIT);
    itemBannedItemsLifeEssence.at20 = !!(uBannedItems&BANNED_LIFEESSENCE);
    itemBannedItemsLifeSeed.at20 = !!(uBannedItems&BANNED_LIFESEED);
    itemBannedItemsSuperArmor.at20 = !!(uBannedItems&BANNED_SUPERARMOR);
    itemBannedItemsCrystalBall.at20 = !!(uBannedItems&BANNED_CRYSTALBALL);

    // powerups
    itemBannedItemsJumpBoots.at20 = !!(uBannedItems&BANNED_JUMPBOOTS);
    itemBannedItemsCloak.at20 = !!(uBannedItems&BANNED_CLOAK);
    itemBannedItemsDeathMask.at20 = !!(uBannedItems&BANNED_DEATHMASK);
    itemBannedItemsAkimbo.at20 = !!(uBannedItems&BANNED_AKIMBO);
    itemBannedItemsReflect.at20 = !!(uBannedItems&BANNED_REFLECT);
}

void NetLoadTestMap(void)
{
    netBroadcastUserMapPath(zUserMapName);
    itemNetStart11.m_pzText = zNetStartGame;
}

void NetAlertMissingMap(char bError)
{
    itemNetStart11.m_pzText = bError ? zNetStartGameError : zNetStartGame;
}

void NetClearUserMap(CGameMenuItemZCycle *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    memset(zUserMapName, 0, sizeof(zUserMapName));
    itemNetStart11.m_pzText = zNetStartGame;
}

void StartNetGame(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    gPacketStartGame.gameType = itemNetGameMode.m_nFocus+1;
    if (gPacketStartGame.gameType == kGameTypeSinglePlayer)
        gPacketStartGame.gameType = kGameTypeBloodBath;
    gPacketStartGame.uNetGameFlags = kNetGameFlagNone;
    if (gPacketStartGame.gameType != kGameTypeCoop) // bloodbath/teams score and time limits
    {
        if (itemNetGameSliderScoreLimit.nValue > 0)
            gPacketStartGame.uNetGameFlags |= (ClipRange(itemNetGameSliderScoreLimit.nValue, 1, 255)<<kNetGameFlagScoresLimitBase)&kNetGameFlagScoresLimitMask;
        if (itemNetGameSliderTimeLimit.nValue > 0)
            gPacketStartGame.uNetGameFlags |= (ClipRange(itemNetGameSliderTimeLimit.nValue, 1, 63)<<kNetGameFlagTimeLimitBase)&kNetGameFlagTimeLimitMask;
    }
    else if (itemNetGameSliderLivesLimit.nValue > 0) // co-op lives
        gPacketStartGame.uNetGameFlags |= (ClipRange(itemNetGameSliderLivesLimit.nValue, 1, 255)<<kNetGameFlagScoresLimitBase)&kNetGameFlagScoresLimitMask;
    if (!itemNetGameBoolExit.at20 && (gPacketStartGame.gameType != kGameTypeCoop))
        gPacketStartGame.uNetGameFlags |= kNetGameFlagNoLevelExit;
    if (!itemNetGameBoolTeleFrag.at20)
        gPacketStartGame.uNetGameFlags |= kNetGameFlagNoTeleFrag;
    if (!itemNetGameBoolSkillOverride.at20)
        gPacketStartGame.uNetGameFlags |= kNetGameFlagSkillIssue;
    if (!itemNetGameBoolModelOverride.at20)
        gPacketStartGame.uNetGameFlags |= kNetGameFlagCalebOnly;
    if (!itemNetGameBoolPlayerColors.at20)
        gPacketStartGame.uNetGameFlags |= kNetGameFlagVanillaColors;
    if (!itemNetGameBoolTeamColors.at20)
        gPacketStartGame.uNetGameFlags |= kNetGameFlagNoTeamColors;
    if (itemNetGameCycleSpawnLocation.m_nFocus > 0)
        gPacketStartGame.uNetGameFlags |= itemNetGameCycleSpawnLocation.m_nFocus == 1 ? kNetGameFlagSpawnSmart : kNetGameFlagSpawnDist;
    if (gPacketStartGame.gameType == kGameTypeTeams)
    {
        if (!itemNetGameBoolTeamFlags.at20)
            gPacketStartGame.uNetGameFlags |= kNetGameFlagNoTeamFlags;
        if (itemNetGameCycleShowWeaponsOverrideTeams.m_nFocus == 1)
            gPacketStartGame.uNetGameFlags |= kNetGameFlagHideWeaponsCloak;
        else if (itemNetGameCycleShowWeaponsOverrideTeams.m_nFocus == 2)
            gPacketStartGame.uNetGameFlags |= kNetGameFlagHideWeaponsAlways;
        else if (itemNetGameCycleShowWeaponsOverrideTeams.m_nFocus == 3)
            gPacketStartGame.uNetGameFlags |= kNetGameFlagHideWeaponsTeams;
    }
    else
    {
        if (itemNetGameBoolJuggernaut.at20)
            gPacketStartGame.uNetGameFlags |= kNetGameFlagJuggernautGame;
        if (itemNetGameCycleShowWeaponsOverride.m_nFocus == 1)
            gPacketStartGame.uNetGameFlags |= kNetGameFlagHideWeaponsCloak;
        else if (itemNetGameCycleShowWeaponsOverride.m_nFocus == 2)
            gPacketStartGame.uNetGameFlags |= kNetGameFlagHideWeaponsAlways;
    }
    if (itemNetGameCycleMirrorModeOverride.m_nFocus & 1)
        gPacketStartGame.uNetGameFlags |= kNetGameFlagMirrorHoriz;
    if (itemNetGameCycleMirrorModeOverride.m_nFocus & 2)
        gPacketStartGame.uNetGameFlags |= kNetGameFlagMirrorVert;
    if (!itemNetStartBoolChaseView.at20)
        gPacketStartGame.uNetGameFlags |= kNetGameFlagNoChaseView;
    if (!itemNetStartBoolHolstering.at20)
        gPacketStartGame.uNetGameFlags |= kNetGameFlagNoHolstering;
    if ((itemNetStartBoolSecondWind.at20 && gPacketStartGame.gameType == kGameTypeCoop) || (!itemNetStartBoolSecondWind.at20 && gPacketStartGame.gameType != kGameTypeCoop))
        gPacketStartGame.uNetGameFlags |= kNetGameFlagSecondWindToggle;
    if (itemNetStartBoolSpectatorMode.at20)
        gPacketStartGame.uNetGameFlags |= kNetGameFlagSpectatingAllow;
    if (itemNetStartBoolLagCompensation.at20)
        gPacketStartGame.uNetGameFlags |= kNetGameFlagLagCompensation;
    gPacketStartGame.episodeId = itemNetStart2.m_nFocus;
    gPacketStartGame.levelId = itemNetStart3.m_nFocus;
    gPacketStartGame.difficulty = itemNetStart4.m_nFocus;
    gPacketStartGame.weaponSettings = itemNetStart6.m_nFocus;
    gPacketStartGame.itemSettings = itemNetStart7.m_nFocus;
    gPacketStartGame.respawnSettings = 0;
    gPacketStartGame.bFriendlyFire = itemNetGameBoolFriendlyFire.at20;
    gPacketStartGame.keySettings = itemNetGameCycleKey.m_nFocus;
    gPacketStartGame.itemWeaponSettings = itemNetGameCycleItemWeapon.m_nFocus;
    gPacketStartGame.bAutoTeams = itemNetGameBoolAutoTeams.at20;
    gPacketStartGame.nSpawnProtection = itemNetGameCycleSpawnProtection.m_nFocus;
    gPacketStartGame.nSpawnWeapon = itemNetGameCycleSpawnWeapon.m_nFocus;

    gPacketStartGame.monsterSettings = itemNetMonsterSettings.m_nFocus;
    gPacketStartGame.monsterQuantity = ClipRange(itemNetMonsterQuantity.nValue, 0, 4);
    gPacketStartGame.monsterHealth = ClipRange(itemNetMonsterHealth.nValue, 0, 4);
    gPacketStartGame.monsterSpeed = ClipRange(itemNetMonsterSpeed.m_nFocus, 0, 4);

    ////
    SetGameVanillaMode(0); // turn off vanilla mode for multiplayer so menus don't get bugged
    gPacketStartGame.bQuadDamagePowerup = itemNetMutatorBoolQuadDamagePowerup.at20;
    gPacketStartGame.nBeastVision = itemNetMutatorBoolBeastVision.at20;
    gPacketStartGame.nDamageInvul = itemNetMutatorDamageInvul.m_nFocus % ARRAY_SSIZE(pzDamageInvulBehaviorStrings);
    gPacketStartGame.nProjectileBehavior = itemNetMutatorProjectileBehavior.m_nFocus % ARRAY_SSIZE(pzProjectileBehaviorStrings);
    gPacketStartGame.bNapalmFalloff = itemNetMutatorNapalmFalloff.at20;
    gPacketStartGame.nEnemyBehavior = itemNetMutatorEnemyBehavior.m_nFocus % ARRAY_SSIZE(pzEnemyBehaviorStrings);
    gPacketStartGame.bEnemyRandomTNT = itemNetMutatorBoolEnemyRandomTNT.at20;
    gPacketStartGame.nWeaponsVer = itemNetMutatorWeaponsVer.m_nFocus % ARRAY_SSIZE(pzWeaponsVersionStrings);
    gPacketStartGame.bWeaponImpulseLimit = itemNetMutatorBoolWeaponImpulseLimit.at20;
    gPacketStartGame.nAmmoScale = itemNetMutatorAmmoScale.m_nFocus % ARRAY_SSIZE(pzAmmoScaleStrings);
    gPacketStartGame.bSectorBehavior = itemNetMutatorSectorBehavior.at20;
    gPacketStartGame.nEnemyHitscanProjectiles = itemNetMutatorEnemyHitscanProjectiles.m_nFocus % ARRAY_SSIZE(pzHitscanProjectilesStrings);
    gPacketStartGame.nPlayerHitscanProjectiles = itemNetMutatorPlayerHitscanProjectiles.m_nFocus % ARRAY_SSIZE(pzHitscanProjectilesStrings);
    gPacketStartGame.nGoreBehavior = itemNetMutatorGoreBehavior.m_nFocus % ARRAY_SSIZE(pzGoreBehaviorStrings);
    gPacketStartGame.nGoreCollision = itemNetMutatorGoreCollision.m_nFocus % ARRAY_SSIZE(pzGoreCollisionStrings);
    gPacketStartGame.nPlayerSpeed = itemNetMutatorPlayerSpeed.m_nFocus % ARRAY_SSIZE(pzPlayerSpeeds);
    gPacketStartGame.randomizerMode = itemNetMutatorRandomizerMode.m_nFocus % ARRAY_SSIZE(pzRandomizerModeStrings);
    Bstrncpy(gPacketStartGame.szRandomizerSeed, szRandomizerSeedMenu, sizeof(gPacketStartGame.szRandomizerSeed));
    if (gPacketStartGame.szRandomizerSeed[0] == '\0') // if no seed entered, generate new one before sending packet
        sprintf(gPacketStartGame.szRandomizerSeed, "%08X", QRandom2(gGameMenuMgr.m_mousepos.x*gGameMenuMgr.m_mousepos.y));
    gPacketStartGame.uSpriteBannedFlags = SetBannedSprites(0);
    ////
    Bstrncpy(gPacketStartGame.userMapName, zUserMapName, sizeof(zUserMapName));
    gPacketStartGame.userMap = gPacketStartGame.userMapName[0] != '\0';

    netBroadcastNewGame();
    gStartNewGame = 1;
    gGameMenuMgr.Deactivate();
}

void Restart(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    if (gGameOptions.nGameType == kGameTypeSinglePlayer || numplayers == 1)
    {
        gQuitGame = true;
        gRestartGame = true;
    }
    else
        gQuitRequest = 2;
    gGameMenuMgr.Deactivate();
}

void Quit(CGameMenuItemChain *pItem)
{
    UNREFERENCED_PARAMETER(pItem);
    if (gGameOptions.nGameType == kGameTypeSinglePlayer || numplayers == 1)
        gQuitGame = true;
    else
        gQuitRequest = 1;
    gGameMenuMgr.Deactivate();
}

void MenuSetupEpisodeInfo(void)
{
    memset(zEpisodeNames, 0, sizeof(zEpisodeNames));
    memset(zLevelNames, 0, sizeof(zLevelNames));
    for (int i = 0; i < 6; i++)
    {
        if (i < gEpisodeCount)
        {
            EPISODEINFO *pEpisode = &gEpisodeInfo[i];
            zEpisodeNames[i] = pEpisode->title;
            for (int j = 0; j < kMaxLevels; j++)
            {
                if (j < pEpisode->nLevels)
                {
                    zLevelNames[i][j] = pEpisode->levelsInfo[j].Title;
                }
            }
        }
    }
}

void drawLoadingScreen(int nTile)
{
    char buffer[80];
    if (gGameOptions.nGameType == kGameTypeSinglePlayer)
    {
        if (gDemo.bPlaying)
            sprintf(buffer, "Chargement de la démo");
        else
            sprintf(buffer, "Chargement du niveau");
    }
    else
        sprintf(buffer, "%s", zNetGameTypes[gGameOptions.nGameType-1]);
    viewLoadingScreen(nTile, buffer, levelGetTitle(), NULL);
}
