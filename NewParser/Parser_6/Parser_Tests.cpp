#include "pch.h"
#include "AnalyserClasses.h"


// Parser interface:
CFormulaTreeBase* Parse6(const std::string& s);
CFormulaTreeBase* XParse6(const std::string& s);

int error_count = 0;

#define IS_OK(r) if (!r.has_value()) std::cout << "ERROR\n"; else delete r.value();

#define IS_NOT_OK(r) if (!r.has_value())  ; else { std::cout << "ERROR\n"; delete r.value(); }

//#define _EXPECT_PASS (r) { std::cout << #r << std::endl; auto result = r; if (!result.has_value()) std::cout << "ERROR "; else delete result.value(); std::cout << "\n"; }

//#define _EXPECT_PASS (r) { std::cout << r << std::endl; auto result = Parse(r); if (!result.has_value()) std::cout << "ERROR (failed, but expected to pass)\n-----\n"; else {delete result.value(); std::cout << "OK (passed as expected)\n-----\n";} }

//#define IS_NOT_OK(r) if (!r.has_value())  ; else { std::cout << "ERROR\n"; delete r.value(); }
//#define ___No(r) { std::cout << r << std::endl; auto result = Parse(r); if (result.has_value()) { std::cout << "ERROR (passed, but expected to fail)\n-----\n"; delete result.value(); } else { std::cout << "OK (failed as expected)\n-----\n"; } }


#define _EXPECT_PASS(CODE) { std::cout << CODE << std::endl; auto result = Parse6(CODE); \
if (!result) std::cout << "ERROR (failed, but expected to pass) error count: " << ++error_count << "\n-----\n"; \
else {delete result; std::cout << "OK (passed as expected)\n-----\n";} }

#define _EXPECT_FAIL(CODE) { std::cout << CODE << std::endl; auto result = Parse6(CODE); \
if (result) { std::cout << "ERROR (passed, but expected to fail) error count: " << ++error_count << "\n-----\n"; delete result; } \
else { std::cout << "OK (failed as expected)\n-----\n"; } }


#define _X_EXPECT_PASS(CODE) { std::cout << CODE << std::endl; auto result = XParse6(CODE); \
if (!result) std::cout << "ERROR (failed, but expected to pass) error count: " << ++error_count << "\n-----\n"; \
else {delete result; std::cout << "OK (passed as expected)\n-----\n";} }

#define _X_EXPECT_FAIL(CODE) { std::cout << CODE << std::endl; auto result = XParse6(CODE); \
if (result) { std::cout << "ERROR (passed, but expected to fail) error count: " << ++error_count << "\n-----\n"; delete result; } \
else { std::cout << "OK (failed as expected)\n-----\n"; } }


void Test1() {

    // ARRAY_SUM(ASSET_AG_MV(asset_group,t),"asset_group",1,ARRAY_SIZE("asset_group"))

//    auto res00 = Parse6(
//        R"(
//    ARRAY_SUM(ASSET_AG_MV(asset_group,t),"asset_group",1,ARRAY_SIZE("asset_group"))
//)"
//);


    auto res0 = Parse6(
        R"(
F(NUMBER_A) ; error

)"
        //R"(X.Y)"
    );
    delete res0;

  
    _EXPECT_PASS("MLINK:OUTPUT");
    _EXPECT_PASS("MLINK(10):OUTPUT");
    _EXPECT_PASS("MLINK:OUTPUT(N,M)");
    _EXPECT_PASS("MLINK(5):OUTPUT(100)");
    _EXPECT_PASS("ML1(1):N + ML1(2):N + ML1:N + ML1(1):M + ML1(2):M   ; loop(1), loop(2) and average");
    _EXPECT_PASS("ML1(X) :OUTPUT(t)");
    _EXPECT_PASS("ML1(STAT_LIST.MAXIMUM) :OUTPUT(t)");
    _EXPECT_PASS("F(NUMBER_A)");

    _EXPECT_PASS("A");
    _EXPECT_PASS("A.B");
    _EXPECT_PASS("A(T)");
    _EXPECT_PASS("A()");
    _EXPECT_PASS("A(t).B");
    _EXPECT_PASS("A(t).B(C)");
    _EXPECT_PASS("A(t).B(1,2)");
    _EXPECT_PASS("A(t).B()");
    _EXPECT_PASS("A().B()");
    _EXPECT_PASS("UDF.B()");
    _EXPECT_PASS("UDF.Test_each_alowed (2)");

    _EXPECT_PASS(
        R"(
IF t < DUR_S OR t < DUR_M - 1 THEN
  0
ELSE IF t = DUR_M - 1 THEN
  READ_RESULTS("PROD_RES",0,"P","VAR_NAME",NUMBER,"Z","Y",-1)
ELSE
  AG_AV_AT(asset_group,t) - AG_ESAL_AV(asset_group,t) 
  + AG_EBUY_CP(asset_group,t)
)"
);

    //    _EXPECT_PASS( // NOTE that bp::double_ rule interprets INF as infinity, so should check identifiers first before trying numbers
    auto res1 = Parse6(
        R"(
IF t < DUR_M OR t = DUR_S THEN
  0
ELSE IF t = DUR_M THEN
  G_ADNRES_M(t) - READ_RESULTS("PROD_RES",0,"P","G_ADNRES_M",NUMBER,"Z","Y",-1)
ELSE
  G_ADNRES_M(t) - G_ADNRES_M(t-1))"
);

    //    _EXPECT_PASS(
    auto res2 = Parse6(
        R"(
  ((INFL_INDEX(t) / INFL_INDEX(t-12)) - 1)
)"
);
    //    _EXPECT_PASS(
    auto res3 = Parse6(
        R"(
IF t <= DUR_S OR t < DUR_M THEN
  0
ELSE IF t < 12 AND
 ABS(READ_GENERIC_TABLE("History_Values_by_LOB","Y",LOB,HIST_DATES.YEAR(12 + DUR_S - t),
 HIST_DATES.MONTH(12 + DUR_S - t),"INFL_INDEX")) > ZERO_TOL THEN
  ((INFL_INDEX(t)
    / READ_GENERIC_TABLE("History_Values_by_LOB","Y",LOB,HIST_DATES.YEAR(12 + DUR_S - t),
       HIST_DATES.MONTH(12 + DUR_S - t),"INFL_INDEX")) - 1) * 100
ELSE IF ABS(INFL_INDEX(t-12)) > ZERO_TOL THEN
  ((INFL_INDEX(t) / INFL_INDEX(t-12)) - 1) * 100
ELSE
  0
; The annual inflation rate is calculated as the rate of increase in the
; inflation index over the past 12 months. Values for the inflation index
; from before the start of the projection are read from the History_Values_by_LOB
; table.)"
);


