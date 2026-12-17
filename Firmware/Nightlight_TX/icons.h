#pragma once
#include <Arduino.h>

// Include this file in display.cpp only: the pictures are large.

#include "heading.h"
#include "btn1.h"
#include "btn2.h"
#include "btn3.h"
#include "btn4.h"
#include "btn5.h"
#include "btn6.h"
#include "btn7.h"
#include "btn8.h"
#include "btn9.h"
#include "btnbr.h"
#include "btnsle.h"
#include "btnoff.h"
#include "btn1_s.h"
#include "btn2_s.h"
#include "btn3_s.h"
#include "btn4_s.h"
#include "btn5_s.h"
#include "btn6_s.h"
#include "btn7_s.h"
#include "btn8_s.h"
#include "btn9_s.h"
#include "btnbr_s.h"
#include "btnsle_s.h"
#include "btnoff_s.h"

const uint16_t* const icons_normal[12] = {
  btn1, btn2, btn3,
  btn4, btn5, btn6,
  btn7, btn8, btn9,
  btnbr, btnsle, btnoff
};

const uint16_t* const icons_selected[12] = {
  btn1_s, btn2_s, btn3_s,
  btn4_s, btn5_s, btn6_s,
  btn7_s, btn8_s, btn9_s,
  btnbr_s, btnsle_s, btnoff_s
};
