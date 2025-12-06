#pragma once
#include "utils/vectors.h"

// ----------------------- EDIT ------------------------
/*
    Uncomment CALIBRATION to 1 to go at calibration position
    Uncomment also VERIFY to 1 to verify the custom_corrections values

    Comment both to get back to normal behavior
*/
//#define BUILDING 1
//#define CALIBRATION 1
//#define VERIFY 1

//#define SPIDER_ID 0   // CYAN A
//#define SPIDER_ID 1   // PURPLE A
//#define SPIDER_ID 2   // FLUO GREEN A
//#define SPIDER_ID 3   // WHITE A
//#define SPIDER_ID 4  // ORANGE A
//#define SPIDER_ID 5   // CYAN B

//#define SPIDER_ID 6   // GRAY A
#define SPIDER_ID 7   // PINK B
//#define SPIDER_ID 8   // RED A
//#define SPIDER_ID 9   // YELLOW A
//#define SPIDER_ID 10    // PINK A

// #define SPIDER_ID 11  // FOREST GREEN A
//#define SPIDER_ID 12   // YELLOW B
//#define SPIDER_ID 13  // CYAN C
//#define SPIDER_ID 14  // MULTICOLOR A
//#define SPIDER_ID 15  // FLUO GREEN B



// ----------------------- DO NOT TOUCH ---------------

#ifdef CALIBRATION

static Vectorf default_position = {100, 70, 42};

#endif

/****** DEFAULT FOR CALIBRATION ******/
#if defined(CALIBRATION) && !defined(VERIFY)

//default
static Vectorf corrections[] =
{ default_position,   // Leg R2 (front right) - HFT
    default_position,   // Leg R1 (back right) - HFT
    default_position,   // Leg L1 (front left) - HFT
    default_position }; // Default