//    _EXPECT_PASS(
        auto res4 = Parse6(
        R"(
IF t <= DUR_S OR t < DUR_M THEN
  0
ELSE IF ABS(INFL_INDEX(t-12)) > ZERO_TOL THEN
  ((INFL_INDEX(t) / INFL_INDEX(t-12)) - 1) * 100
ELSE
  0
)"
);
        delete res4;


//    _EXPECT_PASS(
        auto res5 = Parse6(
            R"(
IF t <= DUR_S OR t < DUR_M THEN
  0
ELSE IF t < 12 AND
 ABS(READ_GENERIC_TABLE("History_Values_by_LOB","Y",LOB,HIST_DATES.YEAR(12 + DUR_S - t),
 HIST_DATES.MONTH(12 + DUR_S - t),"INFL_INDEX")) > ZERO_TOL THEN
  ((INFL_INDEX(t)
    / READ_GENERIC_TABLE("History_Values_by_LOB","Y",LOB,HIST_DATES.YEAR(12 + DUR_S - t),
       HIST_DATES.MONTH(12 + DUR_S - t),"INFL_INDEX")) - 1) * 100
ELSE IF ABS(INFL_INDEX(t-12)) > ZERO_TOL THEN
  ((INFL_INDEX(t) / INFL_INDEX(t-12)) - 1) * 100
ELSE
  0
; The annual inflation rate is calculated as the rate of increase in the
; inflation index over the past 12 months. Values for the inflation index
; from before the start of the projection are read from the History_Values_by_LOB
; table.
)"
);

    _EXPECT_PASS(R"(.01)");

    _EXPECT_PASS(R"(0.01)");

    _EXPECT_PASS
    //auto r = Parse6
    (
        R"(-0.01)"
    );

    _EXPECT_PASS(R"(1.01)");

    _EXPECT_PASS(R"(1.)");

    _EXPECT_PASS(R"(1)");

    _EXPECT_PASS(R"(1e3)");

    _EXPECT_PASS(R"(-1e-3)");

    _EXPECT_PASS(R"(-.0123e100)");

    _EXPECT_PASS(R"( MAX(X,.01) )");

    _EXPECT_PASS( R"( MAX(X,0.01) )");

    _EXPECT_PASS(
        R"(
 MAX(TOT_LIAB_IF(t),.01)
)"
);
// MAX(TOT_LIAB_IF(t) - INIT_AS_EXCL(t),.01)

    _EXPECT_PASS(

        R"(
IF t < DUR_M THEN
  1
ELSE IF t = MIN(DUR_M + CURR_DYN_PER, PROJ_TERM_Y * 12)
OR (IN_LAST_MAIN_LOOP = 1 AND t = FUT_ACCUM_Y * 12) THEN
 (IF COUNT_ITNS(t) = 1 AND MAX_NUM_ITNS > 1 THEN
    0
  ELSE IF ITERATION >= MAX_NUM_ITNS THEN
    1
  ELSE IF DIFF_TAX_TR(t) < CONVERG_TOL
  AND DIFF_END_INV(t) < CONVERG_TOL
  AND DIFF_VINT_DN(t) < ZERO_TOL
  AND DIFF_MATHRES(t) < CONVERG_TOL
  AND DIFF_TOTASST(t) < CONVERG_TOL THEN
    1
  ELSE
    0)
ELSE IF t > 0 THEN
  IF_CONVERGED(t-1)
ELSE
  1 + 0 * (TOT_BS_LIABS(t) + ED_ASSETS(t) + ED_PROFIT_M(t))
 ;forces all calculations within the goalseeking loop

)"
);


    _EXPECT_PASS(
        R"(
if t < 2 then
   CURR_DYN_START_T
else
   TXF(t).m + TXF_DYNCALC(t).m + XF(t).m + XF_DYNCALC(t).m + TXF_2(t-2).m + TXF_DYNCALC_2(t-2).m _
+ XF_2(t-2).m + XF_DYNCALC_2(t-2).m
)"
    );

    _EXPECT_PASS(
        R"(
IF AG_CALCTYP(asset_group) = 3 AND t = DUR_S THEN
  WARNING("Calculation type is 3(index linked) - select the INDEX_LINKED indicator")
ELSE IF AG_CALCTYP(asset_group) <> 1 THEN
  0
ELSE IF AG_RED_TRM(asset_group) < 1 THEN
  PAR_YLD_Y_PC(1,t)
ELSE IF AG_RED_TRM(asset_group) >= MIN(ARRAY_SIZE("sc_os_term_y"),SC_MX_YLD_OT) THEN 
  ; If redemption term >= largest value in table then
  PAR_YLD_Y_PC(MIN(ARRAY_SIZE("sc_os_term_y"),SC_MX_YLD_OT), t) 
  ; no interpolation needed as values do not vary (from GRY_FIX_Y_PC) 
ELSE
  PAR_YLD_Y_PC(INT(AG_RED_TRM(asset_group)), t) * (1 - FRACT(AG_RED_TRM(asset_group,t)))
  + PAR_YLD_Y_PC(INT(AG_RED_TRM(asset_group)) + 1, t) * FRACT(AG_RED_TRM(asset_group,t))
 
; This variable is an array which contains values for the previous (or current)
; yield date for which there is a value in the yield table, after having interpolated
; between redemption terms when redemption term in years is not an integer.
)"
);

    _EXPECT_PASS ("XF.MEMBER(1)");

    _EXPECT_PASS ("XF.MEMBER");

    _EXPECT_PASS ("F(3.1415)");

    _EXPECT_PASS ("F()");

    _EXPECT_PASS ("NOT NOT A");

    _EXPECT_PASS ("!!!!!A && B");

    _EXPECT_FAIL ("!!!!!A+ && B");

    _EXPECT_PASS("A > B > C");

    _EXPECT_PASS("A and B");

    _EXPECT_PASS("A>B>C");

    //////////////////////////////////////////////////
    /*
    Parse "A"
    ---------
    lhs
    leaf sz=1
    lhs
    leaf sz=1
    lhs
    leaf sz=1
    */

    /*
    "A and B":
    ---------
    lhs A
    leaf sz=1
    lhs A
--> op AND
    lhs B
    leaf sz=1
    lhs B
    leaf sz=2
--> rhs sz=1
    lhs AND
    leaf sz=1
    */

    _EXPECT_PASS("NOT A");

    _EXPECT_PASS("A AND B AND C AND D");

    _EXPECT_PASS("A AND B AND C AND D AND E");

    _EXPECT_PASS("A or B or C or D or E");

    _EXPECT_PASS("NOT A");

    _EXPECT_PASS("NOT NOT A");

    _EXPECT_PASS ("NOT NOT NOT A");

    _EXPECT_PASS ("!!!A");

    _EXPECT_PASS ("1+2");

    _EXPECT_PASS ("(a + 2)/((2+1)/2)");

    _EXPECT_PASS ("\"a123\"");

    _EXPECT_PASS ("a123");

    // see id_with_args, argument_list
    _EXPECT_PASS ("F()");

    _EXPECT_PASS ("F(1)");

    _EXPECT_PASS ("F(1,X1*2.5,A,B+C)");

    _EXPECT_PASS ("X1^Y2");

    _EXPECT_PASS ("1+{(2-([(1.2-1.0}])/3)*3.1415}/(0.1e07 + 1)");

    _EXPECT_PASS ("1/(2-3)");

    _EXPECT_PASS ("A and B");

    _EXPECT_PASS ("NOT A");

    _EXPECT_PASS ("NOT NOT A");

    _EXPECT_PASS ("-x");

    _EXPECT_PASS ("--x");

    _EXPECT_PASS ("A and not B");

    _EXPECT_PASS ("A<>B");

    _EXPECT_PASS ("A<>B AND A<=B");

    _EXPECT_PASS ("A=B OR A>1 AND A<10");

    _EXPECT_PASS ("A<>B AND A<=B OR A>=B");

    _EXPECT_PASS ("A<>B AND A<=B OR A>=B");

    _EXPECT_PASS ("A<>B OR A<=B OR A>=B");

    _EXPECT_PASS ("A<>B AND A<=B AND A>=B");


}

