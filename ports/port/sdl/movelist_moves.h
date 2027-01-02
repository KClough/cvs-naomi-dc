/*
 * movelist_moves.h  The move list's moves, as the game's own command lists have them (src/dc/cmd_data.c, src/dc/train_menu.c),
 * with the names of Justin Gibbins's English translation, and what each groove adds (src/pl_act.c, src/pl_main.c).
 * A move: its kind, its name, and its signs in one row or two: pictures of movelist_game.c's by number, and words.
 */

#ifndef MOVELIST_MOVES_H
#define MOVELIST_MOVES_H

#include <stdint.h>

enum { MOVE, SUPER, SUPER_3, OTHER, RULE };     /* SUPER_3: at level 3 alone. OTHER, RULE: a groove's */

typedef struct { uint8_t kind; const char *name, *signs; } MOVE_CARD;
typedef struct { const char *name, *form; const MOVE_CARD* moves; int count; } MOVE_LIST;

/* the signs' numbers and one; Z_F is the dragon punch's, H_ a direction held */
#define DOWN "\001"
#define RIGHT "\002"
#define DOWN_RIGHT "\003"
#define UP "\004"
#define QUARTER_F "\005"
#define LEFT "\006"
#define HALF_F "\007"
#define DOWN_LEFT "\010"
#define QUARTER_B "\011"
#define LEFT_RIGHT "\012"
#define HALF_B "\013"
#define TURN "\014"
#define Z_F "\015"
#define Z_B "\016"
#define UP_RIGHT "\017"
#define H_LEFT "\020"
#define H_DOWN_LEFT "\021"
#define H_LEFT_RIGHT "\022"
#define H_DOWN_UP "\023"
#define H_DOWN "\024"
#define LK "\025"
#define HK "\026"
#define LP "\027"
#define HP "\030"
#define PLUS "\031"
#define OPEN "\032"
#define CLOSE "\033"
#define OR "\034"
#define NEXT "\035"
#define THEN "\036"     /* the small arrow between two steps */
#define AND "\177"      /* parts two words */
#define ROW "\037"      /* the second row */

