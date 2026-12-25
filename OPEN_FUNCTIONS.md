# Open functions: Mario Party 6 (US)

Generated from the objdiff report of a build of this repository. Regenerate rather than edit
by hand.

**Columns.** *match*: objdiff's score for the function as it builds now (100% is identical).
*bytes*: size of the original function. Functions at 0% either have no C yet or have C whose
shape differs from the original (functions merged or split, wrong inlining).

**Summary:** 15,771 functions short of 100%: 90 at 95% or better, 169 at 80-95%, 75 below 80%, 15,437 at 0%; in 463 units.

## Started, not matching yet

Best first: near the top, the remaining difference is usually register allocation, instruction
order or one wrong type.

| match | function | unit | bytes |
|--:|---|---|--:|
| 99.86% | `fn_1_1E86C` | `mdminidll/REL/mdminidll/mdmini` | 2,880 |
| 99.85% | `fn_1_C398` | `w05Dll/REL/w05Dll/w05` | 2,672 |
| 99.78% | `mbev_CapDebugWarp` | `main/board/capevent` | 1,844 |
| 99.77% | `fn_1_1330C` | `w01Dll/REL/w01Dll/w01` | 1,756 |
| 99.74% | `MdPResultGlitterUpdate` | `mdpresultdll/REL/mdpresultdll/mdpresult` | 1,540 |
| 99.67% | `fn_1_5900` | `w05Dll/REL/w05Dll/w05` | 7,292 |
| 99.65% | `fn_1_B20C` | `m606Dll/REL/m606Dll/m606` | 11,440 |
| 99.63% | `fn_1_7754` | `micquizmyokodll/REL/micquizmyokodll/myoko` | 2,136 |
| 99.57% | `fn_1_E234` | `w01Dll/REL/w01Dll/w01` | 2,764 |
| 99.52% | `MgCallBattleExec` | `main/board/mgcall` | 3,312 |
| 99.51% | `fn_1_AB00` | `mgmfreedll/REL/mgmfreedll/mgmfree` | 1,632 |
| 99.49% | `fn_1_336C` | `m629Dll/REL/m629Dll/m629` | 2,336 |
| 99.45% | `fn_1_E4A0` | `w05Dll/REL/w05Dll/w05` | 4,388 |
| 99.39% | `__ct__Q24m62310CCameraObjFv` | `m623DLL/REL/m623DLL/camera_obj` | 1,308 |
| 99.35% | `_BodyMeshCol` | `main/game/colman` | 5,520 |
| 99.33% | `procFall__Q24m6778CEvTaraiFv` | `m677DLL/REL/m677DLL/ev_tarai` | 596 |
| 99.31% | `fn_1_2718` | `w03Dll/REL/w03Dll/w03` | 12,776 |
| 99.30% | `procPress__Q24m6778CEvTaraiFv` | `m677DLL/REL/m677DLL/ev_tarai` | 568 |
| 99.29% | `fn_1_8C9C` | `w02Dll/REL/w02Dll/w02` | 6,168 |
| 99.26% | `fn_1_6A14` | `m631Dll/REL/m631Dll/player` | 536 |
| 99.25% | `mbev_CapKillerMove` | `main/board/capmove` | 6,368 |
| 99.17% | `DiceNumObjBendOMExec` | `main/board/dice` | 968 |
| 98.97% | `fn_1_12D20` | `w05Dll/REL/w05Dll/w05` | 3,868 |
| 98.87% | `on_update__Q24m6394CFanFv` | `m639DLL/REL/m639DLL/fan` | 1,056 |
| 98.84% | `PlayerTurn` | `main/board/player` | 1,380 |
| 98.73% | `fn_1_3380` | `w06Dll/REL/w06Dll/w06` | 5,676 |
| 98.61% | `_BodyMeshCylCol` | `main/game/colman` | 4,608 |
| 98.59% | `MgRouletteExec` | `main/board/mgcall` | 3,412 |
| 98.54% | `MdPartyHostWalkIn` | `mdpartydll/REL/mdpartydll/mdparty` | 824 |
| 98.53% | `fn_1_78C` | `m678Dll/REL/m678Dll/m678` | 5,180 |
| 98.49% | `fn_1_3618` | `w04Dll/REL/w04Dll/w04` | 3,444 |
| 98.49% | `fn_1_5F58` | `mgmbingodll/REL/mgmbingodll/card` | 4,236 |
| 98.48% | `fn_1_F4` | `w03Dll/REL/w03Dll/w03` | 5,788 |
| 98.45% | `update__Q24m6104CComFv` | `m610DLL/REL/m610DLL/com` | 1,032 |
| 98.41% | `fn_1_83EC` | `m647dll/REL/m647dll/stage` | 248 |
| 98.33% | `MdPartyMainSeq` | `mdpartydll/REL/mdpartydll/mdparty` | 2,396 |
| 98.21% | `MasuDraw` | `main/board/masu` | 2,900 |
| 98.05% | `__add_back__Q23std31deque<Uc,Q23std13allocator<Uc>>FUlRQ210Metrowerks34cdeque<PUc,Q23std14allocator<PUc>>RUlUl` | `m639DLL/REL/m639DLL/player` | 1,640 |
| 98.01% | `MdPartyComSelMain` | `mdpartydll/REL/mdpartydll/mdparty` | 3,816 |
| 97.93% | `MdSelModeSelect` | `mdseldll/REL/mdseldll/mdsel` | 10,056 |
| 97.84% | `procStun__Q24m6287CPlayerFv` | `m628DLL/REL/m628DLL/act_player` | 1,112 |
| 97.84% | `DiceRun` | `main/board/player` | 1,852 |
| 97.81% | `fn_1_3C24` | `m640dll/REL/m640dll/object` | 4,204 |
| 97.71% | `DiceObjEffCreate` | `main/board/dice` | 872 |
| 97.69% | `sort<P7CTriHit,PFRC7CTriHitRC7CTriHit_b>__3stdFP7CTriHitP7CTriHitPFRC7CTriHitRC7CTriHit_b` | `m605DLL/REL/m605DLL/tri_colli` | 1,560 |
| 97.69% | `sort<P7CTriHit,PFRC7CTriHitRC7CTriHit_b>__3stdFP7CTriHitP7CTriHitPFRC7CTriHitRC7CTriHit_b` | `m610DLL/REL/m610DLL/tri_colli` | 1,560 |
| 97.69% | `sort<P7CTriHit,PFRC7CTriHitRC7CTriHit_b>__3stdFP7CTriHitP7CTriHitPFRC7CTriHitRC7CTriHit_b` | `m623DLL/REL/m623DLL/tri_colli` | 1,560 |
| 97.67% | `fn_1_16CCC` | `m699Dll/REL/m699Dll/draw` | 172 |
| 97.63% | `CapSelect` | `main/board/capselect` | 4,720 |
| 97.61% | `WipeImageDraw` | `main/board/wipe` | 1,676 |
| 97.55% | `fn_1_88FC` | `m649Dll/REL/m649Dll/object` | 816 |
| 97.48% | `MdPartyTeamConfirm` | `mdpartydll/REL/mdpartydll/mdparty` | 3,016 |
| 97.37% | `fn_1_5898` | `m667dll/REL/m667dll/m667` | 608 |
| 97.24% | `fn_1_24D4` | `m644dll/REL/m644dll/player` | 1,016 |
| 97.22% | `fn_1_47AC` | `mdbankdll/REL/mdbankdll/mdbank` | 288 |
| 97.20% | `follow__Q24m6104CComFf` | `m610DLL/REL/m610DLL/com` | 572 |
| 97.06% | `ev_CapKoopaStart` | `main/board/capspecial` | 3,532 |
| 96.99% | `fn_1_1E1AC` | `mdminidll/REL/mdminidll/mdmini` | 1,728 |
| 96.82% | `MdPartyCharSelect` | `mdpartydll/REL/mdpartydll/mdparty` | 3,148 |
| 96.78% | `fn_1_11208` | `mdpresultdll/REL/mdpresultdll/mdpresult` | 5,972 |
| 96.73% | `fn_1_20624` | `mdsingdll/REL/mdsingdll/mdsing` | 4,892 |
| 96.72% | `mbPos2Dto3D` | `main/board/math` | 244 |
| 96.59% | `assign__Q23std41__vector_scalar<Sc,Q23std13allocator<Sc>>FUlRCSc` | `m677DLL/REL/m677DLL/spot` | 352 |
| 96.57% | `ev_CapKettouStart` | `main/board/capspecial` | 6,532 |
| 96.52% | `PlayerMoveOMExec` | `main/board/player` | 916 |
| 96.51% | `fn_1_A074` | `m602Dll/REL/m602Dll/score` | 1,492 |
| 96.43% | `fn_1_B75C` | `mgmfreedll/REL/mgmfreedll/mgmfree` | 4,372 |
| 96.43% | `push_back__Q23std45__deque_imp<PC3Vec,Q23std17allocator<PC3Vec>>FRCPC3Vec` | `m610DLL/REL/m610DLL/com` | 448 |
| 96.41% | `MdPartyPlayerNumSelExec` | `mdpartydll/REL/mdpartydll/mdparty` | 4,012 |
| 96.39% | `mbSingleCall` | `main/board/single` | 2,440 |
| 96.38% | `SNpcDiceValueGet` | `main/board/snpc` | 2,432 |
| 96.23% | `move__Q24m6117CPlayerFP3Vec` | `m611DLL/REL/m611DLL/player` | 956 |
| 96.23% | `assign__Q23std42__vector_pod<3Vec,Q23std15allocator<3Vec>>FUlRC3Vec` | `m677DLL/REL/m677DLL/spark_rain` | 848 |
| 96.10% | `ev_DiceZoromeCoin` | `main/board/dice` | 820 |
| 96.04% | `StarChangeExec` | `main/board/snpc` | 404 |
| 95.88% | `Last5RouletteCreate` | `main/board/last5` | 680 |
| 95.87% | `fn_1_B570` | `w02Dll/REL/w02Dll/w02` | 7,840 |
| 95.85% | `ev_DiceZorome` | `main/board/dice` | 868 |
| 95.62% | `MdPartyPlayerNumSelect` | `mdpartydll/REL/mdpartydll/mdparty` | 3,652 |
| 95.54% | `ev_SingleMgEnd` | `main/board/single` | 1,792 |
| 95.52% | `MdPartyBoardConfirm` | `mdpartydll/REL/mdpartydll/mdparty` | 4,644 |
| 95.44% | `MdPartyHandicapConfirm` | `mdpartydll/REL/mdpartydll/mdparty` | 4,388 |
| 95.44% | `MdPartyTeamHandicapConfirm` | `mdpartydll/REL/mdpartydll/mdparty` | 4,388 |
| 95.41% | `CapCheckComPath` | `main/board/capsule` | 784 |
| 95.38% | `__ct__Q24m6775CSpotFPC3Vecff` | `m677DLL/REL/m677DLL/spot` | 952 |
| 95.32% | `ObjectCullUpdate` | `main/board/math` | 1,796 |
| 95.31% | `__add_back__Q23std45__deque_imp<PC3Vec,Q23std17allocator<PC3Vec>>FUlUl` | `m610DLL/REL/m610DLL/com` | 1,704 |
| 95.24% | `mbMusBoardFadeOut` | `main/board/audio` | 1,008 |
| 95.06% | `procIntro__Q24m6117CPlayerFv` | `m611DLL/REL/m611DLL/player` | 972 |
| 95.06% | `fn_1_3107C` | `mdmicdll/REL/mdmicdll/mdmic` | 1,780 |
| 94.97% | `MdPartyAllKill` | `mdpartydll/REL/mdpartydll/mdparty` | 1,272 |
| 94.97% | `sort<PP8CGameObj,Q23std51pointer_to_binary_function<P8CGameObj,P8CGameObj,b>>__3stdFPP8CGameObjPP8CGameObjQ23std51pointer_to_binary_function<P8CGameObj,P8CGameObj,b>` | `m605DLL/REL/m605DLL/player` | 1,192 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m603DLL/REL/m603DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m605DLL/REL/m605DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m610DLL/REL/m610DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m611DLL/REL/m611DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m623DLL/REL/m623DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m624DLL/REL/m624DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m628DLL/REL/m628DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m634DLL/REL/m634DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m639DLL/REL/m639DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m648DLL/REL/m648DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m652DLL/REL/m652DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m653DLL/REL/m653DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m654DLL/REL/m654DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m655DLL/REL/m655DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m671DLL/REL/m671DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m672DLL/REL/m672DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m673DLL/REL/m673DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m677DLL/REL/m677DLL/game_object_man` | 312 |
| 94.87% | `SetPostFunc__11CGameObjManFiPFv_v` | `m681DLL/REL/m681DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m603DLL/REL/m603DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m605DLL/REL/m605DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m610DLL/REL/m610DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m611DLL/REL/m611DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m623DLL/REL/m623DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m624DLL/REL/m624DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m628DLL/REL/m628DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m634DLL/REL/m634DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m639DLL/REL/m639DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m648DLL/REL/m648DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m652DLL/REL/m652DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m653DLL/REL/m653DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m654DLL/REL/m654DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m655DLL/REL/m655DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m671DLL/REL/m671DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m672DLL/REL/m672DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m673DLL/REL/m673DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m677DLL/REL/m677DLL/game_object_man` | 312 |
| 94.87% | `SetPreFunc__11CGameObjManFiPFv_v` | `m681DLL/REL/m681DLL/game_object_man` | 312 |
| 94.73% | `__ct__Q24m6287CPlayerFii` | `m628DLL/REL/m628DLL/act_player` | 2,124 |
| 94.72% | `fn_1_471C` | `w02Dll/REL/w02Dll/w02` | 2,196 |
| 94.67% | `insert__Q210Metrowerks38__cdeque_imp<Ul,Q23std13allocator<Ul>>FQ310Metrowerks38__cdeque_imp<Ul,Q23std13allocator<Ul>>13__iterator<0>UlRCUl` | `m610DLL/REL/m610DLL/com` | 4,052 |
| 94.67% | `insert__Q210Metrowerks38__cdeque_imp<Ul,Q23std13allocator<Ul>>FQ310Metrowerks38__cdeque_imp<Ul,Q23std13allocator<Ul>>13__iterator<0>UlRCUl` | `m639DLL/REL/m639DLL/player` | 4,052 |
| 94.64% | `fn_1_6290` | `mdbankdll/REL/mdbankdll/mdbank` | 880 |
| 94.64% | `Hu3DTevStageTexSet` | `main/game/hsfdraw` | 9,764 |
| 94.57% | `procTurn__Q24m67716CEvStageRotationFv` | `m677DLL/REL/m677DLL/ev_stage_rotation` | 736 |
| 94.55% | `fn_1_CAD4` | `mgmfreedll/REL/mgmfreedll/mgmfree` | 2,128 |
| 94.52% | `procFinish__Q24m6117CPlayerFv` | `m611DLL/REL/m611DLL/player` | 584 |
| 94.39% | `fn_1_3B54` | `m647dll/REL/m647dll/game` | 1,712 |
| 94.36% | `fn_1_2DD8` | `m641Dll/REL/m641Dll/stage` | 4,040 |
| 94.23% | `ev_Branch` | `main/board/branch` | 2,288 |
| 94.19% | `MdPartyRuleConfirm` | `mdpartydll/REL/mdpartydll/mdparty` | 6,884 |
| 94.19% | `holdRope__Q24m6557CPlayerFbf` | `m655DLL/REL/m655DLL/player` | 688 |
| 93.59% | `on_update__Q24m6235CBodyFv` | `m623DLL/REL/m623DLL/body` | 312 |
| 93.59% | `MdPartyComSelect` | `mdpartydll/REL/mdpartydll/mdparty` | 5,612 |
| 93.55% | `fn_1_C45C` | `resultDll/REL/resultDll/effect` | 124 |
| 93.28% | `fn_1_404` | `m658dll/REL/m658dll/m658` | 536 |
| 93.13% | `insert__Q23std70__list_imp<Q24m63910CSparkLine,Q23std30allocator<Q24m63910CSparkLine>>FQ33std70__list_imp<Q24m63910CSparkLine,Q23std30allocator<Q24m63910CSparkLine>>8iteratorRCQ24m63910CSparkLine` | `m639DLL/REL/m639DLL/spark` | 524 |
| 92.87% | `SNpcMoveExec` | `main/board/snpc` | 4,488 |
| 92.54% | `ev_SingleMKoopaMgEnd` | `main/board/single` | 3,004 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m603DLL/REL/m603DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m605DLL/REL/m605DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m610DLL/REL/m610DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m611DLL/REL/m611DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m623DLL/REL/m623DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m624DLL/REL/m624DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m628DLL/REL/m628DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m634DLL/REL/m634DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m639DLL/REL/m639DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m648DLL/REL/m648DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m652DLL/REL/m652DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m653DLL/REL/m653DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m654DLL/REL/m654DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m655DLL/REL/m655DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m671DLL/REL/m671DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m672DLL/REL/m672DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m673DLL/REL/m673DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m677DLL/REL/m677DLL/event` | 1,992 |
| 91.97% | `destroy__Q23std549__tree<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>,Q33std259map<i,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>,Q23std7less<i>,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>15__value_compare,Q23std128allocator<Q23std108pair<Ci,Q23std91set<P14CEventListener,Q23std23less<P14CEventListener>,Q23std28allocator<P14CEventListener>>>>>FPQ33std19__red_black_tree<1>9node_base` | `m681DLL/REL/m681DLL/event` | 1,992 |
| 91.86% | `MdPartyTeamWinOpen` | `mdpartydll/REL/mdpartydll/mdparty` | 884 |
| 91.78% | `MetalEffectCreate` | `main/board/player` | 1,216 |
| 91.76% | `mbev_CapTeresa` | `main/board/capspecial` | 10,260 |
| 91.67% | `mbPlayerMoveMain` | `main/board/player` | 1,384 |
| 91.30% | `updateDust__Q24m67714CEvCoinsStolenFv` | `m677DLL/REL/m677DLL/ev_coins_stolen` | 368 |
| 90.72% | `insert__Q23std40__list_imp<3Vec,Q23std15allocator<3Vec>>FQ33std40__list_imp<3Vec,Q23std15allocator<3Vec>>8iteratorRC3Vec` | `m677DLL/REL/m677DLL/bombhey` | 388 |
| 90.32% | `insert__Q23std36__list_imp<Pv,Q23std13allocator<Pv>>FQ33std36__list_imp<Pv,Q23std13allocator<Pv>>8iteratorRCPv` | `m623DLL/REL/m623DLL/shadow` | 372 |
| 90.26% | `fn_1_169A4` | `mdpresultdll/REL/mdpresultdll/mdpresult` | 1,848 |
| 90.00% | `fn_1_3E0` | `m667dll/REL/m667dll/m667` | 200 |
| 90.00% | `msmStreamPauseOff` | `main/msm/msmstream` | 720 |
| 89.80% | `mbCapEffThrowCheck` | `main/board/capsule` | 196 |
| 89.78% | `setRate__Q24m67711CModelColorFf` | `m677DLL/REL/m677DLL/model_color` | 744 |
| 89.77% | `MgCallBattleCoinGet` | `main/board/mgcall` | 352 |
| 89.74% | `fn_1_4430` | `m650dll/REL/m650dll/player` | 780 |
| 89.70% | `fn_1_5EFC` | `m658dll/REL/m658dll/m658` | 644 |
| 89.47% | `ev_CapKettouReturn` | `main/board/capspecial` | 2,692 |
| 89.29% | `__init<PC3Vec>__Q23std40__list_imp<3Vec,Q23std15allocator<3Vec>>FPC3VecPC3Vec` | `m677DLL/REL/m677DLL/path` | 112 |
| 88.89% | `fn_1_4A8` | `m667dll/REL/m667dll/m667` | 180 |
| 88.83% | `FileBoxInit` | `fileseldll/REL/fileseldll/saveload` | 2,400 |
| 88.62% | `fn_1_138E0` | `micquizohdedll/REL/micquizohdedll/game` | 3,024 |
| 88.32% | `fn_1_4FB0` | `m678Dll/REL/m678Dll/m678` | 46,856 |
| 88.11% | `fn_1_5A8` | `m632dll/REL/m632dll/m632` | 4,500 |
| 87.84% | `SMCharSelMain` | `selmenuDll/REL/selmenuDll/selmenu` | 3,520 |
| 87.68% | `insert__Q23std82__list_imp<Q34m67710CSparkRain5CPart,Q23std36allocator<Q34m67710CSparkRain5CPart>>FQ33std82__list_imp<Q34m67710CSparkRain5CPart,Q23std36allocator<Q34m67710CSparkRain5CPart>>8iteratorRCQ34m67710CSparkRain5CPart` | `m677DLL/REL/m677DLL/spark_rain` | 552 |
| 87.23% | `fn_1_3CC8` | `w02Dll/REL/w02Dll/w02` | 752 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m603DLL/REL/m603DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m605DLL/REL/m605DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m610DLL/REL/m610DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m611DLL/REL/m611DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m623DLL/REL/m623DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m624DLL/REL/m624DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m628DLL/REL/m628DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m634DLL/REL/m634DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m639DLL/REL/m639DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m648DLL/REL/m648DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m652DLL/REL/m652DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m653DLL/REL/m653DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m654DLL/REL/m654DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m655DLL/REL/m655DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m671DLL/REL/m671DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m672DLL/REL/m672DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m673DLL/REL/m673DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m677DLL/REL/m677DLL/game_object_man` | 364 |
| 86.81% | `updateList__11CGameObjManFRQ23std33pair<Ci,P21CLinkListT<8CGameObj>>` | `m681DLL/REL/m681DLL/game_object_man` | 364 |
| 86.58% | `MasuFind` | `main/board/masu` | 1,580 |
| 86.30% | `CapEffTrailOMExec` | `main/board/capsule` | 1,748 |
| 86.11% | `ConfigPadMain` | `main/board/config` | 2,444 |
| 85.97% | `ev_SingleKoopaMgEnd` | `main/board/single` | 6,116 |
| 85.70% | `fn_1_2A3C` | `m601Dll/REL/m601Dll/m601` | 11,220 |
| 85.58% | `fn_1_A30` | `miraclebookdll/REL/miraclebookdll/miraclebook` | 9,628 |
| 85.49% | `fn_1_F4` | `w02Dll/REL/w02Dll/w02` | 6,780 |
| 85.46% | `fn_1_B5D8` | `resultDll/REL/resultDll/effect` | 3,656 |
| 85.24% | `fn_1_125A0` | `mgmbattledll/REL/mgmbattledll/player` | 5,148 |
| 84.97% | `fn_1_147DC` | `w01Dll/REL/w01Dll/w01` | 692 |
| 84.97% | `fn_1_19A0` | `s01Dll/REL/s01Dll/s01` | 692 |
| 84.97% | `fn_1_E64C` | `w04Dll/REL/w04Dll/w04` | 692 |
| 84.92% | `fn_1_144C0` | `w01Dll/REL/w01Dll/w01` | 796 |
| 84.92% | `fn_1_1684` | `s01Dll/REL/s01Dll/s01` | 796 |
| 84.92% | `fn_1_E330` | `w04Dll/REL/w04Dll/w04` | 796 |
| 84.29% | `__ct__Q24m6778CEvKoopaFv` | `m677DLL/REL/m677DLL/ev_koopa` | 280 |
| 84.21% | `fn_1_8B8C` | `m662dll/REL/m662dll/game` | 64 |
| 84.07% | `insert__Q23std76__list_imp<Q24m65513CHazeParticle,Q23std33allocator<Q24m65513CHazeParticle>>FQ33std76__list_imp<Q24m65513CHazeParticle,Q23std33allocator<Q24m65513CHazeParticle>>8iteratorRCQ24m65513CHazeParticle` | `m655DLL/REL/m655DLL/haze` | 452 |
| 83.33% | `fn_1_8BCC` | `m662dll/REL/m662dll/game` | 60 |
| 82.95% | `fn_1_5900` | `w03Dll/REL/w03Dll/w03` | 10,324 |
| 82.17% | `fn_1_D434` | `endingdll/REL/endingdll/ending` | 2,236 |
| 82.00% | `setLight__Q24m6774CMapFv` | `m677DLL/REL/m677DLL/map` | 200 |
| 81.90% | `fn_1_17C0` | `m632dll/REL/m632dll/m632` | 2,984 |
| 81.88% | `mbMathDistScale` | `main/board/math` | 596 |
| 81.58% | `fn_1_B4C` | `mikeactdll/REL/mikeactdll/mikeact` | 3,192 |
| 81.19% | `fn_1_51FC` | `m649Dll/REL/m649Dll/player` | 872 |
| 80.77% | `Update__13CEventManagerFv` | `m603DLL/REL/m603DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m605DLL/REL/m605DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m610DLL/REL/m610DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m611DLL/REL/m611DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m623DLL/REL/m623DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m624DLL/REL/m624DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m628DLL/REL/m628DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m634DLL/REL/m634DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m639DLL/REL/m639DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m648DLL/REL/m648DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m652DLL/REL/m652DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m653DLL/REL/m653DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m654DLL/REL/m654DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m655DLL/REL/m655DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m671DLL/REL/m671DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m672DLL/REL/m672DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m673DLL/REL/m673DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m677DLL/REL/m677DLL/event` | 208 |
| 80.77% | `Update__13CEventManagerFv` | `m681DLL/REL/m681DLL/event` | 208 |
| 79.50% | `fn_1_48DC` | `m646Dll/REL/m646Dll/coll` | 1,268 |
| 79.46% | `GetBiriQEffectRadius` | `main/board/player` | 1,032 |
| 79.12% | `ObjectCullHook` | `main/board/math` | 728 |
| 78.85% | `fn_1_17A84` | `w05Dll/REL/w05Dll/w05` | 6,620 |
| 78.48% | `push_back__Q23std31deque<Uc,Q23std13allocator<Uc>>FRCUc` | `m639DLL/REL/m639DLL/player` | 632 |
| 78.38% | `__ct__Q23std41__vector_scalar<Ul,Q23std13allocator<Ul>>FRCQ23std41__vector_scalar<Ul,Q23std13allocator<Ul>>` | `m677DLL/REL/m677DLL/message` | 148 |
| 77.66% | `fn_1_2548` | `mikeactdll/REL/mikeactdll/mikeact` | 2,668 |
| 77.65% | `fn_1_20208` | `mdpresultdll/REL/mdpresultdll/effect` | 340 |
| 77.65% | `fn_1_2035C` | `mdpresultdll/REL/mdpresultdll/effect` | 340 |
| 75.56% | `finish__Q24m6487CButtonFv` | `m648DLL/REL/m648DLL/button` | 180 |
| 75.45% | `ParticleDraw` | `main/board/effect` | 2,668 |
| 75.40% | `fn_1_523C` | `resultDll/REL/resultDll/team` | 3,772 |
| 74.96% | `fn_1_717C` | `mgmfreedll/REL/mgmfreedll/mgmfree` | 2,412 |
| 74.33% | `fn_1_1B194` | `mdpresultdll/REL/mdpresultdll/mdpresult` | 2,400 |
| 74.26% | `mbPlayerInit` | `main/board/player` | 2,284 |
| 74.19% | `fn_1_4CC0` | `w06Dll/REL/w06Dll/w06` | 5,704 |
| 73.96% | `fn_1_42C` | `m680Dll/REL/m680Dll/m680` | 4,500 |
| 73.42% | `__init<PCUl>__Q23std41__vector_scalar<Ul,Q23std13allocator<Ul>>FPCUlPCUlQ23std20forward_iterator_tag` | `m677DLL/REL/m677DLL/message` | 316 |
| 72.64% | `fn_1_15C8` | `instDll/REL/instDll/inst` | 5,204 |
| 71.48% | `ev_Shop` | `main/board/shopevent` | 5,876 |
| 71.14% | `ev_OpeningSingle` | `main/board/opening` | 4,244 |
| 70.63% | `fn_1_13708` | `w02Dll/REL/w02Dll/w02` | 6,292 |
| 70.33% | `fn_1_1C9B8` | `mdpresultdll/REL/mdpresultdll/mdpresult` | 2,400 |
| 69.58% | `fn_1_1350C` | `m678Dll/REL/m678Dll/m678` | 10,544 |
| 67.97% | `CapSelectMasuCom` | `main/board/capsule` | 1,536 |
| 67.67% | `fn_1_E074` | `w02Dll/REL/w02Dll/w02` | 7,744 |
| 65.81% | `fn_1_8F60` | `w03Dll/REL/w03Dll/w03` | 8,680 |
| 65.36% | `fn_1_11148` | `m678Dll/REL/m678Dll/m678` | 6,248 |
| 65.35% | `fn_1_1074` | `resultDll/REL/resultDll/result` | 3,608 |
| 65.31% | `fn_1_5E48` | `m658dll/REL/m658dll/m658` | 180 |
| 62.86% | `mbBezierCalcVList` | `main/board/math` | 140 |
| 62.75% | `mbNormPosto3D` | `main/board/math` | 404 |
| 61.66% | `fn_1_2AD60` | `mdsingdll/REL/mdsingdll/mdsing` | 5,112 |
| 58.97% | `fn_1_5F0` | `m636dll/REL/m636dll/m636` | 3,312 |
| 58.78% | `fn_1_7100` | `w06Dll/REL/w06Dll/w06` | 8,648 |
| 55.10% | `MdPartyResume` | `mdpartydll/REL/mdpartydll/mdparty` | 6,432 |
| 54.72% | `mbHermiteCalcV` | `main/board/math` | 212 |
| 51.69% | `fn_1_2987C` | `mdsingdll/REL/mdsingdll/mdsing` | 3,192 |
| 51.35% | `pullRope__Q24m6777CPlayerFv` | `m677DLL/REL/m677DLL/player` | 136 |
| 50.59% | `update__Q24m6775CPathFv` | `m677DLL/REL/m677DLL/path` | 680 |
| 48.81% | `fn_1_EE4` | `m601Dll/REL/m601Dll/m601` | 6,548 |
| 48.44% | `on_update__Q24m67710CSparkRainFv` | `m677DLL/REL/m677DLL/spark_rain` | 900 |
| 47.83% | `fn_1_5288` | `micquizmyokodll/REL/micquizmyokodll/myoko` | 7,936 |
| 43.90% | `fn_1_1D4AC` | `micquizohdedll/REL/micquizohdedll/game` | 13,248 |
| 41.22% | `fn_1_B404` | `resultDll/REL/resultDll/effect` | 468 |
| 37.22% | `fn_1_4660` | `m641Dll/REL/m641Dll/stage` | 8,652 |
| 36.27% | `fn_1_112C` | `m606Dll/REL/m606Dll/m606` | 8,216 |
| 36.03% | `fn_1_6F14` | `m602Dll/REL/m602Dll/player` | 7,804 |
| 31.36% | `fn_1_11AC` | `m614Dll/REL/m614Dll/m614` | 16,944 |
| 29.47% | `fn_1_12D7C` | `mdpresultdll/REL/mdpresultdll/mdpresult` | 9,724 |
| 27.45% | `OnHit__4m610FiPviPv` | `m610DLL/REL/m610DLL/gamemaster` | 420 |
| 25.68% | `fn_1_5658` | `m601Dll/REL/m601Dll/m601` | 7,056 |
| 18.57% | `updateCom__Q24m6107CPlayerFv` | `m610DLL/REL/m610DLL/com` | 156 |
| 18.18% | `DrawHook0__Q24m62310CShadowManFP11Hu3DModel_sPA3_A4_f` | `m623DLL/REL/m623DLL/shadow` | 220 |
| 18.18% | `DrawHook1__Q24m62310CShadowManFP11Hu3DModel_sPA3_A4_f` | `m623DLL/REL/m623DLL/shadow` | 220 |
| 15.25% | `ParticleColorCopy` | `main/board/effect` | 468 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m603DLL/REL/m603DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m605DLL/REL/m605DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m610DLL/REL/m610DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m611DLL/REL/m611DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m623DLL/REL/m623DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m624DLL/REL/m624DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m628DLL/REL/m628DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m634DLL/REL/m634DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m639DLL/REL/m639DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m648DLL/REL/m648DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m652DLL/REL/m652DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m653DLL/REL/m653DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m654DLL/REL/m654DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m655DLL/REL/m655DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m671DLL/REL/m671DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m672DLL/REL/m672DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m673DLL/REL/m673DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m677DLL/REL/m677DLL/event` | 3,552 |
| 12.16% | `balance_erase__Q23std19__red_black_tree<1>FPQ33std19__red_black_tree<1>9node_basePQ33std19__red_black_tree<1>9node_base` | `m681DLL/REL/m681DLL/event` | 3,552 |