void Test2() {

    _EXPECT_PASS (" if t = 1 then 0  else t "); // ok

    _EXPECT_PASS ("if t = 1 then {if (X = 1.5) then Y else Z} else t"); // ok

    _EXPECT_PASS ("if t = 1\n\tthen 0\n\telse t\n"); // ok

    _EXPECT_PASS ("\nif\nt\n = \n1\nthen\n0\nelse\nt\n"); // ok

    _EXPECT_PASS ("if(t=1)then(0)else(t)"); // ok

    _EXPECT_PASS ("if(  t = 1  )then( 0 )else([  t ])"); // ok

    //----------------------

    _EXPECT_FAIL ("ifa=1 then1 else t"); // not ok
    //IS_NOT_OK(res);

    _EXPECT_FAIL ("if a=1 then1 else t"); // not ok
    //IS_NOT_OK(res);

    _EXPECT_FAIL ("if a=1 then1else t"); // not ok
    //IS_NOT_OK(res);

    //_EXPECT_FAIL ("if a=1 then 1else t"); // not ok, but currently passes
    //IS_NOT_OK(res1);

    //-----------------------

    _EXPECT_PASS(
    //    auto res = Parse(
        R"(; using eol comments here...
if t=1 then ; ...and there
    if t=2 then
        100
    else
        if t=3 then
            200 ;two hundred
        else 
            300;three
;hundred
else
    if t= 4 then
        400
    else
        500
)"
);

}

void Test3()
{
    _EXPECT_PASS ("switch (t) case 1: X case 2: Y case else: A endswitch"); // ok

    _EXPECT_PASS ("switch (VAR_0) case VAR_1: X case VAR_2: Y case else: VAR_3 endswitch"); // ok

    _EXPECT_PASS ("switch (C) case COLOUR.RED : X case COLOUR.GREEN: Y case else: COLOUR.BLUE endswitch"); // ok

    _EXPECT_PASS ("switch (N) case ARR(1) : X case ARR(2): Y case else: A endswitch"); // ok

    _EXPECT_PASS ("switch (t) case 1: X case 2: { switch (N) case 1: X1 case 2: Y2 case else: A3 endswitch } case else: A endswitch"); // ok

    _EXPECT_FAIL ("switch t case 1: X case 2: Y case else A endswitch"); // not ok - missing brackets

    _EXPECT_FAIL ("switch {t} case 1 X case 2: Y case else: A endswitch"); // not ok - missing colon

    _EXPECT_FAIL ("(switch (t) case {1}: X case [2]: (Y) case else: A endswitch)"); // cannot use brackets here

    _EXPECT_PASS ("switch( t )case 1: X   case else  :A endswitch"); // ok

    _EXPECT_FAIL ("switch (t) "); // case 1: X; case 2: Y; case else: A; endswitch"); // not ok

    _EXPECT_FAIL ("switch (t) case 1: X case 2: Y case else: A"); // not ok

    _EXPECT_FAIL ("switch (t) case 1: X case 2: Y case else:"); // not ok

    _EXPECT_FAIL ("switcht case 1: X case 2: Y case else: A"); // not ok

    _EXPECT_FAIL ("switch (t) case 1: X 1:Y case else: A"); // not ok

    _EXPECT_FAIL ("\nswitch( t )\n    case 1:\nX  ;\n    caseelse  :A;\nendswitch\n"); // not ok

    _EXPECT_PASS("switch ( t ); comment\n case 1: X;\n case else;\n  :A endswitch"); // ok

    _EXPECT_PASS("switch\n(\nt\n)\n case\n 1\n:\n X;\n case\n else\n;\n  :\nA\n endswitch\n"); // ok

    /////////////////////////////

    _EXPECT_PASS(R"(
Switch(TEST_SWITCH)
    Case 11 :
        Switch(TEST_SWITCH)
        CASE 11 : 1
        CASE ELSE : 2
        ENDSWITCH
    Case ELSE :
        Switch(TEST_SWITCH)
        CASE 11 : 3
        CASE ELSE : 4
        ENDSWITCH
ENDSWITCH
)");


    _EXPECT_PASS(R"(
    SWITCH(TEST_ARRAY(1))
    CASE 1 : 1
    CASE ELSE : 0
    ENDSWITCH
        )");


    _EXPECT_PASS(R"(
    SWITCH(TEST_EXT_NUM2.Test12)
    CASE 12 : 1
    CASE ELSE : 0
    ENDSWITCH
        )");


    _EXPECT_PASS(R"(
    SWITCH(TEST_SWITCH)
    CASE TEST_CASE : 1
    CASE ELSE : 0
    ENDSWITCH
        )");

    _EXPECT_PASS(R"(SWITCH(TEST_SWITCH)CASE TEST_CASE: 1 CASE ELSE: 0 ENDSWITCH)");

    _EXPECT_PASS(R"(
    SWITCH(TEST_INPUT_TEXT)
    CASE "Hello": "A"
    CASE "Goodbye" : "B"
    CASE ELSE : "C"
    ENDSWITCH
        )");


    _EXPECT_PASS(R"(SWITCH(TEST_INPUT_NUM)
CASE 0: 0
CASE 1 : 12
CASE 2 : 24
CASE 3 : 36
CASE 4 : 48
CASE 5 : 60
CASE 6 : 72
CASE 7 : 84
CASE 8 : 96
CASE 9 : 108
CASE 10 : 120
CASE 11 : 132
CASE 12 : 144
CASE ELSE : 156
ENDSWITCH
        )");



    _EXPECT_PASS(R"(
    SWITCH(TEST_ARRAY(A_PROJ_BAS))
    CASE 1: 1
    CASE 2 : 2
    CASE 3 : 3
    CASE ELSE : 0
    ENDSWITCH
        )");


}