static const MOVE_CARD list_00[] = {     /* RYU */
    { MOVE, "Hadouken", QUARTER_F PLUS LP OR HP },
    { MOVE, "Shakunetsu Hadouken", HALF_F PLUS LP OR HP },
    { MOVE, "Shouryuken", Z_F PLUS LP OR HP },
    { MOVE, "(Air) Tatsumaki Senpukyaku", OPEN "IN AIR" CLOSE QUARTER_B PLUS LK OR HK },
    { SUPER, "Shinku Hadouken", QUARTER_F QUARTER_F PLUS LP OR HP },
    { SUPER, "Shinku Tatsumaki", QUARTER_B QUARTER_B PLUS LK OR HK },
    { SUPER_3, "Shin Shouryuken", QUARTER_F DOWN DOWN_RIGHT PLUS LK OR HK },
};
static const MOVE_CARD list_01[] = {     /* RYU, extra */
    { MOVE, "Hadouken", QUARTER_F PLUS LP OR HP },
    { MOVE, "Shakunetsu Hadouken", HALF_F PLUS LP OR HP },
    { MOVE, "Shouryuken", Z_F PLUS LP OR HP },
    { MOVE, "(Air) Tatsumaki Senpukyaku", OPEN "IN AIR" CLOSE QUARTER_B PLUS LK OR HK },
    { MOVE, "Ashura Senku", Z_F OPEN Z_B CLOSE PLUS LP HP "SIMULTANEOUSLY" },
    { MOVE, "Ashura Senku", Z_F OPEN Z_B CLOSE PLUS LK HK "SIMULTANEOUSLY" },
    { SUPER, "Shinku Hadouken", HALF_B HALF_B PLUS LP OR HP },
    { SUPER, "Messatsu Goushouryu", QUARTER_F DOWN DOWN_RIGHT PLUS LP OR HP },
    { SUPER_3, "Shungokusatsu", LP LP RIGHT LK HP },
};
static const MOVE_CARD list_02[] = {     /* KEN */
    { MOVE, "Hadouken", QUARTER_F PLUS LP OR HP },
    { MOVE, "Shouryuken", Z_F PLUS LP OR HP },
    { MOVE, "(Air) Tatsumaki Senpukyaku", OPEN "IN AIR" CLOSE QUARTER_B PLUS LK OR HK },
    { MOVE, "Front Rolling Move", QUARTER_B PLUS LP OR HP },
    { MOVE, "Ryusenkyaku", Z_B PLUS LK OR HK },
    { SUPER, "Shouryureppa", QUARTER_F DOWN DOWN_RIGHT PLUS LP OR HP },
    { SUPER, "Shinryuken", QUARTER_F DOWN DOWN_RIGHT PLUS LK OR HK THEN ROW "RAPID PRESS" },
    { SUPER_3, "Shippu Jinraikyaku", QUARTER_B QUARTER_B PLUS LK OR HK },
};
static const MOVE_CARD list_03[] = {     /* KEN, extra */
    { MOVE, "Hadouken", QUARTER_F PLUS LP OR HP },
    { MOVE, "Shouryuken", Z_F PLUS LP OR HP },
    { MOVE, "(Air) Tatsumaki Senpukyaku", OPEN "IN AIR" CLOSE QUARTER_B PLUS LK OR HK },
    { MOVE, "Nataotoshi Kick", RIGHT DOWN_RIGHT DOWN PLUS LK OR HK },
    { MOVE, "Kamabarai Kick", QUARTER_F PLUS LK OR HK },
    { MOVE, "Oosotomawashi Kick", HALF_F PLUS LK OR HK },
    { MOVE, "Inazuma Kakato Kick", "AFTER ANY OF THE ABOVE KICKS" ROW "KEEP ATTACK HELD" },
    { SUPER, "Shouryureppa", QUARTER_F DOWN DOWN_RIGHT PLUS LP OR HP },
};
static const MOVE_CARD list_04[] = {     /* CHUN-LI */
    { MOVE, "Kikouken", HALF_F PLUS LP OR HP },
    { MOVE, "Hyakuretsukyaku", LK OR HK "RAPID PRESS" },
    { MOVE, "Tenshoukyaku", H_DOWN_UP PLUS LK OR HK },
    { MOVE, "Spinning Bird Kick", H_LEFT_RIGHT PLUS LK OR HK },
    { SUPER, "Kikoushou", QUARTER_F QUARTER_F PLUS LP OR HP },
    { SUPER, "Senretsukyaku", H_LEFT_RIGHT LEFT_RIGHT PLUS LK OR HK },
    { SUPER, "Hazan Tenshoukyaku", H_DOWN_LEFT DOWN_RIGHT DOWN_LEFT UP_RIGHT PLUS LK OR HK },
};
static const MOVE_CARD list_05[] = {     /* CHUN-LI, extra */
    { MOVE, "Hyakuretsukyaku", LK OR HK "RAPID PRESS" },
    { MOVE, "(Air) Spinning Bird Kick", OPEN "IN AIR" CLOSE H_DOWN_UP PLUS LK OR HK },
    { SUPER, "Senretsukyaku", H_LEFT_RIGHT LEFT_RIGHT PLUS LK OR HK },
    { SUPER, "Spinning Hornet Kick", H_DOWN_LEFT DOWN_RIGHT DOWN_LEFT UP_RIGHT PLUS LK OR HK },
};
static const MOVE_CARD list_06[] = {     /* GUILE */
    { MOVE, "Sonic Boom", H_LEFT_RIGHT PLUS LP OR HP },
    { MOVE, "Somersault Kick", H_DOWN_UP PLUS LK OR HK },
    { SUPER, "Somersault Strike", H_DOWN_LEFT DOWN_RIGHT DOWN_LEFT UP_RIGHT PLUS LK OR HK },
    { SUPER, "Total Wipeout", H_LEFT_RIGHT LEFT_RIGHT PLUS LP OR HP },
};
static const MOVE_CARD list_07[] = {     /* GUILE, extra */
    { MOVE, "Sonic Boom", H_LEFT_RIGHT PLUS LP OR HP },
    { MOVE, "Somersault Kick", H_DOWN_UP PLUS LK OR HK },
    { SUPER, "Somersault Strike", H_DOWN_LEFT DOWN_RIGHT DOWN_LEFT UP_RIGHT PLUS LK OR HK },
};
static const MOVE_CARD list_08[] = {     /* ZANGIEF */
    { MOVE, "Double Lariat", LP PLUS HP "SIMULTANEOUSLY" },
    { MOVE, "Quick Double Lariat", LK PLUS HK "SIMULTANEOUSLY" },
    { MOVE, "Vanishing Flat", Z_F PLUS LP OR HP },
    { MOVE, "Screw Pile Driver", TURN PLUS LP OR HP },
    { MOVE, "Atomic Suplex", OPEN "NEAR OPPONENT" CLOSE TURN PLUS LK OR HK },
    { MOVE, "Flying Power Bomb", TURN PLUS LK OR HK },
    { SUPER, "Final Atomic Buster", TURN TURN PLUS LP OR HP },
    { SUPER, "Aerial Russian Slam", QUARTER_F DOWN DOWN_RIGHT PLUS LK OR HK },
};
static const MOVE_CARD list_09[] = {     /* ZANGIEF, extra */
    { MOVE, "Double Lariat", LP PLUS HP "SIMULTANEOUSLY" },
    { MOVE, "High Speed Double Lariat", LK PLUS HK "SIMULTANEOUSLY" },
    { MOVE, "Screw Pile Driver", TURN PLUS LP OR HP },
    { SUPER, "Final Atomic Buster", TURN TURN PLUS LP OR HP },
};
static const MOVE_CARD list_10[] = {     /* DHALSIM */
    { MOVE, "Yoga Fire", QUARTER_F PLUS LP OR HP },
    { MOVE, "Yoga Flame", HALF_B PLUS LP OR HP },
    { MOVE, "Yoga Blast", HALF_B PLUS LK OR HK },
    { MOVE, "Yoga Teleport", Z_F OPEN Z_B CLOSE PLUS LP HP "SIMULTANEOUSLY" },
    { MOVE, "Yoga Teleport", Z_F OPEN Z_B CLOSE PLUS LK HK "SIMULTANEOUSLY" },
    { SUPER, "Yoga Volcano", QUARTER_F QUARTER_F PLUS LK OR HK },
    { SUPER, "Yoga Stream", QUARTER_F QUARTER_F PLUS LP OR HP },
};
static const MOVE_CARD list_11[] = {     /* DHALSIM, extra */
    { MOVE, "Yoga Fire", QUARTER_F PLUS LP OR HP },
    { MOVE, "Yoga Flame", HALF_F PLUS LP OR HP },
    { MOVE, "Yoga Blast", HALF_F PLUS LK OR HK },
    { MOVE, "Yoga Teleport", Z_F OPEN Z_B CLOSE PLUS LP HP "SIMULTANEOUSLY" },
    { MOVE, "Yoga Teleport", Z_F OPEN Z_B CLOSE PLUS LK HK "SIMULTANEOUSLY" },
    { SUPER, "Yoga Tempest", HALF_F HALF_F PLUS LP OR HP },
};
static const MOVE_CARD list_12[] = {     /* E.HONDA */
    { MOVE, "Hyakuretsu Harite", LP OR HP "RAPID PRESS" },
    { MOVE, "Super Zutsuki", H_LEFT_RIGHT PLUS LP OR HP },
    { MOVE, "Super Hyakkan Otoshi", H_DOWN_UP PLUS LK OR HK },
    { MOVE, "Ooichou Nage", TURN PLUS LP OR HP },
    { SUPER, "Onimusou", H_LEFT_RIGHT LEFT_RIGHT PLUS LP OR HP },
    { SUPER_3, "Orochi Kudaki", TURN TURN PLUS LP OR HP },
};
static const MOVE_CARD list_13[] = {     /* E.HONDA, extra */
    { MOVE, "Hyakuretsu Harite", LP OR HP "RAPID PRESS" },
    { MOVE, "Super Zutsuki", H_LEFT_RIGHT PLUS LP OR HP },
    { MOVE, "Super Hyakkan Otoshi", H_DOWN_UP PLUS LK OR HK },
    { SUPER, "Onimusou", H_LEFT_RIGHT LEFT_RIGHT PLUS LP OR HP },
};
static const MOVE_CARD list_14[] = {     /* BLANKA */
    { MOVE, "Rolling Attack", H_LEFT_RIGHT PLUS LP OR HP },
    { MOVE, "Back Step Rolling", H_LEFT_RIGHT PLUS LK OR HK },
    { MOVE, "Electric Thunder", LP OR HP "RAPID PRESS" },
    { SUPER, "Direct Lightning", H_LEFT_RIGHT LEFT_RIGHT PLUS LP OR HP },
    { SUPER, "Shout of Earth", H_DOWN_LEFT DOWN_RIGHT DOWN_LEFT UP_RIGHT PLUS LP OR HP THEN "RAPID PRESS" },
};
static const MOVE_CARD list_15[] = {     /* BLANKA, extra */
    { MOVE, "Rolling Attack", H_LEFT_RIGHT PLUS LP OR HP },
    { MOVE, "Vertical Rolling", H_DOWN_UP PLUS LK OR HK },
    { MOVE, "Electric Thunder", LP OR HP "RAPID PRESS" },
    { MOVE, "Surprise Forward", RIGHT PLUS LK HK "SIMULTANEOUSLY" },
    { MOVE, "Surprise Back", LEFT PLUS LK HK "SIMULTANEOUSLY" },
    { SUPER, "Ground Shave Rolling", H_LEFT_RIGHT LEFT_RIGHT PLUS LP OR HP OPEN "CHARGEABLE" CLOSE },
};
static const MOVE_CARD list_16[] = {     /* BALROG */
    { MOVE, "Dash Straight", H_LEFT_RIGHT PLUS LP OR HP },
    { MOVE, "Dash Uppercut", H_LEFT_RIGHT PLUS LK OR HK },
    { MOVE, "Dash Ground Straight", H_LEFT DOWN_RIGHT PLUS LP OR HP },
    { MOVE, "Dash Ground Uppercut", H_LEFT DOWN_RIGHT PLUS LK OR HK },
    { MOVE, "Turn Punch", LP OR HP OR LK OR HK "HOLD AND RELEASE" },
    { MOVE, "Buffalo Headbutt", H_DOWN_UP PLUS LP OR HP },
    { SUPER, "Crazy Buffalo", H_LEFT_RIGHT LEFT_RIGHT PLUS LP OR HP THEN LK OR HK "ALT. ATTACK" },
    { SUPER_3, "Gigaton Punch", H_LEFT_RIGHT LEFT_RIGHT PLUS LK OR HK },
};
static const MOVE_CARD list_17[] = {     /* BALROG, extra */
    { MOVE, "Dash Straight", H_LEFT_RIGHT PLUS LP OR HP },
    { MOVE, "Dash Uppercut", H_LEFT_RIGHT PLUS LK OR HK },
    { MOVE, "Turn Punch", LP OR HP OR LK OR HK "HOLD AND RELEASE" },
    { SUPER, "Crazy Buffalo", H_LEFT_RIGHT LEFT_RIGHT PLUS LP OR HP THEN LK OR HK "ALT. ATTACK" },
};
static const MOVE_CARD list_18[] = {     /* VEGA */
    { MOVE, "Rolling Crystal Flash", H_LEFT_RIGHT PLUS LP OR HP },
    { MOVE, "Sky High Claw", H_DOWN_UP PLUS LP OR HP "WALL BOUNCE" THEN LP OR HP },
    { MOVE, "Flying Barcelona Attack", H_DOWN_UP PLUS LK OR HK "WALL BOUNCE" THEN LP OR HP },
    { MOVE, "Izuna Drop", H_DOWN_UP PLUS LK OR HK "WALL BOUNCE" THEN "NEAR OPPONENT" ROW "ANY WAY BUT" UP PLUS LP OR HP },
    { MOVE, "Scarlet Terror", H_DOWN_LEFT RIGHT PLUS LK OR HK },
    { MOVE, "Back Slash", LP PLUS HP "SIMULTANEOUSLY" },
    { MOVE, "Short Back Slash", LK PLUS HK "SIMULTANEOUSLY" },
    { SUPER, "Flying Barcelona Special", H_DOWN_LEFT DOWN_RIGHT DOWN_LEFT UP_RIGHT PLUS LK OR HK ROW "WALL BOUNCE" THEN LP OR HP },
    { SUPER, "Rolling Izuna Drop", H_DOWN_LEFT DOWN_RIGHT DOWN_LEFT UP_RIGHT PLUS LK OR HK "WALL BOUNCE" THEN ROW "NEAR OPPONENT" AND "ANY WAY BUT" UP PLUS LP OR HP },
    { SUPER, "Scarlet Mirage", H_LEFT_RIGHT LEFT_RIGHT PLUS LK OR HK },
    { SUPER_3, "Red Impact", H_LEFT_RIGHT LEFT_RIGHT PLUS LP OR HP },
};
static const MOVE_CARD list_19[] = {     /* VEGA, extra */
    { MOVE, "Rolling Crystal Flash", H_LEFT_RIGHT PLUS LP OR HP },
    { MOVE, "Sky High Claw", H_DOWN_UP PLUS LP OR HP "WALL BOUNCE" THEN LP OR HP },
    { MOVE, "Flying Barcelona Attack", H_DOWN_UP PLUS LK OR HK "WALL BOUNCE" THEN LP OR HP },
    { MOVE, "Izuna Drop", H_DOWN_UP PLUS LK OR HK "WALL BOUNCE" THEN "NEAR OPPONENT" ROW "ANY WAY BUT" UP PLUS LP OR HP },
    { MOVE, "Scarlet Terror", H_DOWN_LEFT RIGHT PLUS LK OR HK },
    { MOVE, "Back Slash", LP PLUS HP "SIMULTANEOUSLY" },
    { MOVE, "Short Back Slash", LK PLUS HK "SIMULTANEOUSLY" },
    { SUPER, "Rolling Izuna Drop", H_DOWN_LEFT DOWN_RIGHT DOWN_LEFT UP_RIGHT PLUS LK OR HK "WALL BOUNCE" THEN ROW "NEAR OPPONENT" AND "ANY WAY BUT" UP PLUS LP OR HP },
};
static const MOVE_CARD list_20[] = {     /* SAGAT */
    { MOVE, "Tiger Shot", QUARTER_F PLUS LP OR HP },
    { MOVE, "Ground Tiger Shot", QUARTER_F PLUS LK OR HK },
    { MOVE, "Tiger Crush", Z_F PLUS LK OR HK },
    { MOVE, "Tiger Uppercut", Z_F PLUS LP OR HP },
    { SUPER, "Tiger Genocide", QUARTER_F QUARTER_F PLUS LP OR HP },
    { SUPER, "Tiger Raid", QUARTER_B QUARTER_B PLUS LK OR HK },
};
static const MOVE_CARD list_21[] = {     /* SAGAT, extra */
    { MOVE, "Tiger Shot", QUARTER_F PLUS LP OR HP },
    { MOVE, "Ground Tiger Shot", QUARTER_F PLUS LK OR HK },
    { MOVE, "Tiger Crush", QUARTER_F UP_RIGHT PLUS LK OR HK },
    { MOVE, "Tiger Uppercut", Z_F PLUS LP OR HP },
    { SUPER, "Tiger Cannon", QUARTER_F QUARTER_F PLUS LP OR HP },
    { SUPER, "Ground Tiger Cannon", QUARTER_F QUARTER_F PLUS LK OR HK },
};
static const MOVE_CARD list_22[] = {     /* M.BISON */
    { MOVE, "Psycho Vanish", Z_F PLUS LP OR HP },
    { MOVE, "Psycho Impact", H_LEFT_RIGHT PLUS LP OR HP },
    { MOVE, "Double Knee Press", H_LEFT_RIGHT PLUS LK OR HK },
    { MOVE, "Head Press", H_DOWN_UP PLUS LK OR HK },
    { MOVE, "Somersault Skull Diver", "AFTER HEAD PRESS" LP OR HP },
    { MOVE, "Somersault Skull Diver", H_DOWN_UP PLUS LP OR HP THEN "MID AIR" LP OR HP },
    { SUPER, "Knee Press Nightmare", H_LEFT_RIGHT LEFT_RIGHT PLUS LK OR HK },
    { SUPER, "Heartbreak Despair", H_LEFT_RIGHT LEFT_RIGHT PLUS LP OR HP },
};
static const MOVE_CARD list_23[] = {     /* M.BISON, extra */
    { MOVE, "Psycho Crusher Attack", H_LEFT_RIGHT PLUS LP OR HP },
    { MOVE, "Double Knee Press", H_LEFT_RIGHT PLUS LK OR HK },
    { MOVE, "Head Press", H_DOWN_UP PLUS LK OR HK },
    { MOVE, "Somersault Skull Diver", "AFTER HEAD PRESS" LP OR HP },
    { MOVE, "Devil Reverse", H_DOWN_UP PLUS LP OR HP THEN "MID AIR" LP OR HP },
    { SUPER, "Knee Press Nightmare", H_LEFT_RIGHT LEFT_RIGHT PLUS LK OR HK },
};
static const MOVE_CARD list_24[] = {     /* SAKURA */
    { MOVE, "Hadoushou", QUARTER_F PLUS LP OR HP },
    { MOVE, "Kououken", Z_F PLUS LP OR HP },
    { MOVE, "Oukakyaku", "AIR ONLY" QUARTER_B PLUS LK OR HK },
    { MOVE, "Shunpu Renkyaku", OPEN QUARTER_B PLUS LK OR HK CLOSE "x2" },
    { SUPER, "Shinku Hadouken", QUARTER_F QUARTER_F PLUS LP OR HP },
    { SUPER, "Haruissen", QUARTER_B QUARTER_B PLUS LK OR HK },
};
static const MOVE_CARD list_25[] = {     /* SAKURA, extra */
    { MOVE, "Hadouken", QUARTER_F PLUS LP OR HP THEN LP OR HP "RAPID PRESS" },
    { MOVE, "Shououken", Z_F PLUS LP OR HP },
    { MOVE, "(Air) Shunpukyaku", OPEN "IN AIR" CLOSE QUARTER_B PLUS LK OR HK },
    { SUPER, "Midarezakura", QUARTER_F QUARTER_F PLUS LK OR HK },
    { SUPER, "Shinku Hadouken", QUARTER_F QUARTER_F PLUS LP OR HP },
    { SUPER, "Haruichiban", QUARTER_B QUARTER_B PLUS LK OR HK },
};
static const MOVE_CARD list_26[] = {     /* CAMMY */
    { MOVE, "Spiral Arrow", QUARTER_F PLUS LK OR HK },
    { MOVE, "Cannon Spike", Z_F PLUS LK OR HK },
    { MOVE, "Hooligan Combination (H.C.)", DOWN_LEFT DOWN DOWN_RIGHT RIGHT UP_RIGHT PLUS LP OR HP },
    { MOVE, "Fatal Leg Twister", "H.C." THEN "NEAR OPPONENT HEAD OR CROUCHED" ROW LEFT OR RIGHT PLUS LP OR HP },
    { MOVE, "Cross Scissors Pressure", "H.C." THEN "NEAR OPPONENT BODY OR MID-AIR" ROW LEFT OR RIGHT PLUS LP OR HP },
    { MOVE, "Razor Edge Slicer", "AFTER H.C.," AND "NO ADDITIONAL INPUT" },
    { MOVE, "Axel Spinning Knuckle", HALF_B PLUS LP OR HP },
    { SUPER, "Spin Drive Smasher", QUARTER_F DOWN DOWN_RIGHT PLUS LK OR HK },
};
static const MOVE_CARD list_27[] = {     /* CAMMY, extra */
    { MOVE, "Spiral Arrow", QUARTER_F PLUS LK OR HK },
    { MOVE, "Cannon Spike", Z_F PLUS LK OR HK },
    { MOVE, "Cannon Strike", "AIR ONLY" QUARTER_B PLUS LK OR HK },
    { SUPER, "Spin Drive Smasher", QUARTER_F DOWN DOWN_RIGHT PLUS LK OR HK },
    { SUPER, "Reverse Shaft Breaker", QUARTER_B QUARTER_B PLUS LK OR HK THEN "RAPID PRESS" },
};
static const MOVE_CARD list_28[] = {     /* MORRIGAN */
    { MOVE, "(Air) Soul Fist", OPEN "IN AIR" CLOSE QUARTER_F PLUS LP OR HP },
    { MOVE, "Shadow Blade", Z_F PLUS LP OR HP },
    { MOVE, "Vector Drain", HALF_B PLUS LP OR HP },
    { SUPER, "(Air) Valkyrie Turn", OPEN "IN AIR" CLOSE HALF_B PLUS LK OR HK THEN LK OR HK },
    { SUPER, "Cardinal Blade", QUARTER_F DOWN DOWN_RIGHT PLUS LP OR HP },
    { SUPER_3, "(Air) Darkness Illusion", OPEN "IN AIR" CLOSE LP LP RIGHT LK HP },
};
static const MOVE_CARD list_29[] = {     /* AKUMA */
    { MOVE, "Gouhadouken", QUARTER_F PLUS LP OR HP },
    { MOVE, "Zanku Hadouken", "AIR ONLY" QUARTER_F PLUS LP OR HP },
    { MOVE, "Shakunetsu Hadouken", HALF_B PLUS LP OR HP },
    { MOVE, "Goushouryuken", Z_F PLUS LP OR HP },
    { MOVE, "(Air) Tatsumaki Zankukyaku", OPEN "IN AIR" CLOSE QUARTER_B PLUS LK OR HK },
    { MOVE, "Ashura Senku", Z_F OPEN Z_B CLOSE PLUS LP HP "SIMULTANEOUSLY" },
    { MOVE, "Ashura Senku", Z_F OPEN Z_B CLOSE PLUS LK HK "SIMULTANEOUSLY" },
    { SUPER, "Messatsu Gouhadou", HALF_B HALF_B PLUS LP OR HP },
    { SUPER, "Messatsu Goushouryu", QUARTER_F DOWN DOWN_RIGHT PLUS LP OR HP },
    { SUPER, "Tenma Gouzanku", "AIR ONLY" QUARTER_F QUARTER_F PLUS LP OR HP },
    { SUPER_3, "Shungokusatsu", LP LP RIGHT LK HP },
};
static const MOVE_CARD list_30[] = {     /* KYO */
    { MOVE, "Method 100: Demon Scorcher", Z_F PLUS LP OR HP },
    { MOVE, "Method 212: Rising Crescent Harp", HALF_B PLUS LK OR HK },
    { MOVE, "R.E.D. Kick", Z_B PLUS LK OR HK },
    { MOVE, "Method 114: Savage Bite", QUARTER_F PLUS LP OR HP },
    { MOVE, "Method 128: Searing of Nine Wounds", "SAVAGE BITE" THEN QUARTER_F PLUS LP OR HP },
    { MOVE, "Method 127: Corrosion of Eight Scars", "SAVAGE BITE" THEN HALF_B PLUS LP OR HP ROW "NINE WOUNDS" THEN OR LP OR HP },
    { MOVE, "Method 125: Wrath of Seven Rapids", "EIGHT SCARS" THEN LK OR HK ROW "NINE WOUNDS" THEN OR LK OR HK },
    { MOVE, "Foreign Method: Flash Excavation", "EIGHT SCARS" THEN LP OR HP },
    { SUPER, "Hidden Method 108: Orochi Slayer", QUARTER_B HALF_F PLUS LP OR HP OPEN "CHARGEABLE" CLOSE },
    { SUPER, "Method \"None\": Final Showdown", QUARTER_F QUARTER_F PLUS LP OR HP },
};
static const MOVE_CARD list_31[] = {     /* KYO, extra */
    { MOVE, "Method 108: Darkness Sweep", QUARTER_F PLUS LP OR HP },
    { MOVE, "Method 100: Demon Scorcher", Z_F PLUS LP OR HP },
    { MOVE, "Method 212: Rising Crescent Harp", HALF_B PLUS LK OR HK },
    { MOVE, "Method 101: Dusk Wheel", Z_B PLUS LK OR HK },
    { MOVE, "Revised Method 75", QUARTER_F PLUS LK OR HK THEN LK OR HK },
    { SUPER, "Hidden Method 108: Orochi Slayer", QUARTER_B HALF_F PLUS LP OR HP OPEN "CHARGEABLE" CLOSE },
};
static const MOVE_CARD list_32[] = {     /* IORI */
    { MOVE, "Method 108: Darkness Sweep", QUARTER_F PLUS LP OR HP },
    { MOVE, "Method 100: Demon Scorcher", Z_F PLUS LP OR HP },
    { MOVE, "Method 127: Hollyhock Blossom", OPEN QUARTER_B PLUS LP OR HP CLOSE "x3" },
    { MOVE, "Method 212: Falling Crescent Harp", HALF_B PLUS LK OR HK },
    { MOVE, "Dust Gale", HALF_B RIGHT PLUS LP OR HP },
    { SUPER, "Hidden Method 108: Eight Cups of Sake", QUARTER_B HALF_F PLUS LP OR HP OPEN "CHARGEABLE" CLOSE },
    { SUPER, "Forbidden Method 1211: Maiden Masher", QUARTER_F HALF_B PLUS LP OR HP },
};
static const MOVE_CARD list_33[] = {     /* IORI, extra */
    { MOVE, "Method 108: Darkness Sweep", QUARTER_F PLUS LP OR HP },
    { MOVE, "Method 100: Demon Scorcher", Z_F PLUS LP OR HP },
    { MOVE, "Method 127: Hollyhock Blossom", OPEN QUARTER_B PLUS LP OR HP CLOSE "x3" },
    { MOVE, "Method 212: Falling Crescent Harp", HALF_B PLUS LK OR HK },
    { SUPER, "Hidden Method 100: Demon Blaze", QUARTER_F DOWN DOWN_RIGHT PLUS LP OR HP },
    { SUPER, "Forbidden Method 1211: Maiden Masher", QUARTER_F HALF_B PLUS LP OR HP },
};
static const MOVE_CARD list_34[] = {     /* TERRY */
    { MOVE, "Power Wave", QUARTER_F PLUS LP OR HP },
    { MOVE, "Burn Knuckle", QUARTER_B PLUS LP OR HP },
    { MOVE, "Crack Shoot", QUARTER_B PLUS LK OR HK },
    { MOVE, "Rising Tackle", H_DOWN_UP PLUS LP OR HP },
    { SUPER, "Power Geyser", QUARTER_B DOWN_LEFT RIGHT PLUS LP OR HP },
    { SUPER, "Buster Wolf", QUARTER_F QUARTER_F PLUS LK OR HK },
};
static const MOVE_CARD list_35[] = {     /* TERRY, extra */
    { MOVE, "Power Wave", QUARTER_F PLUS LP OR HP },
    { MOVE, "Burn Knuckle", QUARTER_B PLUS LP OR HP },
    { MOVE, "Crack Shoot", QUARTER_B PLUS LK OR HK },
    { MOVE, "Power Dunk", Z_F PLUS LK OR HK },
    { SUPER, "Power Geyser", QUARTER_B DOWN_LEFT RIGHT PLUS LP OR HP },
    { SUPER, "Buster Wolf", QUARTER_F QUARTER_F PLUS LK OR HK },
};
static const MOVE_CARD list_36[] = {     /* RYO */
    { MOVE, "(Air) Ko'ou Ken", OPEN "IN AIR" CLOSE QUARTER_F PLUS LP OR HP },
    { MOVE, "Rising Tiger", Z_F PLUS LP OR HP },
    { MOVE, "Soaring Swallow Swift Kick", H_DOWN_LEFT RIGHT PLUS LK OR HK },
    { MOVE, "Swift & Sure Strike", RIGHT LEFT RIGHT PLUS LP OR HP },
    { SUPER, "Haoh Shoukou Ken", RIGHT HALF_F PLUS LP OR HP },
    { SUPER, "Ryuko Ranbu - Tiger & Dragon Dance", QUARTER_F HALF_B PLUS LP OR HP },
};
static const MOVE_CARD list_37[] = {     /* RYO, extra */
    { MOVE, "Ko'ou Ken", QUARTER_F PLUS LP OR HP },
    { MOVE, "Rising Tiger", Z_F PLUS LP OR HP },
    { MOVE, "Kyokugenryu Fury Dance", HALF_B PLUS LP OR HP },
    { MOVE, "Soaring Swallow Swift Kick", H_DOWN_LEFT RIGHT PLUS LK OR HK },
    { MOVE, "Tiger God Thunder", Z_B PLUS LP OR HP },
    { SUPER, "Haoh Shoukou Ken", RIGHT HALF_F PLUS LP OR HP },
    { SUPER, "Ryuko Ranbu - Tiger & Dragon Dance", QUARTER_F HALF_B PLUS LP OR HP },
    { SUPER_3, "Tenchi Haohken - Ultimate Strike", QUARTER_F QUARTER_F PLUS LP OR HP },
};
static const MOVE_CARD list_38[] = {     /* MAI */
    { MOVE, "Kacho Sen", QUARTER_F PLUS LP OR HP },
    { MOVE, "Ryu En Bu", QUARTER_B PLUS LP OR HP },
    { MOVE, "Flying Squirrel Dance", "AIR ONLY" QUARTER_B PLUS LP OR HP },
    { MOVE, "Flying Squirrel Dance", H_DOWN_UP PLUS LP OR HP },
    { MOVE, "Deadly Ninja Bees", HALF_F PLUS LK OR HK },
    { SUPER, "Super Deadly Ninja Bees", QUARTER_B HALF_F PLUS LK OR HK },
    { SUPER, "Crimson Firebird Diver", "AIR ONLY" QUARTER_B QUARTER_B PLUS LP OR HP },
};
static const MOVE_CARD list_39[] = {     /* MAI, extra */
    { MOVE, "Kacho Sen", QUARTER_F PLUS LP OR HP },
    { MOVE, "Ryu En Bu", QUARTER_B PLUS LP OR HP },
    { MOVE, "Flying Squirrel Dance", "AIR ONLY" QUARTER_B PLUS LP OR HP },
    { MOVE, "Flying Squirrel Dance", H_DOWN_UP PLUS LP OR HP },
    { MOVE, "Sun Fire Samba", H_DOWN_UP PLUS LK OR HK },
    { SUPER, "Super Deadly Ninja Bees", QUARTER_B HALF_F PLUS LK OR HK },
    { SUPER, "Swan's Fandango", QUARTER_F QUARTER_F PLUS LP OR HP },
};
static const MOVE_CARD list_40[] = {     /* KIM */
    { MOVE, "Crescent Moon Slice", QUARTER_B PLUS LK OR HK },
    { MOVE, "Flying Kick", "AIR ONLY" QUARTER_F PLUS LK OR HK },
    { MOVE, "Flying Slice", H_DOWN_UP PLUS LK OR HK "WHILE ATTACKING" ROW "ATTACK AGAIN" DOWN PLUS HK },
    { MOVE, "Spirit of Conquest Kick", DOWN DOWN PLUS LK OR HK },
    { SUPER, "Phoenix Flattener", QUARTER_B DOWN_LEFT RIGHT PLUS LK OR HK },
    { SUPER, "Super Phoenix Kick", "AIR ONLY" QUARTER_F HALF_B PLUS LK OR HK },
};
static const MOVE_CARD list_41[] = {     /* KIM, extra */
    { MOVE, "Crescent Moon Slice", QUARTER_B PLUS LK OR HK },
    { MOVE, "Flying Kick", "AIR ONLY" QUARTER_F PLUS LK OR HK },
    { MOVE, "Sand Blaster", H_DOWN_UP PLUS LP OR HP },
    { MOVE, "Spirit of Conquest Kick", DOWN DOWN PLUS LK OR HK },
    { SUPER, "Phoenix Flattener", QUARTER_B DOWN_LEFT RIGHT PLUS LK OR HK },
    { SUPER, "Phoenix Kick Tornado", QUARTER_F QUARTER_F PLUS LK OR HK },
};
static const MOVE_CARD list_42[] = {     /* GEESE */
    { MOVE, "Wind Slice", QUARTER_F PLUS LP },
    { MOVE, "Double Wind Slice", QUARTER_F PLUS HP },
    { MOVE, "Gale Slash", "AIR ONLY" QUARTER_B PLUS LP OR HP },
    { MOVE, "Upper Body Blow", HALF_B PLUS LP },
    { MOVE, "Middle Body Blow", HALF_B PLUS HP },
    { MOVE, "Lower Body Blow", HALF_B PLUS LK },
    { SUPER, "Raging Storm", DOWN_LEFT HALF_B DOWN_RIGHT PLUS LP OR HP },
    { SUPER_3, "Deadly Rave", HALF_B RIGHT PLUS LK NEXT LP NEXT LP NEXT LK NEXT LK NEXT ROW HP NEXT HP NEXT HK NEXT HK NEXT QUARTER_B PLUS HP },
};
static const MOVE_CARD list_43[] = {     /* GEESE, extra */
    { MOVE, "Wind Slice", QUARTER_F PLUS LP },
    { MOVE, "Double Wind Slice", QUARTER_F PLUS HP },
    { MOVE, "Upper Body Blow", HALF_B PLUS LP },
    { MOVE, "Middle Body Blow", HALF_B PLUS HP },
    { MOVE, "Evil Shadow Smasher", HALF_B PLUS LK OR HK },
    { SUPER, "Raging Storm", DOWN_LEFT HALF_B DOWN_RIGHT PLUS LP OR HP },
    { SUPER_3, "Deadly Rave", HALF_B RIGHT PLUS LK NEXT LP NEXT LP NEXT LK NEXT LK NEXT ROW HP NEXT HP NEXT HK NEXT HK NEXT QUARTER_B PLUS HP },
};
static const MOVE_CARD list_44[] = {     /* YAMAZAKI */
    { MOVE, "Hydra's Judgment", Z_F PLUS LP OR HP },
    { MOVE, "Serpent Slash (Upper)", QUARTER_B PLUS LP OPEN "CHARGEABLE" CLOSE },
    { MOVE, "Serpent Slash (Middle)", QUARTER_B PLUS HP OPEN "CHARGEABLE" CLOSE },
    { MOVE, "Serpent Slash (Lower)", QUARTER_B PLUS LK OPEN "CHARGEABLE" CLOSE },
    { MOVE, "Serpent's Feint", "SERPENT SLASH" THEN HK },
    { MOVE, "Sadomasochist", HALF_F PLUS LK OR HK },
    { MOVE, "Double Return", QUARTER_F PLUS LP OR HP },
    { MOVE, "Poison Tentacles", Z_B PLUS LP OR HP OPEN "CHARGEABLE" CLOSE },
    { MOVE, "Flight of Tempering", Z_F PLUS LK OR HK },
    { SUPER, "Guillotine", RIGHT HALF_F PLUS LP OR HP },
    { SUPER, "Drill", TURN PLUS LP OR HP THEN "RAPID PRESS" },
};
static const MOVE_CARD list_45[] = {     /* YAMAZAKI, extra */
    { MOVE, "Hydra's Judgment", Z_F PLUS LP OR HP },
    { MOVE, "Serpent Slash (Upper)", QUARTER_B PLUS LP OPEN "CHARGEABLE" CLOSE },
    { MOVE, "Serpent Slash (Middle)", QUARTER_B PLUS HP OPEN "CHARGEABLE" CLOSE },
    { MOVE, "Serpent Slash (Lower)", QUARTER_B PLUS LK OPEN "CHARGEABLE" CLOSE },
    { MOVE, "Serpent's Feint", "SERPENT SLASH" THEN HK },
    { MOVE, "Sadomasochist", HALF_F PLUS LK OR HK },
    { MOVE, "Double Return", QUARTER_F PLUS LP OR HP },
    { MOVE, "Bomb Cracker", HALF_B RIGHT PLUS LP OR HP },
    { MOVE, "Sand Scatter", Z_F PLUS LK OR HK },
    { SUPER, "Guillotine", QUARTER_F QUARTER_F PLUS LP OR HP },
    { SUPER, "Drill", HALF_B HALF_B PLUS LP OR HP THEN "RAPID PRESS" },
};
static const MOVE_CARD list_46[] = {     /* RAIDEN */
    { MOVE, "Giant Bomb", H_LEFT_RIGHT PLUS LP OR HP },
    { MOVE, "Poison Mist", HALF_B PLUS LP OR HP },
    { MOVE, "Super Drop Kick", LK OR HK "HOLD AND RELEASE" },
    { MOVE, "Thunder Crash Bomb", TURN PLUS LK OR HK },
    { MOVE, "Raiden Body Blow", Z_B PLUS LP OR HP },
    { MOVE, "Headbutt", "AFTER BODY BLOW" QUARTER_B PLUS LP OR HP },
    { MOVE, "Front Suplex", "AFTER BODY BLOW" QUARTER_B PLUS LK OR HK },
    { SUPER, "Destruction Drop", TURN TURN PLUS LK OR HK },
    { SUPER, "Flame Breath", HALF_B HALF_B PLUS LP OR HP },
};
static const MOVE_CARD list_47[] = {     /* RAIDEN, extra */
    { MOVE, "Giant Bomb", H_LEFT_RIGHT PLUS LP OR HP },
    { MOVE, "Poison Mist", HALF_B PLUS LP OR HP },
    { MOVE, "Super Drop Kick", LK OR HK "HOLD AND RELEASE" },
    { MOVE, "Thunder Crash Bomb", TURN PLUS LK OR HK },
    { MOVE, "Jumping Lariat Drop", Z_F PLUS LP OR HP },
    { SUPER, "Destruction Drop", TURN TURN PLUS LK OR HK },
    { SUPER, "Crazy Train", QUARTER_F QUARTER_F PLUS LP OR HP },
};
static const MOVE_CARD list_48[] = {     /* RUGAL */
    { MOVE, "Wind Slice", QUARTER_F PLUS LP OR HP },
    { MOVE, "Kaiser Wave", RIGHT HALF_F PLUS LP OR HP OPEN "CHARGEABLE" CLOSE },
    { MOVE, "God Press", HALF_B PLUS LP OR HP },
    { MOVE, "Dark Barrier", HALF_F PLUS LK OR HK },
    { MOVE, "Genocide Cutter", Z_F PLUS LK OR HK },
    { SUPER, "Gigantic Pressure", QUARTER_F HALF_B PLUS LP OR HP },
    { SUPER, "Genocide Heaven", QUARTER_F QUARTER_F PLUS LK OR HK },
};
static const MOVE_CARD list_49[] = {     /* RUGAL, extra */
    { MOVE, "(Air) Dark Smash", OPEN "IN AIR" CLOSE QUARTER_F PLUS LP OR HP },
    { MOVE, "Rugal Execution", HALF_B PLUS LP OR HP },
    { MOVE, "Genocide Cutter", Z_F PLUS LK OR HK },
    { MOVE, "Dark Barrier", HALF_F PLUS LK OR HK },
    { SUPER, "Gigantic Pressure", QUARTER_F HALF_B PLUS LP OR HP },
    { SUPER, "Genocide Heaven", QUARTER_F QUARTER_F PLUS LK OR HK },
};
static const MOVE_CARD list_50[] = {     /* VICE */
    { MOVE, "Nail Bomb", HALF_F PLUS LP OR HP },
    { MOVE, "Gore Fest", HALF_B RIGHT PLUS LP OR HP },
    { MOVE, "Deicide", HALF_F PLUS LK OR HK },
    { MOVE, "Outrage", QUARTER_B PLUS LK OR HK },
    { MOVE, "Rave Fest", "AIR ONLY" QUARTER_B PLUS LK OR HK },
    { MOVE, "Tranquility", Z_F PLUS LK OR HK },
    { SUPER, "Negative Gain", HALF_B HALF_B PLUS LK OR HK },
    { SUPER, "Withering Force", QUARTER_F QUARTER_F PLUS LP OR HP },
};
static const MOVE_CARD list_51[] = {     /* VICE, extra */
    { MOVE, "Nail Bomb", HALF_F PLUS LP OR HP },
    { MOVE, "Mayhem", QUARTER_B PLUS LP OR HP },
    { MOVE, "Deicide", HALF_F PLUS LK OR HK },
    { MOVE, "Outrage", QUARTER_B PLUS LK OR HK },
    { MOVE, "Rave Fest", "AIR ONLY" QUARTER_B PLUS LK OR HK },
    { MOVE, "Deicide Slayer", Z_F PLUS LK OR HK },
    { SUPER, "Negative Gain", HALF_B HALF_B PLUS LK OR HK },
    { SUPER, "Withering Force", QUARTER_F QUARTER_F PLUS LP OR HP },
};
static const MOVE_CARD list_52[] = {     /* BENIMARU */
    { MOVE, "Lightning Fist", QUARTER_F PLUS LP },
    { MOVE, "Lightning Fist", QUARTER_F PLUS HP THEN HP "RAPID PRESS" },
    { MOVE, "Iaido Kick", QUARTER_F PLUS LK OR HK },
    { MOVE, "Shinku Katategoma", HALF_B PLUS LK OR HK ROW OPEN LP PLUS HP PLUS LK PLUS HK "SIMULTANEOUSLY" AND "CANCEL" CLOSE },
    { SUPER, "Blast Flash", QUARTER_F QUARTER_F PLUS LP OR HP },
    { SUPER, "Discharge Spark", QUARTER_B QUARTER_B PLUS LP OR HP },
};
static const MOVE_CARD list_53[] = {     /* BENIMARU, extra */
    { MOVE, "Lightning Fist", QUARTER_F PLUS LP OR HP },
    { MOVE, "Lightning Fist (Anti-Air)", Z_F PLUS LP OR HP },
    { MOVE, "Shinku Katategoma", HALF_B PLUS LK OR HK },
    { MOVE, "Iaido Kick", QUARTER_F PLUS LK OR HK },
    { MOVE, "Benimaru Corridor Crunch", HALF_B RIGHT PLUS LP OR HP },
    { SUPER, "Blast Flash", QUARTER_F QUARTER_F PLUS LP OR HP },
    { SUPER, "Blast Flash (Anti-Air)", QUARTER_F QUARTER_F PLUS LK OR HK },
    { SUPER, "Elec-Trigger", HALF_B HALF_B PLUS LP OR HP },
};
static const MOVE_CARD list_54[] = {     /* YURI */
    { MOVE, "Ko'ou Ken", QUARTER_F PLUS LP OR HP },
    { MOVE, "Sky Fang (Yuri Super Upper)", Z_F PLUS LP OR HP },
    { MOVE, "Hidden Sky Fang (Yuri Double Upper)", "YURI SUPER UPPER" THEN Z_F PLUS HP },
    { MOVE, "Raiou Ken", QUARTER_F PLUS LK OR HK },
    { MOVE, "The 100 Blows", HALF_B PLUS LK OR HK },
    { SUPER, "Haoh Shoukou Ken", RIGHT HALF_F PLUS LP OR HP },
    { SUPER, "Furious Swallow Piercing Blows", QUARTER_F DOWN DOWN_RIGHT PLUS LP OR HP },
};
static const MOVE_CARD list_55[] = {     /* YURI, extra */
    { MOVE, "Ko'ou Ken", QUARTER_F PLUS LP OR HP },
    { MOVE, "Saiha", QUARTER_B PLUS LP OR HP },
    { MOVE, "Raiou Ken", QUARTER_F PLUS LK OR HK },
    { MOVE, "The 100 Blows", RIGHT LEFT RIGHT PLUS LP OR HP },
    { SUPER, "Haoh Shoukou Ken", RIGHT HALF_F PLUS LP OR HP },
    { SUPER, "Rising Swallow Kick", RIGHT LEFT HALF_B PLUS LK OR HK },
};
static const MOVE_CARD list_56[] = {     /* KING */
    { MOVE, "Venom Strike", QUARTER_F PLUS LK OR HK },
    { MOVE, "Double Strike", QUARTER_F QUARTER_F PLUS LK OR HK },
    { MOVE, "Surprise Rose", Z_F PLUS LK OR HK },
    { MOVE, "Trap Shot", Z_B PLUS LK OR HK },
    { MOVE, "Tornado Kick", HALF_B PLUS LK OR HK },
    { SUPER, "Illusion Dance", QUARTER_F HALF_B PLUS LK OR HK },
    { SUPER, "Silent Flash", QUARTER_B QUARTER_B PLUS LK OR HK },
};
static const MOVE_CARD list_57[] = {     /* KING, extra */
    { MOVE, "Venom Strike", QUARTER_F PLUS LK OR HK },
    { MOVE, "Moshu Kyaku", QUARTER_B PLUS LK OR HK },
    { MOVE, "Double Knee Kicks", Z_F PLUS LK OR HK },
    { MOVE, "Trap Shot", Z_B PLUS LK OR HK },
    { SUPER, "Illusion Dance", QUARTER_F HALF_B PLUS LK OR HK },
    { SUPER, "Double Strike", RIGHT LEFT RIGHT DOWN_RIGHT DOWN PLUS LK OR HK },
};
static const MOVE_CARD list_58[] = {     /* NAKORURU */
    { MOVE, "Annu Mutsube", LEFT DOWN_LEFT DOWN PLUS LP OR HP },
    { MOVE, "Lela Mutsube", QUARTER_F PLUS LP OR HP },
    { MOVE, "Amube Yatoro", HALF_B PLUS LP OR HP },
    { MOVE, "Shichikapu Etu", HALF_F PLUS LK OR HK },
    { MOVE, "Mamahaha Grab", QUARTER_B PLUS LK OR HK },
    { MOVE, "Mamahaha Slash", "MAMAHAHA GRAB" THEN LP OR HP OR LK },
    { MOVE, "Mamahaha Release", "MAMAHAHA GRAB" THEN HK },
    { MOVE, "Shichikapu Ai", "MAMAHAHA GRAB" THEN QUARTER_F PLUS LP OR HP },
    { MOVE, "Kamui Mutsube", "MAMAHAHA GRAB" THEN QUARTER_B PLUS LP OR HP },
    { SUPER, "Shichikapu Kamui Irushika", HALF_B HALF_B PLUS LP OR HP },
    { SUPER_3, "Shirikoro Kamui Nomi", QUARTER_F QUARTER_F PLUS LK OR HK ROW OPEN LP PLUS HP PLUS LK PLUS HK "SIMULTANEOUSLY" AND "CANCEL" CLOSE },
};
static const MOVE_CARD list_59[] = {     /* DAN */
    { MOVE, "Gadoken", QUARTER_F PLUS LP OR HP },
    { MOVE, "Kouryuuken", Z_F PLUS LP OR HP },
    { MOVE, "(Air) Dankukyaku", OPEN "IN AIR" CLOSE QUARTER_B PLUS LK OR HK },
    { SUPER, "Shinkuugadouken", QUARTER_F QUARTER_F PLUS LP OR HP },
    { SUPER, "Kouryuu Rekka", QUARTER_F QUARTER_F PLUS LK OR HK },
    { SUPER, "Victory Buraiken", QUARTER_B QUARTER_B PLUS LK OR HK },
    { SUPER, "The Legendary Taunt", QUARTER_F QUARTER_F PLUS LK PLUS "START BUTTON" },
};
static const MOVE_CARD list_60[] = {     /* JOE */
    { MOVE, "Hurricane Upper", HALF_F PLUS LP OR HP },
    { MOVE, "Tiger Kick", Z_F PLUS LK OR HK },
    { MOVE, "Slash Kick", HALF_F PLUS LK OR HK },
    { SUPER, "Screw Upper", QUARTER_F QUARTER_F PLUS LP OR HP },
};
static const MOVE_CARD list_61[] = {     /* CAPCOM groove */
    { RULE, "Super at level 1", "MOVE" PLUS LP OR LK },
    { RULE, "Super at level 2", "MOVE" PLUS HP OR HK },
    { RULE, "Super at level 3", "MOVE" PLUS LP PLUS HP OR LK PLUS HK },
    { OTHER, "Roll", LP PLUS LK },
    { OTHER, "Throw", LEFT OR RIGHT PLUS HP OR HK ROW "NEAR OPPONENT" },
    { OTHER, "Taunt", "HOLD" LK PLUS "START" },
};
static const MOVE_CARD list_62[] = {     /* SNK groove */
    { OTHER, "Charge the gauge", "HOLD" HP PLUS HK },
    { RULE, "Super", "DURING MAX, OR LIFE UNDER 30%" },
    { RULE, "Strongest super", "DURING MAX AND LIFE UNDER 30%" },
    { OTHER, "Roll", LP PLUS LK },
    { OTHER, "Throw", LEFT OR RIGHT PLUS HP OR HK ROW "NEAR OPPONENT" },
    { OTHER, "Taunt", "HOLD" LK PLUS "START" },
};

