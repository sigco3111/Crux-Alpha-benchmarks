// SHOOT 01 - parametric enclosure (base + lid) for USB OBS controller.
// Editable OpenSCAD source. All units millimetres.
//
// IMPORTANT DIMENSION ASSUMPTIONS (verify against official mechanical
// drawings and the actual purchased modules before fabrication):
//   * Raspberry Pi Pico: 51.0 x 21.0 mm PCB, ~1.6 mm thick, 4 mounting holes.
//     Hole spacing/position below is a conservative assumption; confirm with
//     https://datasheets.raspberrypi.com/pico/pico-datasheet.pdf mechanical drawing.
//   * SSD1306 0.96" 4-pin I2C OLED module: assumed ~30 x 18 mm PCB with a
//     ~26 x 13 mm active window (module sizes vary by seller; measure the part).
//   * 2x tactile buttons 6x6 mm; 1x 5 mm LED.
// This is an editable design, NOT a verified "ready to manufacture" file.
// OpenSCAD is not installed in the build environment, so no STL was rendered
// and interference was checked by construction/comment only, not by render.

PART = "assembly";          // "base" | "lid" | "assembly"
SHOW_ELECTRONICS = true;   // include simplified board/parts for interference view
$fn = 48;

// ---- global parameters ----
TOL      = 0.3;   // general clearance for holes/cutouts
W        = 72;    // case outer width  (X)
D        = 52;    // case outer depth  (Y)
WALL     = 3;     // wall thickness
BASE_H   = 3;     // bottom floor thickness
WALL_H   = 12;    // tray wall height above floor
LID_T    = 4;     // lid plate thickness
CORNER_R = 4;     // outer corner radius (visual)

// Pico
PICO_L = 51; PICO_W = 21; PICO_T = 1.6;
HOLE_D = 2.2;             // M2 clearance
HOLE_DX = 46; HOLE_DY = 11.4; // assumed hole spacing; VERIFY against datasheet
STANDOFF_H = 6;

// OLED module (assumed)
OLED_L = 30; OLED_W = 18; OLED_T = 2;
OLED_WIN_L = 26; OLED_WIN_W = 13;

// Buttons / LED
BTN = 6.5;                // button cap/hole clearance
LED_D = 5.2;

// positions (centres), origin at case centre in X/Y, floor top at z=BASE_H
PICO_X = 0; PICO_Y = -6;
OLED_X = 0; OLED_Y = 14;
BTN1_X = -14; BTN2_X = 14; BTN_Y = -14;
LED_X = 0; LED_Y = -22;

FLOOR_TOP = BASE_H;
PICO_Z = FLOOR_TOP + STANDOFF_H;          // board centre height
OLED_Z = WALL_H - 2;                      // mounted just under lid
LID_Z  = WALL_H;                          // lid sits on top of walls

// ---------- simplified electronics (for fit/interference view only) ----------
module pico_board() {
  color("#0a7d34") translate([0,0,-PICO_T/2]) cube([PICO_L,PICO_W,PICO_T]);
  // USB connector
  color("#c8c8c8") translate([-PICO_L/2-3, -5, -PICO_T/2]) cube([6,10,3.2]);
  // pin headers
  color("#222222") translate([-PICO_L/2+2, -PICO_W/2-1.2, 0]) cube([PICO_L-4,2.4,2]);
  color("#222222") translate([-PICO_L/2+2,  PICO_W/2-1.2, 0]) cube([PICO_L-4,2.4,2]);
  // main chip
  color("#111111") translate([-4,-4,0.2]) cube([8,8,1.2]);
}

module oled_module() {
  color("#1b3a8a") translate([0,0,-OLED_T/2]) cube([OLED_L,OLED_W,OLED_T]);
  color("#050505") translate([0,0,OLED_T/2+0.05]) cube([OLED_WIN_L,OLED_WIN_W,0.2]);
}

module buttons() {
  for (x=[BTN1_X, BTN2_X]) {
    color("#333333") translate([x,BTN_Y,0]) cylinder(r=3.4,h=4);
  }
  color("#cc2222") translate([LED_X,LED_Y,0]) cylinder(r=2.6,h=3);
}

// ---------- base tray ----------
module base() {
  difference() {
    // outer solid
    cube([W,D,BASE_H+WALL_H]);
    // inner cavity (leaves floor + walls)
    translate([WALL,WALL,BASE_H])
      cube([W-2*WALL, D-2*WALL, WALL_H+1]);
    // USB cutout in the front wall (front = -Y), sized for micro-USB + tolerance
    translate([-PICO_L/2-6, -1, FLOOR_TOP+1])
      cube([12, WALL+2, 6]);
  }

  // standoffs for Pico (4 posts with screw clearance holes)
  for (sx=[-1,1], sy=[-1,1]) {
    px = PICO_X + sx*HOLE_DX/2;
    py = PICO_Y + sy*HOLE_DY/2;
    difference() {
      translate([px,py,FLOOR_TOP]) cylinder(r=3, h=STANDOFF_H);
      translate([px,py,FLOOR_TOP-0.2]) cylinder(r=HOLE_D/2, h=STANDOFF_H+0.4);
    }
  }

  if (SHOW_ELECTRONICS) {
    translate([PICO_X,PICO_Y,PICO_Z]) pico_board();
  }
}

// ---------- lid / top plate ----------
module lid() {
  difference() {
    cube([W,D,LID_T]);

    // OLED window
    translate([OLED_X-OLED_WIN_L/2-TOL, OLED_Y-OLED_WIN_W/2-TOL, -1])
      cube([OLED_WIN_L+2*TOL, OLED_WIN_W+2*TOL, LID_T+2]);

    // two button holes
    for (x=[BTN1_X, BTN2_X])
      translate([x,BTN_Y,-1]) cylinder(r=BTN/2+TOL, h=LID_T+2);

    // LED hole
    translate([LED_X,LED_Y,-1]) cylinder(r=LED_D/2+TOL, h=LID_T+2);

    // lid screw holes near corners (M2 clearance), aligned to wall/standoff plan
    for (sx=[-1,1], sy=[-1,1])
      translate([sx*(W/2-6), sy*(D/2-6), -1]) cylinder(r=HOLE_D/2, h=LID_T+2);
  }

  if (SHOW_ELECTRONICS) {
    // parts as they sit just under/through the lid
    translate([OLED_X,OLED_Y,LID_Z-OLED_Z- OLED_T/2 - 0]) oled_module();
    translate([0,0,LID_Z-2]) buttons();
  }
}

// ---------- assembly ----------
module assembly() {
  base();
  translate([0,0,LID_Z]) lid();
}

if (PART == "base") {
  base();
} else if (PART == "lid") {
  translate([0,0,0]) lid();
} else {
  assembly();
}