void Test4()
{
    auto printMapping = [](CMappedIdentifier* mappedId) {
        if (mappedId) {
            std::cout
                << mappedId->getMapName() << "{"
                << mappedId->getText() << "->" << mappedId->getArgument(0)->getText()
                << "}\n";
        }
        };

    _EXPECT_PASS ("F (1->\"TEST\")"); // ok 

    _EXPECT_PASS ("ID(-1->\"TEST\")"); // ok

    _EXPECT_PASS ("ID(X->\"Y\")"); // ok

    _EXPECT_PASS ("ID ( X()->\"Y\" )"); // ok

}


void Test5()
{
    // expr_8 tests
    _EXPECT_PASS ("ID1(ARG1)"); // ok

    _EXPECT_PASS ("ID1(ARG1,2,1000)"); // ok

//    _EXPECT_PASS ("Arg1,x,y"); // error

    _EXPECT_PASS ("ID1.ID2"); // ok

    _EXPECT_PASS ("ID1().ID2"); // ok

    _EXPECT_PASS ("ID1(ARG1).ID2"); // ok

    _EXPECT_PASS ("ID1(ARG1,ARG2).ID2"); // ok

    _EXPECT_PASS ("X ( D1, D2 ) . Y "); // ok

    _EXPECT_PASS ("X ( D1, D2 ) . Y(t) "); // ok

    _EXPECT_PASS ("MLINK:OUTPUT(t) "); // ok

}

void XfTest1() {

    std::optional<CFormulaTreeBase*> res;

    _X_EXPECT_PASS(
        R"(
Public PS_MIN(0) As Number
)"
);


