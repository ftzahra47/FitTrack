// Ids.h - control ids, grouped per page
#pragma once

enum ControlIds {
    ID_NAV_HOME = 601, ID_NAV_ASSESS, ID_NAV_PLAN, ID_NAV_TREE, ID_NAV_LOGOUT,

    ID_LOGIN_USER = 101, ID_LOGIN_PASS, ID_LOGIN_BTN, ID_LOGIN_REG,

    ID_HOME_START = 201, ID_HOME_PLAN,

    ID_OB_NEXT = 301, ID_OB_BACK, ID_OB_REDO, ID_OB_RESTART, ID_OB_SAVE,
    ID_OB_AGE = 330, ID_OB_HEIGHT, ID_OB_WEIGHT,
    ID_OB_RADIO0 = 340,   // option cards 340..344
    ID_OB_DAY0 = 350,     // day chips 350..356
    ID_OB_EDITBTN = 360,  // review "Edit" links 360..366
    ID_OB_GENDER0 = 370,  // gender chips 370..373
    ID_OB_TIME0 = 380,    // time chips 380..383

    ID_RES_REGEN = 401, ID_RES_EDIT, ID_RES_TREE
};