// default
const int limits[][2] = {
  {0, 180}, {0, 180}, {0, 180}, // R2 H{rear, front} F{up, down} T{down, up}
  {0, 180}, {0, 180}, {0, 180}, // R1 H{rear, front} F{down, up} T{up, down}
  {0, 180}, {0, 180}, {0, 180}, // L1 H{front, rear} F{down, up} T{up, down}
  {0, 180}, {0, 180}, {0, 180}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/


/****** CYAN A ******/
#elif SPIDER_ID == 0
static Vectorf corrections[] = {
    { 104, 72, 68 },   // Leg R2 (front right)
    { 103, 66, 65 },   // Leg R1 (back right)
    { 115, 60, 35 },   // Leg L1 (front left)
    { 114, 62, 38 }     // Leg L2 (back left)
};

const int limits[][2] = {
  {60, 170}, {10, 125}, {45, 170}, // R2 H{rear, front} F{up, down} T{down, up}
  {10, 120}, {50, 170}, {10, 135}, // R1 H{rear, front} F{down, up} T{up, down}
  {10, 115}, {50, 170}, {10, 135}, // L1 H{front, rear} F{down, up} T{up, down}
  {65, 175}, {5, 120}, {50, 170}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/

/****** PURPLE A ******/
#elif SPIDER_ID == 1
static Vectorf corrections[] = {
    { 94, 57, 33 },   // Leg R2 (front right) - HFT
    { 98, 62, 15 },  // Leg R1 (back right) - HFT
    { 88, 89, 32 },   // Leg L1 (front left) - HFT
    { 112, 61, 49 }   // Leg L2 (back left) - HFT
};

const int limits[][2] = {
  {65, 175}, {10, 155}, {65, 175}, // R2 H{rear, front} F{up, down} T{down, up}
  {10, 140}, {50, 175}, {05, 115}, // R1 H{rear, front} F{down, up} T{up, down}
  {10, 130}, {40, 175}, {05, 130}, // L1 H{front, rear} F{down, up} T{up, down}
  {60, 170}, {10, 135}, {45, 175}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/


/****** FLUO GREEN A ******/
#elif SPIDER_ID == 2 
static Vectorf corrections[] = {
    { 102, 65, 67 },   // Leg R2 (front right) - HFT
    { 110, 63, 46 },   // Leg R1 (back right) - HFT
    { 97, 79, 27 },   // Leg L1 (front left) - HFT
    { 108, 73, 53}     // Leg L2 (back left) - HFT
};

const int limits[][2] = {
  {50, 170}, {10, 135}, {50, 170}, // R2 H{rear, front} F{up, down} T{down, up}
  {05, 120}, {30, 170}, {05, 145}, // R1 H{rear, front} F{down, up} T{up, down}
  {20, 110}, {50, 175}, {05, 135}, // L1 H{front, rear} F{down, up} T{up, down}
  {60, 170}, {10, 125}, {40, 170}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/

/****** WHITE A ******/
#elif SPIDER_ID == 3
static Vectorf corrections[] = {
    { 102, 52, 52 },   // Leg R2 (front right) - HFT
    { 109, 83, 33 },   // Leg R1 (back right) - HFT
    { 101, 71, 49 },   // Leg L1 (front left) - HFT
    { 102, 69, 65 }    // leg l2 (back left)
};

const int limits[][2] = {
  {65, 170}, {10, 135}, {60, 175}, // R2 H{rear, front} F{up, down} T{down, up}
  {10, 120}, {50, 175}, {05, 140}, // R1 H{rear, front} F{down, up} T{up, down}
  {10, 125}, {55, 170}, {10, 125}, // L1 H{front, rear} F{down, up} T{up, down}
  {60, 170}, {10, 130}, {45, 170}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/


/****** ORANGE A ******/
#elif SPIDER_ID == 4
static Vectorf corrections[] = {
    { 85, 82, 31 },   // Leg R2 (front right) - HFT
    { 78, 86, 22 },   // Leg R1 (back right) - HFT
    { 101, 74, 45 },   // Leg L1 (front left) - HFT
    { 90, 82, 47 }   // Leg L2 (back left) - HFT
};

const int limits[][2] = {
  {45, 165}, {10, 125}, {60, 170}, // R2 H{rear, front} F{up, down} T{down, up}
  {20, 130}, {50, 170}, {05, 120}, // R1 H{rear, front} F{down, up} T{up, down}
  {05, 115}, {55, 170}, {10, 135}, // L1 H{front, rear} F{down, up} T{up, down}
  {45, 170}, {10, 130}, {55, 170}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/


/****** CYAN B ******/
#elif SPIDER_ID == 5
static Vectorf corrections[] = {
    { 107, 63, 78},   // Leg R2 (front right) - HFT
    { 95, 70, 83 },   // Leg R1 (back right) - HFT
    { 98, 80, 70 },   // Leg L1 (front left) - HFT
    { 97, 77, 52 }   // leg l2 (back left)
};

const int limits[][2] = {
  {60, 170}, {10, 130}, {30, 170}, // R2 H{rear, front} F{up, down} T{down, up}
  {10, 120}, {45, 170}, {10, 140}, // R1 H{rear, front} F{down, up} T{up, down}
  {10, 125}, {45, 170}, {10, 150}, // L1 H{front, rear} F{down, up} T{up, down}
  {50, 170}, {10, 130}, {50, 170}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/


/****** GRAY A ******/
#elif SPIDER_ID == 6
static Vectorf corrections[] = {
    { 104, 60, 30 },   // Leg R2 (front right) - HFT
    { 109, 59, 26 },   // Leg R1 (back right) - HFT
    { 107, 77, 43 },   // Leg L1 (front left) - HFT
    { 102, 81, 43 }   // leg l2 (back left)
};

const int limits[][2] = {
  {45, 175}, {05, 135}, {55, 175}, // R2 H{rear, front} F{up, down} T{down, up}
  {05, 115}, {40, 175}, {10, 120}, // R1 H{rear, front} F{down, up} T{up, down}
  {15, 125}, {55, 175}, {05, 140}, // L1 H{front, rear} F{down, up} T{up, down}
  {45, 175}, {05, 145}, {35, 170}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/



/****** PINK B ******/
#elif SPIDER_ID == 7
static Vectorf corrections[] = {
    { 103, 81, 61 },   // Leg R2 (front right) - HFT
    { 108, 67, 53 },   // Leg R1 (back right) - HFT
    { 100, 80, 53 },   // Leg L1 (front left) - HFT
    { 95, 78, 66 }   // leg L2 (back left) - HFT
};

const int limits[][2] = {
  {55, 170}, {10, 120}, {40, 150}, // R2 H{rear, front} F{up, down} T{down, up}
  {10, 120}, {55, 175}, {10, 145}, // R1 H{rear, front} F{down, up} T{up, down}
  {10, 120}, {50, 170}, {30, 125}, // L1 H{front, rear} F{down, up} T{up, down}
  {55, 170}, {10, 130}, {50, 175}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/


/****** RED A ******/
#elif SPIDER_ID == 8
static Vectorf corrections[] = {
    { 117, 50, 22 },   // Leg R2 (front right) - HFT
    { 98, 64, 43 },   // Leg R1 (back right) - HFT
    { 84, 70, 51 },    // Leg L1 (front left) - HFT
    { 110, 45, 49 }    // leg l2 (back left)
};


const int limits[][2] = {
  {55, 175}, {05, 135}, {60, 175}, // R2 H{rear, front} F{up, down} T{down, up}
  {10, 135}, {45, 170}, {05, 125}, // R1 H{rear, front} F{down, up} T{up, down}
  {10, 150}, {45, 165}, {10, 110}, // L1 H{front, rear} F{down, up} T{up, down}
  {65, 175}, {10, 130}, {60, 170}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/


/****** YELLOW A ******/
#elif SPIDER_ID == 9
static Vectorf corrections[] = {
    { 121, 64, 38 },   // Leg R2 (front right) - HFT
    { 110, 65, 29 },   // Leg R1 (back right) - HFT
    { 91, 73, 79 },   // Leg L1 (front left) - HFT
    { 95, 73, 60 }   // Leg L2 (back left) - HFT
};

const int limits[][2] = {
  {50, 175}, {05, 125}, {35, 155}, // R2 H{rear, front} F{up, down} T{down, up}
  {15, 105}, {55, 175}, {15, 125}, // R1 H{rear, front} F{down, up} T{up, down}
  {25, 110}, {60, 155}, {15, 135}, // L1 H{front, rear} F{down, up} T{up, down}
  {40, 170}, {15, 120}, {55, 155}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/


/****** PINK A ******/
#elif SPIDER_ID == 10
static Vectorf corrections[] = {
    { 111, 70, 25 },  // Leg R2 (front right) - HFT
    { 109, 62, 20 },  // Leg R1 (back right) - HFT
    { 107, 84, 42 },  // Leg L1 (front left) - HFT
    { 113, 71, 47 }   // Leg L2 (back left) - HFT    
};

const int limits[][2] = {
  {45, 170}, {10, 135}, {45, 170}, // R2 H{rear, front} F{up, down} T{down, up}
  {10, 130}, {50, 170}, {10, 130}, // R1 H{rear, front} F{down, up} T{up, down}
  {10, 130}, {50, 170}, {10, 145}, // L1 H{front, rear} F{down, up} T{up, down}
  {50, 170}, {05, 135}, {35, 170}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/


/****** FOREST GREEN ******/
#elif SPIDER_ID == 11
static Vectorf corrections[] = {
    { 95, 75, 63 },   // Leg R2 (front right) - HFT
    { 80, 80, 58 },   // Leg R1 (back right) - HFT
    { 100, 67, 57 },   // Leg L1 (front left) - HFT
    { 91, 81, 22 }   // Leg L2 (back left) - HFT
};

const int limits[][2] = {
  {50, 175}, {10, 135}, {45, 170}, // R2 H{rear, front} F{up, down} T{down, up}
  {20, 130}, {40, 165}, {10, 120}, // R1 H{rear, front} F{down, up} T{up, down}
  {05, 130}, {40, 175}, {10, 130}, // L1 H{front, rear} F{down, up} T{up, down}
  {50, 165}, {05, 150}, {55, 175}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/


/****** YELLOW B ******/
#elif SPIDER_ID == 12
static Vectorf corrections[] = {
    { 106, 76, 50 },   // Leg R2 (front right) - HFT
    { 97, 93, 49 },   // Leg R1 (back right) - HFT
    { 110, 50, 34 },   // Leg L1 (front left) - HFT
    { 115, 63, 28 }   // Leg L2 (back left) - HFT
};

const int limits[][2] = {
  {40, 170}, {10, 140}, {40, 170}, // R2 H{rear, front} F{up, down} T{down, up}
  {05, 145}, {40, 175}, {10, 150}, // R1 H{rear, front} F{down, up} T{up, down}
  {05, 120}, {35, 170}, {05, 130}, // L1 H{front, rear} F{down, up} T{up, down}
  {40, 170}, {05, 140}, {35, 175}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/


/****** CYAN C ******/
#elif SPIDER_ID == 13
static Vectorf corrections[] = {
    { 105, 65, 39 },   // Leg R2 (front right) - HFT
    { 98, 73, 27 },   // Leg R1 (back right) - HFT
    { 112, 54, 45 },   // Leg L1 (front left) - HFT
    { 110, 63, 48 }   // Leg L2 (back left) - HFT
};

const int limits[][2] = {
  {65, 175}, {10, 120}, {60, 165}, // R2 H{rear, front} F{up, down} T{down, up}
  {10, 120}, {60, 175}, {10, 120}, // R1 H{rear, front} F{down, up} T{up, down}
  {05, 120}, {50, 170}, {05, 135}, // L1 H{front, rear} F{down, up} T{up, down}
  {65, 170}, {10, 120}, {50, 170}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/


/****** MULTICOLOR A ******/
#elif SPIDER_ID == 14
static Vectorf corrections[] = {
    { 112, 65, 51 },   // Leg R2 (front right) - HFT
    { 98, 78, 33 },   // Leg R1 (back right) - HFT
    { 111, 65, 61 },   // Leg L1 (front left) - HFT
    { 110, 74, 51 }   // Leg L2 (back left) - HFT
};

const int limits[][2] = {
  {60, 170}, {10, 130}, {35, 170}, // R2 H{rear, front} F{up, down} T{down, up}
  {15, 115}, {55, 170}, {10, 125}, // R1 H{rear, front} F{down, up} T{up, down}
  {10, 115}, {50, 170}, {25, 130}, // L1 H{front, rear} F{down, up} T{up, down}
  {45, 170}, {10, 120}, {40, 170}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/


/****** FLUO GREEN B ******/
#elif SPIDER_ID == 15
static Vectorf corrections[] = {
    { 101, 68, 28 },   // Leg R2 (front right) - HFT
    { 102, 70, 37 },   // Leg R1 (back right) - HFT
    { 101, 78, 24 },   // Leg L1 (front left) - HFT
    { 104, 91, 33 }   // Leg L2 (back left) - HFT
};

const int limits[][2] = {
  {55, 175}, {00, 145}, {55, 170}, // R2 H{rear, front} F{up, down} T{down, up}
  {05, 125}, {40, 175}, {05, 130}, // R1 H{rear, front} F{down, up} T{up, down}
  {05, 130}, {50, 175}, {10, 130}, // L1 H{front, rear} F{down, up} T{up, down}
  {50, 170}, {05, 125}, {35, 160}, // L2 H{front, rear} F{up, down} T{down, up}
};
/****************************************************************/
/****************************************************************/


#endif