//    4:13 : error : Expected AS here :
//    PUBLIC PS_MIN(0) AS NUMBER
//                 ^
    res = XParse6(
        //_X_EXPECT_PASS(
    R"(
; POL_NUMBERPS variable from 60qtest C_DWEN
PRIVATE i AS NUMBER
PUBLIC PS_MIN(0) AS NUMBER
PUBLIC PS_MAX(0) AS NUMBER
PUBLIC PS_INTERP(0) AS NUMBER
PUBLIC PS_ABS(0) AS NUMBER
PUBLIC PS_BEM(0) AS NUMBER
PUBLIC PS_BLACK_SCH(0) AS NUMBER
PUBLIC PS_BUY_ASSET(0) AS NUMBER
PUBLIC PS_CALC_LOOP(0) AS NUMBER
PUBLIC PS_COM_YEND(0) AS NUMBER
PUBLIC PS_CUR_SM(0) AS NUMBER
PUBLIC PS_CUR_SY(0) AS NUMBER
PUBLIC PS_DIV(0) AS NUMBER
PUBLIC PS_DYN_PER(0) AS NUMBER
PUBLIC PS_DYN_RUN(0) AS NUMBER
PUBLIC PS_ERROR(0) AS NUMBER
PUBLIC PS_EXP(0) AS NUMBER
PUBLIC PS_FSTCALC(0) AS NUMBER
PUBLIC PS_FRACT(0) AS NUMBER
PUBLIC PS_FUT_ACY(0) AS NUMBER
PUBLIC PS_GRAFTER(0) AS NUMBER
PUBLIC PS_IGN_MP(0) AS NUMBER
PUBLIC PS_INC_NBACC(0) AS NUMBER
PUBLIC PS_FST_MLOOP(0) AS NUMBER
PUBLIC PS_LST_MLOOP(0) AS NUMBER
PUBLIC PS_INLPEND(0) AS NUMBER
PUBLIC PS_INLPSTART(0) AS NUMBER
PUBLIC PS_INB_ACC(0) AS NUMBER
PUBLIC PS_INT(0) AS NUMBER
PUBLIC PS_IRR(0) AS NUMBER
PUBLIC PS_ITER(0) AS NUMBER
PUBLIC PS_LSP_EB(0) AS NUMBER
PUBLIC PS_LSP_NBSAL(0) AS NUMBER
PUBLIC PS_LEV_NR(0) AS NUMBER
PUBLIC PS_LN(0) AS NUMBER
PUBLIC PS_LOG(0) AS NUMBER
PUBLIC PS_LOOPEND(0) AS NUMBER
PUBLIC PS_LOOPSTART(0) AS NUMBER
PUBLIC PS_MOD(0) AS NUMBER
PUBLIC PS_MP_NO(0) AS NUMBER
PUBLIC PS_MONINT(0) AS NUMBER
PUBLIC PS_MT_MAXAGE(0) AS NUMBER
PUBLIC PS_MT_MINAGE(0) AS NUMBER
PUBLIC PS_MT_RATE(0) AS NUMBER
PUBLIC PS_MT_SELPER(0) AS NUMBER
PUBLIC PS_MULT(0) AS NUMBER
PUBLIC PS_NB_ACC(0) AS NUMBER
PUBLIC PS_NB_METH(0) AS NUMBER
PUBLIC PS_NO_CALC(0) AS NUMBER
PUBLIC PS_PAST_ACCY(0) AS NUMBER
PUBLIC PS_PROD(0) AS NUMBER
PUBLIC PS_RD_AIDS_T(0) AS NUMBER
PUBLIC PS_RD_GEN_T(0) AS NUMBER
PUBLIC PS_RD_GLOBAL(0) AS NUMBER
PUBLIC PS_RD_MT_T(0) AS NUMBER
PUBLIC PS_RD_PARAM(0) AS NUMBER
PUBLIC PS_RD_PRDYNL(0) AS NUMBER
PUBLIC PS_RD_RESLTS(0) AS NUMBER
PUBLIC PS_RD_YMT_T(0) AS NUMBER
PUBLIC PS_RD_Y_X_T(0) AS NUMBER
PUBLIC PS_REPT_COUNT(0) AS NUMBER
PUBLIC PS_REPT_LEVEL(0) AS NUMBER
PUBLIC PS_ROUND(0) AS NUMBER
PUBLIC PS_ROUND_D(0) AS NUMBER
PUBLIC PS_ROUND_N(0) AS NUMBER
PUBLIC PS_ROUND_U(0) AS NUMBER
PUBLIC PS_RUN_IDENT(0) AS NUMBER
PUBLIC PS_RUN_NR(0) AS NUMBER
PUBLIC PS_SELL_ASS(0) AS NUMBER
PUBLIC PS_SIM(0) AS NUMBER
PUBLIC PS_SPCODE(0) AS NUMBER
PUBLIC PS_START_M(0) AS NUMBER
PUBLIC PS_START_Y(0) AS NUMBER
PUBLIC PS_SUM(0) AS NUMBER
PUBLIC PS_TERM(0) AS NUMBER
PUBLIC PS_VALN_D(0) AS NUMBER
PUBLIC PS_VALN_M(0) AS NUMBER
PUBLIC PS_VALN_Y(0) AS NUMBER
PUBLIC PS_WARNING(0) AS NUMBER
PUBLIC PS_YDMT_XAGE(0) AS NUMBER
PUBLIC PS_YDMT_XY(0) AS NUMBER
PUBLIC PS_YDMT_IAGE(0) AS NUMBER
PUBLIC PS_YDMT_IY(0) AS NUMBER
PUBLIC PS_YDMT_RATE(0) AS NUMBER


FOR i:=0 TO PROJ_TERM_Y * 12
;	VAR_NAME(i):=SEED_POISSON(0.1,2)
;	VAR_NAME(i):=RAND_POISSON()
  VAR_NAME(i):= 1
	PS_MIN(i) := MIN(VAR_NAME(i), 5)
	PS_MAX(i) := MAX(VAR_NAME(i), 5)
	PS_IRR(i) := IRR(PROFIT)
	;PS_PROD(i) := PROD(1, 2, PROFIT)
	;PS_SUM(i) := SUM(1, 2, PROFIT)
	PS_ABS(i) := ABS(ANNUAL_PREM)
	PS_BEM(i) := BEM(profit(i))
	PS_BLACK_SCH(i) :=BLACK_SCH(354.85,500,3)
	PS_CALC_LOOP(i) :=CALC_LOOP
	PS_COM_YEND(i) :=COM_YEAR_END
	PS_CUR_SM(i) := CURRENT_START_MONTH
	PS_CUR_SY(i) := CURRENT_START_YEAR
	PS_DIV(i) := DIV(ANNUAL_PREM, POL_TERM_Y)
	PS_DYN_PER(i) :=DYNAMIC_PERIOD(10)
	PS_DYN_RUN(i) :=DYNAMIC_RUN
	;PS_ERROR(i) := ERROR("THIS IS REALLY GOING WRONG")
	PS_EXP(i) := EXP(AGE_AT_ENTRY)
	PS_FRACT(i) :=FRACT(PROFIT(i))
	PS_FSTCALC(i) :=FIRST_CALC
	PS_FUT_ACY(i) :=FUT_ACCUM_Y
	PS_FST_MLOOP(i) := IN_FIRST_MAIN_LOOP
	PS_LST_MLOOP(i) := IN_LAST_MAIN_LOOP
	;PS_IGN_MP(i) :=IGNORE_MODEL_POINT
	PS_INC_NBACC(i) := INCLUDING_NEW_BUS_IN_ACCUMS
	PS_INLPEND(i) := IN_LOOP_AT_END
	PS_INLPSTART(i) := IN_LOOP_AT_START
	PS_INT(i) := INT(ANNUAL_PREM)
	;PS_INTERP(i) :=INTERP(PROFIT(i),12)
	PS_INTERP(i) :=0
	PS_ITER(i) := ITERATION
	PS_LSP_EB(i) := LAST_SPCODE_FOR_EXISTING_BUS
	PS_LEV_NR(i) := LEVEL_NUMBER
	PS_LN(i) := LN(PREM_FREQ)
	PS_LOG(i) := LOG(PREM_FREQ)
	PS_LOOPEND(i) := LOOP_AT_END
	PS_LOOPSTART(i) := LOOP_AT_START
	PS_LSP_EB(i) := LAST_SPCODE_FOR_EXISTING_BUS
	PS_LSP_NBSAL(i) :=LAST_SPCODE_FOR_NB_BASED_ON_SALES
	PS_MOD(i) := MOD(ANNUAL_PREM, AGE_AT_ENTRY)
	PS_MONINT(i) :=MONINT(0.1)
	PS_MP_NO(i) := MOD_POINT_NO
	;IF MULT(i,12) THEN
		;PS_MULT(i):=10 
	;ELSE
		;PS_MULT(i):=-10
	;ENDIF
	PS_NB_ACC(i) :=NEW_BUS_IN_ACCUMS
	PS_NB_METH(i) :=NEW_BUSINESS_METHOD
	;IF i<13 THEN
	;  PS_NO_CALC(i):=PROFIT(i)
	;ELSE
	;  PS_NO_CALC(i):=NO_CALC	
	;ENDIF	
	PS_PAST_ACCY(i) :=PAST_ACCUM_Y
	;PS_RD_AIDS_T(i) :=READ_AIDS_TABLE("AIDST",AGE_AT_ENTRY,2000,0)
	PS_RD_GEN_T(i) :=(READ_GENERIC_TABLE("COMM_VAR","N","C_DWEN","RC_RATE_PC") + _
	READ_GENERIC_TABLE("COMM_VAR","N","PROD_NAME","RC_RATE_PC"))/2
	PS_RD_GLOBAL(i) := READ_GLOBAL("OTAX_PH_PC")
	;PS_RD_MT_T(i) :=READ_MORT_TABLE("ERET_M",AGE_AT_ENTRY,"S",0)
	PS_RD_PARAM(i) := READ_PARAMETER("IE_FIXED")
	;PS_RD_PRDYNL(i) := READ_PREVIOUS_DYN_LOOP ("MATH_RES_IF",-1)
       ;PS_RD_RESLTS(i) := READ_RESULTS("PROD_RES", "MATH_RES_IF", "Z", "Y", -1)
	PS_RD_Y_X_T(i) := 0
	;PS_RD_Y_X_T(i) :=READ_YEAR_INDEX_TABLE("YEAR_IN1",START_YEAR)
	PS_REPT_COUNT(i) :=REPEAT_COUNT(10)
	;IF PS_INC_NBACC(i)=0 THEN
	;  PS_REPT_LEVEL(i) :=REPEAT_LEVEL(10,"Y")
	;ELSE
	;  PS_REPT_LEVEL(i) :=0
	;ENDIF			
	PS_REPT_LEVEL(i) :=0
	PS_ROUND(i) := ROUND(ANNUAL_PREM)
	PS_ROUND_D(i) := ROUND_DOWN(ANNUAL_PREM, 1)
	PS_ROUND_N(i) := ROUND_NEAR(ANNUAL_PREM, 1)
	PS_ROUND_U(i) := ROUND_UP(ANNUAL_PREM, 1)
	PS_RUN_IDENT(i) := RUN_IDENT
	PS_RUN_NR(i) := RUN_NUMBER
	PS_SIM(i) :=SIMULATION
	PS_SPCODE(i) := SPCODE
	PS_START_M(i) := START_MONTH
	PS_START_Y(i) := START_YEAR
	;PS_TERM(i) :=TERMINATE(LEVEL_NUMBER)
	PS_TERM(i) :=0
	PS_VALN_D(i) := VALN_DAY
	PS_VALN_M(i) := VALN_MONTH
	PS_VALN_Y(i) := VALN_YEAR
	;PS_WARNING(i) := WARNING("BE CAREFUL SOMETHING IS GOING WRONG")

NEXT
)"
    );


    _X_EXPECT_PASS(
R"(
; Declare the public variables
PUBLIC ZILL_RES(0) AS NUMBER
PUBLIC ZILL_RES_AT_0(0) AS NUMBER
; Declare the private variables
PRIVATE EXT_PERIOD AS NUMBER
PRIVATE START_MNTH AS NUMBER
PRIVATE END_MNTH AS NUMBER

; Calculate first and last months of calculation within the extended formula
START_MNTH := MAX(CALC_FIRST_T - 12,0)
END_MNTH := MAX(CALC_LAST_T + 24,0)

; Calculate the zillmer reserve for each month within the period of calculation
FOR EXT_PERIOD := START_MNTH TO END_MNTH 
  IF INIT_POLSTAT = 2 OR INIT_POLSTAT = 4 OR INIT_POLSTAT = 3 THEN
    ZILL_RES(EXT_PERIOD):= SUM_ASSURED * VAL_FAC.VAL_SA_FAC(EXT_PERIOD)_
    -  NET_PREMIUM(CALC_FIRST_T) * VAL_FAC.VAL_NET_PRM1(EXT_PERIOD)
   ELSEIF INIT_POLSTAT = 1 AND POL_TERM_Y = PREM_PAYBL_Y THEN
    ZILL_RES(EXT_PERIOD):= SUM_ASSURED *   VAL_FAC.VAL_SA_FAC(EXT_PERIOD)_
    -  NET_PREMIUM(CALC_FIRST_T) * VAL_FAC.VAL_NET_PRM1(EXT_PERIOD)
  ELSE 
    ZILL_RES(EXT_PERIOD):= SUM_ASSURED *   VAL_FAC.VAL_SA_FAC(EXT_PERIOD)_
    -  NET_PREMIUM(CALC_FIRST_T) * VAL_FAC.VAL_NET_PRM1(EXT_PERIOD)_
    + GAMMA_2 * SUM_ASSURED * (VAL_FAC.ADUE_POLVAL1(EXT_PERIOD)_
    - ((VALN_BASIS.N(CF_TYPE,AGE_AT_ENTRY)_
    - VALN_BASIS.N(CF_TYPE,AGE_AT_ENTRY+POL_TERM_Y))_
    /(VALN_BASIS.N(CF_TYPE,AGE_AT_ENTRY)_
    - VALN_BASIS.N(CF_TYPE,AGE_AT_ENTRY+PREM_PAYBL_Y)))_
    * VAL_FAC.VAL_NET_PRM1(EXT_PERIOD))
  ENDIF
NEXT
IF INIT_POLSTAT = 2 THEN
 ZILL_RES_AT_0(CALC_FIRST_T) := (SUM_ASSURED * _
  ( VALN_BASIS.M_BAR(CF_TYPE,AGE_AT_ENTRY)_
  - VALN_BASIS.M_BAR(CF_TYPE,AGE_AT_ENTRY + POL_TERM_Y))_
  - NET_PREMIUM(CALC_FIRST_T) * (VALN_BASIS.N(CF_TYPE,AGE_AT_ENTRY)_
  - VALN_BASIS.N(CF_TYPE,AGE_AT_ENTRY + PREM_PAYBL_Y)))_
  / VALN_BASIS.D(CF_TYPE,AGE_AT_ENTRY)  
ENDIF


)"
    );

    // FOR-LOOP

    _X_EXPECT_PASS("for i := 1 to 10\nx:=i\nnext");

    _X_EXPECT_PASS ("\n\n\n for i := 1 to 10  \n a := i \nx:=x+i \n\n next\n\n"); // ok

    _X_EXPECT_PASS ("for i := 1 to 10 \n  X:=i\n\n NEXT ");

    _X_EXPECT_PASS ("for i := 1 to 10\na := i\nnext");

    _X_EXPECT_PASS ("for i := 1 to 10^j step 2 \na := i\nnext\n"); // ok

    _X_EXPECT_PASS ("for i := 1 to (10^j) step 2 \na := i\nnext\n"); // ok

    _X_EXPECT_PASS ("for i := 1 to (10^j)  \na := i\nnext\n"); // ok

    _X_EXPECT_PASS ("for i := 1 to (10^j)  \na := i\nnext"); // ok

    _X_EXPECT_PASS ("\n\n\n for i := 1 to 10  \n a := i \nx:=x+i \n\n next\n\n"); // ok

    _X_EXPECT_FAIL ("\n\n\n for i := 1 to 10  \n a := i x:=x+i \n\n next\n\n"); // fail

    _X_EXPECT_FAIL ("for i := (1) to (n+1) a := i\nnext"); // fail

    _X_EXPECT_FAIL ("for i := (1) to (n+1)\n a := i next"); // fail

    _X_EXPECT_PASS ("for i:=(1)to(n+1)\na:=i\nnext"); // ok

    _X_EXPECT_FAIL ("for i:=1to10\na:=i\nnext"); // fail

    _X_EXPECT_PASS ("\n\n\n\tfor i := 1 to 10 step 1\n\n\t\ta := i\n\t\tx:=x+i\n\t\tz:=i\n\n\tnext\n\n"); // ok
  
}