#define LIST(name, form, moves) { name, form, moves, sizeof moves / sizeof *moves }
static const MOVE_LIST move_lists[] = {
    LIST("RYU", "", list_00),
    LIST("RYU", "EXTRA", list_01),
    LIST("KEN", "", list_02),
    LIST("KEN", "EXTRA", list_03),
    LIST("CHUN-LI", "", list_04),
    LIST("CHUN-LI", "EXTRA", list_05),
    LIST("GUILE", "", list_06),
    LIST("GUILE", "EXTRA", list_07),
    LIST("ZANGIEF", "", list_08),
    LIST("ZANGIEF", "EXTRA", list_09),
    LIST("DHALSIM", "", list_10),
    LIST("DHALSIM", "EXTRA", list_11),
    LIST("E.HONDA", "", list_12),
    LIST("E.HONDA", "EXTRA", list_13),
    LIST("BLANKA", "", list_14),
    LIST("BLANKA", "EXTRA", list_15),
    LIST("BALROG", "", list_16),
    LIST("BALROG", "EXTRA", list_17),
    LIST("VEGA", "", list_18),
    LIST("VEGA", "EXTRA", list_19),
    LIST("SAGAT", "", list_20),
    LIST("SAGAT", "EXTRA", list_21),
    LIST("M.BISON", "", list_22),
    LIST("M.BISON", "EXTRA", list_23),
    LIST("SAKURA", "", list_24),
    LIST("SAKURA", "EXTRA", list_25),
    LIST("CAMMY", "", list_26),
    LIST("CAMMY", "EXTRA", list_27),
    LIST("MORRIGAN", "", list_28),
    LIST("AKUMA", "", list_29),
    LIST("KYO", "", list_30),
    LIST("KYO", "EXTRA", list_31),
    LIST("IORI", "", list_32),
    LIST("IORI", "EXTRA", list_33),
    LIST("TERRY", "", list_34),
    LIST("TERRY", "EXTRA", list_35),
    LIST("RYO", "", list_36),
    LIST("RYO", "EXTRA", list_37),
    LIST("MAI", "", list_38),
    LIST("MAI", "EXTRA", list_39),
    LIST("KIM", "", list_40),
    LIST("KIM", "EXTRA", list_41),
    LIST("GEESE", "", list_42),
    LIST("GEESE", "EXTRA", list_43),
    LIST("YAMAZAKI", "", list_44),
    LIST("YAMAZAKI", "EXTRA", list_45),
    LIST("RAIDEN", "", list_46),
    LIST("RAIDEN", "EXTRA", list_47),
    LIST("RUGAL", "", list_48),
    LIST("RUGAL", "EXTRA", list_49),
    LIST("VICE", "", list_50),
    LIST("VICE", "EXTRA", list_51),
    LIST("BENIMARU", "", list_52),
    LIST("BENIMARU", "EXTRA", list_53),
    LIST("YURI", "", list_54),
    LIST("YURI", "EXTRA", list_55),
    LIST("KING", "", list_56),
    LIST("KING", "EXTRA", list_57),
    LIST("NAKORURU", "", list_58),
    LIST("DAN", "", list_59),
    LIST("JOE", "", list_60),
    LIST("CAPCOM", "", list_61),
    LIST("SNK", "", list_62),
};
#undef LIST

/* each fighter's list, by number, and its EX form's; the grooves' two are last */
static const uint8_t list_of[2][35] = {
    { 0, 2, 4, 6, 8, 10, 12, 14, 18, 20, 22, 24, 26, 29, 28, 1, 30, 32, 34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 33, 16, 59, 60 },
    { 0, 3, 5, 7, 9, 11, 13, 15, 19, 21, 23, 25, 27, 29, 28, 1, 31, 32, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57, 58, 33, 17, 59, 60 },
};

#endif
