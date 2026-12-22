/* The sound test */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#include "REL/optionDll/option.h"
#include "game/audio.h"

#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);

#define SOUND_MESS(no) MESSNUM(MESS_OPTION_SOUND, no)
#define OPTION_MESS(no) MESSNUM(MESS_OPTION_MESS, no)
#define GUIDE_MESS(no) MESSNUM(MESS_SYS_GUIDE, no)

#define SOUND_PAGE_MAX 30

typedef struct OptionSound_s {
    s8 type; //0x00 0 stream, 1 effect, -1 end
    s32 grpNo; //0x04
    u32 mess; //0x08
    int no; //0x0C
} OPTION_SOUND; //size 0x10

OPTION_SOUND *lbl_1_bss_B78[SOUND_PAGE_MAX];
u32 lbl_1_bss_B00[SOUND_PAGE_MAX];
OPTION_SOUND *lbl_1_bss_AFC;
HUWINID lbl_1_bss_AE0[7][2];

static void fn_1_E538(s16 top);
static void fn_1_E688(OPTION_SOUND *sound);

OPTION_SOUND lbl_1_data_510[8] = {
    { 0, -1, SOUND_MESS(28), 0 },
    { 0, -1, SOUND_MESS(29), 1 },
    { 0, -1, SOUND_MESS(30), 2 },
    { 0, -1, SOUND_MESS(31), 3 },
    { 0, -1, SOUND_MESS(32), 4 },
    { 0, -1, SOUND_MESS(33), 5 },
    { 0, -1, SOUND_MESS(34), 6 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_590[14] = {
    { 0, -1, SOUND_MESS(36), 37 },
    { 0, -1, SOUND_MESS(51), 38 },
    { 0, -1, SOUND_MESS(35), 11 },
    { 0, -1, SOUND_MESS(54), 33 },
    { 0, -1, SOUND_MESS(37), 12 },
    { 0, -1, SOUND_MESS(52), 39 },
    { 0, -1, SOUND_MESS(56), 35 },
    { 0, -1, SOUND_MESS(57), 36 },
    { 0, -1, SOUND_MESS(58), 40 },
    { 0, -1, SOUND_MESS(59), 41 },
    { 0, -1, SOUND_MESS(44), 31 },
    { 0, -1, SOUND_MESS(53), 32 },
    { 0, -1, SOUND_MESS(55), 34 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_670[13] = {
    { 0, -1, SOUND_MESS(38), 13 },
    { 0, -1, SOUND_MESS(45), 14 },
    { 0, -1, SOUND_MESS(39), 15 },
    { 0, -1, SOUND_MESS(46), 16 },
    { 0, -1, SOUND_MESS(40), 17 },
    { 0, -1, SOUND_MESS(47), 18 },
    { 0, -1, SOUND_MESS(41), 19 },
    { 0, -1, SOUND_MESS(48), 20 },
    { 0, -1, SOUND_MESS(42), 21 },
    { 0, -1, SOUND_MESS(49), 22 },
    { 0, -1, SOUND_MESS(43), 23 },
    { 0, -1, SOUND_MESS(50), 24 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_740[7] = {
    { 0, -1, SOUND_MESS(60), 45 },
    { 0, -1, SOUND_MESS(61), 46 },
    { 0, -1, SOUND_MESS(62), 47 },
    { 0, -1, SOUND_MESS(63), 48 },
    { 0, -1, SOUND_MESS(64), 49 },
    { 0, -1, SOUND_MESS(65), 50 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_7B0[14] = {
    { 0, -1, SOUND_MESS(66), 51 },
    { 0, -1, SOUND_MESS(67), 52 },
    { 0, -1, SOUND_MESS(68), 53 },
    { 0, -1, SOUND_MESS(69), 54 },
    { 0, -1, SOUND_MESS(70), 55 },
    { 0, -1, SOUND_MESS(71), 62 },
    { 0, -1, SOUND_MESS(72), 63 },
    { 0, -1, SOUND_MESS(73), 61 },
    { 0, -1, SOUND_MESS(74), 56 },
    { 0, -1, SOUND_MESS(75), 57 },
    { 0, -1, SOUND_MESS(76), 58 },
    { 0, -1, SOUND_MESS(77), 59 },
    { 0, -1, SOUND_MESS(78), 60 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_890[14] = {
    { 0, -1, SOUND_MESS(79), 64 },
    { 0, -1, SOUND_MESS(80), 72 },
    { 0, -1, SOUND_MESS(81), 73 },
    { 0, -1, SOUND_MESS(82), 74 },
    { 0, -1, SOUND_MESS(83), 75 },
    { 0, -1, SOUND_MESS(84), 76 },
    { 0, -1, SOUND_MESS(85), 77 },
    { 0, -1, SOUND_MESS(86), 78 },
    { 0, -1, SOUND_MESS(87), 79 },
    { 0, -1, SOUND_MESS(88), 81 },
    { 0, -1, SOUND_MESS(89), 82 },
    { 0, -1, SOUND_MESS(90), 83 },
    { 0, -1, SOUND_MESS(91), 84 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_970[11] = {
    { 0, -1, SOUND_MESS(92), 85 },
    { 0, -1, SOUND_MESS(93), 86 },
    { 0, -1, SOUND_MESS(94), 87 },
    { 0, -1, SOUND_MESS(95), 88 },
    { 0, -1, SOUND_MESS(96), 89 },
    { 0, -1, SOUND_MESS(99), 66 },
    { 0, -1, SOUND_MESS(100), 67 },
    { 0, -1, SOUND_MESS(101), 68 },
    { 0, -1, SOUND_MESS(102), 69 },
    { 0, -1, SOUND_MESS(103), 70 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_A20[8] = {
    { 0, -1, SOUND_MESS(97), 90 },
    { 0, -1, SOUND_MESS(105), 80 },
    { 0, -1, SOUND_MESS(104), 71 },
    { 0, -1, SOUND_MESS(98), 91 },
    { 0, -1, SOUND_MESS(106), 10 },
    { 0, -1, SOUND_MESS(107), 43 },
    { 0, -1, SOUND_MESS(108), 42 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_AA0[12] = {
    { 0, -1, SOUND_MESS(109), 95 },
    { 0, -1, SOUND_MESS(110), 96 },
    { 0, -1, SOUND_MESS(111), 97 },
    { 0, -1, SOUND_MESS(123), 93 },
    { 0, -1, SOUND_MESS(112), 99 },
    { 0, -1, SOUND_MESS(113), 100 },
    { 0, -1, SOUND_MESS(114), 101 },
    { 0, -1, SOUND_MESS(115), 102 },
    { 0, -1, SOUND_MESS(116), 103 },
    { 0, -1, SOUND_MESS(117), 104 },
    { 0, -1, SOUND_MESS(118), 105 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_B60[5] = {
    { 0, -1, SOUND_MESS(120), 107 },
    { 0, -1, SOUND_MESS(121), 108 },
    { 0, -1, SOUND_MESS(122), 109 },
    { 0, -1, SOUND_MESS(119), 106 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_BB0[5] = {
    { 0, -1, SOUND_MESS(124), 92 },
    { 0, -1, SOUND_MESS(125), 94 },
    { 0, -1, SOUND_MESS(126), 8 },
    { 0, -1, SOUND_MESS(127), 9 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_C00[13] = {
    { 1, -1, SOUND_MESS(142), 949 },
    { 1, -1, SOUND_MESS(143), 950 },
    { 1, -1, SOUND_MESS(144), 951 },
    { 1, -1, SOUND_MESS(145), 952 },
    { 1, -1, SOUND_MESS(147), 954 },
    { 1, -1, SOUND_MESS(148), 955 },
    { 1, -1, SOUND_MESS(149), 941 },
    { 1, -1, SOUND_MESS(150), 942 },
    { 1, -1, SOUND_MESS(151), 943 },
    { 1, -1, SOUND_MESS(152), 944 },
    { 1, -1, SOUND_MESS(154), 946 },
    { 1, -1, SOUND_MESS(155), 947 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_CD0[14] = {
    { 1, -1, SOUND_MESS(128), 573 },
    { 1, -1, SOUND_MESS(130), 575 },
    { 1, -1, SOUND_MESS(132), 577 },
    { 1, -1, SOUND_MESS(129), 574 },
    { 1, -1, SOUND_MESS(133), 579 },
    { 1, -1, SOUND_MESS(134), 580 },
    { 1, -1, SOUND_MESS(135), 581 },
    { 1, -1, SOUND_MESS(136), 584 },
    { 1, -1, SOUND_MESS(137), 585 },
    { 1, -1, SOUND_MESS(138), 586 },
    { 1, -1, SOUND_MESS(140), 593 },
    { 1, -1, SOUND_MESS(139), 588 },
    { 1, -1, SOUND_MESS(131), 576 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_DB0[14] = {
    { 1, -1, SOUND_MESS(128), 549 },
    { 1, -1, SOUND_MESS(130), 551 },
    { 1, -1, SOUND_MESS(132), 553 },
    { 1, -1, SOUND_MESS(129), 550 },
    { 1, -1, SOUND_MESS(133), 555 },
    { 1, -1, SOUND_MESS(134), 556 },
    { 1, -1, SOUND_MESS(135), 557 },
    { 1, -1, SOUND_MESS(136), 560 },
    { 1, -1, SOUND_MESS(137), 561 },
    { 1, -1, SOUND_MESS(138), 562 },
    { 1, -1, SOUND_MESS(140), 569 },
    { 1, -1, SOUND_MESS(139), 564 },
    { 1, -1, SOUND_MESS(131), 552 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_E90[14] = {
    { 1, -1, SOUND_MESS(128), 693 },
    { 1, -1, SOUND_MESS(130), 695 },
    { 1, -1, SOUND_MESS(132), 697 },
    { 1, -1, SOUND_MESS(129), 694 },
    { 1, -1, SOUND_MESS(133), 699 },
    { 1, -1, SOUND_MESS(134), 700 },
    { 1, -1, SOUND_MESS(135), 701 },
    { 1, -1, SOUND_MESS(136), 704 },
    { 1, -1, SOUND_MESS(137), 705 },
    { 1, -1, SOUND_MESS(138), 706 },
    { 1, -1, SOUND_MESS(140), 713 },
    { 1, -1, SOUND_MESS(139), 708 },
    { 1, -1, SOUND_MESS(131), 696 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_F70[14] = {
    { 1, -1, SOUND_MESS(128), 789 },
    { 1, -1, SOUND_MESS(130), 791 },
    { 1, -1, SOUND_MESS(132), 793 },
    { 1, -1, SOUND_MESS(129), 790 },
    { 1, -1, SOUND_MESS(133), 795 },
    { 1, -1, SOUND_MESS(134), 796 },
    { 1, -1, SOUND_MESS(135), 797 },
    { 1, -1, SOUND_MESS(136), 800 },
    { 1, -1, SOUND_MESS(137), 801 },
    { 1, -1, SOUND_MESS(138), 802 },
    { 1, -1, SOUND_MESS(140), 809 },
    { 1, -1, SOUND_MESS(139), 804 },
    { 1, -1, SOUND_MESS(131), 792 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_1050[14] = {
    { 1, -1, SOUND_MESS(128), 741 },
    { 1, -1, SOUND_MESS(130), 743 },
    { 1, -1, SOUND_MESS(132), 745 },
    { 1, -1, SOUND_MESS(129), 742 },
    { 1, -1, SOUND_MESS(133), 747 },
    { 1, -1, SOUND_MESS(134), 748 },
    { 1, -1, SOUND_MESS(135), 749 },
    { 1, -1, SOUND_MESS(136), 752 },
    { 1, -1, SOUND_MESS(137), 753 },
    { 1, -1, SOUND_MESS(138), 754 },
    { 1, -1, SOUND_MESS(140), 761 },
    { 1, -1, SOUND_MESS(139), 756 },
    { 1, -1, SOUND_MESS(131), 744 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_1130[14] = {
    { 1, -1, SOUND_MESS(128), 477 },
    { 1, -1, SOUND_MESS(130), 479 },
    { 1, -1, SOUND_MESS(132), 481 },
    { 1, -1, SOUND_MESS(129), 478 },
    { 1, -1, SOUND_MESS(133), 483 },
    { 1, -1, SOUND_MESS(134), 484 },
    { 1, -1, SOUND_MESS(135), 485 },
    { 1, -1, SOUND_MESS(136), 488 },
    { 1, -1, SOUND_MESS(137), 489 },
    { 1, -1, SOUND_MESS(138), 490 },
    { 1, -1, SOUND_MESS(140), 497 },
    { 1, -1, SOUND_MESS(139), 492 },
    { 1, -1, SOUND_MESS(131), 480 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_1210[14] = {
    { 1, -1, SOUND_MESS(128), 765 },
    { 1, -1, SOUND_MESS(130), 767 },
    { 1, -1, SOUND_MESS(132), 769 },
    { 1, -1, SOUND_MESS(129), 766 },
    { 1, -1, SOUND_MESS(133), 771 },
    { 1, -1, SOUND_MESS(134), 772 },
    { 1, -1, SOUND_MESS(135), 773 },
    { 1, -1, SOUND_MESS(136), 776 },
    { 1, -1, SOUND_MESS(137), 777 },
    { 1, -1, SOUND_MESS(138), 778 },
    { 1, -1, SOUND_MESS(140), 785 },
    { 1, -1, SOUND_MESS(139), 780 },
    { 1, -1, SOUND_MESS(131), 768 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_12F0[14] = {
    { 1, -1, SOUND_MESS(128), 501 },
    { 1, -1, SOUND_MESS(130), 503 },
    { 1, -1, SOUND_MESS(132), 505 },
    { 1, -1, SOUND_MESS(129), 502 },
    { 1, -1, SOUND_MESS(133), 507 },
    { 1, -1, SOUND_MESS(134), 508 },
    { 1, -1, SOUND_MESS(135), 509 },
    { 1, -1, SOUND_MESS(136), 512 },
    { 1, -1, SOUND_MESS(137), 513 },
    { 1, -1, SOUND_MESS(138), 514 },
    { 1, -1, SOUND_MESS(140), 521 },
    { 1, -1, SOUND_MESS(139), 516 },
    { 1, -1, SOUND_MESS(131), 504 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_13D0[14] = {
    { 1, -1, SOUND_MESS(128), 717 },
    { 1, -1, SOUND_MESS(130), 719 },
    { 1, -1, SOUND_MESS(132), 721 },
    { 1, -1, SOUND_MESS(129), 718 },
    { 1, -1, SOUND_MESS(133), 723 },
    { 1, -1, SOUND_MESS(134), 724 },
    { 1, -1, SOUND_MESS(135), 725 },
    { 1, -1, SOUND_MESS(136), 728 },
    { 1, -1, SOUND_MESS(137), 729 },
    { 1, -1, SOUND_MESS(138), 730 },
    { 1, -1, SOUND_MESS(140), 737 },
    { 1, -1, SOUND_MESS(139), 732 },
    { 1, -1, SOUND_MESS(131), 720 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_14B0[14] = {
    { 1, -1, SOUND_MESS(128), 669 },
    { 1, -1, SOUND_MESS(130), 671 },
    { 1, -1, SOUND_MESS(132), 673 },
    { 1, -1, SOUND_MESS(129), 670 },
    { 1, -1, SOUND_MESS(133), 675 },
    { 1, -1, SOUND_MESS(134), 676 },
    { 1, -1, SOUND_MESS(135), 677 },
    { 1, -1, SOUND_MESS(136), 680 },
    { 1, -1, SOUND_MESS(137), 681 },
    { 1, -1, SOUND_MESS(138), 682 },
    { 1, -1, SOUND_MESS(140), 689 },
    { 1, -1, SOUND_MESS(139), 684 },
    { 1, -1, SOUND_MESS(131), 672 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_1590[14] = {
    { 1, -1, SOUND_MESS(128), 525 },
    { 1, -1, SOUND_MESS(130), 527 },
    { 1, -1, SOUND_MESS(132), 529 },
    { 1, -1, SOUND_MESS(129), 526 },
    { 1, -1, SOUND_MESS(133), 531 },
    { 1, -1, SOUND_MESS(134), 532 },
    { 1, -1, SOUND_MESS(135), 533 },
    { 1, -1, SOUND_MESS(136), 536 },
    { 1, -1, SOUND_MESS(137), 537 },
    { 1, -1, SOUND_MESS(138), 538 },
    { 1, -1, SOUND_MESS(140), 545 },
    { 1, -1, SOUND_MESS(139), 540 },
    { 1, -1, SOUND_MESS(131), 528 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_1670[9] = {
    { 1, -1, SOUND_MESS(156), 971 },
    { 1, -1, SOUND_MESS(157), 972 },
    { 1, -1, SOUND_MESS(158), 973 },
    { 1, -1, SOUND_MESS(159), 974 },
    { 1, -1, SOUND_MESS(160), 975 },
    { 1, -1, SOUND_MESS(161), 976 },
    { 1, -1, SOUND_MESS(162), 977 },
    { 1, -1, SOUND_MESS(163), 978 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_1700[12] = {
    { 1, -1, SOUND_MESS(164), 935 },
    { 1, -1, SOUND_MESS(165), 936 },
    { 1, -1, SOUND_MESS(166), 937 },
    { 1, -1, SOUND_MESS(170), 986 },
    { 1, -1, SOUND_MESS(171), 987 },
    { 1, -1, SOUND_MESS(172), 988 },
    { 1, -1, SOUND_MESS(167), 981 },
    { 1, -1, SOUND_MESS(168), 982 },
    { 1, -1, SOUND_MESS(173), 960 },
    { 1, -1, SOUND_MESS(174), 961 },
    { 1, -1, SOUND_MESS(175), 962 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_17C0[13] = {
    { 1, -1, SOUND_MESS(176), 999 },
    { 1, -1, SOUND_MESS(177), 1000 },
    { 1, -1, SOUND_MESS(178), 956 },
    { 1, -1, SOUND_MESS(179), 957 },
    { 1, -1, SOUND_MESS(180), 965 },
    { 1, -1, SOUND_MESS(181), 966 },
    { 1, -1, SOUND_MESS(182), 967 },
    { 1, -1, SOUND_MESS(183), 968 },
    { 1, -1, SOUND_MESS(184), 931 },
    { 1, -1, SOUND_MESS(185), 932 },
    { 1, -1, SOUND_MESS(186), 925 },
    { 1, -1, SOUND_MESS(187), 926 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_1890[7] = {
    { 1, -1, SOUND_MESS(188), 928 },
    { 1, -1, SOUND_MESS(189), 939 },
    { 1, -1, SOUND_MESS(190), 929 },
    { 1, -1, SOUND_MESS(191), 1001 },
    { 1, -1, SOUND_MESS(192), 992 },
    { 1, -1, SOUND_MESS(193), 1045 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND lbl_1_data_1900[5] = {
    { 1, -1, SOUND_MESS(194), 25 },
    { 1, -1, SOUND_MESS(195), 26 },
    { 1, -1, SOUND_MESS(196), 27 },
    { 1, -1, SOUND_MESS(197), 28 },
    { -1, 0, 0, 0 },
};

OPTION_SOUND *lbl_1_data_1950[29] = {
    lbl_1_data_510,
    lbl_1_data_590,
    lbl_1_data_670,
    lbl_1_data_740,
    lbl_1_data_7B0,
    lbl_1_data_890,
    lbl_1_data_970,
    lbl_1_data_A20,
    lbl_1_data_AA0,
    lbl_1_data_B60,
    lbl_1_data_BB0,
    lbl_1_data_C00,
    lbl_1_data_CD0,
    lbl_1_data_DB0,
    lbl_1_data_E90,
    lbl_1_data_F70,
    lbl_1_data_1050,
    lbl_1_data_1130,
    lbl_1_data_1210,
    lbl_1_data_12F0,
    lbl_1_data_13D0,
    lbl_1_data_14B0,
    lbl_1_data_1590,
    lbl_1_data_1670,
    lbl_1_data_1700,
    lbl_1_data_17C0,
    lbl_1_data_1890,
    lbl_1_data_1900,
    NULL,
};

u32 lbl_1_data_19C4[29] = {
    SOUND_MESS(0),
    SOUND_MESS(1),
    SOUND_MESS(2),
    SOUND_MESS(3),
    SOUND_MESS(4),
    SOUND_MESS(5),
    SOUND_MESS(6),
    SOUND_MESS(26),
    SOUND_MESS(7),
    SOUND_MESS(8),
    SOUND_MESS(27),
    SOUND_MESS(20),
    SOUND_MESS(9),
    SOUND_MESS(10),
    SOUND_MESS(11),
    SOUND_MESS(12),
    SOUND_MESS(13),
    SOUND_MESS(14),
    SOUND_MESS(15),
    SOUND_MESS(16),
    SOUND_MESS(17),
    SOUND_MESS(18),
    SOUND_MESS(19),
    SOUND_MESS(21),
    SOUND_MESS(22),
    SOUND_MESS(23),
    SOUND_MESS(24),
    SOUND_MESS(25),
    0,
};

HuVec2f lbl_1_data_1A38[14] = {
    { -120.6f, -60.0f },
    { 120.6f, -60.0f },
    { -120.6f, -33.0f },
    { 120.6f, -33.0f },
    { -120.6f, -6.0f },
    { 120.6f, -6.0f },
    { -120.6f, 21.0f },
    { 120.6f, 21.0f },
    { -120.6f, 48.0f },
    { 120.6f, 48.0f },
    { -120.6f, 75.0f },
    { 120.6f, 75.0f },
    { -120.6f, 102.0f },
    { 120.6f, 102.0f },
};

char lbl_1_data_1AA8[] = "";

void fn_1_C484(void)
{
    s16 i;
    s16 j;
    s16 sel;
    s16 top;
    s16 num;
    s16 page;
    HUWINID titleWin;
    s16 dirY;
    OPTION_SOUND *sound;
    s16 dirX;
    s16 pageNum;
    s16 prevPage;
    float t;
    float scale;
    float upScale;
    float downScale;

    top = 0;
    i = 0;
    lbl_1_bss_B78[i] = lbl_1_data_1950[0];
    lbl_1_bss_B00[i] = lbl_1_data_19C4[0];
    i++;
    if (GWBankFlagGet(31)) {
        lbl_1_bss_B78[i] = lbl_1_data_1950[1];
        lbl_1_bss_B00[i] = lbl_1_data_19C4[1];
        i++;
        lbl_1_bss_B78[i] = lbl_1_data_1950[2];
        lbl_1_bss_B00[i] = lbl_1_data_19C4[2];
        i++;
    }
    if (GWBankFlagGet(32)) {
        lbl_1_bss_B78[i] = lbl_1_data_1950[3];
        lbl_1_bss_B00[i] = lbl_1_data_19C4[3];
        i++;
    }
    if (GWBankFlagGet(33)) {
        lbl_1_bss_B78[i] = lbl_1_data_1950[4];
        lbl_1_bss_B00[i] = lbl_1_data_19C4[4];
        lbl_1_bss_B78[i + 1] = lbl_1_data_1950[5];
        lbl_1_bss_B00[i + 1] = lbl_1_data_19C4[5];
        lbl_1_bss_B78[i + 2] = lbl_1_data_1950[6];
        lbl_1_bss_B00[i + 2] = lbl_1_data_19C4[6];
        lbl_1_bss_B78[i + 3] = lbl_1_data_1950[7];
        lbl_1_bss_B00[i + 3] = lbl_1_data_19C4[7];
        i += 4;
    }
    if (GWBankFlagGet(34)) {
        lbl_1_bss_B78[i] = lbl_1_data_1950[8];
        lbl_1_bss_B00[i] = lbl_1_data_19C4[8];
        lbl_1_bss_B78[i + 1] = lbl_1_data_1950[9];
        lbl_1_bss_B00[i + 1] = lbl_1_data_19C4[9];
        lbl_1_bss_B78[i + 2] = lbl_1_data_1950[10];
        lbl_1_bss_B00[i + 2] = lbl_1_data_19C4[10];
        i += 3;
    }
    if (GWBankFlagGet(35)) {
        lbl_1_bss_B78[i] = lbl_1_data_1950[12];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[12];
        lbl_1_bss_B78[i] = lbl_1_data_1950[13];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[13];
        lbl_1_bss_B78[i] = lbl_1_data_1950[14];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[14];
        lbl_1_bss_B78[i] = lbl_1_data_1950[15];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[15];
        lbl_1_bss_B78[i] = lbl_1_data_1950[16];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[16];
        lbl_1_bss_B78[i] = lbl_1_data_1950[17];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[17];
        lbl_1_bss_B78[i] = lbl_1_data_1950[18];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[18];
        lbl_1_bss_B78[i] = lbl_1_data_1950[19];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[19];
        lbl_1_bss_B78[i] = lbl_1_data_1950[20];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[20];
        lbl_1_bss_B78[i] = lbl_1_data_1950[21];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[21];
        lbl_1_bss_B78[i] = lbl_1_data_1950[22];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[22];
        lbl_1_bss_B78[i] = lbl_1_data_1950[23];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[23];
        lbl_1_bss_B78[i] = lbl_1_data_1950[24];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[24];
        lbl_1_bss_B78[i] = lbl_1_data_1950[25];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[25];
        lbl_1_bss_B78[i] = lbl_1_data_1950[26];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[26];
        lbl_1_bss_B78[i] = lbl_1_data_1950[27];
        lbl_1_bss_B00[i++] = lbl_1_data_19C4[27];
    }
    lbl_1_bss_B78[i] = NULL;
    lbl_1_bss_B00[i] = 0;
    pageNum = i;
    HuSprGrpPosSet(lbl_1_bss_5D4, 288.0f, 200.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_BOARD, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_UP, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_UP, 5);
    HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_UP, 0.0f, -90.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_DOWN, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 7);
    HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 0.0f, 130.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_LEFT, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_LEFT, -205.0f, -110.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_RIGHT, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_RIGHT, 205.0f, -110.0f);
    if (pageNum <= 1) {
        HuSprColorSet(lbl_1_bss_5D4, OPTION_SPR_RIGHT, 128, 128, 128);
        HuSprColorSet(lbl_1_bss_5D4, OPTION_SPR_LEFT, 128, 128, 128);
    }
    titleWin = HuWinCreate(-10000.0f, 53.0f, 400, 40, 0);
    HuWinPriSet(titleWin, 10);
    HuWinBGTPLvlSet(titleWin, 0.0f);
    HuWinAttrSet(titleWin, HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSpeedSet(titleWin, 0);
    HuWinMesSet(titleWin, lbl_1_bss_B00[0]);
    for (i = 0; i < 7; i++) {
        lbl_1_bss_AE0[i][0] = HuWinCreate(288.0f - 241.2f, (i * 27) + 120, 267, 40, 0);
        lbl_1_bss_AE0[i][1] = HuWinCreate(288.0f, (i * 27) + 120, 267, 40, 0);
        for (j = 0; j < 2; j++) {
            HuWinPriSet(lbl_1_bss_AE0[i][j], 10);
            HuWinBGTPLvlSet(lbl_1_bss_AE0[i][j], 0.0f);
            HuWinMesSpeedSet(lbl_1_bss_AE0[i][j], 0);
        }
    }
    prevPage = page = 0;
    lbl_1_bss_AFC = lbl_1_bss_B78[page];
    for (sound = lbl_1_bss_AFC, num = 0; sound->type != -1; num++, sound++) {
    }
    OSReport("%d\n", num);
    HuSprAttrSet(lbl_1_bss_5D4, OPTION_SPR_UP, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, HUSPR_ATTR_DISPOFF);
    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, 0.0f, 0.0f);
    if (num > 14) {
        HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_DOWN, HUSPR_ATTR_DISPOFF);
        HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 1.0f, 1.0f);
    }
    fn_1_E538(0);
    HuAudSStreamAllFadeOut(500);
    HuAudFXPlay(1205);
    for (i = 1; i <= 10; i++) {
        t = i / 10.0f;
        HuWinPosSet(titleWin, 288.0f - (200.0f * t), 200.0f - (147.0f * t));
        HuWinScaleSet(titleWin, t, t);
        for (j = 0; j < 7; j++) {
            HuWinPosSet(lbl_1_bss_AE0[j][0], 288.0f - (241.2f * t), 200.0f - (t * (200.0f - ((j * 27) + 120))));
            HuWinScaleSet(lbl_1_bss_AE0[j][0], 0.9f * t, t);
            HuWinPosSet(lbl_1_bss_AE0[j][1], 288.0f, 200.0f - (t * (200.0f - ((j * 27) + 120))));
            HuWinScaleSet(lbl_1_bss_AE0[j][1], 0.9f * t, t);
        }
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        HuPrcVSleep();
    }
    sel = 0;
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_CURSOR, 8.7f, 1.0f);
    HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_CURSOR, lbl_1_data_1A38[sel].x, lbl_1_data_1A38[sel].y);
    HuWinDispOn(lbl_1_bss_6A0);
    HuWinMesSet(lbl_1_bss_6A0, GUIDE_MESS(16));
    HuWinMesSet(lbl_1_bss_6A2, OPTION_MESS(19));
    while (TRUE) {
        if (pageNum > 1) {
            if (HuPadBtnDown[0] & PAD_BUTTON_TRIGGER_L) {
                page--;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_TRIGGER_R) {
                page++;
            }
        }
        if (page != prevPage) {
            HuAudFXPlay(1207);
            if (page < prevPage) {
                HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_LEFT, 1);
            } else {
                HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_RIGHT, 1);
            }
            if (page < 0) {
                page = pageNum - 1;
            }
            if (page >= pageNum) {
                page = 0;
            }
            lbl_1_bss_AFC = lbl_1_bss_B78[page];
            HuSprAttrSet(lbl_1_bss_5D4, OPTION_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
            for (i = 1; i <= 5; i++) {
                t = 1.0 - (i / 5.0f);
                HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, t, t);
                HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, t, t);
                HuPrcVSleep();
            }
            top = sel = 0;
            HuWinMesSet(titleWin, lbl_1_bss_B00[page]);
            fn_1_E538(top);
            HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_CURSOR, lbl_1_data_1A38[sel].x, lbl_1_data_1A38[sel].y);
            for (sound = lbl_1_bss_AFC, num = 0; sound->type != -1; num++, sound++) {
            }
            HuSprAttrSet(lbl_1_bss_5D4, OPTION_SPR_UP, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, HUSPR_ATTR_DISPOFF);
            for (i = 1; i <= 5; i++) {
                t = i / 5.0f;
                if (num > 14) {
                    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_DOWN, HUSPR_ATTR_DISPOFF);
                    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, t, t);
                }
                HuPrcVSleep();
            }
            HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
            HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_LEFT, 0);
            HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_RIGHT, 0);
            prevPage = page;
        }
        dirX = dirY = 0;
        if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
            if (sel & 1) {
                dirX = -1;
            }
        } else if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
            if (!(sel & 1)) {
                dirX = 1;
            }
        } else if (HuPadDStkRep[0] & PAD_BUTTON_UP) {
            if (sel + (top * 2) >= 2) {
                dirY = -1;
            }
        } else if (HuPadDStkRep[0] & PAD_BUTTON_DOWN) {
            if (sel + (top * 2) < ((num - 1) & 0xFFFE)) {
                dirY = 1;
            }
        }
        if (num == (top * 2) + (sel + (dirY * 2) + dirX) && (num & 1)) {
            if (dirX == 1) {
                dirY = -1;
            } else if (dirY == 1) {
                dirX = -1;
            } else {
                dirX = dirY = 0;
            }
        }
        if (dirX != 0 || dirY != 0) {
            HuAudFXPlay(0);
            sel += (dirY * 2) + dirX;
            if (dirY != 0) {
                upScale = fn_1_F684(lbl_1_bss_5D4, OPTION_SPR_UP);
                downScale = fn_1_F684(lbl_1_bss_5D4, OPTION_SPR_DOWN);
                if (sel < 0) {
                    top--;
                    sel += 2;
                    for (i = 1; i <= 5; i++) {
                        if (top != 0) {
                            scale = 1.0 + (0.3f * HuSin(180.0f * (i / 5.0f)));
                        } else {
                            scale = HuCos(90.0f * (i / 5.0f));
                        }
                        HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, scale, scale);
                        if (top * 2 < num - 14 && downScale < 0.1f) {
                            scale = HuSin(90.0f * (i / 5.0f));
                            HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, scale, scale);
                            HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_DOWN, HUSPR_ATTR_DISPOFF);
                        }
                        if (i == 3) {
                            fn_1_E538(top);
                        }
                        HuPrcVSleep();
                    }
                    if (top == 0) {
                        HuSprAttrSet(lbl_1_bss_5D4, OPTION_SPR_UP, HUSPR_ATTR_DISPOFF);
                    }
                } else if (sel >= 14) {
                    top++;
                    sel -= 2;
                    for (i = 1; i <= 5; i++) {
                        if (top * 2 < num - 14) {
                            scale = 1.0 + (0.3f * HuSin(180.0f * (i / 5.0f)));
                        } else {
                            scale = HuCos(90.0f * (i / 5.0f));
                        }
                        HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, scale, scale);
                        if (top != 0 && upScale < 0.1f) {
                            scale = HuSin(90.0f * (i / 5.0f));
                            HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, scale, scale);
                            HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_UP, HUSPR_ATTR_DISPOFF);
                        }
                        if (i == 3) {
                            fn_1_E538(top);
                        }
                        HuPrcVSleep();
                    }
                    if (top * 2 >= num - 14) {
                        HuSprAttrSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, HUSPR_ATTR_DISPOFF);
                    }
                } else {
                    for (i = 1; i <= 5; i++) {
                        t = i / 5.0f;
                        scale = 1.0 + (0.3f * HuSin(180.0f * t));
                        if (dirY < 0) {
                            HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, scale, scale);
                        } else {
                            HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, scale, scale);
                        }
                        if (i == 3) {
                            fn_1_E538(top);
                        }
                        HuPrcVSleep();
                    }
                }
            }
            HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_CURSOR, lbl_1_data_1A38[sel].x, lbl_1_data_1A38[sel].y);
        }
        if (HuPadBtnDown[0] & PAD_BUTTON_A) {
            fn_1_E688(&lbl_1_bss_AFC[sel + (top * 2)]);
        }
        if (HuPadBtnDown[0] & PAD_BUTTON_B) {
            break;
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(1206);
    HuWinDispOff(lbl_1_bss_6A0);
    HuAudSStreamAllFadeOut(150);
    for (i = 1; i <= 10; i++) {
        t = 1.0f - (i / 10.0f);
        HuWinPosSet(titleWin, 288.0f - (200.0f * t), 200.0f - (147.0f * t));
        HuWinScaleSet(titleWin, t, t);
        for (j = 0; j < 7; j++) {
            HuWinPosSet(lbl_1_bss_AE0[j][0], 288.0f - (241.2f * t), 200.0f - (t * (200.0f - ((j * 27) + 120))));
            HuWinScaleSet(lbl_1_bss_AE0[j][0], 0.9f * t, t);
            HuWinPosSet(lbl_1_bss_AE0[j][1], 288.0f, 200.0f - (t * (200.0f - ((j * 27) + 120))));
            HuWinScaleSet(lbl_1_bss_AE0[j][1], 0.9f * t, t);
        }
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        HuPrcVSleep();
    }
    HuAudBGMPlay(7);
    HuWinKill(titleWin);
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 2; j++) {
            HuWinKill(lbl_1_bss_AE0[i][j]);
        }
    }
    for (i = 0; i < OPTION_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
    }
    HuSprGrpScaleSet(lbl_1_bss_5D4, 1.0f, 1.0f);
    HuSprColorSet(lbl_1_bss_5D4, OPTION_SPR_RIGHT, 255, 255, 255);
    HuSprColorSet(lbl_1_bss_5D4, OPTION_SPR_LEFT, 255, 255, 255);
    HuSprGrpPosSet(lbl_1_bss_5D4, 288.0f, 240.0f);
}

static void fn_1_E538(s16 top)
{
    s16 rowNum;
    OPTION_SOUND *sound;
    s16 i;
    s16 j;
    s16 num;

    for (sound = lbl_1_bss_AFC, num = 0; sound->type != -1; num++, sound++) {
    }
    rowNum = (num + 1) / 2;
    sound = &lbl_1_bss_AFC[top * 2];
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 2; j++, sound++) {
            if ((i * 2) + j + (top * 2) >= num) {
                HuWinMesSet(lbl_1_bss_AE0[i][j], (u32)lbl_1_data_1AA8);
            } else {
                HuWinMesSet(lbl_1_bss_AE0[i][j], sound->mess);
            }
        }
    }
}

static void fn_1_E688(OPTION_SOUND *sound)
{
    HuAudSStreamAllFadeOut(150);
    HuAudStreamFadeOut(10);
    if (sound->type == 0) {
        HuPrcSleep(30);
        HuAudSStreamPlay(sound->no);
    } else {
        HuAudFXPlay(sound->no);
        HuPrcSleep(20);
    }
}