void XfTest2() {

    // FOR-EACH
    _X_EXPECT_PASS(
R"(For Each C
    My_Array(C) := 1
Next)"
);

/*
* 
* For assignment statements we get nested CCodeBlocks here as we may get chained statements X:=Y:=Z:=Expr
* 
    -m_Children{ size = 2 }	std::vector<CFormulaTreeBase*, std::allocator<CFormulaTreeBase*>>
        [capacity]	2	unsigned __int64
        + [allocator]	allocator	std::_Compressed_pair<std::allocator<CFormulaTreeBase*>, std::_Vector_val<std::_Simple_types<CFormulaTreeBase*>>, 1>
        -[0]	0x000002bf0f960230 {...}	CFormulaTreeBase* { CCodeBlock }
        + [CCodeBlock] {...}	CCodeBlock
        + __vfptr	0x00007ff6967201b0 {Parser_6.exe!void(*CCodeBlock::`vftable'[2])()} {
        0x00007ff695b0f853 {Parser_6.exe!CCodeBlock::`vector deleting destructor'(unsigned int)}}	void * *
            m_lineNo	0	int
            + m_ExpressionText	"inner statement list"	std::string
            - m_Children{ size = 1 }	std::vector<CFormulaTreeBase*, std::allocator<CFormulaTreeBase*>>
            [capacity]	1	unsigned __int64
            + [allocator]	allocator	std::_Compressed_pair<std::allocator<CFormulaTreeBase*>, std::_Vector_val<std::_Simple_types<CFormulaTreeBase*>>, 1>
            -[0]	0x000002bf0f967c00 {...}	CFormulaTreeBase* { CCodeBlock }
            + [CCodeBlock] {...}	CCodeBlock
            + __vfptr	0x00007ff6967201b0 {Parser_6.exe!void(*CCodeBlock::`vftable'[2])()} {
            0x00007ff695b0f853 {Parser_6.exe!CCodeBlock::`vector deleting destructor'(unsigned int)}}	void * *
                m_lineNo	0	int
                + m_ExpressionText	"list of assignment statements"	std::string
                + m_Children{ size = 1 }	std::vector<CFormulaTreeBase*, std::allocator<CFormulaTreeBase*>>
*/


    _X_EXPECT_FAIL (
R"(For Each C
 My_Array(C) := 1 Next)"
);


    _X_EXPECT_FAIL (
R"(For Each C My_Array(C) := 1
Next)"
);

    _X_EXPECT_PASS ( // same formula but with newlines inserted
 R"(


For Each C
 


   My_Array(C) := 1



Next

)"
);



    _X_EXPECT_PASS(
R"(For Each C
    My_Array(C) := 1
    Var := Var+1
Next)"
);