## By unit

Every unit with a function short of 100%, largest remaining code first.

| unit | source | open | functions | open bytes |
|---|---|--:|--:|--:|
| `m678Dll/REL/m678Dll/m678` | (no source yet) | 4 | 30 | 68,828 |
| `mdpartydll/REL/mdpartydll/mdparty` | (no source yet) | 15 | 315 | 55,368 |
| `w02Dll/REL/w02Dll/w02` | (no source yet) | 7 | 118 | 37,772 |
| `w03Dll/REL/w03Dll/w03` | (no source yet) | 4 | 45 | 37,568 |
| `main/dolphin/thp/THPDec` | (no source yet) | 19 | 19 | 30,016 |
| `w05Dll/REL/w05Dll/w05` | (no source yet) | 5 | 100 | 24,840 |
| `m601Dll/REL/m601Dll/m601` | (no source yet) | 3 | 32 | 24,824 |
| `mdpresultdll/REL/mdpresultdll/mdpresult` | (no source yet) | 6 | 184 | 23,884 |
| `main/board/capspecial` | (no source yet) | 4 | 44 | 23,016 |
| `main/gssdk_lib/asrpho/rec1600/spi1600` | (no source yet) | 57 | 57 | 22,404 |
| `main/gssdk_lib/asrpho/common/blocks/nbestdp` | (no source yet) | 25 | 25 | 20,688 |
| `w06Dll/REL/w06Dll/w06` | (no source yet) | 3 | 57 | 20,028 |
| `m606Dll/REL/m606Dll/m606` | (no source yet) | 2 | 34 | 19,656 |
| `m614Dll/REL/m614Dll/m614` | (no source yet) | 1 | 33 | 16,944 |
| `micquizohdedll/REL/micquizohdedll/game` | (no source yet) | 2 | 28 | 16,272 |
| `main/board/single` | (no source yet) | 4 | 58 | 13,352 |
| `mdsingdll/REL/mdsingdll/mdsing` | (no source yet) | 3 | 223 | 13,196 |
| `m641Dll/REL/m641Dll/stage` | (no source yet) | 2 | 22 | 12,692 |
| `main/gssdk_lib/asrpho/common/blocks/flfxblks/dist16` | (no source yet) | 21 | 21 | 11,660 |
| `mgmfreedll/REL/mgmfreedll/mgmfree` | (no source yet) | 4 | 83 | 10,544 |
| `main/gssdk_lib/asrpho/rec1600/crsptrch` | (no source yet) | 11 | 11 | 10,332 |
| `main/game/colman` | (no source yet) | 2 | 43 | 10,128 |
| `main/dolphin/dvd/dvd` | (no source yet) | 47 | 47 | 10,120 |
| `micquizmyokodll/REL/micquizmyokodll/myoko` | (no source yet) | 2 | 177 | 10,072 |
| `main/board/player` | (no source yet) | 7 | 165 | 10,064 |
| `mdseldll/REL/mdseldll/mdsel` | (no source yet) | 1 | 113 | 10,056 |
| `main/gssdk_lib/asrpho/rec1600/creaspch` | (no source yet) | 12 | 12 | 9,932 |
| `main/game/hsfdraw` | (no source yet) | 1 | 54 | 9,764 |
| `miraclebookdll/REL/miraclebookdll/miraclebook` | (no source yet) | 1 | 39 | 9,628 |
| `main/gssdk_lib/gsapi/gsapi` | (no source yet) | 30 | 30 | 9,516 |
| `main/gssdk_lib/asrpho/asrspi` | (no source yet) | 22 | 22 | 9,196 |
| `main/gssdk_lib/asrpho/common/blocks/isoword` | (no source yet) | 15 | 15 | 9,068 |
| `main/dolphin/vi/vi` | (no source yet) | 23 | 23 | 8,660 |
| `main/dolphin/mic/mic` | (no source yet) | 41 | 41 | 8,224 |
| `m610DLL/REL/m610DLL/com` | (no source yet) | 7 | 27 | 8,136 |
| `main/gssdk_lib/asrpho/rec1600/userword` | (no source yet) | 21 | 21 | 8,064 |
| `main/gssdk_lib/asrpho/common/blocks/flblocks/vad` | (no source yet) | 11 | 11 | 7,844 |
| `m602Dll/REL/m602Dll/player` | (no source yet) | 1 | 25 | 7,804 |
| `main/gssdk_lib/asrpho/common/tos/tinyos` | (no source yet) | 25 | 25 | 7,568 |
| `m632dll/REL/m632dll/m632` | (no source yet) | 2 | 33 | 7,484 |
| `main/board/snpc` | (no source yet) | 3 | 85 | 7,324 |
| `main/board/mgcall` | (no source yet) | 3 | 38 | 7,076 |
| `main/dolphin/ar/ar` | (no source yet) | 12 | 12 | 7,064 |
| `main/dolphin/os/OSThread` | (no source yet) | 26 | 26 | 7,044 |
| `main/gssdk_lib/asrpho/rec1600/creatree` | (no source yet) | 15 | 15 | 6,948 |
| `main/dolphin/exi/EXIBios` | (no source yet) | 23 | 23 | 6,620 |
| `main/dolphin/si/SIBios` | (no source yet) | 25 | 25 | 6,584 |
| `main/dolphin/pad/Pad` | (no source yet) | 19 | 19 | 6,472 |
| `main/board/capmove` | (no source yet) | 1 | 24 | 6,368 |
| `m639DLL/REL/m639DLL/player` | (no source yet) | 3 | 57 | 6,324 |
| `main/gssdk_lib/asrpho/rec1600/train` | (no source yet) | 9 | 9 | 6,216 |
| `w01Dll/REL/w01Dll/w01` | (no source yet) | 4 | 132 | 6,008 |
| `main/board/shopevent` | (no source yet) | 1 | 13 | 5,876 |
| `main/gssdk_lib/asrpho/rec1600/creaspt` | (no source yet) | 4 | 4 | 5,868 |
| `mikeactdll/REL/mikeactdll/mikeact` | (no source yet) | 2 | 36 | 5,860 |
| `m603DLL/REL/m603DLL/event` | (no source yet) | 3 | 82 | 5,752 |
| `m605DLL/REL/m605DLL/event` | (no source yet) | 3 | 80 | 5,752 |
| `m610DLL/REL/m610DLL/event` | (no source yet) | 3 | 78 | 5,752 |
| `m611DLL/REL/m611DLL/event` | (no source yet) | 3 | 82 | 5,752 |
| `m623DLL/REL/m623DLL/event` | (no source yet) | 3 | 82 | 5,752 |
| `m624DLL/REL/m624DLL/event` | (no source yet) | 3 | 82 | 5,752 |
| `m628DLL/REL/m628DLL/event` | (no source yet) | 3 | 81 | 5,752 |
| `m634DLL/REL/m634DLL/event` | (no source yet) | 3 | 81 | 5,752 |
| `m639DLL/REL/m639DLL/event` | (no source yet) | 3 | 82 | 5,752 |
| `m648DLL/REL/m648DLL/event` | (no source yet) | 3 | 82 | 5,752 |
| `m652DLL/REL/m652DLL/event` | (no source yet) | 3 | 82 | 5,752 |
| `m653DLL/REL/m653DLL/event` | (no source yet) | 3 | 78 | 5,752 |
| `m654DLL/REL/m654DLL/event` | (no source yet) | 3 | 82 | 5,752 |
| `m655DLL/REL/m655DLL/event` | (no source yet) | 3 | 81 | 5,752 |
| `m671DLL/REL/m671DLL/event` | (no source yet) | 3 | 81 | 5,752 |
| `m672DLL/REL/m672DLL/event` | (no source yet) | 3 | 81 | 5,752 |
| `m673DLL/REL/m673DLL/event` | (no source yet) | 3 | 81 | 5,752 |
| `m677DLL/REL/m677DLL/event` | (no source yet) | 3 | 81 | 5,752 |
| `m681DLL/REL/m681DLL/event` | (no source yet) | 3 | 82 | 5,752 |
| `main/gssdk_lib/asrpho/common/blocks/pitchdp` | (no source yet) | 11 | 11 | 5,568 |
| `main/dolphin/card/CARDBios` | (no source yet) | 27 | 27 | 5,496 |
| `main/gssdk_lib/asrpho/common/blocks/flfxblks/shs_vuv` | (no source yet) | 8 | 8 | 5,404 |
| `main/dolphin/gx/GXAttr` | (no source yet) | 16 | 16 | 5,304 |
| `main/gssdk_lib/asrpho/rec1600/convert` | (no source yet) | 6 | 6 | 5,272 |
| `instDll/REL/instDll/inst` | (no source yet) | 1 | 30 | 5,204 |
| `mgmbattledll/REL/mgmbattledll/player` | (no source yet) | 1 | 39 | 5,148 |
| `main/gssdk_lib/asrpho/common/blocks/flfxblks/pitchco` | (no source yet) | 13 | 13 | 5,112 |
| `main/dolphin/gx/GXInit` | (no source yet) | 6 | 6 | 5,004 |
| `w04Dll/REL/w04Dll/w04` | (no source yet) | 3 | 115 | 4,932 |
| `main/gssdk_lib/asrpho/common/blocks/dpgenuw` | (no source yet) | 12 | 12 | 4,912 |
| `main/board/capselect` | (no source yet) | 1 | 32 | 4,720 |
| `main/dolphin/card/CARDUnlock` | (no source yet) | 6 | 6 | 4,704 |
| `mdminidll/REL/mdminidll/mdmini` | (no source yet) | 2 | 183 | 4,608 |
| `main/gssdk_lib/asrpho/common/blocks/dpscruw` | (no source yet) | 14 | 14 | 4,532 |
| `m680Dll/REL/m680Dll/m680` | (no source yet) | 1 | 75 | 4,500 |
| `main/board/masu` | (no source yet) | 2 | 119 | 4,480 |
| `main/gssdk_lib/asrpho/common/blocks/flblocks/specsub` | (no source yet) | 8 | 8 | 4,344 |
| `main/gssdk_lib/asrpho/rec1600/creasp` | (no source yet) | 3 | 3 | 4,316 |
| `main/gssdk_lib/asrpho/common/blocks/flfxblks/trigglr` | (no source yet) | 5 | 5 | 4,292 |
| `main/board/capsule` | (no source yet) | 4 | 165 | 4,264 |
| `main/gssdk_lib/asrpho/common/blocks/flblocks/gender` | (no source yet) | 12 | 12 | 4,264 |
| `resultDll/REL/resultDll/effect` | (no source yet) | 3 | 12 | 4,248 |
| `main/board/opening` | (no source yet) | 1 | 22 | 4,244 |
| `mgmbingodll/REL/mgmbingodll/card` | (no source yet) | 1 | 35 | 4,236 |
| `m640dll/REL/m640dll/object` | (no source yet) | 1 | 29 | 4,204 |
| `main/dolphin/gx/GXTexture` | (no source yet) | 20 | 20 | 4,196 |
| `main/gssdk_lib/asrpho/common/tos/mqueue` | (no source yet) | 16 | 16 | 4,140 |
| `main/board/math` | (no source yet) | 7 | 56 | 4,120 |
| `main/dolphin/gx/GXPerf` | (no source yet) | 12 | 12 | 3,952 |
| `main/dolphin/card/CARDCheck` | (no source yet) | 7 | 7 | 3,944 |
| `resultDll/REL/resultDll/team` | (no source yet) | 1 | 13 | 3,772 |
| `main/dolphin/dvd/dvdlow` | (no source yet) | 21 | 21 | 3,708 |
| `resultDll/REL/resultDll/result` | (no source yet) | 1 | 20 | 3,608 |
| `main/board/dice` | (no source yet) | 4 | 68 | 3,528 |
| `selmenuDll/REL/selmenuDll/selmenu` | (no source yet) | 1 | 25 | 3,520 |
| `main/dolphin/demo/DEMOStats` | (no source yet) | 3 | 3 | 3,416 |
| `main/dolphin/mic/m2s` | (no source yet) | 14 | 14 | 3,408 |
| `m636dll/REL/m636dll/m636` | (no source yet) | 1 | 45 | 3,312 |
| `main/dolphin/gx/GXFrameBuf` | (no source yet) | 15 | 15 | 3,296 |
| `m628DLL/REL/m628DLL/act_player` | (no source yet) | 2 | 58 | 3,236 |
| `main/gssdk_lib/asrpho/common/blocks/fftmod` | (no source yet) | 6 | 6 | 3,204 |
| `main/gssdk_lib/asrpho/common/ctxdata/langdata` | (no source yet) | 76 | 76 | 3,192 |
| `main/board/effect` | (no source yet) | 2 | 35 | 3,136 |
| `main/gssdk_lib/asrpho/common/blocks/flblocks/acne` | (no source yet) | 8 | 8 | 3,108 |
| `bootDll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `endingdll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `fileseldll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `instDll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m601Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m602Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m603DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m604DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m605DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m606Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m607DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m608dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m609dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m610DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m611DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m612dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m613Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m614Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m615DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m616dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m617dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m618dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m619Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m620Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m621dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m622DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m623DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m624DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m625Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m626Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m627dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m628DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m629Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m630dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m631Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m632dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m633dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m634DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m635dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m636dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m637dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m638Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m639DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m640dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m641Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m642dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m643DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m644dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m645DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m646Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m647dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m648DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m649Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m650dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m651dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m652DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m653DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m654DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m655DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m656DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m657Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m658dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m659Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m660dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m661dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m662dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m663dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m664dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m665dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m666dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m667dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m668DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m669DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m670dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m671DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m672DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m673DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m674Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m675Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m676Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m677DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m678Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m679dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m680Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m681DLL/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `m699Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `mdbankdll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `mdmicdll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `mdminidll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `mdpartydll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `mdpresultdll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `mdseldll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `mdsingdll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `meschkdll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `mgmbattledll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `mgmbingodll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `mgmdecathlondll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `mgmfreedll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `mgmrenshodll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `mgmtournamentdll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `micquizdll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `micquizishidll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `micquizmyokodll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `micquizohdedll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `micquizseldll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `mikeactdll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `miraclebookdll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `openingDll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `optionDll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `resultDll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `s01Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `s02Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `s03Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `safdll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `selmenuDll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `staffdll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `ttwarsdll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `w01Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `w02Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `w03Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `w04Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `w05Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `w06Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `w10Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `w11Dll/REL/runtime` | (no source yet) | 109 | 109 | 3,100 |
| `main/dolphin/os/OSRtc` | (no source yet) | 18 | 18 | 3,068 |
| `main/gssdk_lib/asrpho/common/blocks/flblocks/window` | (no source yet) | 5 | 5 | 3,068 |
| `main/dolphin/os/OS` | (no source yet) | 17 | 17 | 2,832 |
| `main/dolphin/card/CARDMount` | (no source yet) | 8 | 8 | 2,820 |
| `main/dolphin/gx/GXDraw` | (no source yet) | 2 | 2 | 2,632 |
| `main/dolphin/os/OSAlloc` | (no source yet) | 9 | 9 | 2,552 |
| `main/dolphin/os/OSLink` | (no source yet) | 8 | 8 | 2,540 |
| `m611DLL/REL/m611DLL/player` | (no source yet) | 3 | 58 | 2,512 |
| `main/gssdk_lib/gsapi/ctxfuncs` | (no source yet) | 15 | 15 | 2,500 |
| `main/dolphin/gx/GXMisc` | (no source yet) | 23 | 23 | 2,492 |
| `main/board/config` | (no source yet) | 1 | 51 | 2,444 |
| `main/dolphin/mtx/mtx` | (no source yet) | 17 | 17 | 2,424 |
| `fileseldll/REL/fileseldll/saveload` | (no source yet) | 1 | 22 | 2,400 |
| `main/dolphin/os/OSExec` | (no source yet) | 8 | 8 | 2,400 |
| `m629Dll/REL/m629Dll/m629` | (no source yet) | 1 | 26 | 2,336 |
| `main/dolphin/ai/ai` | (no source yet) | 20 | 20 | 2,304 |
| `m677DLL/REL/m677DLL/spark_rain` | (no source yet) | 3 | 20 | 2,300 |
| `main/board/branch` | (no source yet) | 1 | 17 | 2,288 |
| `main/gssdk_lib/asrpho/common/blocks/fft_maye` | (no source yet) | 2 | 2 | 2,288 |
| `main/dolphin/dvd/dvdfs` | (no source yet) | 11 | 11 | 2,268 |
| `main/gssdk_lib/asrpho/common/blocks/flblocks/mel` | (no source yet) | 5 | 5 | 2,244 |
| `endingdll/REL/endingdll/ending` | (no source yet) | 1 | 91 | 2,236 |
| `main/dolphin/dsp/dsp_task` | (no source yet) | 5 | 5 | 2,180 |
| `main/gssdk_lib/asrpho/common/blocks/flfxblks/voicing` | (no source yet) | 6 | 6 | 2,168 |
| `main/dolphin/os/OSContext` | (no source yet) | 13 | 13 | 2,160 |
| `main/dolphin/os/OSInterrupt` | (no source yet) | 11 | 11 | 2,156 |
| `main/dolphin/gx/GXFifo` | (no source yet) | 18 | 18 | 2,100 |
| `main/Runtime.PPCEABI.H/runtime` | (no source yet) | 81 | 81 | 2,044 |
| `main/gssdk_lib/asrpho/common/blocks/flblocks/mtx` | (no source yet) | 12 | 12 | 2,044 |
| `main/dolphin/card/CARDFormat` | (no source yet) | 3 | 3 | 2,032 |
| `main/gssdk_lib/gsapi/callbacks` | (no source yet) | 7 | 7 | 2,016 |
| `main/dolphin/os/OSAlarm` | (no source yet) | 9 | 9 | 2,008 |
| `main/board/capevent` | (no source yet) | 1 | 237 | 1,844 |
| `main/dolphin/gx/GXTransform` | (no source yet) | 16 | 16 | 1,836 |
| `main/dolphin/gx/GXTev` | (no source yet) | 16 | 16 | 1,824 |
| `mdmicdll/REL/mdmicdll/mdmic` | (no source yet) | 1 | 250 | 1,780 |
| `main/dolphin/gx/GXBump` | (no source yet) | 11 | 11 | 1,768 |
| `main/gssdk_lib/asrpho/common/blocks/flfxblks/subsamp` | (no source yet) | 5 | 5 | 1,768 |
| `main/dolphin/gx/GXLight` | (no source yet) | 13 | 13 | 1,760 |
| `m647dll/REL/m647dll/game` | (no source yet) | 1 | 47 | 1,712 |
| `main/gssdk_lib/asrpho/common/blocks/flblocks/smoother` | (no source yet) | 3 | 3 | 1,684 |
| `main/board/wipe` | (no source yet) | 1 | 33 | 1,676 |
| `main/dolphin/os/OSCache` | (no source yet) | 19 | 19 | 1,656 |
| `main/dolphin/gx/GXPixel` | (no source yet) | 12 | 12 | 1,592 |
| `main/dolphin/demo/DEMOPuts` | (no source yet) | 3 | 3 | 1,584 |
| `main/dolphin/mtx/quat` | (no source yet) | 11 | 11 | 1,576 |
| `m605DLL/REL/m605DLL/tri_colli` | (no source yet) | 1 | 30 | 1,560 |
| `m610DLL/REL/m610DLL/tri_colli` | (no source yet) | 1 | 30 | 1,560 |
| `m623DLL/REL/m623DLL/tri_colli` | (no source yet) | 1 | 30 | 1,560 |
| `main/dolphin/card/CARDOpen` | (no source yet) | 7 | 7 | 1,508 |
| `m602Dll/REL/m602Dll/score` | (no source yet) | 1 | 9 | 1,492 |
| `s01Dll/REL/s01Dll/s01` | (no source yet) | 2 | 44 | 1,488 |
| `main/gssdk_lib/asrpho/common/blocks/pitchwin` | (no source yet) | 5 | 5 | 1,476 |
| `main/dolphin/exi/EXIUart` | (no source yet) | 4 | 4 | 1,464 |
| `main/gssdk_lib/asrpho/common/blocks/flfxblks/combiner` | (no source yet) | 4 | 4 | 1,440 |
| `main/dolphin/os/OSError` | (no source yet) | 3 | 3 | 1,408 |
| `m658dll/REL/m658dll/m658` | (no source yet) | 3 | 127 | 1,360 |
| `main/gssdk_lib/asrpho/common/blocks/flfxblks/slidhist` | (no source yet) | 8 | 8 | 1,340 |
| `main/dolphin/thp/THPAudio` | (no source yet) | 3 | 3 | 1,328 |
| `m623DLL/REL/m623DLL/camera_obj` | (no source yet) | 1 | 25 | 1,308 |
| `m677DLL/REL/m677DLL/spot` | (no source yet) | 2 | 16 | 1,304 |
| `m646Dll/REL/m646Dll/coll` | (no source yet) | 1 | 25 | 1,268 |
| `main/gssdk_lib/asrpho/common/blocks/flblocks/vq1500` | (no source yet) | 9 | 9 | 1,264 |
| `main/gssdk_lib/asrpho/common/blocks/exev_dp` | (no source yet) | 6 | 6 | 1,240 |
| `main/dolphin/card/CARDStat` | (no source yet) | 4 | 4 | 1,224 |
| `m605DLL/REL/m605DLL/player` | (no source yet) | 1 | 46 | 1,192 |
| `mdbankdll/REL/mdbankdll/mdbank` | (no source yet) | 2 | 121 | 1,168 |
| `m677DLL/REL/m677DLL/ev_tarai` | (no source yet) | 2 | 13 | 1,164 |
| `main/dolphin/os/OSReset` | (no source yet) | 7 | 7 | 1,156 |
| `main/gssdk_lib/asrpho/common/blocks/flblocks/dctlift` | (no source yet) | 4 | 4 | 1,156 |
| `main/dolphin/os/OSTime` | (no source yet) | 6 | 6 | 1,148 |
| `main/dolphin/card/CARDRead` | (no source yet) | 4 | 4 | 1,140 |
| `main/gssdk_lib/asrpho/common/blocks/flfxblks/median` | (no source yet) | 4 | 4 | 1,136 |
| `m639DLL/REL/m639DLL/fan` | (no source yet) | 1 | 10 | 1,056 |
| `main/dolphin/card/CARDBlock` | (no source yet) | 6 | 6 | 1,028 |
| `m644dll/REL/m644dll/player` | (no source yet) | 1 | 39 | 1,016 |
| `main/board/audio` | (no source yet) | 1 | 49 | 1,008 |
| `m603DLL/REL/m603DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m605DLL/REL/m605DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m610DLL/REL/m610DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m611DLL/REL/m611DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m623DLL/REL/m623DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m624DLL/REL/m624DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m628DLL/REL/m628DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m634DLL/REL/m634DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m639DLL/REL/m639DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m648DLL/REL/m648DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m652DLL/REL/m652DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m653DLL/REL/m653DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m654DLL/REL/m654DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m655DLL/REL/m655DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m667dll/REL/m667dll/m667` | (no source yet) | 3 | 114 | 988 |
| `m671DLL/REL/m671DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m672DLL/REL/m672DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m673DLL/REL/m673DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m677DLL/REL/m677DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `m681DLL/REL/m681DLL/game_object_man` | (no source yet) | 3 | 42 | 988 |
| `main/gssdk_lib/asrpho/common/blocks/flfxblks/statio` | (no source yet) | 4 | 4 | 956 |
| `main/gssdk_lib/asrpho/common/blocks/delaybl` | (no source yet) | 4 | 4 | 940 |
| `main/dolphin/card/CARDCreate` | (no source yet) | 4 | 4 | 928 |
| `main/dolphin/ar/arq` | (no source yet) | 5 | 5 | 924 |
| `main/dolphin/os/OSResetSW` | (no source yet) | 2 | 2 | 908 |
| `main/dolphin/mtx/vec` | (no source yet) | 12 | 12 | 904 |
| `main/gssdk_lib/asrpho/common/blocks/stacker` | (no source yet) | 4 | 4 | 900 |
| `main/dolphin/card/CARDWrite` | (no source yet) | 4 | 4 | 892 |
| `main/dolphin/os/OSStopwatch` | (no source yet) | 6 | 6 | 880 |
| `m649Dll/REL/m649Dll/player` | (no source yet) | 1 | 27 | 872 |
| `main/gssdk_lib/common/rsrc/rsrc` | (no source yet) | 3 | 3 | 856 |
| `m649Dll/REL/m649Dll/object` | (no source yet) | 1 | 32 | 816 |
| `m623DLL/REL/m623DLL/shadow` | (no source yet) | 3 | 19 | 812 |
| `main/dolphin/gx/GXGeometry` | (no source yet) | 9 | 9 | 800 |
| `m677DLL/REL/m677DLL/path` | (no source yet) | 2 | 14 | 792 |
| `main/dolphin/os/OSFont` | (no source yet) | 3 | 3 | 788 |
| `m650dll/REL/m650dll/player` | (no source yet) | 1 | 34 | 780 |
| `main/dolphin/os/__start` | (no source yet) | 7 | 7 | 772 |
| `main/dolphin/os/OSMemory` | (no source yet) | 8 | 8 | 752 |
| `m677DLL/REL/m677DLL/model_color` | (no source yet) | 1 | 12 | 744 |
| `m677DLL/REL/m677DLL/ev_stage_rotation` | (no source yet) | 1 | 7 | 736 |
| `main/msm/msmstream` | (no source yet) | 1 | 28 | 720 |
| `main/dolphin/pad/Padclamp` | (no source yet) | 2 | 2 | 692 |
| `m655DLL/REL/m655DLL/player` | (no source yet) | 1 | 50 | 688 |
| `main/gssdk_lib/asrpho/common/blocks/flfxblks/lkahead` | (no source yet) | 4 | 4 | 684 |
| `main/board/last5` | (no source yet) | 1 | 10 | 680 |
| `mdpresultdll/REL/mdpresultdll/effect` | (no source yet) | 2 | 73 | 680 |
| `main/dolphin/os/OSAudioSystem` | (no source yet) | 2 | 2 | 660 |
| `main/dolphin/card/CARDRdwr` | (no source yet) | 4 | 4 | 656 |
| `main/dolphin/card/CARDDir` | (no source yet) | 4 | 4 | 612 |
| `main/gssdk_lib/asrpho/common/blocks/flblocks/mtxopt` | (no source yet) | 3 | 3 | 600 |
| `main/gssdk_lib/asrpho/common/blocks/undersam` | (no source yet) | 4 | 4 | 600 |
| `main/dolphin/dvd/fstload` | (no source yet) | 2 | 2 | 576 |
| `main/dolphin/os/OSMutex` | (no source yet) | 4 | 4 | 540 |
| `m631Dll/REL/m631Dll/player` | (no source yet) | 1 | 36 | 536 |
| `main/dolphin/dsp/dsp` | (no source yet) | 9 | 9 | 536 |
| `m639DLL/REL/m639DLL/spark` | (no source yet) | 1 | 16 | 524 |
| `main/dolphin/os/OSMessage` | (no source yet) | 3 | 3 | 516 |
| `main/dolphin/gx/GXDisplayList` | (no source yet) | 3 | 3 | 512 |
| `main/dolphin/card/CARDDelete` | (no source yet) | 3 | 3 | 508 |
| `main/dolphin/dvd/dvdqueue` | (no source yet) | 5 | 5 | 504 |
| `main/gssdk_lib/asrpho/common/fastallo/fastallo` | (no source yet) | 3 | 3 | 492 |
| `m677DLL/REL/m677DLL/message` | (no source yet) | 2 | 19 | 464 |
| `main/gssdk_lib/asrpho/common/blocks/flfxblks/genfilt` | (no source yet) | 4 | 4 | 464 |
| `main/gssdk_lib/asrpho/common/ctxdata/ctxdata` | (no source yet) | 21 | 21 | 464 |
| `main/gssdk_lib/asrpho/common/blocks/flblocks/logexp` | (no source yet) | 2 | 2 | 456 |
| `m655DLL/REL/m655DLL/haze` | (no source yet) | 1 | 33 | 452 |
| `main/gssdk_lib/gsapi/sid/sid` | (no source yet) | 8 | 8 | 452 |
| `main/dolphin/mtx/mtxvec` | (no source yet) | 4 | 4 | 444 |
| `m610DLL/REL/m610DLL/gamemaster` | (no source yet) | 1 | 17 | 420 |
| `main/dolphin/dvd/dvderror` | (no source yet) | 2 | 2 | 408 |
| `m677DLL/REL/m677DLL/bombhey` | (no source yet) | 1 | 33 | 388 |
| `m677DLL/REL/m677DLL/ev_coins_stolen` | (no source yet) | 1 | 23 | 368 |
| `main/dolphin/mtx/mtx44` | (no source yet) | 2 | 2 | 360 |
| `main/dolphin/mtx/psmtx` | (no source yet) | 2 | 2 | 356 |
| `m603DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m604DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m605DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m610DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m611DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m622DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m623DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m624DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m628DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m634DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m639DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m648DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m652DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m653DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m654DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m655DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m671DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m672DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m673DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m677DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m681DLL/REL/ptmf` | (no source yet) | 7 | 7 | 328 |
| `m623DLL/REL/m623DLL/body` | (no source yet) | 1 | 10 | 312 |
| `main/dolphin/os/OSSemaphore` | (no source yet) | 3 | 3 | 296 |
| `main/dolphin/base/PPCArch` | (no source yet) | 23 | 23 | 288 |
| `m677DLL/REL/m677DLL/ev_koopa` | (no source yet) | 1 | 16 | 280 |
| `main/gssdk_lib/gsapi/wrddata` | (no source yet) | 2 | 2 | 280 |
| `main/dolphin/si/SISamplingRate` | (no source yet) | 2 | 2 | 264 |
| `m647dll/REL/m647dll/stage` | (no source yet) | 1 | 63 | 248 |
| `main/dolphin/dvd/dvdidutils` | (no source yet) | 1 | 1 | 248 |
| `main/dolphin/db/db` | (no source yet) | 5 | 5 | 236 |
| `main/dolphin/os/__ppc_eabi_init` | (no source yet) | 5 | 5 | 236 |
| `main/gssdk_lib/common/safeh/safeh` | (no source yet) | 2 | 2 | 212 |
| `m677DLL/REL/m677DLL/map` | (no source yet) | 1 | 7 | 200 |
| `main/gssdk_lib/gsapi/extaudio` | (no source yet) | 6 | 6 | 200 |
| `main/dolphin/card/CARDNet` | (no source yet) | 1 | 1 | 196 |
| `m648DLL/REL/m648DLL/button` | (no source yet) | 1 | 31 | 180 |
| `m699Dll/REL/m699Dll/draw` | (no source yet) | 1 | 41 | 172 |
| `m603DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m604DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m605DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m611DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m622DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m623DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m624DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m628DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m634DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m639DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m648DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m652DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m654DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m655DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m671DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m672DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m673DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m677DLL/REL/global_destructor_chain` | (no source yet) | 2 | 2 | 136 |
| `m677DLL/REL/m677DLL/player` | (no source yet) | 1 | 37 | 136 |
| `main/dolphin/os/OSSync` | (no source yet) | 3 | 3 | 136 |
| `main/dolphin/os/OSReboot` | (no source yet) | 2 | 2 | 132 |
| `m662dll/REL/m662dll/game` | (no source yet) | 2 | 12 | 124 |
| `main/dolphin/mtx/mtx44vec` | (no source yet) | 1 | 1 | 120 |
| `main/dolphin/dsp/dsp_debug` | (no source yet) | 1 | 1 | 80 |
| `main/dolphin/os/OSArena` | (no source yet) | 5 | 5 | 76 |
| `main/gssdk_lib/gsapi/mathusage` | (no source yet) | 1 | 1 | 60 |
| `main/gssdk_lib/common/osspi/osspi` | (no source yet) | 2 | 2 | 56 |
| `main/dolphin/dvd/dvdFatal` | (no source yet) | 1 | 1 | 48 |
| `main/gssdk_lib/common/csspi/csspi` | (no source yet) | 2 | 2 | 16 |
| `main/dolphin/demo/DEMOInit` | (no source yet) | 1 | 1 | 8 |