_X_EXPECT_PASS(
R"(For Each C
    My_Array(C) := 1
    My_Array(C) := 100
    for i:=0 to 10
        x := x+i
    next
Next)"
    );

_X_EXPECT_PASS (
R"(For Each C
    My_Array(C) := 1
Next)"
); // ok



_X_EXPECT_PASS (
R"(For Each C
    My_Array(C) := 1
    If C = eRGB.GREEN Then
      QUITLOOP
    EndIf
Next)"
    ); // ok

_X_EXPECT_PASS (
R"(
For Each C
    My_Array(C) := 1
    If C = eRGB.GREEN Then
      QUITLOOP
    EndIf
Next
)"
); // ok

}


void XfTest3() {


_X_EXPECT_PASS (
R"(DO WHILE X>Y
    Z := Z + X
    X := X - 1


LOOP)"
);

_X_EXPECT_PASS (
R"(DO WHILE X>Y
    X := X - 1
LOOP)"
);

_X_EXPECT_PASS (
R"(DO WHILE X>Y
    X := X - 1
LOOP
)"
);

_X_EXPECT_PASS (
R"(DO WHILE X>Y
    X := X - 1
LOOP

)"
);

_X_EXPECT_PASS (
R"(DO WHILE X>Y
    Z := Z + X
    X := X - 1
LOOP)"
);

_X_EXPECT_PASS (
R"(

DO WHILE X>Y



    Z := Z + X
    X := X - 1



LOOP

)"
);

_X_EXPECT_FAIL (
R"(DO WHILE X>Y  Z := Z + X
    X := X - 1
LOOP)");


}

void XfTest4() {

    CFormulaTreeBase* res;

    res = XParse6(
R"(IF X>1 THEN
    X := X - 1
ELSEIF X=1 THEN
    X := 100
ELSE
    X := X * 2
ENDIF)"
);

    _X_EXPECT_PASS(
R"(IF A>1 THEN
    X := 1
ELSEIF A=1 THEN
       X := 10
    ELSEIF A=0 THEN
        X := 20
    ELSE
        X := 30
  ENDIF
)"
);

    _X_EXPECT_PASS(
R"(IF A>1 THEN
    X := 1
ELSEIF A=1 THEN
       X := 10
    ELSEIF A=0 THEN
        X := 20
  ENDIF
)"
);

    _X_EXPECT_PASS(
R"(IF X>0 THEN
    X := X - 1
ENDIF)"
);

    _X_EXPECT_PASS(
R"(IF X>0 THEN
    X := X - 1
ELSE
    X := X * 2
ENDIF)"
);

}


void XfTest5() {

    CFormulaTreeBase* res;

    res = XParse6(
R"(PRINT(123)
)"
);

    _X_EXPECT_PASS(
R"(
PRINT(123))"
);

    _X_EXPECT_PASS(
R"(
PRINT("Text")
)"
);


    _X_EXPECT_PASS(
R"(
RETURN 
)"
);

    _X_EXPECT_PASS(
R"(
RETURN 123
)"
);

    _X_EXPECT_PASS(
R"(
RETURN (X*Y+Z/123.45)
)"
);

    _X_EXPECT_PASS(
R"(
QuitLoop
)"
);

    _X_EXPECT_PASS(
R"(
QuitFormula
)"
);

    _X_EXPECT_PASS(
R"(SWITCH (A)
CASE 1: 
    X:=100
    Y:=1
    QUITFORMULA
ENDSWITCH
)"
);
    // Expected result:
    // Children of CSwitchStatement:
    // [0]	{m_LHSOfExtended = false m_LHSOfModuleOutput = false }	CFormulaTreeBase* { CIdentifier }
    // [1]	{m_caseValue = 0x00000295700d7a00 {m_type = 0 } m_statement = 0x00000295700d7950 {...} }	CFormulaTreeBase* { CCaseStatement }
    //        [0]	0x00000295700d7a00 {m_type = 0 }	CFormulaTreeBase* { CLiteral }
    //        [1]	0x00000295700d7950 {...}	CFormulaTreeBase* { CCodeBlock }

    // And for CSwitchBase<CStatement, CCaseStatement, CCaseStmtList>	{m_switchExpr = 0x00000295700d4f20 {m_LHSOfExtended = false m_LHSOfModuleOutput = false } m_cases = { size = 1 } ...}	CSwitchBase<CStatement, CCaseStatement, CCaseStmtList>
    //    CStatement{ ... }	CStatement
    //    m_switchExpr	0x00000295700d4f20 {m_LHSOfExtended = false m_LHSOfModuleOutput = false }	CFormulaTreeBase* { CIdentifier }
    //    m_cases{ size = 1 }	std::list<CFormulaTreeBase*, std::allocator<CFormulaTreeBase*>>
    //    m_reachableCases{ size = 1 }	std::list<CFormulaTreeBase*, std::allocator<CFormulaTreeBase*>>
    //    m_default	0x0000000000000000 < NULL > CFormulaTreeBase *
    //    m_isDefaultReachable	true	bool



    _X_EXPECT_PASS(
R"(SWITCH (SEX)
CASE "MALE": PRINT("It is a boy!")
CASE "FEMALE": PRINT("It is a girl!")
CASE ELSE: PRINT("Invalid value (case else) ")
ENDSWITCH
)"
);
    // Children of CSwitchStatement res that we expect to get here:
    // switch variable SEX  [0]		CFormulaTreeBase* { CIdentifier }
    // CASE ELSE block      [1]		CFormulaTreeBase* { CCodeBlock }
    // CASE "MALE" block    [2]	{m_caseValue = ... {m_type = 1 } m_statement = ... {...} }	CFormulaTreeBase* {CCaseStatement}
    // CASE "FEMALE" block  [3]	{m_caseValue = ... {m_type = 1 } m_statement = ... {...} }	CFormulaTreeBase* {CCaseStatement}



    _X_EXPECT_PASS(
        R"(SWITCH (N)
CASE 1:
    PRINT("---1---")
    SWITCH (M)
    CASE 1:
        X:=100
        FOR I:=1 TO 5
            X:=X+I
        NEXT 
    CASE 2: 
        X:=1000
    ENDSWITCH

CASE 2: 
    PRINT("---2---")
    SWITCH (M)
    CASE 1:
        X:=200
        FOR I:=1 TO 5
            X:=X*I
        NEXT 
    CASE 2: 
        X:=2000
    ENDSWITCH

CASE ELSE: PRINT("Error")

ENDSWITCH
)"
);


    _X_EXPECT_PASS(
//res = XParse6(
    R"(

SWITCH (M)
CASE 1:
    X:=100
    FOR I:=1 TO 5
        X:=X+I
    NEXT 
CASE 2: 
    X:=1000
ENDSWITCH

PRINT("---2---")
SWITCH (M)
CASE 1:
    X:=200
    FOR I:=1 TO 5
        X:=X*I
    NEXT 
CASE 2: 
    X:=2000
ENDSWITCH

)"
);



    _X_EXPECT_FAIL(
        R"(SWITCH (N)
CASE 1:
    PRINT("---1---")
    SWITCH (M)
    CASE 1:
        X:=100
        FOR I:=1 TO 5
            X:=X+I
        NEXT 
    CASE 2: 
        X:=1000
    ENDSWITCH

CASE 2: 
    PRINT("---2---")
    SWITCH (M)
    CASE 1:
        X:=200
        FOR I:=1 TO 5
            X:=X*I
        NEXT 
    CASE 2: 
        X:=2000

CASE ELSE: PRINT("Error")

ENDSWITCH
)"
);

}


void XfTest6() {
    CFormulaTreeBase* res;

    res = XParse6(
        R"(
private X, Y as number
X := DUR_M + T ; end-of-line comment!
Y := _
X + 1
)"
);

    res = XParse6(
        R"(
private X(ENUM_NAME) as number
)"
);

    res = XParse6(
R"(
private persistent X(0) as number
)"
);

    res = XParse6(
        R"(
private dynamic_persistent X, Y, Z as text
)"
);


}

// Public PROD_LINK As Text CONSTRAINT {"LIAB_RES01", "LIAB_RES02", "LIAB_RES03", "LIAB_RES04"}


void XfTest7() {
    CFormulaTreeBase* res;

//    _X_EXPECT_PASS(
    res = XParse6(
    R"(OPTION FIRST_MODEL_POINT_ONLY
)"
    );

    _X_EXPECT_PASS(
    R"(#PEF(33))"
);

    _X_EXPECT_PASS(
        R"(

#PEF(33)

)"
    );

    _X_EXPECT_PASS(
        R"(
;begin
# PEF ( 33 ) ; comment
; end
)"
    );

    _X_EXPECT_PASS(
        //res = XParse6(
        R"(
public vc1 as text variable_constraint {A}
;public c1 as number constraint {1, 2, 3} ; ok
;Private VAR1 as text Variable_Constraint ( ID1, ID2(DIM, 1), ID3 )
;Private VAR2 as text Variable_Constraint {ARRAY_VAR(DIM1,DIM2)}
;Private VAR3 as text Variable_Constraint { ID, ARRAY_VAR(DIM1,DIM2), ARRAY_VAR2(1,DIM2)}

)"
);

    _X_EXPECT_PASS(
        R"(
Public N As Integer
Public ENUM_VAR As eRGB
Public S As Text
Public Var1, Var2, Arr1(10,5), Arr2(0,0,0) As Number
Private X1, X2(0), X3(0,0) As Real
Public COLOUR(eRGB) As Text
)"
);

    _X_EXPECT_PASS(
        R"(
Public PROD_LINK As Text CONSTRAINT {"LIAB_RES01", "LIAB_RES02", "LIAB_RES03", "LIAB_RES04"}

Private TEXT_VAR1 as text Contraint {"ARRAY_VAR[1,1]", "ARRAY_VAR[1,2]", "ARRAY_VAR[1,3]", "ARRAY_VAR[2,1]", "ARRAY_VAR[2,2]", "ARRAY_VAR[2,3]" }
)"
);

    res = XParse6(
        R"(
Private TEXT_VAR2 as text Variable_Constraint {ARRAY_VAR(DIM1,DIM2)}

private consVar as text Variable_Constraint {Create_Input_t, Create_Input_t_Array(Dim)} 

)"
);


}

