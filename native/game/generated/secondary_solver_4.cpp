// IAS secondary motion compiled by tools/native-port/emit.py.
#include "secondary_solver.hpp"

namespace ias::game::secondary::compiled {
// IAS reference, line 5872
Row display_5872_197(Context& ctx, const Row& args, Cell* directDisplay_3297, Cell* edgeFrame_1721, Cell* fitChain_1770, Cell* recoverTails_2648, Cell* updateColliderBounds_487, Cell* Contacts_431, Cell* abs_25, Cell* sqrt_22, Cell* generation_3014, Cell* max_23, Cell* min_24, Cell* sweptImpact_1882, Cell* activeContacts_1918, Cell* refreshEdge_2009, Cell* separateEdge_2137, Cell* projectPoint_2203, Cell* projectImpact_1851, Cell* pushEdge_518, Cell* carryImpact_2039, Cell* pointPass_2218, Cell* displacePoint_2181, Cell* solveOrdered_3443, Cell* linkProjection_669, Cell* projectDynamic_1545, Cell* stripFrames_765, Cell* dynamicEndpoints_1040, Cell* coneDirection_1620, Cell* atan2_2) {
    Value obj_3525 = args[0];
    Value poses_3526 = args[1];
    Value over_3527 = args[2];
    Value reset_3528 = args[3];
    Value sameSample_3529 = args[4];
    Value dt_3530 = args[5];
    if ((ctx.get(obj_3525, Value{"direct"})).truth()) {
        return call(ctx, { directDisplay_3297->value, Row{obj_3525, poses_3526, over_3527, reset_3528, sameSample_3529, dt_3530} });
    }
    Value garment_3531 = ctx.get(obj_3525, Value{"garment"});
    if (((garment_3531).truth() && (ctx.get(garment_3531, Value{"directInputs"})).truth())) {
        call(ctx, { ctx.get(garment_3531, Value{"directInputs"}), Row{ctx.get(ctx.get(obj_3525, Value{"profiles"}), Value{1.0}), poses_3526, ([&] { const Value _operand1 = sameSample_3529; return _operand1.truth() ? ctx.get(ctx.get(sameSample_3529, Value{"profiles"}), Value{1.0}) : _operand1; }())} });
        garment_3531 = Value{};
    }
    else if ((garment_3531).truth()) {
        call(ctx, { ctx.get(garment_3531, Value{"begin"}), Row{poses_3526, over_3527} });
    }
    {
        const Value _table3 = ctx.get(obj_3525, Value{"profiles"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value pi_3532 = Value{_index4};
            Value p_3533 = _entry2;
            if ((reset_3528).truth()) {
                put(ctx, { p_3533, Value{"tailClock"}, Value{} });
            }
            else if ((ctx.get(p_3533, Value{"tails"})).truth()) {
                put(ctx, { p_3533, Value{"tailClock"}, Value{((([&] { const Value _operand5 = ctx.get(p_3533, Value{"tailClock"}); return !_operand5.truth() ? Value{0.0} : _operand5; }())).number() + (([&] { const Value _operand6 = dt_3530; return !_operand6.truth() ? Value{(1.0 / 60.0)} : _operand6; }())).number())} });
            }
            if (((garment_3531).truth() && (ctx.get(garment_3531, Value{"colliderPose"})).truth())) {
                collider_points_586_34(ctx, join({ Row{p_3533}, call(ctx, { ctx.get(garment_3531, Value{"colliderPose"}), Row{p_3533} }) }), updateColliderBounds_487, Contacts_431, abs_25, sqrt_22);
            }
            else {
                collider_points_586_34(ctx, Row{p_3533, poses_3526, ([&] { const Value _operand7 = sameSample_3529; return _operand7.truth() ? ctx.get(ctx.get(sameSample_3529, Value{"profiles"}), pi_3532) : _operand7; }())}, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22);
            }
            Value synced_3534 = ([&] { const Value _operand8 = sameSample_3529; return _operand8.truth() ? ctx.get(ctx.get(sameSample_3529, Value{"profiles"}), pi_3532) : _operand8; }());
            if (((garment_3531).truth() && (ctx.get(garment_3531, Value{"streamInputs"})).truth())) {
                call(ctx, { ctx.get(garment_3531, Value{"streamInputs"}), Row{p_3533, poses_3526, synced_3534} });
            }
            if (((ctx.get(p_3533, Value{"bucket"})).truth() || (ctx.get(p_3533, Value{"borrowable"})).truth())) {
                borrowComponents_4665_167(ctx, Row{p_3533, ([&] { const Value _operand9 = ctx.get(p_3533, Value{"streamTargets"}); return !_operand9.truth() ? poses_3526 : _operand9; }()), over_3527, reset_3528}, generation_3014);
                if (((ctx.get(p_3533, Value{"whole"})).truth() && (ctx.get(ctx.get(p_3533, Value{"whole"}), Value{"borrowed"})).truth())) {
                    put(ctx, { p_3533, Value{"targets"}, Value{} });
                    return Row{over_3527};
                }
            }
            if ((!((reset_3528).truth()) && (ctx.get(ctx.get(p_3533, Value{"def"}), Value{"nested"})).truth())) {
                if ((ctx.global("IASPalChainKernels")).truth()) {
                    call(ctx, { ctx.get(ctx.global("IASPalChainKernels"), Value{"displaySaveMounts"}), Row{p_3533, over_3527} });
                }
                else {
                    {
                        const Value _table11 = ctx.get(p_3533, Value{"order"});
                        for (int _index12 = 1;; ++_index12) {
                            const Value _entry10 = ctx.get(_table11, Value{_index12});
                            if (_entry10.isNil()) break;
                            Value n_3535 = Value{_index12};
                            Value ch_3536 = _entry10;
                            if ((ctx.get(ch_3536, Value{"attach"})).truth()) {
                                const auto _values13 = Row{ctx.get(over_3527, ctx.get(ch_3536, Value{"attach"})), ctx.get(ctx.get(ctx.get(p_3533, Value{"chains"}), n_3535), Value{"attachSample"})};
                                Value src_3537 = _values13[0];
                                Value dst_3538 = _values13[1];
                                {
                                    double _index14 = 1.0;
                                    const double _limit15 = 7.0;
                                    for (; _index14 <= _limit15; ++_index14) {
                                        Value i_3539 = Value{_index14};
                                        put(ctx, { dst_3538, i_3539, ctx.get(src_3537, i_3539) });
                                    }
                                }
                            }
                        }
                    }
                }
            }
            {
                double _index17 = 1.0;
                const double _limit18 = static_cast<double>(ctx.length(ctx.get(p_3533, Value{"order"})));
                for (; _index17 <= _limit18; ++_index17) {
                    Value ordinal_3540 = Value{_index17};
                    Value n_3541 = ([&] { const Value _operand20 = ([&] { const Value _operand21 = ctx.get(p_3533, Value{"garmentOrder"}); return _operand21.truth() ? ctx.get(ctx.get(p_3533, Value{"garmentOrder"}), ordinal_3540) : _operand21; }()); return !_operand20.truth() ? ordinal_3540 : _operand20; }());
                    const auto _values22 = Row{ctx.get(ctx.get(p_3533, Value{"order"}), n_3541), ctx.get(ctx.get(p_3533, Value{"chains"}), n_3541)};
                    Value ch_3542 = _values22[0];
                    Value states_3543 = _values22[1];
                    if ((((ctx.get(ch_3542, Value{"attach"})).truth() && !((reset_3528).truth())) && (ctx.get(ctx.get(p_3533, Value{"def"}), Value{"nested"})).truth())) {
                        if ((ctx.global("IASPalChainKernels")).truth()) {
                            call(ctx, { ctx.get(ctx.global("IASPalChainKernels"), Value{"displayReframe"}), Row{ch_3542, states_3543, over_3527} });
                        }
                        else {
                            const auto _values23 = Row{ctx.get(states_3543, Value{"attachSample"}), ctx.get(over_3527, ctx.get(ch_3542, Value{"attach"}))};
                            Value src_3544 = _values23[0];
                            Value dst_3545 = _values23[1];
                            Value delta_3546 = frameDelta_2365_103(ctx, Row{ctx.get(states_3543, Value{"delta"}), src_3544, dst_3545})[0];
                            {
                                double _index24 = (([&] { const Value _operand27 = ([&] { const Value _operand28 = ctx.get(ch_3542, Value{"root_swing"}); return _operand28.truth() ? Value{1.0} : _operand28; }()); return !_operand27.truth() ? Value{2.0} : _operand27; }())).number();
                                const double _limit25 = static_cast<double>(ctx.length(ctx.get(ch_3542, Value{"j"})));
                                for (; _index24 <= _limit25; ++_index24) {
                                    Value i_3547 = Value{_index24};
                                    Value shown_3548 = ctx.get(over_3527, ctx.get(ctx.get(ctx.get(ctx.get(ch_3542, Value{"j"}), i_3547), Value{1.0}), Value{1.0}));
                                    if ((ctx.get(shown_3548, Value{4.0})).truth()) {
                                        reframe_2359_102(ctx, Row{shown_3548, shown_3548, src_3544, dst_3545, delta_3546});
                                    }
                                    else {
                                        const auto _values29 = rotate_544_28(ctx, Row{delta_3546, Value{((ctx.get(shown_3548, Value{1.0})).number() - (ctx.get(src_3544, Value{1.0})).number())}, Value{((ctx.get(shown_3548, Value{2.0})).number() - (ctx.get(src_3544, Value{2.0})).number())}, Value{((ctx.get(shown_3548, Value{3.0})).number() - (ctx.get(src_3544, Value{3.0})).number())}});
                                        Value x_3549 = _values29[0];
                                        Value y_3550 = _values29[1];
                                        Value z_3551 = _values29[2];
                                        {
                                            const Value _table30 = shown_3548;
                                            const Value _key31 = Value{1.0};
                                            const Value _table32 = shown_3548;
                                            const Value _key33 = Value{2.0};
                                            const Value _table34 = shown_3548;
                                            const Value _key35 = Value{3.0};
                                            const auto _values36 = Row{Value{((ctx.get(dst_3545, Value{1.0})).number() + (x_3549).number())}, Value{((ctx.get(dst_3545, Value{2.0})).number() + (y_3550).number())}, Value{((ctx.get(dst_3545, Value{3.0})).number() + (z_3551).number())}};
                                            ctx.set(_table34, _key35, _values36[2]);
                                            ctx.set(_table32, _key33, _values36[1]);
                                            ctx.set(_table30, _key31, _values36[0]);
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (((ctx.get(states_3543, Value{"contact"})).truth() && !((ctx.get(states_3543, Value{"borrowed"})).truth()))) {
                        Value target_3552 = Value{};
                        if (((ctx.get(p_3533, Value{"streamTargets"})).truth() && (ctx.get(states_3543, Value{"stream"})).truth())) {
                            target_3552 = ctx.get(p_3533, Value{"streamTargets"});
                            put(ctx, { states_3543, Value{"garmentFrames"}, target_3552 });
                        }
                        else if ((garment_3531).truth()) {
                            target_3552 = call(ctx, { ctx.get(garment_3531, Value{"chain"}), Row{states_3543} })[0];
                            {
                                const Value _table38 = ctx.get(ch_3542, Value{"j"});
                                for (int _index39 = 1;; ++_index39) {
                                    const Value _entry37 = ctx.get(_table38, Value{_index39});
                                    if (_entry37.isNil()) break;
                                    Value __3553 = Value{_index39};
                                    Value joint_3554 = _entry37;
                                    call(ctx, { ctx.get(garment_3531, Value{"joint"}), Row{ctx.get(ctx.get(joint_3554, Value{1.0}), Value{1.0}), Value{true}} });
                                }
                            }
                        }
                        else {
                            target_3552 = branchPose_2374_105(ctx, Row{ch_3542, states_3543, poses_3526, over_3527})[0];
                        }
                        Value fixed_3555 = ([&] { const Value _operand40 = ([&] { const Value _operand41 = ([&] { const Value _operand42 = ([&] { const Value _operand43 = Value{!((garment_3531).truth())}; return !_operand43.truth() ? ctx.get(states_3543, Value{"stream"}) : _operand43; }()); return _operand42.truth() ? synced_3534 : _operand42; }()); return _operand41.truth() ? Value{!((ctx.get(ctx.get(ctx.get(synced_3534, Value{"chains"}), n_3541), Value{"borrowed"})).truth())} : _operand41; }()); return _operand40.truth() ? ctx.get(ctx.get(synced_3534, Value{"chains"}), n_3541) : _operand40; }());
                        Value tailBias_3556 = tailWeight_3975_147(ctx, Row{p_3533, states_3543, ch_3542, target_3552, dt_3530, reset_3528}, abs_25, max_23, min_24)[0];
                        if ((ctx.global("IASPalChainKernels")).truth()) {
                            call(ctx, { ctx.get(ctx.global("IASPalChainKernels"), Value{"displaySeed"}), Row{ch_3542, states_3543, target_3552, over_3527, fixed_3555, reset_3528, tailBias_3556} });
                        }
                        else {
                            {
                                const Value _table45 = ctx.get(ch_3542, Value{"j"});
                                for (int _index46 = 1;; ++_index46) {
                                    const Value _entry44 = ctx.get(_table45, Value{_index46});
                                    if (_entry44.isNil()) break;
                                    Value i_3557 = Value{_index46};
                                    Value j_3558 = _entry44;
                                    Value k_3559 = ctx.get(states_3543, i_3557);
                                    remember_2567_111(ctx, Row{k_3559});
                                    Value node_3560 = ctx.get(ctx.get(j_3558, Value{1.0}), Value{1.0});
                                    Value shown_3561 = ([&] { const Value _operand47 = ctx.get(over_3527, node_3560); return !_operand47.truth() ? ctx.get(target_3552, node_3560) : _operand47; }());
                                    const auto _values48 = Row{ctx.get(shown_3561, Value{1.0}), ctx.get(shown_3561, Value{2.0}), ctx.get(shown_3561, Value{3.0})};
                                    Value x_3562 = _values48[0];
                                    Value y_3563 = _values48[1];
                                    Value z_3564 = _values48[2];
                                    if ((((Value{1.0} < i_3557) && !((reset_3528).truth())) && (ctx.get(k_3559, Value{"requestX"})).truth())) {
                                        put(ctx, { k_3559, Value{1.0}, Value{((x_3562).number() + (((ctx.get(k_3559, Value{1.0})).number() - (ctx.get(k_3559, Value{"requestX"})).number()) / 3.0))} });
                                        put(ctx, { k_3559, Value{2.0}, Value{((y_3563).number() + (((ctx.get(k_3559, Value{2.0})).number() - (ctx.get(k_3559, Value{"requestY"})).number()) / 3.0))} });
                                        put(ctx, { k_3559, Value{3.0}, Value{((z_3564).number() + (((ctx.get(k_3559, Value{3.0})).number() - (ctx.get(k_3559, Value{"requestZ"})).number()) / 3.0))} });
                                    }
                                    else {
                                        {
                                            const Value _table49 = k_3559;
                                            const Value _key50 = Value{1.0};
                                            const Value _table51 = k_3559;
                                            const Value _key52 = Value{2.0};
                                            const Value _table53 = k_3559;
                                            const Value _key54 = Value{3.0};
                                            const auto _values55 = Row{x_3562, y_3563, z_3564};
                                            ctx.set(_table53, _key54, _values55[2]);
                                            ctx.set(_table51, _key52, _values55[1]);
                                            ctx.set(_table49, _key50, _values55[0]);
                                        }
                                    }
                                    if (((Value{0.0} < tailBias_3556) && (Value{1.0} < i_3557))) {
                                        Value goal_3565 = ctx.get(target_3552, node_3560);
                                        Value weight_3566 = Value{((tailBias_3556).number() * ((i_3557).number() - 1.0))};
                                        if ((i_3557 == Value{static_cast<double>(ctx.length(ctx.get(ch_3542, Value{"j"})))})) {
                                            weight_3566 = Value{((weight_3566).number() * .5)};
                                        }
                                        put(ctx, { k_3559, Value{1.0}, Value{((ctx.get(k_3559, Value{1.0})).number() + (((ctx.get(goal_3565, Value{1.0})).number() - (ctx.get(k_3559, Value{1.0})).number()) * (weight_3566).number()))} });
                                        put(ctx, { k_3559, Value{2.0}, Value{((ctx.get(k_3559, Value{2.0})).number() + (((ctx.get(goal_3565, Value{2.0})).number() - (ctx.get(k_3559, Value{2.0})).number()) * (weight_3566).number()))} });
                                        put(ctx, { k_3559, Value{3.0}, Value{((ctx.get(k_3559, Value{3.0})).number() + (((ctx.get(goal_3565, Value{3.0})).number() - (ctx.get(k_3559, Value{3.0})).number()) * (weight_3566).number()))} });
                                    }
                                    {
                                        const Value _table56 = k_3559;
                                        const Value _key57 = Value{"requestX"};
                                        const Value _table58 = k_3559;
                                        const Value _key59 = Value{"requestY"};
                                        const Value _table60 = k_3559;
                                        const Value _key61 = Value{"requestZ"};
                                        const auto _values62 = Row{x_3562, y_3563, z_3564};
                                        ctx.set(_table60, _key61, _values62[2]);
                                        ctx.set(_table58, _key59, _values62[1]);
                                        ctx.set(_table56, _key57, _values62[0]);
                                    }
                                    if (((Value{1.0} < i_3557) && !((reset_3528).truth()))) {
                                        put(ctx, { k_3559, Value{"animation"}, ([&] { const Value _operand63 = ([&] { const Value _operand64 = Value{!((ctx.get(ch_3542, Value{"attach"})).truth())}; return _operand64.truth() ? fixed_3555 : _operand64; }()); return _operand63.truth() ? ctx.get(fixed_3555, i_3557) : _operand63; }()) });
                                        if (!((ctx.get(k_3559, Value{"animation"})).truth())) {
                                            call(ctx, { edgeFrame_1721->value, Row{k_3559, j_3558, ctx.get(target_3552, ctx.get(ctx.get(ctx.get(ctx.get(ch_3542, Value{"j"}), Value{((i_3557).number() - 1.0)}), Value{1.0}), Value{1.0})), ctx.get(target_3552, node_3560)} });
                                        }
                                    }
                                }
                            }
                        }
                        if (!((reset_3528).truth())) {
                            call(ctx, { fitChain_1770->value, Row{ch_3542, states_3543, Value{2.0}} });
                            if (((ctx.get(states_3543, Value{"stream"})).truth() && !((ctx.get(p_3533, Value{"pointProfile"})).truth()))) {
                                resolveStripPoints_5217_182(ctx, Row{ch_3542, states_3543, p_3533, Value{false}}, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, pointPass_2218, displacePoint_2181, sqrt_22, min_24);
                            }
                            else {
                                resolveEdges_3337_134(ctx, Row{ch_3542, states_3543, p_3533, Value{false}}, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, sweptImpact_1882, pointPass_2218, displacePoint_2181, sqrt_22, min_24);
                            }
                            if ((ctx.get(p_3533, Value{"independentFrames"})).truth()) {
                                publishOffsetFrames_3883_145(ctx, Row{ch_3542, states_3543, poses_3526, over_3527, Value{2.0}}, max_23, sqrt_22);
                                put(ctx, { states_3543, Value{"dynamicWrite"}, Value{true} });
                            }
                            else if (!((ctx.get(states_3543, Value{"finalOnly"})).truth())) {
                                writeOverrides_3625_136(ctx, Row{ch_3542, states_3543, poses_3526, over_3527, ctx.get(states_3543, Value{"deferRotation"})}, sqrt_22);
                            }
                        }
                    }
                    if (((garment_3531).truth() && (!((ctx.get(states_3543, Value{"stream"})).truth()) || (ctx.get(states_3543, Value{"publishDriven"})).truth()))) {
                        publishGarment_5786_192(ctx, Row{garment_3531, ch_3542, over_3527});
                    }
                }
            }
            if (((ctx.get(p_3533, Value{"coupled"})).truth() && !((reset_3528).truth()))) {
                fitGroups_5718_191(ctx, Row{p_3533, poses_3526, over_3527, Value{false}, synced_3534}, solveOrdered_3443, sweptImpact_1882, fitChain_1770, max_23, abs_25, sqrt_22, min_24, linkProjection_669, projectDynamic_1545, stripFrames_765, dynamicEndpoints_1040, pushEdge_518, Contacts_431, coneDirection_1620, activeContacts_1918, projectImpact_1851, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, atan2_2, edgeFrame_1721);
                if ((ctx.get(p_3533, Value{"tails"})).truth()) {
                    call(ctx, { recoverTails_2648->value, Row{p_3533, poses_3526, over_3527, ([&] { const Value _operand65 = dt_3530; return !_operand65.truth() ? Value{(1.0 / 60.0)} : _operand65; }())} });
                }
            }
            else if (((reset_3528).truth() && (ctx.get(p_3533, Value{"borrowable"})).truth())) {
                {
                    const Value _table67 = ctx.get(p_3533, Value{"borrowable"});
                    for (int _index68 = 1;; ++_index68) {
                        const Value _entry66 = ctx.get(_table67, Value{_index68});
                        if (_entry66.isNil()) break;
                        Value __3567 = Value{_index68};
                        Value group_3568 = _entry66;
                        saveComponent_4728_168(ctx, Row{group_3568});
                    }
                }
            }
            if (((ctx.get(p_3533, Value{"dynamic"})).truth() && (reset_3528).truth())) {
                rememberDynamic_2163_94(ctx, Row{p_3533, over_3527}, dynamicEndpoints_1040, sqrt_22, atan2_2, min_24, max_23, abs_25);
            }
        }
    }
    return Row{over_3527};
}

// IAS reference, line 6002
Row qmul_6002_198(Context& ctx, const Row& args) {
    Value a_3571 = args[0];
    Value b_3572 = args[1];
    Value out_3573 = args[2];
    const auto _values1 = Row{ctx.get(a_3571, Value{1.0}), ctx.get(a_3571, Value{2.0}), ctx.get(a_3571, Value{3.0}), ctx.get(a_3571, Value{4.0})};
    Value x_3574 = _values1[0];
    Value y_3575 = _values1[1];
    Value z_3576 = _values1[2];
    Value w_3577 = _values1[3];
    const auto _values2 = Row{ctx.get(b_3572, Value{1.0}), ctx.get(b_3572, Value{2.0}), ctx.get(b_3572, Value{3.0}), ctx.get(b_3572, Value{4.0})};
    Value i_3578 = _values2[0];
    Value j_3579 = _values2[1];
    Value k_3580 = _values2[2];
    Value s_3581 = _values2[3];
    out_3573 = ([&] { const Value _operand3 = out_3573; return !_operand3.truth() ? ctx.table() : _operand3; }());
    {
        const Value _table4 = out_3573;
        const Value _key5 = Value{1.0};
        const Value _table6 = out_3573;
        const Value _key7 = Value{2.0};
        const Value _table8 = out_3573;
        const Value _key9 = Value{3.0};
        const Value _table10 = out_3573;
        const Value _key11 = Value{4.0};
        const auto _values12 = Row{Value{(((((w_3577).number() * (i_3578).number()) + ((x_3574).number() * (s_3581).number())) + ((y_3575).number() * (k_3580).number())) - ((z_3576).number() * (j_3579).number()))}, Value{(((((w_3577).number() * (j_3579).number()) - ((x_3574).number() * (k_3580).number())) + ((y_3575).number() * (s_3581).number())) + ((z_3576).number() * (i_3578).number()))}, Value{(((((w_3577).number() * (k_3580).number()) + ((x_3574).number() * (j_3579).number())) - ((y_3575).number() * (i_3578).number())) + ((z_3576).number() * (s_3581).number()))}, Value{(((((w_3577).number() * (s_3581).number()) - ((x_3574).number() * (i_3578).number())) - ((y_3575).number() * (j_3579).number())) - ((z_3576).number() * (k_3580).number()))}};
        ctx.set(_table10, _key11, _values12[3]);
        ctx.set(_table8, _key9, _values12[2]);
        ctx.set(_table6, _key7, _values12[1]);
        ctx.set(_table4, _key5, _values12[0]);
    }
    return Row{out_3573};
}

// IAS reference, line 6009
Row inv_6009_199(Context& ctx, const Row& args) {
    Value q_3583 = args[0];
    return Row{ctx.table(Row{Value{(-(ctx.get(q_3583, Value{1.0})).number())}, Value{(-(ctx.get(q_3583, Value{2.0})).number())}, Value{(-(ctx.get(q_3583, Value{3.0})).number())}, ctx.get(q_3583, Value{4.0})})};
}

// IAS reference, line 6010
Row transform_6010_200(Context& ctx, const Row& args) {
    Value out_3585 = args[0];
    Value px_3586 = args[1];
    Value py_3587 = args[2];
    Value pz_3588 = args[3];
    Value i_3589 = args[4];
    Value j_3590 = args[5];
    Value k_3591 = args[6];
    Value w_3592 = args[7];
    Value x_3593 = args[8];
    Value y_3594 = args[9];
    Value z_3595 = args[10];
    Value qx_3596 = args[11];
    Value qy_3597 = args[12];
    Value qz_3598 = args[13];
    Value qw_3599 = args[14];
    const auto _values1 = Row{Value{(2.0 * (((j_3590).number() * (z_3595).number()) - ((k_3591).number() * (y_3594).number())))}, Value{(2.0 * (((k_3591).number() * (x_3593).number()) - ((i_3589).number() * (z_3595).number())))}, Value{(2.0 * (((i_3589).number() * (y_3594).number()) - ((j_3590).number() * (x_3593).number())))}};
    Value a_3600 = _values1[0];
    Value b_3601 = _values1[1];
    Value c_3602 = _values1[2];
    {
        const Value _table2 = out_3585;
        const Value _key3 = Value{1.0};
        const Value _table4 = out_3585;
        const Value _key5 = Value{2.0};
        const Value _table6 = out_3585;
        const Value _key7 = Value{3.0};
        const auto _values8 = Row{Value{(((((px_3586).number() + (x_3593).number()) + ((w_3592).number() * (a_3600).number())) + ((j_3590).number() * (c_3602).number())) - ((k_3591).number() * (b_3601).number()))}, Value{(((((py_3587).number() + (y_3594).number()) + ((w_3592).number() * (b_3601).number())) + ((k_3591).number() * (a_3600).number())) - ((i_3589).number() * (c_3602).number()))}, Value{(((((pz_3588).number() + (z_3595).number()) + ((w_3592).number() * (c_3602).number())) + ((i_3589).number() * (b_3601).number())) - ((j_3590).number() * (a_3600).number()))}};
        ctx.set(_table6, _key7, _values8[2]);
        ctx.set(_table4, _key5, _values8[1]);
        ctx.set(_table2, _key3, _values8[0]);
    }
    if (!((qx_3596).truth())) {
        put(ctx, { out_3585, Value{4.0}, Value{} });
        return Row{out_3585};
    }
    {
        const Value _table9 = out_3585;
        const Value _key10 = Value{4.0};
        const Value _table11 = out_3585;
        const Value _key12 = Value{5.0};
        const Value _table13 = out_3585;
        const Value _key14 = Value{6.0};
        const Value _table15 = out_3585;
        const Value _key16 = Value{7.0};
        const auto _values17 = Row{Value{(((((w_3592).number() * (qx_3596).number()) + ((i_3589).number() * (qw_3599).number())) + ((j_3590).number() * (qz_3598).number())) - ((k_3591).number() * (qy_3597).number()))}, Value{(((((w_3592).number() * (qy_3597).number()) - ((i_3589).number() * (qz_3598).number())) + ((j_3590).number() * (qw_3599).number())) + ((k_3591).number() * (qx_3596).number()))}, Value{(((((w_3592).number() * (qz_3598).number()) + ((i_3589).number() * (qy_3597).number())) - ((j_3590).number() * (qx_3596).number())) + ((k_3591).number() * (qw_3599).number()))}, Value{(((((w_3592).number() * (qw_3599).number()) - ((i_3589).number() * (qx_3596).number())) - ((j_3590).number() * (qy_3597).number())) - ((k_3591).number() * (qz_3598).number()))}};
        ctx.set(_table15, _key16, _values17[3]);
        ctx.set(_table13, _key14, _values17[2]);
        ctx.set(_table11, _key12, _values17[1]);
        ctx.set(_table9, _key10, _values17[0]);
    }
    return Row{out_3585};
}

// IAS reference, line 6018
Row localPose_6018_201(Context& ctx, const Row& args) {
    Value out_3604 = args[0];
    Value parent_3605 = args[1];
    Value world_3606 = args[2];
    return transform_6010_200(ctx, Row{out_3604, Value{0.0}, Value{0.0}, Value{0.0}, Value{(-(ctx.get(parent_3605, Value{4.0})).number())}, Value{(-(ctx.get(parent_3605, Value{5.0})).number())}, Value{(-(ctx.get(parent_3605, Value{6.0})).number())}, ctx.get(parent_3605, Value{7.0}), Value{((ctx.get(world_3606, Value{1.0})).number() - (ctx.get(parent_3605, Value{1.0})).number())}, Value{((ctx.get(world_3606, Value{2.0})).number() - (ctx.get(parent_3605, Value{2.0})).number())}, Value{((ctx.get(world_3606, Value{3.0})).number() - (ctx.get(parent_3605, Value{3.0})).number())}, ctx.get(world_3606, Value{4.0}), ctx.get(world_3606, Value{5.0}), ctx.get(world_3606, Value{6.0}), ctx.get(world_3606, Value{7.0})});
}

// IAS reference, line 6023
Row qengine_6023_202(Context& ctx, const Row& args) {
    Value x_3608 = args[0];
    Value y_3609 = args[1];
    Value z_3610 = args[2];
    Value w_3611 = args[3];
    Value n_3612 = Value{std::sqrt((((((x_3608).number() * (x_3608).number()) + ((y_3609).number() * (y_3609).number())) + ((z_3610).number() * (z_3610).number())) + ((w_3611).number() * (w_3611).number())))};
    if ((n_3612 < Value{1e-8})) {
        return Row{ctx.table(Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}})};
    }
    return Row{ctx.table(Row{Value{((x_3608).number() / (n_3612).number())}, Value{((y_3609).number() / (n_3612).number())}, Value{((z_3610).number() / (n_3612).number())}, Value{((w_3611).number() / (n_3612).number())}})};
}

// IAS reference, line 6028
Row passivePose_6028_203(Context& ctx, const Row& args) {
    Value s_3614 = args[0];
    Value b_3615 = args[1];
    Value p_3616 = args[2];
    Value q_3617 = args[3];
    Value a_3618 = localPose_6018_201(ctx, Row{ctx.get(ctx.get(s_3614, Value{"u"}), Value{"scratch"}), ctx.get(ctx.get(ctx.get(s_3614, Value{"u"}), Value{"input"}), ctx.get(b_3615, Value{2.0})), ctx.get(ctx.get(ctx.get(s_3614, Value{"u"}), Value{"input"}), ctx.get(b_3615, Value{1.0}))})[0];
    {
        const Value _table1 = p_3616;
        const Value _key2 = Value{1.0};
        const Value _table3 = p_3616;
        const Value _key4 = Value{2.0};
        const Value _table5 = p_3616;
        const Value _key6 = Value{3.0};
        const auto _values7 = Row{ctx.get(a_3618, Value{1.0}), ctx.get(a_3618, Value{2.0}), ctx.get(a_3618, Value{3.0})};
        ctx.set(_table5, _key6, _values7[2]);
        ctx.set(_table3, _key4, _values7[1]);
        ctx.set(_table1, _key2, _values7[0]);
    }
    {
        const Value _table8 = q_3617;
        const Value _key9 = Value{1.0};
        const Value _table10 = q_3617;
        const Value _key11 = Value{2.0};
        const Value _table12 = q_3617;
        const Value _key13 = Value{3.0};
        const Value _table14 = q_3617;
        const Value _key15 = Value{4.0};
        const auto _values16 = Row{ctx.get(a_3618, Value{4.0}), ctx.get(a_3618, Value{5.0}), ctx.get(a_3618, Value{6.0}), ctx.get(a_3618, Value{7.0})};
        ctx.set(_table14, _key15, _values16[3]);
        ctx.set(_table12, _key13, _values16[2]);
        ctx.set(_table10, _key11, _values16[1]);
        ctx.set(_table8, _key9, _values16[0]);
    }
    return {};
}

// IAS reference, line 6033
Row angles_6033_204(Context& ctx, const Row& args, Cell* unpack_1, Cell* atan2_2) {
    Value q_3620 = args[0];
    Value out_3621 = args[1];
    const auto _values1 = call(ctx, { unpack_1->value, Row{q_3620} });
    Value x_3622 = _values1[0];
    Value y_3623 = _values1[1];
    Value z_3624 = _values1[2];
    Value w_3625 = _values1[3];
    Value r11_3626 = Value{(1.0 - (2.0 * (((y_3623).number() * (y_3623).number()) + ((z_3624).number() * (z_3624).number()))))};
    Value r21_3627 = Value{(2.0 * (((x_3622).number() * (y_3623).number()) + ((w_3625).number() * (z_3624).number())))};
    Value r31_3628 = Value{(2.0 * (((x_3622).number() * (z_3624).number()) - ((w_3625).number() * (y_3623).number())))};
    Value cy_3629 = Value{std::sqrt((((r11_3626).number() * (r11_3626).number()) + ((r21_3627).number() * (r21_3627).number())))};
    const auto _values2 = join({ Row{Value{std::atan2((2.0 * (((y_3623).number() * (z_3624).number()) + ((w_3625).number() * (x_3622).number()))), (1.0 - (2.0 * (((x_3622).number() * (x_3622).number()) + ((y_3623).number() * (y_3623).number())))))}, Value{std::atan2((-(r31_3628).number()), (cy_3629).number())}}, Row{Value{std::atan2((r21_3627).number(), (r11_3626).number())}} });
    Value a_3630 = _values2[0];
    Value b_3631 = _values2[1];
    Value c_3632 = _values2[2];
    if ((cy_3629 < Value{.000002})) {
        {
            const auto _values3 = Row{Value{std::atan2(((-2.0) * (((y_3623).number() * (z_3624).number()) - ((w_3625).number() * (x_3622).number()))), (1.0 - (2.0 * (((x_3622).number() * (x_3622).number()) + ((z_3624).number() * (z_3624).number())))))}, Value{0.0}};
            c_3632 = _values3[1];
            a_3630 = _values3[0];
        }
    }
    else {
        Value pi_3633 = Value{pi};
        const auto _values4 = Row{Value{((a_3630).number() + (([&] { const Value _operand5 = ([&] { const Value _operand6 = Value{(Value{0.0} < a_3630)}; return _operand6.truth() ? Value{(-pi)} : _operand6; }()); return !_operand5.truth() ? pi_3633 : _operand5; }())).number())}, Value{((([&] { const Value _operand7 = ([&] { const Value _operand8 = Value{(Value{0.0} <= b_3631)}; return _operand8.truth() ? pi_3633 : _operand8; }()); return !_operand7.truth() ? Value{(-pi)} : _operand7; }())).number() - (b_3631).number())}, Value{((c_3632).number() + (([&] { const Value _operand9 = ([&] { const Value _operand10 = Value{(Value{0.0} < c_3632)}; return _operand10.truth() ? Value{(-pi)} : _operand10; }()); return !_operand9.truth() ? pi_3633 : _operand9; }())).number())}};
        Value aa_3634 = _values4[0];
        Value bb_3635 = _values4[1];
        Value cc_3636 = _values4[2];
        if ((Value{((std::abs((aa_3634).number()) + std::abs((bb_3635).number())) + std::abs((cc_3636).number()))} < Value{((std::abs((a_3630).number()) + std::abs((b_3631).number())) + std::abs((c_3632).number()))})) {
            {
                const auto _values11 = Row{aa_3634, bb_3635, cc_3636};
                c_3632 = _values11[2];
                b_3631 = _values11[1];
                a_3630 = _values11[0];
            }
        }
    }
    out_3621 = ([&] { const Value _operand12 = out_3621; return !_operand12.truth() ? ctx.table() : _operand12; }());
    {
        const Value _table13 = out_3621;
        const Value _key14 = Value{1.0};
        const Value _table15 = out_3621;
        const Value _key16 = Value{2.0};
        const Value _table17 = out_3621;
        const Value _key18 = Value{3.0};
        const auto _values19 = join({ Row{Value{((a_3630).number() * (180.0 / pi))}, Value{((b_3631).number() * (180.0 / pi))}}, Row{Value{((c_3632).number() * (180.0 / pi))}} });
        ctx.set(_table17, _key18, _values19[2]);
        ctx.set(_table15, _key16, _values19[1]);
        ctx.set(_table13, _key14, _values19[0]);
    }
    return Row{out_3621};
}

// IAS reference, line 6048
Row curve_6048_205(Context& ctx, const Row& args) {
    Value points_3638 = args[0];
    Value x_3639 = args[1];
    Value previous_3640 = ctx.get(points_3638, Value{1.0});
    {
        const Value _table2 = points_3638;
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __3641 = Value{_index3};
            Value p_3642 = _entry1;
            if ((x_3639 <= ctx.get(p_3642, Value{1.0}))) {
                if ((p_3642 == previous_3640)) {
                    return Row{ctx.get(p_3642, Value{2.0}), ctx.get(p_3642, Value{3.0}), ctx.get(p_3642, Value{4.0})};
                }
                Value t_3643 = Value{(((x_3639).number() - (ctx.get(previous_3640, Value{1.0})).number()) / ((ctx.get(p_3642, Value{1.0})).number() - (ctx.get(previous_3640, Value{1.0})).number()))};
                return Row{Value{((ctx.get(previous_3640, Value{2.0})).number() + ((t_3643).number() * ((ctx.get(p_3642, Value{2.0})).number() - (ctx.get(previous_3640, Value{2.0})).number())))}, Value{((ctx.get(previous_3640, Value{3.0})).number() + ((t_3643).number() * ((ctx.get(p_3642, Value{3.0})).number() - (ctx.get(previous_3640, Value{3.0})).number())))}, Value{((ctx.get(previous_3640, Value{4.0})).number() + ((t_3643).number() * ((ctx.get(p_3642, Value{4.0})).number() - (ctx.get(previous_3640, Value{4.0})).number())))}};
            }
            previous_3640 = p_3642;
        }
    }
    return Row{ctx.get(previous_3640, Value{2.0}), ctx.get(previous_3640, Value{3.0}), ctx.get(previous_3640, Value{4.0})};
}

// IAS reference, line 6061
Row garmentCurve_6061_206(Context& ctx, const Row& args, Cell* unpack_1) {
    Value points_3645 = args[0];
    Value x_3646 = args[1];
    Value kind_3647 = args[2];
    Value tangents_3648 = args[3];
    if ((!((kind_3647).truth()) || (kind_3647 == Value{0.0}))) {
        return curve_6048_205(ctx, Row{points_3645, x_3646});
    }
    const auto _values1 = Row{Value{1.0}, Value{static_cast<double>(ctx.length(points_3645))}};
    Value lo_3649 = _values1[0];
    Value hi_3650 = _values1[1];
    if ((x_3646 <= ctx.get(ctx.get(points_3645, lo_3649), Value{1.0}))) {
        return call(ctx, { unpack_1->value, Row{ctx.get(points_3645, lo_3649), Value{2.0}, Value{4.0}} });
    }
    if ((ctx.get(ctx.get(points_3645, hi_3650), Value{1.0}) <= x_3646)) {
        return call(ctx, { unpack_1->value, Row{ctx.get(points_3645, hi_3650), Value{2.0}, Value{4.0}} });
    }
    while ((Value{1.0} < Value{((hi_3650).number() - (lo_3649).number())})) {
        Value mid_3651 = Value{std::floor((((hi_3650).number() + (lo_3649).number()) / 2.0))};
        if ((x_3646 < ctx.get(ctx.get(points_3645, mid_3651), Value{1.0}))) {
            hi_3650 = mid_3651;
        }
        else {
            lo_3649 = mid_3651;
        }
    }
    const auto _values2 = Row{ctx.get(points_3645, lo_3649), ctx.get(points_3645, hi_3650)};
    Value a_3652 = _values2[0];
    Value b_3653 = _values2[1];
    Value h_3654 = Value{((ctx.get(b_3653, Value{1.0})).number() - (ctx.get(a_3652, Value{1.0})).number())};
    Value t_3655 = Value{(((x_3646).number() - (ctx.get(a_3652, Value{1.0})).number()) / (h_3654).number())};
    Value eased_3656 = Value{};
    if ((kind_3647 == Value{4.0})) {
        eased_3656 = Value{((((t_3655).number() * (t_3655).number()) * (t_3655).number()) * (10.0 + ((t_3655).number() * ((6.0 * (t_3655).number()) - 15.0))))};
    }
    else {
        eased_3656 = Value{(((t_3655).number() * (t_3655).number()) * (3.0 - (2.0 * (t_3655).number())))};
    }
    if (((kind_3647 == Value{1.0}) || (kind_3647 == Value{4.0}))) {
        return Row{Value{((ctx.get(a_3652, Value{2.0})).number() + ((eased_3656).number() * ((ctx.get(b_3653, Value{2.0})).number() - (ctx.get(a_3652, Value{2.0})).number())))}, Value{((ctx.get(a_3652, Value{3.0})).number() + ((eased_3656).number() * ((ctx.get(b_3653, Value{3.0})).number() - (ctx.get(a_3652, Value{3.0})).number())))}, Value{((ctx.get(a_3652, Value{4.0})).number() + ((eased_3656).number() * ((ctx.get(b_3653, Value{4.0})).number() - (ctx.get(a_3652, Value{4.0})).number())))}};
    }
    const auto _values3 = Row{ctx.get(tangents_3648, lo_3649), ctx.get(tangents_3648, hi_3650)};
    Value m_3657 = _values3[0];
    Value n_3658 = _values3[1];
    const auto _values4 = Row{Value{(((h_3654).number() * (t_3655).number()) * square((1.0 - (t_3655).number())))}, Value{((((h_3654).number() * (t_3655).number()) * (t_3655).number()) * ((t_3655).number() - 1.0))}};
    Value left_3659 = _values4[0];
    Value right_3660 = _values4[1];
    return Row{Value{((((ctx.get(a_3652, Value{2.0})).number() + ((eased_3656).number() * ((ctx.get(b_3653, Value{2.0})).number() - (ctx.get(a_3652, Value{2.0})).number()))) + ((left_3659).number() * (ctx.get(m_3657, Value{1.0})).number())) + ((right_3660).number() * (ctx.get(n_3658, Value{1.0})).number()))}, Value{((((ctx.get(a_3652, Value{3.0})).number() + ((eased_3656).number() * ((ctx.get(b_3653, Value{3.0})).number() - (ctx.get(a_3652, Value{3.0})).number()))) + ((left_3659).number() * (ctx.get(m_3657, Value{2.0})).number())) + ((right_3660).number() * (ctx.get(n_3658, Value{2.0})).number()))}, Value{((((ctx.get(a_3652, Value{4.0})).number() + ((eased_3656).number() * ((ctx.get(b_3653, Value{4.0})).number() - (ctx.get(a_3652, Value{4.0})).number()))) + ((left_3659).number() * (ctx.get(m_3657, Value{3.0})).number())) + ((right_3660).number() * (ctx.get(n_3658, Value{3.0})).number()))}};
}

// IAS reference, line 6090
Row driverAngles_6090_207(Context& ctx, const Row& args, Cell* garmentKernels_3661, Cell* unpack_1, Cell* atan2_2) {
    Value s_3663 = args[0];
    Value input_3664 = args[1];
    Value driver_3665 = ctx.get(ctx.get(s_3663, Value{"drivers"}), input_3664);
    if ((ctx.get(driver_3665, Value{"frame"}) != ctx.get(s_3663, Value{"frame"}))) {
        Value q_3666 = ctx.get(s_3663, Value{"rotations"});
        if ((garmentKernels_3661->value).truth()) {
            put(ctx, { driver_3665, Value{"neutral"}, ([&] { const Value _operand1 = ctx.get(driver_3665, Value{"neutral"}); return !_operand1.truth() ? inv_6009_199(ctx, Row{ctx.get(input_3664, Value{3.0})})[0] : _operand1; }()) });
            put(ctx, { driver_3665, Value{"angles"}, call(ctx, { ctx.get(garmentKernels_3661->value, Value{"driverAngles"}), Row{ctx.get(q_3666, ctx.get(input_3664, Value{1.0})), ctx.get(q_3666, ctx.get(input_3664, Value{2.0})), ctx.get(driver_3665, Value{"neutral"}), ctx.get(driver_3665, Value{"angles"}), Value{1.0}} })[0] });
            put(ctx, { driver_3665, Value{"frame"}, ctx.get(s_3663, Value{"frame"}) });
            return Row{ctx.get(driver_3665, Value{"angles"})};
        }
        Value relative_3667 = ([&] { const Value _operand2 = ctx.get(driver_3665, Value{"relative"}); return !_operand2.truth() ? ctx.table() : _operand2; }());
        put(ctx, { driver_3665, Value{"relative"}, relative_3667 });
        Value parent_3668 = ctx.get(q_3666, ctx.get(input_3664, Value{2.0}));
        Value invParent_3669 = ([&] { const Value _operand3 = ctx.get(driver_3665, Value{"invParent"}); return !_operand3.truth() ? ctx.table() : _operand3; }());
        put(ctx, { driver_3665, Value{"invParent"}, invParent_3669 });
        {
            const Value _table4 = invParent_3669;
            const Value _key5 = Value{1.0};
            const Value _table6 = invParent_3669;
            const Value _key7 = Value{2.0};
            const Value _table8 = invParent_3669;
            const Value _key9 = Value{3.0};
            const Value _table10 = invParent_3669;
            const Value _key11 = Value{4.0};
            const auto _values12 = Row{Value{(-(ctx.get(parent_3668, Value{1.0})).number())}, Value{(-(ctx.get(parent_3668, Value{2.0})).number())}, Value{(-(ctx.get(parent_3668, Value{3.0})).number())}, ctx.get(parent_3668, Value{4.0})};
            ctx.set(_table10, _key11, _values12[3]);
            ctx.set(_table8, _key9, _values12[2]);
            ctx.set(_table6, _key7, _values12[1]);
            ctx.set(_table4, _key5, _values12[0]);
        }
        qmul_6002_198(ctx, Row{invParent_3669, ctx.get(q_3666, ctx.get(input_3664, Value{1.0})), relative_3667});
        put(ctx, { driver_3665, Value{"neutral"}, ([&] { const Value _operand13 = ctx.get(driver_3665, Value{"neutral"}); return !_operand13.truth() ? inv_6009_199(ctx, Row{ctx.get(input_3664, Value{3.0})})[0] : _operand13; }()) });
        put(ctx, { driver_3665, Value{"angles"}, angles_6033_204(ctx, Row{qmul_6002_198(ctx, Row{ctx.get(driver_3665, Value{"neutral"}), relative_3667, relative_3667})[0], ctx.get(driver_3665, Value{"angles"})}, unpack_1, atan2_2)[0] });
        put(ctx, { driver_3665, Value{"frame"}, ctx.get(s_3663, Value{"frame"}) });
    }
    return Row{ctx.get(driver_3665, Value{"angles"})};
}

// IAS reference, line 6113
Row mappedRotation_6113_208(Context& ctx, const Row& args) {
    Value r_3671 = args[0];
    Value first_3672 = args[1];
    Value second_3673 = args[2];
    Value interpolate_3674 = args[3];
    Value firstAxis_3675 = args[4];
    Value out_3676 = args[5];
    const auto _values1 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
    Value ax_3677 = _values1[0];
    Value ay_3678 = _values1[1];
    Value az_3679 = _values1[2];
    {
        double _index2 = (([&] { const Value _operand5 = firstAxis_3675; return !_operand5.truth() ? Value{1.0} : _operand5; }())).number();
        const double _limit3 = static_cast<double>(ctx.length(ctx.get(r_3671, Value{"axes"})));
        for (; _index2 <= _limit3; ++_index2) {
            Value i_3680 = Value{_index2};
            Value axis_3681 = ctx.get(ctx.get(r_3671, Value{"axes"}), i_3680);
            const auto _values6 = call(ctx, { interpolate_3674, Row{ctx.get(axis_3681, Value{4.0}), Value{((ctx.get(first_3672, i_3680)).number() * (ctx.get(axis_3681, Value{1.0})).number())}, ctx.get(axis_3681, Value{5.0}), ctx.get(axis_3681, Value{6.0})} });
            Value x_3682 = _values6[0];
            Value y_3683 = _values6[1];
            Value z_3684 = _values6[2];
            if ((second_3673).truth()) {
                const auto _values7 = call(ctx, { interpolate_3674, Row{ctx.get(axis_3681, Value{4.0}), Value{((ctx.get(second_3673, ctx.get(axis_3681, Value{3.0}))).number() * (ctx.get(axis_3681, Value{2.0})).number())}, ctx.get(axis_3681, Value{5.0}), ctx.get(axis_3681, Value{6.0})} });
                Value u_3685 = _values7[0];
                Value v_3686 = _values7[1];
                Value w_3687 = _values7[2];
                if ((ctx.get(r_3671, Value{"mode"}) == Value{1.0})) {
                    {
                        const auto _values8 = join({ Row{Value{std::max((x_3682).number(), (u_3685).number())}, Value{std::max((y_3683).number(), (v_3686).number())}}, Row{Value{std::max((z_3684).number(), (w_3687).number())}} });
                        z_3684 = _values8[2];
                        y_3683 = _values8[1];
                        x_3682 = _values8[0];
                    }
                }
                else if ((ctx.get(r_3671, Value{"mode"}) == Value{3.0})) {
                    x_3682 = Value{std::max((-180.0), std::min(180.0, ((x_3682).number() + (u_3685).number())))};
                    y_3683 = Value{std::max((-180.0), std::min(180.0, ((y_3683).number() + (v_3686).number())))};
                    z_3684 = Value{std::max((-180.0), std::min(180.0, ((z_3684).number() + (w_3687).number())))};
                }
                else {
                    {
                        const auto _values9 = join({ Row{Value{std::min((x_3682).number(), (u_3685).number())}, Value{std::min((y_3683).number(), (v_3686).number())}}, Row{Value{std::min((z_3684).number(), (w_3687).number())}} });
                        z_3684 = _values9[2];
                        y_3683 = _values9[1];
                        x_3682 = _values9[0];
                    }
                }
            }
            {
                const auto _values10 = Row{Value{((ax_3677).number() + (x_3682).number())}, Value{((ay_3678).number() + (y_3683).number())}, Value{((az_3679).number() + (z_3684).number())}};
                az_3679 = _values10[2];
                ay_3678 = _values10[1];
                ax_3677 = _values10[0];
            }
        }
    }
    {
        const auto _values11 = Row{Value{(((ax_3677).number() * (pi / 180.0)) * .5)}, Value{(((ay_3678).number() * (pi / 180.0)) * .5)}, Value{(((az_3679).number() * (pi / 180.0)) * .5)}};
        az_3679 = _values11[2];
        ay_3678 = _values11[1];
        ax_3677 = _values11[0];
    }
    const auto _values12 = join({ Row{Value{std::sin((ax_3677).number())}}, Row{Value{std::cos((ax_3677).number())}} });
    Value sx_3688 = _values12[0];
    Value cx_3689 = _values12[1];
    const auto _values13 = join({ Row{Value{std::sin((ay_3678).number())}}, Row{Value{std::cos((ay_3678).number())}} });
    Value sy_3690 = _values13[0];
    Value cy_3691 = _values13[1];
    const auto _values14 = join({ Row{Value{std::sin((az_3679).number())}}, Row{Value{std::cos((az_3679).number())}} });
    Value sz_3692 = _values14[0];
    Value cz_3693 = _values14[1];
    const auto _values15 = Row{Value{((-(sz_3692).number()) * (sy_3690).number())}, Value{((cz_3693).number() * (sy_3690).number())}, Value{((sz_3692).number() * (cy_3691).number())}, Value{((cz_3693).number() * (cy_3691).number())}};
    Value i_3694 = _values15[0];
    Value j_3695 = _values15[1];
    Value k_3696 = _values15[2];
    Value s_3697 = _values15[3];
    const auto _values16 = Row{Value{(((s_3697).number() * (sx_3688).number()) + ((i_3694).number() * (cx_3689).number()))}, Value{(((j_3695).number() * (cx_3689).number()) + ((k_3696).number() * (sx_3688).number()))}, Value{(((-(j_3695).number()) * (sx_3688).number()) + ((k_3696).number() * (cx_3689).number()))}, Value{(((s_3697).number() * (cx_3689).number()) - ((i_3694).number() * (sx_3688).number()))}};
    Value x_3698 = _values16[0];
    Value y_3699 = _values16[1];
    Value z_3700 = _values16[2];
    Value w_3701 = _values16[3];
    Value t_3702 = ([&] { const Value _operand17 = ctx.get(r_3671, Value{"influence"}); return !_operand17.truth() ? Value{1.0} : _operand17; }());
    if ((t_3702 < Value{1.0})) {
        Value sign_3703 = ([&] { const Value _operand18 = ([&] { const Value _operand19 = Value{(w_3701 < Value{0.0})}; return _operand19.truth() ? Value{(-1.0)} : _operand19; }()); return !_operand18.truth() ? Value{1.0} : _operand18; }());
        Value a_3704 = Value{std::acos(std::min(1.0, std::abs((w_3701).number())))};
        if ((a_3704 < Value{1e-8})) {
            {
                const auto _values20 = Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}};
                w_3701 = _values20[3];
                z_3700 = _values20[2];
                y_3699 = _values20[1];
                x_3698 = _values20[0];
            }
        }
        else {
            Value scale_3705 = Value{(((sign_3703).number() * std::sin(((t_3702).number() * (a_3704).number()))) / std::sin((a_3704).number()))};
            {
                const auto _values21 = join({ Row{Value{((scale_3705).number() * (x_3698).number())}, Value{((scale_3705).number() * (y_3699).number())}, Value{((scale_3705).number() * (z_3700).number())}}, Row{Value{std::cos(((t_3702).number() * (a_3704).number()))}} });
                w_3701 = _values21[3];
                z_3700 = _values21[2];
                y_3699 = _values21[1];
                x_3698 = _values21[0];
            }
        }
    }
    out_3676 = ([&] { const Value _operand22 = out_3676; return !_operand22.truth() ? ctx.table() : _operand22; }());
    {
        const Value _table23 = out_3676;
        const Value _key24 = Value{1.0};
        const Value _table25 = out_3676;
        const Value _key26 = Value{2.0};
        const Value _table27 = out_3676;
        const Value _key28 = Value{3.0};
        const Value _table29 = out_3676;
        const Value _key30 = Value{4.0};
        const auto _values31 = Row{x_3698, y_3699, z_3700, w_3701};
        ctx.set(_table29, _key30, _values31[3]);
        ctx.set(_table27, _key28, _values31[2]);
        ctx.set(_table25, _key26, _values31[1]);
        ctx.set(_table23, _key24, _values31[0]);
    }
    return Row{out_3676};
}

// IAS reference, line 6154
Row ruleRotation_6154_209(Context& ctx, const Row& args, Cell* garmentKernels_3661, Cell* garmentCurve_3644, Cell* unpack_1, Cell* atan2_2) {
    Value s_3707 = args[0];
    Value r_3708 = args[1];
    const auto _values1 = Row{driverAngles_6090_207(ctx, Row{s_3707, ctx.get(ctx.get(r_3708, Value{"inputs"}), Value{1.0})}, garmentKernels_3661, unpack_1, atan2_2)[0], ([&] { const Value _operand2 = ctx.get(ctx.get(r_3708, Value{"inputs"}), Value{2.0}); return _operand2.truth() ? driverAngles_6090_207(ctx, Row{s_3707, ctx.get(ctx.get(r_3708, Value{"inputs"}), Value{2.0})}, garmentKernels_3661, unpack_1, atan2_2)[0] : _operand2; }())};
    Value first_3709 = _values1[0];
    Value second_3710 = _values1[1];
    if ((garmentKernels_3661->value).truth()) {
        put(ctx, { s_3707, Value{"nativeRules"}, ([&] { const Value _operand3 = ctx.get(s_3707, Value{"nativeRules"}); return !_operand3.truth() ? ctx.table() : _operand3; }()) });
        Value apply_3711 = ctx.get(ctx.get(s_3707, Value{"nativeRules"}), r_3708);
        if (!((apply_3711).truth())) {
            apply_3711 = call(ctx, { ctx.get(garmentKernels_3661->value, Value{"bindRule"}), Row{r_3708, Value{(ctx.get(s_3707, Value{"interpolate"}) == garmentCurve_3644->value)}} })[0];
            put(ctx, { ctx.get(s_3707, Value{"nativeRules"}), r_3708, apply_3711 });
        }
        return call(ctx, { apply_3711, Row{first_3709, second_3710, ctx.get(s_3707, Value{"ruleScratch"})} });
    }
    return mappedRotation_6113_208(ctx, Row{r_3708, first_3709, second_3710, ctx.get(s_3707, Value{"interpolate"}), Value{}, ctx.get(s_3707, Value{"ruleScratch"})});
}

// IAS reference, line 6167
Row compose_6167_210(Context& ctx, const Row& args) {
    Value out_3713 = args[0];
    Value parent_3714 = args[1];
    Value p_3715 = args[2];
    Value q_3716 = args[3];
    return transform_6010_200(ctx, Row{out_3713, ctx.get(parent_3714, Value{1.0}), ctx.get(parent_3714, Value{2.0}), ctx.get(parent_3714, Value{3.0}), ctx.get(parent_3714, Value{4.0}), ctx.get(parent_3714, Value{5.0}), ctx.get(parent_3714, Value{6.0}), ctx.get(parent_3714, Value{7.0}), ctx.get(p_3715, Value{1.0}), ctx.get(p_3715, Value{2.0}), ctx.get(p_3715, Value{3.0}), ctx.get(q_3716, Value{1.0}), ctx.get(q_3716, Value{2.0}), ctx.get(q_3716, Value{3.0}), ctx.get(q_3716, Value{4.0})});
}

// IAS reference, line 6173
Row poseGroups_6173_211(Context& ctx, const Row& args) {
    Value def_3718 = args[0];
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value groups_3719 = _values1[0];
    Value owners_3720 = _values1[1];
    {
        const Value _table3 = ctx.get(def_3718, Value{"sources"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __3721 = Value{_index4};
            Value node_3722 = _entry2;
            if (!((ctx.get(owners_3720, node_3722)).truth())) {
                Value group_3723 = ([&] { auto _table5 = ctx.table(); put(ctx, { _table5, Value{1}, node_3722 }); put(ctx, { _table5, Value{"bones"}, ctx.table() }); return _table5; }());
                put(ctx, { groups_3719, Value{(static_cast<double>(ctx.length(groups_3719)) + 1.0)}, group_3723 });
                put(ctx, { owners_3720, node_3722, group_3723 });
            }
        }
    }
    {
        const Value _table7 = ctx.get(def_3718, Value{"localBones"});
        for (int _index8 = 1;; ++_index8) {
            const Value _entry6 = ctx.get(_table7, Value{_index8});
            if (_entry6.isNil()) break;
            Value __3724 = Value{_index8};
            Value bone_3725 = _entry6;
            Value node_3726 = ctx.get(bone_3725, Value{1.0});
            Value group_3727 = ctx.get(owners_3720, ctx.get(bone_3725, Value{2.0}));
            if (((ctx.get(bone_3725, Value{5.0})).truth() || (ctx.get(bone_3725, Value{7.0})).truth())) {
                group_3727 = ([&] { auto _table9 = ctx.table(); put(ctx, { _table9, Value{"bones"}, ctx.table() }); put(ctx, { _table9, Value{"driven"}, Value{true} }); return _table9; }());
                put(ctx, { groups_3719, Value{(static_cast<double>(ctx.length(groups_3719)) + 1.0)}, group_3727 });
            }
            put(ctx, { owners_3720, node_3726, group_3727 });
            put(ctx, { group_3727, Value{(static_cast<double>(ctx.length(group_3727)) + 1.0)}, node_3726 });
            put(ctx, { ctx.get(group_3727, Value{"bones"}), Value{(static_cast<double>(ctx.length(ctx.get(group_3727, Value{"bones"}))) + 1.0)}, bone_3725 });
        }
    }
    return Row{groups_3719};
}

// IAS reference, line 6197
Row selectPoseGroups_6197_212(Context& ctx, const Row& args) {
    Value groups_3729 = args[0];
    Value omit_3730 = args[1];
    Value selected_3731 = ctx.table();
    {
        const Value _table2 = groups_3729;
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __3732 = Value{_index3};
            Value group_3733 = _entry1;
            Value keep_3734 = ([&] { auto _table4 = ctx.table(); put(ctx, { _table4, Value{"bones"}, ctx.table() }); put(ctx, { _table4, Value{"driven"}, ctx.get(group_3733, Value{"driven"}) }); return _table4; }());
            if (!((ctx.get(group_3733, Value{"driven"})).truth())) {
                put(ctx, { keep_3734, Value{1.0}, ctx.get(group_3733, Value{1.0}) });
            }
            {
                const Value _table6 = ctx.get(group_3733, Value{"bones"});
                for (int _index7 = 1;; ++_index7) {
                    const Value _entry5 = ctx.get(_table6, Value{_index7});
                    if (_entry5.isNil()) break;
                    Value __3735 = Value{_index7};
                    Value b_3736 = _entry5;
                    if (!((ctx.get(omit_3730, ctx.get(b_3736, Value{1.0}))).truth())) {
                        put(ctx, { keep_3734, Value{(static_cast<double>(ctx.length(keep_3734)) + 1.0)}, ctx.get(b_3736, Value{1.0}) });
                        put(ctx, { ctx.get(keep_3734, Value{"bones"}), Value{(static_cast<double>(ctx.length(ctx.get(keep_3734, Value{"bones"}))) + 1.0)}, b_3736 });
                    }
                }
            }
            if ((Value{0.0} < Value{static_cast<double>(ctx.length(keep_3734))})) {
                put(ctx, { selected_3731, Value{(static_cast<double>(ctx.length(selected_3731)) + 1.0)}, keep_3734 });
            }
        }
    }
    return Row{selected_3731};
}

// IAS reference, line 6215
Row reserveSubsteps_6215_213(Context& ctx, const Row& args) {
    Value s_3738 = args[0];
    Value live_3739 = args[1];
    Value raw_3740 = ctx.table();
    {
        const Value _table2 = ctx.get(s_3738, Value{"samples"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __3741 = Value{_index3};
            Value sample_3742 = _entry1;
            if (((((sample_3742 == ctx.get(s_3738, Value{"previous"})) || (sample_3742 == ctx.get(s_3738, Value{"lastFixed"}))) || (sample_3742 == live_3739)) || (ctx.get(s_3738, Value{"subB"})).truth())) {
                put(ctx, { raw_3740, Value{(static_cast<double>(ctx.length(raw_3740)) + 1.0)}, sample_3742 });
            }
            else if (!((ctx.get(s_3738, Value{"subA"})).truth())) {
                put(ctx, { s_3738, Value{"subA"}, sample_3742 });
            }
            else {
                put(ctx, { s_3738, Value{"subB"}, sample_3742 });
            }
        }
    }
    {
        const Value _table4 = s_3738;
        const Value _key5 = Value{"samples"};
        const Value _table6 = s_3738;
        const Value _key7 = Value{"warmSlot"};
        const auto _values8 = Row{raw_3740, Value{}};
        ctx.set(_table6, _key7, _values8[1]);
        ctx.set(_table4, _key5, _values8[0]);
    }
    return {};
}

// IAS reference, line 6229
Row sharedSources_6229_214(Context& ctx, const Row& args) {
    Value s_3744 = args[0];
    Value scope_3745 = args[1];
    Value sources_3746 = ctx.get(s_3744, Value{"sourceNames"});
    if (!((sources_3746).truth())) {
        sources_3746 = ctx.table();
        Value names_3747 = ctx.table();
        {
            const Value _table2 = ctx.get(ctx.get(s_3744, Value{"def"}), Value{"localBones"});
            for (int _index3 = 1;; ++_index3) {
                const Value _entry1 = ctx.get(_table2, Value{_index3});
                if (_entry1.isNil()) break;
                Value __3748 = Value{_index3};
                Value bone_3749 = _entry1;
                put(ctx, { names_3747, ctx.get(bone_3749, Value{1.0}), ctx.get(bone_3749, Value{6.0}) });
            }
        }
        Value link_3750 = ctx.get(ctx.get(ctx.get(s_3744, Value{"def"}), Value{"links"}), Value{1.0});
        Value left_3751 = ctx.get(names_3747, ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(s_3744, Value{"def"}), Value{"chains"}), ctx.get(link_3750, Value{1.0})), Value{"j"}), Value{2.0}), Value{1.0}), Value{1.0}));
        Value right_3752 = ctx.get(names_3747, ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(s_3744, Value{"def"}), Value{"chains"}), ctx.get(link_3750, Value{2.0})), Value{"j"}), Value{2.0}), Value{1.0}), Value{1.0}));
        if ((!((left_3751).truth()) || !((right_3752).truth()))) {
            put(ctx, { s_3744, Value{"sourceNames"}, sources_3746 });
            return Row{};
        }
        Value prefix_3753 = concat(ctx, { Value{static_cast<double>(ctx.length(left_3751))}, concat(ctx, { Value{"/"}, concat(ctx, { left_3751, concat(ctx, { Value{static_cast<double>(ctx.length(right_3752))}, concat(ctx, { Value{"/"}, concat(ctx, { right_3752, Value{"/"} }) }) }) }) }) });
        {
            const Value _table5 = ctx.get(ctx.get(s_3744, Value{"def"}), Value{"guards"});
            for (int _index6 = 1;; ++_index6) {
                const Value _entry4 = ctx.get(_table5, Value{_index6});
                if (_entry4.isNil()) break;
                Value __3754 = Value{_index6};
                Value entry_3755 = _entry4;
                if (!((ctx.get(names_3747, ctx.get(entry_3755, Value{1.0}))).truth())) {
                    put(ctx, { sources_3746, ctx.get(entry_3755, Value{1.0}), concat(ctx, { prefix_3753, ctx.get(entry_3755, Value{2.0}) }) });
                }
            }
        }
        {
            const Value _table7 = s_3744;
            const Value _key8 = Value{"sourceNames"};
            const Value _table9 = s_3744;
            const Value _key10 = Value{"rawSources"};
            const auto _values11 = Row{sources_3746, ctx.table()};
            ctx.set(_table9, _key10, _values11[1]);
            ctx.set(_table7, _key8, _values11[0]);
        }
    }
    put(ctx, { scope_3745, Value{"animation"}, ([&] { const Value _operand12 = ctx.get(scope_3745, Value{"animation"}); return !_operand12.truth() ? ctx.table() : _operand12; }()) });
    return Row{sources_3746, ctx.get(scope_3745, Value{"animation"})};
}

// IAS reference, line 6256
Row samePosition_6256_215(Context& ctx, const Row& args) {
    Value a_3757 = args[0];
    Value b_3758 = args[1];
    Value delta_3759 = Value{std::abs(((a_3757).number() - (b_3758).number()))};
    return Row{([&] { const Value _operand1 = Value{(delta_3759 <= Value{1e-6})}; return !_operand1.truth() ? ([&] { const Value _operand2 = Value{(delta_3759 <= Value{1e-4})}; return _operand2.truth() ? Value{(delta_3759 <= Value{(std::abs((a_3757).number()) * std::pow(2.0, (-22.0)))})} : _operand2; }()) : _operand1; }())};
}

// IAS reference, line 6260
Row sample_6260_216(Context& ctx, const Row& args, Cell* unpack_1, Cell* garmentKernels_3661, Cell* garmentCurve_3644, Cell* atan2_2) {
    Value s_3761 = args[0];
    Value scope_3762 = args[1];
    Value poses_3763 = Value{};
    Value warm_3764 = ctx.get(s_3761, Value{"warmSlot"});
    if ((warm_3764).truth()) {
        poses_3763 = ctx.get(ctx.get(s_3761, Value{"samples"}), warm_3764);
    }
    if (((!((poses_3763).truth()) || (poses_3763 == ctx.get(s_3761, Value{"previous"}))) || (poses_3763 == ctx.get(s_3761, Value{"lastFixed"})))) {
        {
            double _index1 = 1.0;
            const double _limit2 = static_cast<double>(ctx.length(ctx.get(s_3761, Value{"samples"})));
            for (; _index1 <= _limit2; ++_index1) {
                Value i_3765 = Value{_index1};
                Value buffer_3766 = ctx.get(ctx.get(s_3761, Value{"samples"}), i_3765);
                if (((buffer_3766 != ctx.get(s_3761, Value{"previous"})) && (buffer_3766 != ctx.get(s_3761, Value{"lastFixed"})))) {
                    poses_3763 = buffer_3766;
                    break;
                }
            }
        }
    }
    put(ctx, { s_3761, Value{"frame"}, Value{((ctx.get(s_3761, Value{"frame"})).number() + 1.0)} });
    Value previous_3767 = ctx.get(s_3761, Value{"previous"});
    Value stationary_3768 = ([&] { const Value _operand4 = Value{(previous_3767 != Value{})}; return _operand4.truth() ? Value{!((ctx.get(s_3761, Value{"passive"})).truth())} : _operand4; }());
    Value inputs_3769 = ctx.get(s_3761, Value{"sampledInputs"});
    Value capture_3770 = ([&] { const Value _operand5 = inputs_3769; return _operand5.truth() ? ctx.get(inputs_3769, Value{"capture"}) : _operand5; }());
    Value names_3771 = Value{};
    Value animation_3772 = Value{};
    if ((((((scope_3762).truth() && (ctx.get(scope_3762, Value{"components"})).truth()) && (ctx.get(ctx.get(s_3761, Value{"def"}), Value{"links"})).truth()) && (ctx.get(ctx.get(ctx.get(s_3761, Value{"def"}), Value{"links"}), Value{1.0})).truth()) && !((ctx.get(ctx.get(s_3761, Value{"def"}), Value{"dynamic"})).truth()))) {
        {
            const auto _values6 = sharedSources_6229_214(ctx, Row{s_3761, scope_3762});
            animation_3772 = _values6[1];
            names_3771 = _values6[0];
        }
    }
    {
        const Value _table8 = ([&] { const Value _operand10 = ctx.get(s_3761, Value{"sampleSources"}); return !_operand10.truth() ? ctx.get(ctx.get(s_3761, Value{"def"}), Value{"sources"}) : _operand10; }());
        for (int _index9 = 1;; ++_index9) {
            const Value _entry7 = ctx.get(_table8, Value{_index9});
            if (_entry7.isNil()) break;
            Value __3773 = Value{_index9};
            Value n_3774 = _entry7;
            Value v_3775 = ([&] { const Value _operand11 = ctx.get(poses_3763, n_3774); return !_operand11.truth() ? ctx.table() : _operand11; }());
            Value input_3776 = ([&] { const Value _operand12 = inputs_3769; return _operand12.truth() ? ctx.get(inputs_3769, n_3774) : _operand12; }());
            if ((input_3776).truth()) {
                {
                    const Value _table13 = v_3775;
                    const Value _key14 = Value{1.0};
                    const Value _table15 = v_3775;
                    const Value _key16 = Value{2.0};
                    const Value _table17 = v_3775;
                    const Value _key18 = Value{3.0};
                    const auto _values19 = Row{ctx.get(input_3776, Value{1.0}), ctx.get(input_3776, Value{2.0}), ctx.get(input_3776, Value{3.0})};
                    ctx.set(_table17, _key18, _values19[2]);
                    ctx.set(_table15, _key16, _values19[1]);
                    ctx.set(_table13, _key14, _values19[0]);
                }
                {
                    const Value _table20 = v_3775;
                    const Value _key21 = Value{4.0};
                    const Value _table22 = v_3775;
                    const Value _key23 = Value{5.0};
                    const Value _table24 = v_3775;
                    const Value _key25 = Value{6.0};
                    const Value _table26 = v_3775;
                    const Value _key27 = Value{7.0};
                    const auto _values28 = Row{ctx.get(input_3776, Value{4.0}), ctx.get(input_3776, Value{5.0}), ctx.get(input_3776, Value{6.0}), ctx.get(input_3776, Value{7.0})};
                    ctx.set(_table26, _key27, _values28[3]);
                    ctx.set(_table24, _key25, _values28[2]);
                    ctx.set(_table22, _key23, _values28[1]);
                    ctx.set(_table20, _key21, _values28[0]);
                }
            }
            else {
                {
                    double _index29 = 1.0;
                    const double _limit30 = 7.0;
                    for (; _index29 <= _limit30; ++_index29) {
                        Value k_3777 = Value{_index29};
                        put(ctx, { v_3775, k_3777, ctx.get(ctx.get(ctx.get(ctx.get(s_3761, Value{"u"}), Value{"input"}), n_3774), k_3777) });
                    }
                }
            }
            Value name_3778 = ([&] { const Value _operand32 = names_3771; return _operand32.truth() ? ctx.get(names_3771, n_3774) : _operand32; }());
            if ((name_3778).truth()) {
                Value raw_3779 = input_3776;
                if (!((raw_3779).truth())) {
                    raw_3779 = ([&] { const Value _operand33 = ctx.get(ctx.get(s_3761, Value{"rawSources"}), n_3774); return !_operand33.truth() ? ctx.table() : _operand33; }());
                    put(ctx, { ctx.get(s_3761, Value{"rawSources"}), n_3774, raw_3779 });
                    {
                        const Value _table34 = raw_3779;
                        const Value _key35 = Value{1.0};
                        const Value _table36 = raw_3779;
                        const Value _key37 = Value{2.0};
                        const Value _table38 = raw_3779;
                        const Value _key39 = Value{3.0};
                        const auto _values40 = Row{ctx.get(v_3775, Value{1.0}), ctx.get(v_3775, Value{2.0}), ctx.get(v_3775, Value{3.0})};
                        ctx.set(_table38, _key39, _values40[2]);
                        ctx.set(_table36, _key37, _values40[1]);
                        ctx.set(_table34, _key35, _values40[0]);
                    }
                    {
                        const Value _table41 = raw_3779;
                        const Value _key42 = Value{4.0};
                        const Value _table43 = raw_3779;
                        const Value _key44 = Value{5.0};
                        const Value _table45 = raw_3779;
                        const Value _key46 = Value{6.0};
                        const Value _table47 = raw_3779;
                        const Value _key48 = Value{7.0};
                        const auto _values49 = Row{ctx.get(v_3775, Value{4.0}), ctx.get(v_3775, Value{5.0}), ctx.get(v_3775, Value{6.0}), ctx.get(v_3775, Value{7.0})};
                        ctx.set(_table47, _key48, _values49[3]);
                        ctx.set(_table45, _key46, _values49[2]);
                        ctx.set(_table43, _key44, _values49[1]);
                        ctx.set(_table41, _key42, _values49[0]);
                    }
                    if ((capture_3770).truth()) {
                        put(ctx, { inputs_3769, n_3774, raw_3779 });
                    }
                }
                Value a_3780 = ctx.get(animation_3772, name_3778);
                if (!((a_3780).truth())) {
                    put(ctx, { animation_3772, name_3778, raw_3779 });
                }
                else if ((((((((samePosition_6256_215(ctx, Row{ctx.get(a_3780, Value{1.0}), ctx.get(v_3775, Value{1.0})})[0]).truth() && (samePosition_6256_215(ctx, Row{ctx.get(a_3780, Value{2.0}), ctx.get(v_3775, Value{2.0})})[0]).truth()) && (samePosition_6256_215(ctx, Row{ctx.get(a_3780, Value{3.0}), ctx.get(v_3775, Value{3.0})})[0]).truth()) && (Value{std::abs(((ctx.get(a_3780, Value{4.0})).number() - (ctx.get(v_3775, Value{4.0})).number()))} <= Value{1e-6})) && (Value{std::abs(((ctx.get(a_3780, Value{5.0})).number() - (ctx.get(v_3775, Value{5.0})).number()))} <= Value{1e-6})) && (Value{std::abs(((ctx.get(a_3780, Value{6.0})).number() - (ctx.get(v_3775, Value{6.0})).number()))} <= Value{1e-6})) && (Value{std::abs(((ctx.get(a_3780, Value{7.0})).number() - (ctx.get(v_3775, Value{7.0})).number()))} <= Value{1e-6}))) {
                    {
                        const Value _table50 = v_3775;
                        const Value _key51 = Value{1.0};
                        const Value _table52 = v_3775;
                        const Value _key53 = Value{2.0};
                        const Value _table54 = v_3775;
                        const Value _key55 = Value{3.0};
                        const auto _values56 = Row{ctx.get(a_3780, Value{1.0}), ctx.get(a_3780, Value{2.0}), ctx.get(a_3780, Value{3.0})};
                        ctx.set(_table54, _key55, _values56[2]);
                        ctx.set(_table52, _key53, _values56[1]);
                        ctx.set(_table50, _key51, _values56[0]);
                    }
                    {
                        const Value _table57 = v_3775;
                        const Value _key58 = Value{4.0};
                        const Value _table59 = v_3775;
                        const Value _key60 = Value{5.0};
                        const Value _table61 = v_3775;
                        const Value _key62 = Value{6.0};
                        const Value _table63 = v_3775;
                        const Value _key64 = Value{7.0};
                        const auto _values65 = Row{ctx.get(a_3780, Value{4.0}), ctx.get(a_3780, Value{5.0}), ctx.get(a_3780, Value{6.0}), ctx.get(a_3780, Value{7.0})};
                        ctx.set(_table63, _key64, _values65[3]);
                        ctx.set(_table61, _key62, _values65[2]);
                        ctx.set(_table59, _key60, _values65[1]);
                        ctx.set(_table57, _key58, _values65[0]);
                    }
                }
            }
            Value old_3781 = ([&] { const Value _operand66 = previous_3767; return _operand66.truth() ? ctx.get(previous_3767, n_3774) : _operand66; }());
            if (((((((((old_3781).truth() && (ctx.get(v_3775, Value{1.0}) == ctx.get(old_3781, Value{1.0}))) && (ctx.get(v_3775, Value{2.0}) == ctx.get(old_3781, Value{2.0}))) && (ctx.get(v_3775, Value{3.0}) == ctx.get(old_3781, Value{3.0}))) && (ctx.get(v_3775, Value{4.0}) == ctx.get(old_3781, Value{4.0}))) && (ctx.get(v_3775, Value{5.0}) == ctx.get(old_3781, Value{5.0}))) && (ctx.get(v_3775, Value{6.0}) == ctx.get(old_3781, Value{6.0}))) && (ctx.get(v_3775, Value{7.0}) == ctx.get(old_3781, Value{7.0})))) {
                put(ctx, { v_3775, Value{"version"}, ctx.get(old_3781, Value{"version"}) });
            }
            else {
                put(ctx, { v_3775, Value{"version"}, ctx.get(s_3761, Value{"frame"}) });
                stationary_3768 = Value{false};
            }
            if ((((capture_3770).truth() && !((input_3776).truth())) && !((name_3778).truth()))) {
                put(ctx, { inputs_3769, n_3774, ([&] { const Value _operand67 = ([&] { const Value _operand68 = stationary_3768; return _operand68.truth() ? old_3781 : _operand68; }()); return !_operand67.truth() ? v_3775 : _operand67; }()) });
            }
            if ((ctx.get(ctx.get(s_3761, Value{"driverNodes"}), n_3774)).truth()) {
                Value q_3782 = ([&] { const Value _operand69 = ctx.get(ctx.get(s_3761, Value{"rotations"}), n_3774); return !_operand69.truth() ? ctx.table() : _operand69; }());
                {
                    const Value _table70 = q_3782;
                    const Value _key71 = Value{1.0};
                    const Value _table72 = q_3782;
                    const Value _key73 = Value{2.0};
                    const Value _table74 = q_3782;
                    const Value _key75 = Value{3.0};
                    const Value _table76 = q_3782;
                    const Value _key77 = Value{4.0};
                    const auto _values78 = Row{ctx.get(v_3775, Value{4.0}), ctx.get(v_3775, Value{5.0}), ctx.get(v_3775, Value{6.0}), ctx.get(v_3775, Value{7.0})};
                    ctx.set(_table76, _key77, _values78[3]);
                    ctx.set(_table74, _key75, _values78[2]);
                    ctx.set(_table72, _key73, _values78[1]);
                    ctx.set(_table70, _key71, _values78[0]);
                }
                put(ctx, { ctx.get(s_3761, Value{"rotations"}), n_3774, q_3782 });
            }
            put(ctx, { poses_3763, n_3774, v_3775 });
        }
    }
    {
        const Value _table80 = ctx.get(s_3761, Value{"externalDrivers"});
        for (int _index81 = 1;; ++_index81) {
            const Value _entry79 = ctx.get(_table80, Value{_index81});
            if (_entry79.isNil()) break;
            Value __3783 = Value{_index81};
            Value node_3784 = _entry79;
            const auto _values82 = call(ctx, { unpack_1->value, Row{ctx.get(ctx.get(ctx.get(s_3761, Value{"u"}), Value{"input"}), node_3784), Value{4.0}, Value{7.0}} });
            Value x_3785 = _values82[0];
            Value y_3786 = _values82[1];
            Value z_3787 = _values82[2];
            Value w_3788 = _values82[3];
            Value q_3789 = ([&] { const Value _operand83 = ctx.get(ctx.get(s_3761, Value{"rotations"}), node_3784); return !_operand83.truth() ? ctx.table() : _operand83; }());
            if (((((x_3785 != ctx.get(q_3789, Value{1.0})) || (y_3786 != ctx.get(q_3789, Value{2.0}))) || (z_3787 != ctx.get(q_3789, Value{3.0}))) || (w_3788 != ctx.get(q_3789, Value{4.0})))) {
                stationary_3768 = Value{false};
            }
            {
                const Value _table84 = q_3789;
                const Value _key85 = Value{1.0};
                const Value _table86 = q_3789;
                const Value _key87 = Value{2.0};
                const Value _table88 = q_3789;
                const Value _key89 = Value{3.0};
                const Value _table90 = q_3789;
                const Value _key91 = Value{4.0};
                const auto _values92 = Row{x_3785, y_3786, z_3787, w_3788};
                ctx.set(_table90, _key91, _values92[3]);
                ctx.set(_table88, _key89, _values92[2]);
                ctx.set(_table86, _key87, _values92[1]);
                ctx.set(_table84, _key85, _values92[0]);
            }
            put(ctx, { ctx.get(s_3761, Value{"rotations"}), node_3784, q_3789 });
        }
    }
    if ((stationary_3768).truth()) {
        return Row{previous_3767};
    }
    {
        const Value _table94 = ctx.get(s_3761, Value{"poseGroups"});
        for (int _index95 = 1;; ++_index95) {
            const Value _entry93 = ctx.get(_table94, Value{_index95});
            if (_entry93.isNil()) break;
            Value __3790 = Value{_index95};
            Value group_3791 = _entry93;
            Value bones_3792 = ctx.get(group_3791, Value{"bones"});
            if ((Value{0.0} < Value{static_cast<double>(ctx.length(bones_3792))})) {
                Value first_3793 = ctx.get(poses_3763, ctx.get(ctx.get(bones_3792, Value{1.0}), Value{1.0}));
                Value version_3794 = ([&] { const Value _operand96 = ([&] { const Value _operand97 = ctx.get(group_3791, Value{"driven"}); return _operand97.truth() ? ctx.get(s_3761, Value{"frame"}) : _operand97; }()); return !_operand96.truth() ? ctx.get(ctx.get(poses_3763, ctx.get(group_3791, Value{1.0})), Value{"version"}) : _operand96; }());
                if ((!((first_3793).truth()) || (ctx.get(first_3793, Value{"version"}) != version_3794))) {
                    {
                        const Value _table99 = bones_3792;
                        for (int _index100 = 1;; ++_index100) {
                            const Value _entry98 = ctx.get(_table99, Value{_index100});
                            if (_entry98.isNil()) break;
                            Value __3795 = Value{_index100};
                            Value b_3796 = _entry98;
                            const auto _values101 = Row{ctx.get(b_3796, Value{3.0}), ctx.get(b_3796, Value{4.0})};
                            Value p_3797 = _values101[0];
                            Value q_3798 = _values101[1];
                            if ((ctx.get(b_3796, Value{7.0})).truth()) {
                                Value live_3799 = ctx.get(ctx.get(s_3761, Value{"passive"}), ctx.get(b_3796, Value{1.0}));
                                {
                                    const auto _values102 = Row{ctx.get(live_3799, Value{1.0}), ctx.get(live_3799, Value{2.0})};
                                    q_3798 = _values102[1];
                                    p_3797 = _values102[0];
                                }
                                passivePose_6028_203(ctx, Row{s_3761, b_3796, p_3797, q_3798});
                            }
                            if (((ctx.get(b_3796, Value{5.0})).truth() && !((ctx.get(s_3761, Value{"garment"})).truth()))) {
                                q_3798 = qmul_6002_198(ctx, Row{q_3798, ruleRotation_6154_209(ctx, Row{s_3761, ctx.get(ctx.get(ctx.get(s_3761, Value{"def"}), Value{"rules"}), ctx.get(b_3796, Value{5.0}))}, garmentKernels_3661, garmentCurve_3644, unpack_1, atan2_2)[0], ctx.get(ctx.get(s_3761, Value{"localRot"}), ctx.get(b_3796, Value{1.0}))})[0];
                                put(ctx, { ctx.get(s_3761, Value{"localRot"}), ctx.get(b_3796, Value{1.0}), q_3798 });
                            }
                            Value row_3800 = compose_6167_210(ctx, Row{([&] { const Value _operand103 = ctx.get(poses_3763, ctx.get(b_3796, Value{1.0})); return !_operand103.truth() ? ctx.table() : _operand103; }()), ctx.get(poses_3763, ctx.get(b_3796, Value{2.0})), p_3797, q_3798})[0];
                            put(ctx, { row_3800, Value{"version"}, version_3794 });
                            put(ctx, { poses_3763, ctx.get(b_3796, Value{1.0}), row_3800 });
                        }
                    }
                }
            }
        }
    }
    if ((warm_3764).truth()) {
        put(ctx, { s_3761, Value{"warmSlot"}, ([&] { const Value _operand104 = ([&] { const Value _operand105 = Value{(warm_3764 < Value{5.0})}; return _operand105.truth() ? Value{((warm_3764).number() + 1.0)} : _operand105; }()); return !_operand104.truth() ? Value{} : _operand104; }()) });
    }
    return Row{poses_3763};
}

// IAS reference, line 6368
Row blendPose_6368_217(Context& ctx, const Row& args) {
    Value out_3802 = args[0];
    Value a_3803 = args[1];
    Value b_3804 = args[2];
    Value t_3805 = args[3];
    {
        const Value _table1 = out_3802;
        const Value _key2 = Value{1.0};
        const Value _table3 = out_3802;
        const Value _key4 = Value{2.0};
        const Value _table5 = out_3802;
        const Value _key6 = Value{3.0};
        const auto _values7 = Row{Value{((ctx.get(a_3803, Value{1.0})).number() + ((t_3805).number() * ((ctx.get(b_3804, Value{1.0})).number() - (ctx.get(a_3803, Value{1.0})).number())))}, Value{((ctx.get(a_3803, Value{2.0})).number() + ((t_3805).number() * ((ctx.get(b_3804, Value{2.0})).number() - (ctx.get(a_3803, Value{2.0})).number())))}, Value{((ctx.get(a_3803, Value{3.0})).number() + ((t_3805).number() * ((ctx.get(b_3804, Value{3.0})).number() - (ctx.get(a_3803, Value{3.0})).number())))}};
        ctx.set(_table5, _key6, _values7[2]);
        ctx.set(_table3, _key4, _values7[1]);
        ctx.set(_table1, _key2, _values7[0]);
    }
    if (!((ctx.get(b_3804, Value{4.0})).truth())) {
        put(ctx, { out_3802, Value{4.0}, Value{} });
        return Row{out_3802};
    }
    const auto _values8 = Row{ctx.get(a_3803, Value{4.0}), ctx.get(a_3803, Value{5.0}), ctx.get(a_3803, Value{6.0}), ctx.get(a_3803, Value{7.0})};
    Value x_3806 = _values8[0];
    Value y_3807 = _values8[1];
    Value z_3808 = _values8[2];
    Value w_3809 = _values8[3];
    const auto _values9 = Row{ctx.get(b_3804, Value{4.0}), ctx.get(b_3804, Value{5.0}), ctx.get(b_3804, Value{6.0}), ctx.get(b_3804, Value{7.0})};
    Value i_3810 = _values9[0];
    Value j_3811 = _values9[1];
    Value k_3812 = _values9[2];
    Value s_3813 = _values9[3];
    if ((Value{(((((x_3806).number() * (i_3810).number()) + ((y_3807).number() * (j_3811).number())) + ((z_3808).number() * (k_3812).number())) + ((w_3809).number() * (s_3813).number()))} < Value{0.0})) {
        {
            const auto _values10 = Row{Value{(-(i_3810).number())}, Value{(-(j_3811).number())}, Value{(-(k_3812).number())}, Value{(-(s_3813).number())}};
            s_3813 = _values10[3];
            k_3812 = _values10[2];
            j_3811 = _values10[1];
            i_3810 = _values10[0];
        }
    }
    {
        const auto _values11 = Row{Value{((x_3806).number() + ((t_3805).number() * ((i_3810).number() - (x_3806).number())))}, Value{((y_3807).number() + ((t_3805).number() * ((j_3811).number() - (y_3807).number())))}, Value{((z_3808).number() + ((t_3805).number() * ((k_3812).number() - (z_3808).number())))}, Value{((w_3809).number() + ((t_3805).number() * ((s_3813).number() - (w_3809).number())))}};
        w_3809 = _values11[3];
        z_3808 = _values11[2];
        y_3807 = _values11[1];
        x_3806 = _values11[0];
    }
    Value inv_3814 = Value{(1.0 / std::sqrt((((((x_3806).number() * (x_3806).number()) + ((y_3807).number() * (y_3807).number())) + ((z_3808).number() * (z_3808).number())) + ((w_3809).number() * (w_3809).number()))))};
    {
        const Value _table12 = out_3802;
        const Value _key13 = Value{4.0};
        const Value _table14 = out_3802;
        const Value _key15 = Value{5.0};
        const Value _table16 = out_3802;
        const Value _key17 = Value{6.0};
        const Value _table18 = out_3802;
        const Value _key19 = Value{7.0};
        const auto _values20 = Row{Value{((x_3806).number() * (inv_3814).number())}, Value{((y_3807).number() * (inv_3814).number())}, Value{((z_3808).number() * (inv_3814).number())}, Value{((w_3809).number() * (inv_3814).number())}};
        ctx.set(_table18, _key19, _values20[3]);
        ctx.set(_table16, _key17, _values20[2]);
        ctx.set(_table14, _key15, _values20[1]);
        ctx.set(_table12, _key13, _values20[0]);
    }
    return Row{out_3802};
}

// IAS reference, line 6380
Row interpolateInput_6380_218(Context& ctx, const Row& args, Cell* blendPose_3801) {
    Value groups_3816 = args[0];
    Value a_3817 = args[1];
    Value b_3818 = args[2];
    Value t_3819 = args[3];
    Value out_3820 = args[4];
    {
        const Value _table2 = groups_3816;
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __3821 = Value{_index3};
            Value group_3822 = _entry1;
            Value id_3823 = ctx.get(group_3822, Value{1.0});
            const auto _values4 = Row{ctx.get(a_3817, id_3823), ctx.get(b_3818, id_3823), ctx.get(out_3820, id_3823)};
            Value old_3824 = _values4[0];
            Value row_3825 = _values4[1];
            Value dst_3826 = _values4[2];
            Value version_3827 = ([&] { const Value _operand5 = Value{(ctx.get(old_3824, Value{"version"}) == ctx.get(row_3825, Value{"version"}))}; return _operand5.truth() ? Value{(-(ctx.get(row_3825, Value{"version"})).number())} : _operand5; }());
            if (((!((version_3827).truth()) || !((dst_3826).truth())) || (ctx.get(dst_3826, Value{"version"}) != version_3827))) {
                {
                    double _index6 = 1.0;
                    const double _limit7 = static_cast<double>(ctx.length(group_3822));
                    for (; _index6 <= _limit7; ++_index6) {
                        Value i_3828 = Value{_index6};
                        id_3823 = ctx.get(group_3822, i_3828);
                        dst_3826 = call(ctx, { blendPose_3801->value, Row{([&] { const Value _operand9 = ctx.get(out_3820, id_3823); return !_operand9.truth() ? ctx.table() : _operand9; }()), ctx.get(a_3817, id_3823), ctx.get(b_3818, id_3823), t_3819} })[0];
                        put(ctx, { dst_3826, Value{"version"}, version_3827 });
                        put(ctx, { out_3820, id_3823, dst_3826 });
                    }
                }
            }
        }
    }
    return Row{out_3820};
}

// IAS reference, line 6400
Row writePose_6400_219(Context& ctx, const Row& args, Cell* U_3, Cell* vector3_16) {
    Value s_3830 = args[0];
    Value poses_3831 = args[1];
    Value over_3832 = args[2];
    Value anchorParents_3833 = args[3];
    Value group_3834 = args[4];
    Value resolved_3835 = ctx.get(s_3830, Value{"written"});
    const auto _values1 = Row{ctx.get(ctx.get(s_3830, Value{"def"}), Value{"localBones"}), ctx.get(s_3830, Value{"u"})};
    Value bones_3836 = _values1[0];
    Value unit_3837 = _values1[1];
    const auto _values2 = Row{ctx.get(U_3->value, Value{"set_local_position"}), ctx.get(U_3->value, Value{"set_local_rotation"}), vector3_16->value};
    Value setPosition_3838 = _values2[0];
    Value setRotation_3839 = _values2[1];
    Value vector_3840 = _values2[2];
    Value indices_3841 = ([&] { const Value _operand3 = group_3834; return _operand3.truth() ? ctx.get(group_3834, Value{"outputMap"}) : _operand3; }());
    Value writes_3842 = Value{};
    if ((indices_3841).truth()) {
        Value replay_3843 = ctx.get(group_3834, Value{"replay"});
        if ((replay_3843).truth()) {
            put(ctx, { group_3834, Value{"replay"}, Value{} });
            {
                double _index4 = 1.0;
                const double _limit5 = static_cast<double>(ctx.length(bones_3836));
                for (; _index4 <= _limit5; ++_index4) {
                    Value index_3844 = Value{_index4};
                    Value id_3845 = ctx.get(ctx.get(bones_3836, index_3844), Value{1.0});
                    Value slot_3846 = ctx.get(indices_3841, id_3845);
                    call(ctx, { setPosition_3838, Row{unit_3837, id_3845, ctx.get(replay_3843, slot_3846)} });
                    call(ctx, { setRotation_3839, Row{unit_3837, id_3845, ctx.get(replay_3843, Value{(-(slot_3846).number())})} });
                }
            }
            return Row{};
        }
        writes_3842 = ([&] { const Value _operand7 = ctx.get(group_3834, Value{"writes"}); return !_operand7.truth() ? ctx.table() : _operand7; }());
        put(ctx, { group_3834, Value{"writes"}, writes_3842 });
    }
    {
        double _index8 = 1.0;
        const double _limit9 = static_cast<double>(ctx.length(bones_3836));
        for (; _index8 <= _limit9; ++_index8) {
            Value index_3847 = Value{_index8};
            Value b_3848 = ctx.get(bones_3836, index_3847);
            const auto _values11 = Row{ctx.get(b_3848, Value{1.0}), ctx.get(b_3848, Value{2.0})};
            Value node_3849 = _values11[0];
            Value parent_3850 = _values11[1];
            Value driven_3851 = ctx.get(over_3832, node_3849);
            if ((ctx.get(b_3848, Value{7.0})).truth()) {
                Value world_3852 = ([&] { const Value _operand12 = ctx.get(resolved_3835, parent_3850); return _operand12.truth() ? ([&] { const Value _operand13 = ctx.get(ctx.get(s_3830, Value{"inherited"}), node_3849); return !_operand13.truth() ? ctx.table() : _operand13; }()) : _operand12; }());
                if ((world_3852).truth()) {
                    Value live_3853 = ctx.get(ctx.get(s_3830, Value{"passive"}), node_3849);
                    put(ctx, { ctx.get(s_3830, Value{"inherited"}), node_3849, world_3852 });
                    compose_6167_210(ctx, Row{world_3852, ctx.get(resolved_3835, parent_3850), ctx.get(live_3853, Value{1.0}), ([&] { const Value _operand14 = ctx.get(ctx.get(s_3830, Value{"localRot"}), node_3849); return !_operand14.truth() ? ctx.get(live_3853, Value{2.0}) : _operand14; }())});
                }
                put(ctx, { resolved_3835, node_3849, world_3852 });
            }
            else if ((driven_3851).truth()) {
                Value frame_3854 = ([&] { const Value _operand15 = ([&] { const Value _operand16 = ctx.get(resolved_3835, parent_3850); return !_operand16.truth() ? ([&] { const Value _operand17 = anchorParents_3833; return _operand17.truth() ? ctx.get(anchorParents_3833, node_3849) : _operand17; }()) : _operand16; }()); return !_operand15.truth() ? ctx.get(poses_3831, parent_3850) : _operand15; }());
                const auto _values18 = Row{Value{((ctx.get(driven_3851, Value{1.0})).number() - (ctx.get(frame_3854, Value{1.0})).number())}, Value{((ctx.get(driven_3851, Value{2.0})).number() - (ctx.get(frame_3854, Value{2.0})).number())}, Value{((ctx.get(driven_3851, Value{3.0})).number() - (ctx.get(frame_3854, Value{3.0})).number())}};
                Value x_3855 = _values18[0];
                Value y_3856 = _values18[1];
                Value z_3857 = _values18[2];
                const auto _values19 = Row{Value{(-(ctx.get(frame_3854, Value{4.0})).number())}, Value{(-(ctx.get(frame_3854, Value{5.0})).number())}, Value{(-(ctx.get(frame_3854, Value{6.0})).number())}, ctx.get(frame_3854, Value{7.0})};
                Value i_3858 = _values19[0];
                Value j_3859 = _values19[1];
                Value k_3860 = _values19[2];
                Value w_3861 = _values19[3];
                const auto _values20 = Row{Value{(2.0 * (((j_3859).number() * (z_3857).number()) - ((k_3860).number() * (y_3856).number())))}, Value{(2.0 * (((k_3860).number() * (x_3855).number()) - ((i_3858).number() * (z_3857).number())))}, Value{(2.0 * (((i_3858).number() * (y_3856).number()) - ((j_3859).number() * (x_3855).number())))}};
                Value ax_3862 = _values20[0];
                Value ay_3863 = _values20[1];
                Value az_3864 = _values20[2];
                Value position_3865 = call(ctx, { vector_3840, Row{Value{((((x_3855).number() + ((w_3861).number() * (ax_3862).number())) + ((j_3859).number() * (az_3864).number())) - ((k_3860).number() * (ay_3863).number()))}, Value{((((y_3856).number() + ((w_3861).number() * (ay_3863).number())) + ((k_3860).number() * (ax_3862).number())) - ((i_3858).number() * (az_3864).number()))}, Value{((((z_3857).number() + ((w_3861).number() * (az_3864).number())) + ((i_3858).number() * (ay_3863).number())) - ((j_3859).number() * (ax_3862).number()))}} })[0];
                call(ctx, { setPosition_3838, Row{unit_3837, node_3849, position_3865} });
                const auto _values21 = Row{ctx.get(driven_3851, Value{4.0}), ctx.get(driven_3851, Value{5.0}), ctx.get(driven_3851, Value{6.0}), ctx.get(driven_3851, Value{7.0})};
                Value qx_3866 = _values21[0];
                Value qy_3867 = _values21[1];
                Value qz_3868 = _values21[2];
                Value qw_3869 = _values21[3];
                Value rotation_3870 = qengine_6023_202(ctx, Row{Value{(((((w_3861).number() * (qx_3866).number()) + ((i_3858).number() * (qw_3869).number())) + ((j_3859).number() * (qz_3868).number())) - ((k_3860).number() * (qy_3867).number()))}, Value{(((((w_3861).number() * (qy_3867).number()) - ((i_3858).number() * (qz_3868).number())) + ((j_3859).number() * (qw_3869).number())) + ((k_3860).number() * (qx_3866).number()))}, Value{(((((w_3861).number() * (qz_3868).number()) + ((i_3858).number() * (qy_3867).number())) - ((j_3859).number() * (qx_3866).number())) + ((k_3860).number() * (qw_3869).number()))}, Value{(((((w_3861).number() * (qw_3869).number()) - ((i_3858).number() * (qx_3866).number())) - ((j_3859).number() * (qy_3867).number())) - ((k_3860).number() * (qz_3868).number()))}})[0];
                call(ctx, { setRotation_3839, Row{unit_3837, node_3849, rotation_3870} });
                if ((writes_3842).truth()) {
                    Value slot_3871 = ctx.get(indices_3841, node_3849);
                    {
                        const Value _table22 = writes_3842;
                        const Value _key23 = slot_3871;
                        const Value _table24 = writes_3842;
                        const Value _key25 = Value{(-(slot_3871).number())};
                        const auto _values26 = Row{position_3865, rotation_3870};
                        ctx.set(_table24, _key25, _values26[1]);
                        ctx.set(_table22, _key23, _values26[0]);
                    }
                }
                put(ctx, { resolved_3835, node_3849, driven_3851 });
            }
            else {
                const auto _values27 = Row{ctx.get(b_3848, Value{3.0}), ([&] { const Value _operand28 = ctx.get(ctx.get(s_3830, Value{"localRot"}), node_3849); return !_operand28.truth() ? ctx.get(b_3848, Value{4.0}) : _operand28; }())};
                Value pos_3872 = _values27[0];
                Value q_3873 = _values27[1];
                call(ctx, { setPosition_3838, join({ Row{unit_3837, node_3849}, call(ctx, { vector_3840, Row{ctx.get(pos_3872, Value{1.0}), ctx.get(pos_3872, Value{2.0}), ctx.get(pos_3872, Value{3.0})} }) }) });
                call(ctx, { setRotation_3839, join({ Row{unit_3837, node_3849}, qengine_6023_202(ctx, Row{ctx.get(q_3873, Value{1.0}), ctx.get(q_3873, Value{2.0}), ctx.get(q_3873, Value{3.0}), ctx.get(q_3873, Value{4.0})}) }) });
                if ((ctx.get(resolved_3835, parent_3850)).truth()) {
                    Value world_3874 = ([&] { const Value _operand29 = ctx.get(ctx.get(s_3830, Value{"inherited"}), node_3849); return !_operand29.truth() ? ctx.table() : _operand29; }());
                    put(ctx, { ctx.get(s_3830, Value{"inherited"}), node_3849, world_3874 });
                    put(ctx, { resolved_3835, node_3849, compose_6167_210(ctx, Row{world_3874, ctx.get(resolved_3835, parent_3850), pos_3872, q_3873})[0] });
                }
                else {
                    put(ctx, { resolved_3835, node_3849, Value{} });
                }
            }
        }
    }
    if ((writes_3842).truth()) {
        put(ctx, { group_3834, Value{"published"}, ctx.get(group_3834, Value{"history"}) });
    }
    return {};
}

// IAS reference, line 6471
Row anchorGroups_6471_220(Context& ctx, const Row& args) {
    Value chains_3876 = args[0];
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value rows_3877 = _values1[0];
    Value roots_3878 = _values1[1];
    {
        const Value _table3 = chains_3876;
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __3879 = Value{_index4};
            Value chain_3880 = _entry2;
            Value root_3881 = ctx.get(ctx.get(ctx.get(ctx.get(chain_3880, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0});
            Value nodes_3882 = ([&] { const Value _operand5 = Value{!((ctx.get(chain_3880, Value{"attach"})).truth())}; return _operand5.truth() ? ctx.get(roots_3878, root_3881) : _operand5; }());
            if (!((nodes_3882).truth())) {
                nodes_3882 = ([&] { auto _table6 = ctx.table(); put(ctx, { _table6, Value{"root"}, root_3881 }); put(ctx, { _table6, Value{"attach"}, ctx.get(chain_3880, Value{"attach"}) }); return _table6; }());
                put(ctx, { rows_3877, Value{(static_cast<double>(ctx.length(rows_3877)) + 1.0)}, nodes_3882 });
                if ((ctx.get(chain_3880, Value{"attach"})).truth()) {
                    {
                        const Value _table7 = nodes_3882;
                        const Value _key8 = Value{"frame"};
                        const Value _table9 = nodes_3882;
                        const Value _key10 = Value{"delta"};
                        const auto _values11 = Row{ctx.table(), ctx.table()};
                        ctx.set(_table9, _key10, _values11[1]);
                        ctx.set(_table7, _key8, _values11[0]);
                    }
                }
                else {
                    put(ctx, { roots_3878, root_3881, nodes_3882 });
                }
            }
            {
                double _index12 = (([&] { const Value _operand15 = ([&] { const Value _operand16 = ctx.get(chain_3880, Value{"root_swing"}); return _operand16.truth() ? Value{1.0} : _operand16; }()); return !_operand15.truth() ? Value{2.0} : _operand15; }())).number();
                const double _limit13 = static_cast<double>(ctx.length(ctx.get(chain_3880, Value{"j"})));
                for (; _index12 <= _limit13; ++_index12) {
                    Value n_3883 = Value{_index12};
                    put(ctx, { nodes_3882, Value{(static_cast<double>(ctx.length(nodes_3882)) + 1.0)}, ctx.get(ctx.get(ctx.get(ctx.get(chain_3880, Value{"j"}), n_3883), Value{1.0}), Value{1.0}) });
                }
            }
        }
    }
    return Row{rows_3877};
}

// IAS reference, line 6485
Row anchorMatrix_6485_221(Context& ctx, const Row& args) {
    Value a_3885 = args[0];
    const auto _values1 = Row{ctx.get(a_3885, Value{4.0}), ctx.get(a_3885, Value{5.0}), ctx.get(a_3885, Value{6.0}), ctx.get(a_3885, Value{7.0})};
    Value x_3886 = _values1[0];
    Value y_3887 = _values1[1];
    Value z_3888 = _values1[2];
    Value w_3889 = _values1[3];
    const auto _values2 = Row{Value{((2.0 * (x_3886).number()) * (x_3886).number())}, Value{((2.0 * (y_3887).number()) * (y_3887).number())}, Value{((2.0 * (z_3888).number()) * (z_3888).number())}};
    Value xx_3890 = _values2[0];
    Value yy_3891 = _values2[1];
    Value zz_3892 = _values2[2];
    const auto _values3 = Row{Value{((2.0 * (x_3886).number()) * (y_3887).number())}, Value{((2.0 * (x_3886).number()) * (z_3888).number())}, Value{((2.0 * (y_3887).number()) * (z_3888).number())}};
    Value xy_3893 = _values3[0];
    Value xz_3894 = _values3[1];
    Value yz_3895 = _values3[2];
    const auto _values4 = Row{Value{((2.0 * (w_3889).number()) * (x_3886).number())}, Value{((2.0 * (w_3889).number()) * (y_3887).number())}, Value{((2.0 * (w_3889).number()) * (z_3888).number())}};
    Value wx_3896 = _values4[0];
    Value wy_3897 = _values4[1];
    Value wz_3898 = _values4[2];
    return Row{Value{((1.0 - (yy_3891).number()) - (zz_3892).number())}, Value{((xy_3893).number() - (wz_3898).number())}, Value{((xz_3894).number() + (wy_3897).number())}, Value{((xy_3893).number() + (wz_3898).number())}, Value{((1.0 - (xx_3890).number()) - (zz_3892).number())}, Value{((yz_3895).number() - (wx_3896).number())}, Value{((xz_3894).number() - (wy_3897).number())}, Value{((yz_3895).number() + (wx_3896).number())}, Value{((1.0 - (xx_3890).number()) - (yy_3891).number())}};
}

// IAS reference, line 6492
Row displayAnchor_6492_222(Context& ctx, const Row& args, Cell* Solver_3569) {
    Value nodes_3900 = args[0];
    Value pose_3901 = args[1];
    Value over_3902 = args[2];
    Value anchor_3903 = ctx.get(pose_3901, ctx.get(nodes_3900, Value{"root"}));
    if ((ctx.get(nodes_3900, Value{"attach"})).truth()) {
        return call(ctx, { ctx.get(Solver_3569->value, Value{"attachedPose"}), Row{ctx.get(nodes_3900, Value{"frame"}), anchor_3903, ctx.get(pose_3901, ctx.get(nodes_3900, Value{"attach"})), ctx.get(over_3902, ctx.get(nodes_3900, Value{"attach"})), ctx.get(nodes_3900, Value{"delta"})} });
    }
    return Row{anchor_3903};
}

// IAS reference, line 6499
Row anchorLocal_6499_223(Context& ctx, const Row& args, Cell* Solver_3569) {
    Value s_3905 = args[0];
    Value pose_3906 = args[1];
    Value over_3907 = args[2];
    Value out_3908 = args[3];
    Value anchors_3909 = args[4];
    out_3908 = ([&] { const Value _operand1 = out_3908; return !_operand1.truth() ? ctx.table() : _operand1; }());
    Value exact_3910 = ([&] { const Value _operand2 = ctx.get(s_3905, Value{"positionSamples"}); return _operand2.truth() ? Value{!((ctx.get(s_3905, Value{"sampleSources"})).truth())} : _operand2; }());
    {
        const Value _table4 = ([&] { const Value _operand6 = ([&] { const Value _operand7 = anchors_3909; return !_operand7.truth() ? ([&] { const Value _operand8 = Value{(out_3908 == over_3907)}; return _operand8.truth() ? ctx.get(s_3905, Value{"reverseAnchors"}) : _operand8; }()) : _operand7; }()); return !_operand6.truth() ? ctx.get(s_3905, Value{"anchors"}) : _operand6; }());
        for (int _index5 = 1;; ++_index5) {
            const Value _entry3 = ctx.get(_table4, Value{_index5});
            if (_entry3.isNil()) break;
            Value __3911 = Value{_index5};
            Value nodes_3912 = _entry3;
            Value a_3913 = displayAnchor_6492_222(ctx, Row{nodes_3912, pose_3906, over_3907}, Solver_3569)[0];
            const auto _values9 = Row{ctx.get(a_3913, Value{1.0}), ctx.get(a_3913, Value{2.0}), ctx.get(a_3913, Value{3.0})};
            Value px_3914 = _values9[0];
            Value py_3915 = _values9[1];
            Value pz_3916 = _values9[2];
            const auto _values10 = anchorMatrix_6485_221(ctx, Row{a_3913});
            Value xx_3917 = _values10[0];
            Value xy_3918 = _values10[1];
            Value xz_3919 = _values10[2];
            Value yx_3920 = _values10[3];
            Value yy_3921 = _values10[4];
            Value yz_3922 = _values10[5];
            Value zx_3923 = _values10[6];
            Value zy_3924 = _values10[7];
            Value zz_3925 = _values10[8];
            {
                double _index11 = 1.0;
                const double _limit12 = static_cast<double>(ctx.length(nodes_3912));
                for (; _index11 <= _limit12; ++_index11) {
                    Value i_3926 = Value{_index11};
                    Value id_3927 = ctx.get(nodes_3912, i_3926);
                    Value v_3928 = ctx.get(over_3907, id_3927);
                    Value row_3929 = ctx.get(out_3908, id_3927);
                    if (!((row_3929).truth())) {
                        row_3929 = ctx.table();
                        put(ctx, { out_3908, id_3927, row_3929 });
                    }
                    if (((ctx.get(s_3905, Value{"localNodes"})).truth() && (ctx.get(ctx.get(s_3905, Value{"localNodes"}), id_3927)).truth())) {
                        if ((row_3929 != v_3928)) {
                            {
                                double _index14 = 1.0;
                                const double _limit15 = 7.0;
                                for (; _index14 <= _limit15; ++_index14) {
                                    Value j_3930 = Value{_index14};
                                    put(ctx, { row_3929, j_3930, ctx.get(v_3928, j_3930) });
                                }
                            }
                        }
                    }
                    else if (((exact_3910).truth() || ((ctx.get(nodes_3912, Value{"positions"})).truth() && (ctx.get(ctx.get(nodes_3912, Value{"positions"}), id_3927) == Value{1.0})))) {
                        transform_6010_200(ctx, Row{row_3929, Value{0.0}, Value{0.0}, Value{0.0}, Value{(-(ctx.get(a_3913, Value{4.0})).number())}, Value{(-(ctx.get(a_3913, Value{5.0})).number())}, Value{(-(ctx.get(a_3913, Value{6.0})).number())}, ctx.get(a_3913, Value{7.0}), Value{((ctx.get(v_3928, Value{1.0})).number() - (px_3914).number())}, Value{((ctx.get(v_3928, Value{2.0})).number() - (py_3915).number())}, Value{((ctx.get(v_3928, Value{3.0})).number() - (pz_3916).number())}});
                    }
                    else if (((ctx.get(v_3928, Value{4.0})).truth() && !((ctx.get(s_3905, Value{"positionSamples"})).truth()))) {
                        localPose_6018_201(ctx, Row{row_3929, a_3913, v_3928});
                    }
                    else {
                        const auto _values17 = Row{Value{((ctx.get(v_3928, Value{1.0})).number() - (px_3914).number())}, Value{((ctx.get(v_3928, Value{2.0})).number() - (py_3915).number())}, Value{((ctx.get(v_3928, Value{3.0})).number() - (pz_3916).number())}};
                        Value x_3931 = _values17[0];
                        Value y_3932 = _values17[1];
                        Value z_3933 = _values17[2];
                        {
                            const Value _table18 = row_3929;
                            const Value _key19 = Value{1.0};
                            const Value _table20 = row_3929;
                            const Value _key21 = Value{2.0};
                            const Value _table22 = row_3929;
                            const Value _key23 = Value{3.0};
                            const Value _table24 = row_3929;
                            const Value _key25 = Value{4.0};
                            const auto _values26 = Row{Value{((((xx_3917).number() * (x_3931).number()) + ((yx_3920).number() * (y_3932).number())) + ((zx_3923).number() * (z_3933).number()))}, Value{((((xy_3918).number() * (x_3931).number()) + ((yy_3921).number() * (y_3932).number())) + ((zy_3924).number() * (z_3933).number()))}, Value{((((xz_3919).number() * (x_3931).number()) + ((yz_3922).number() * (y_3932).number())) + ((zz_3925).number() * (z_3933).number()))}, Value{}};
                            ctx.set(_table24, _key25, _values26[3]);
                            ctx.set(_table22, _key23, _values26[2]);
                            ctx.set(_table20, _key21, _values26[1]);
                            ctx.set(_table18, _key19, _values26[0]);
                        }
                    }
                }
            }
        }
    }
    return Row{out_3908};
}

// IAS reference, line 6524
Row anchorWorld_6524_224(Context& ctx, const Row& args, Cell* blendPose_3801, Cell* Solver_3569) {
    Value s_3935 = args[0];
    Value pose_3936 = args[1];
    Value prior_3937 = args[2];
    Value current_3938 = args[3];
    Value phase_3939 = args[4];
    Value out_3940 = ctx.get(s_3935, Value{"shown"});
    Value lead_3941 = Value{((phase_3939).number() + (1.0 / 3.0))};
    Value exact_3942 = ([&] { const Value _operand1 = ctx.get(s_3935, Value{"positionSamples"}); return _operand1.truth() ? Value{!((ctx.get(s_3935, Value{"sampleSources"})).truth())} : _operand1; }());
    {
        const Value _table3 = ctx.get(s_3935, Value{"anchors"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __3943 = Value{_index4};
            Value nodes_3944 = _entry2;
            if ((ctx.get(nodes_3944, Value{"relative"})).truth()) {
                {
                    double _index5 = 1.0;
                    const double _limit6 = static_cast<double>(ctx.length(nodes_3944));
                    for (; _index5 <= _limit6; ++_index5) {
                        Value i_3945 = Value{_index5};
                        Value id_3946 = ctx.get(nodes_3944, i_3945);
                        if (((prior_3937).truth() && (phase_3939 != Value{0.0}))) {
                            put(ctx, { out_3940, id_3946, call(ctx, { blendPose_3801->value, Row{ctx.get(ctx.get(nodes_3944, Value{"relative"}), i_3945), ctx.get(prior_3937, id_3946), ctx.get(current_3938, id_3946), phase_3939} })[0] });
                        }
                        else {
                            put(ctx, { out_3940, id_3946, ([&] { const Value _operand8 = ([&] { const Value _operand9 = prior_3937; return _operand9.truth() ? ctx.get(prior_3937, id_3946) : _operand9; }()); return !_operand8.truth() ? ctx.get(current_3938, id_3946) : _operand8; }()) });
                        }
                    }
                }
            }
            else {
                Value a_3947 = displayAnchor_6492_222(ctx, Row{nodes_3944, pose_3936, out_3940}, Solver_3569)[0];
                const auto _values10 = Row{ctx.get(a_3947, Value{1.0}), ctx.get(a_3947, Value{2.0}), ctx.get(a_3947, Value{3.0})};
                Value px_3948 = _values10[0];
                Value py_3949 = _values10[1];
                Value pz_3950 = _values10[2];
                const auto _values11 = anchorMatrix_6485_221(ctx, Row{a_3947});
                Value xx_3951 = _values11[0];
                Value xy_3952 = _values11[1];
                Value xz_3953 = _values11[2];
                Value yx_3954 = _values11[3];
                Value yy_3955 = _values11[4];
                Value yz_3956 = _values11[5];
                Value zx_3957 = _values11[6];
                Value zy_3958 = _values11[7];
                Value zz_3959 = _values11[8];
                {
                    double _index12 = 1.0;
                    const double _limit13 = static_cast<double>(ctx.length(nodes_3944));
                    for (; _index12 <= _limit13; ++_index12) {
                        Value i_3960 = Value{_index12};
                        Value id_3961 = ctx.get(nodes_3944, i_3960);
                        Value v_3962 = ctx.get(current_3938, id_3961);
                        Value row_3963 = ctx.get(out_3940, id_3961);
                        if (!((row_3963).truth())) {
                            row_3963 = ctx.table();
                            put(ctx, { out_3940, id_3961, row_3963 });
                        }
                        if (((exact_3942).truth() || ((ctx.get(nodes_3944, Value{"positions"})).truth() && (ctx.get(ctx.get(nodes_3944, Value{"positions"}), id_3961) == Value{1.0})))) {
                            const auto _values15 = Row{ctx.get(v_3962, Value{1.0}), ctx.get(v_3962, Value{2.0}), ctx.get(v_3962, Value{3.0})};
                            Value x_3964 = _values15[0];
                            Value y_3965 = _values15[1];
                            Value z_3966 = _values15[2];
                            if ((prior_3937).truth()) {
                                Value old_3967 = ctx.get(prior_3937, id_3961);
                                {
                                    const auto _values16 = Row{Value{((ctx.get(old_3967, Value{1.0})).number() + ((lead_3941).number() * ((x_3964).number() - (ctx.get(old_3967, Value{1.0})).number())))}, Value{((ctx.get(old_3967, Value{2.0})).number() + ((lead_3941).number() * ((y_3965).number() - (ctx.get(old_3967, Value{2.0})).number())))}, Value{((ctx.get(old_3967, Value{3.0})).number() + ((lead_3941).number() * ((z_3966).number() - (ctx.get(old_3967, Value{3.0})).number())))}};
                                    z_3966 = _values16[2];
                                    y_3965 = _values16[1];
                                    x_3964 = _values16[0];
                                }
                            }
                            transform_6010_200(ctx, Row{row_3963, px_3948, py_3949, pz_3950, ctx.get(a_3947, Value{4.0}), ctx.get(a_3947, Value{5.0}), ctx.get(a_3947, Value{6.0}), ctx.get(a_3947, Value{7.0}), x_3964, y_3965, z_3966});
                        }
                        else if (((ctx.get(v_3962, Value{4.0})).truth() && !((ctx.get(s_3935, Value{"positionSamples"})).truth()))) {
                            if ((prior_3937).truth()) {
                                v_3962 = call(ctx, { blendPose_3801->value, Row{ctx.get(s_3935, Value{"blendScratch"}), ctx.get(prior_3937, id_3961), v_3962, ([&] { const Value _operand17 = ([&] { const Value _operand18 = ([&] { const Value _operand19 = ctx.get(s_3935, Value{"display"}); return _operand19.truth() ? ctx.get(ctx.get(ctx.get(s_3935, Value{"display"}), Value{"collisionNodes"}), id_3961) : _operand19; }()); return _operand18.truth() ? lead_3941 : _operand18; }()); return !_operand17.truth() ? phase_3939 : _operand17; }())} })[0];
                            }
                            transform_6010_200(ctx, Row{row_3963, px_3948, py_3949, pz_3950, ctx.get(a_3947, Value{4.0}), ctx.get(a_3947, Value{5.0}), ctx.get(a_3947, Value{6.0}), ctx.get(a_3947, Value{7.0}), ctx.get(v_3962, Value{1.0}), ctx.get(v_3962, Value{2.0}), ctx.get(v_3962, Value{3.0}), ctx.get(v_3962, Value{4.0}), ctx.get(v_3962, Value{5.0}), ctx.get(v_3962, Value{6.0}), ctx.get(v_3962, Value{7.0})});
                        }
                        else {
                            const auto _values20 = Row{ctx.get(v_3962, Value{1.0}), ctx.get(v_3962, Value{2.0}), ctx.get(v_3962, Value{3.0})};
                            Value x_3968 = _values20[0];
                            Value y_3969 = _values20[1];
                            Value z_3970 = _values20[2];
                            if ((prior_3937).truth()) {
                                Value old_3971 = ctx.get(prior_3937, id_3961);
                                {
                                    const auto _values21 = Row{Value{((ctx.get(old_3971, Value{1.0})).number() + ((lead_3941).number() * ((x_3968).number() - (ctx.get(old_3971, Value{1.0})).number())))}, Value{((ctx.get(old_3971, Value{2.0})).number() + ((lead_3941).number() * ((y_3969).number() - (ctx.get(old_3971, Value{2.0})).number())))}, Value{((ctx.get(old_3971, Value{3.0})).number() + ((lead_3941).number() * ((z_3970).number() - (ctx.get(old_3971, Value{3.0})).number())))}};
                                    z_3970 = _values21[2];
                                    y_3969 = _values21[1];
                                    x_3968 = _values21[0];
                                }
                            }
                            {
                                const Value _table22 = row_3963;
                                const Value _key23 = Value{1.0};
                                const Value _table24 = row_3963;
                                const Value _key25 = Value{2.0};
                                const Value _table26 = row_3963;
                                const Value _key27 = Value{3.0};
                                const Value _table28 = row_3963;
                                const Value _key29 = Value{4.0};
                                const auto _values30 = Row{Value{((((px_3948).number() + ((xx_3951).number() * (x_3968).number())) + ((xy_3952).number() * (y_3969).number())) + ((xz_3953).number() * (z_3970).number()))}, Value{((((py_3949).number() + ((yx_3954).number() * (x_3968).number())) + ((yy_3955).number() * (y_3969).number())) + ((yz_3956).number() * (z_3970).number()))}, Value{((((pz_3950).number() + ((zx_3957).number() * (x_3968).number())) + ((zy_3958).number() * (y_3969).number())) + ((zz_3959).number() * (z_3970).number()))}, Value{}};
                                ctx.set(_table28, _key29, _values30[3]);
                                ctx.set(_table26, _key27, _values30[2]);
                                ctx.set(_table24, _key25, _values30[1]);
                                ctx.set(_table22, _key23, _values30[0]);
                            }
                        }
                    }
                }
            }
        }
    }
    return Row{out_3940};
}

// IAS reference, line 6574
Row newPoseState_6574_225(Context& ctx, const Row& args, Cell* unpack_1, Cell* garmentCurve_3644, Cell* curve_3637) {
    Value w_3973 = args[0];
    Value u_3974 = args[1];
    Value id_3975 = args[2];
    Value def_3976 = args[3];
    Value step_3977 = args[4];
    Value route_3978 = args[5];
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value roots_3979 = _values1[0];
    Value seen_3980 = _values1[1];
    {
        const Value _table3 = ctx.get(def_3976, Value{"chains"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __3981 = Value{_index4};
            Value chain_3982 = _entry2;
            Value id_3983 = ctx.get(ctx.get(ctx.get(ctx.get(chain_3982, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0});
            if (!((ctx.get(seen_3980, id_3983)).truth())) {
                put(ctx, { roots_3979, Value{(static_cast<double>(ctx.length(roots_3979)) + 1.0)}, id_3983 });
                put(ctx, { seen_3980, id_3983, Value{true} });
            }
        }
    }
    const auto _values5 = Row{ctx.table(), ctx.table(), ctx.table()};
    Value drivers_3984 = _values5[0];
    Value driverNodes_3985 = _values5[1];
    Value unique_3986 = _values5[2];
    {
        const Value _table7 = ([&] { const Value _operand9 = ([&] { const Value _operand10 = Value{(route_3978 != Value{"garment"})}; return _operand10.truth() ? ctx.get(def_3976, Value{"rules"}) : _operand10; }()); return !_operand9.truth() ? ctx.table() : _operand9; }());
        for (int _index8 = 1;; ++_index8) {
            const Value _entry6 = ctx.get(_table7, Value{_index8});
            if (_entry6.isNil()) break;
            Value __3987 = Value{_index8};
            Value rule_3988 = _entry6;
            {
                const Value _table12 = ctx.get(rule_3988, Value{"inputs"});
                for (int _index13 = 1;; ++_index13) {
                    const Value _entry11 = ctx.get(_table12, Value{_index13});
                    if (_entry11.isNil()) break;
                    Value __3989 = Value{_index13};
                    Value input_3990 = _entry11;
                    Value key_3991 = call(ctx, { ctx.get(ctx.global("string"), Value{"format"}), join({ Row{Value{"%d/%d/%.17g/%.17g/%.17g/%.17g"}, ctx.get(input_3990, Value{1.0}), ctx.get(input_3990, Value{2.0})}, call(ctx, { unpack_1->value, Row{ctx.get(input_3990, Value{3.0})} }) }) })[0];
                    put(ctx, { unique_3986, key_3991, ([&] { const Value _operand14 = ctx.get(unique_3986, key_3991); return !_operand14.truth() ? ctx.table() : _operand14; }()) });
                    put(ctx, { drivers_3984, input_3990, ctx.get(unique_3986, key_3991) });
                    {
                        const Value _table15 = driverNodes_3985;
                        const Value _key16 = ctx.get(input_3990, Value{1.0});
                        const Value _table17 = driverNodes_3985;
                        const Value _key18 = ctx.get(input_3990, Value{2.0});
                        const auto _values19 = Row{Value{true}, Value{true}};
                        ctx.set(_table17, _key18, _values19[1]);
                        ctx.set(_table15, _key16, _values19[0]);
                    }
                }
            }
        }
    }
    Value passive_3992 = Value{};
    {
        const Value _table21 = ctx.get(def_3976, Value{"localBones"});
        for (int _index22 = 1;; ++_index22) {
            const Value _entry20 = ctx.get(_table21, Value{_index22});
            if (_entry20.isNil()) break;
            Value __3993 = Value{_index22};
            Value b_3994 = _entry20;
            if ((ctx.get(b_3994, Value{7.0})).truth()) {
                passive_3992 = ([&] { const Value _operand23 = passive_3992; return !_operand23.truth() ? ctx.table() : _operand23; }());
                put(ctx, { passive_3992, ctx.get(b_3994, Value{1.0}), ctx.table(Row{ctx.table(), ctx.table()}) });
            }
        }
    }
    Value outside_3995 = ctx.table();
    for (const auto& _entry24 : ctx.pairs(driverNodes_3985)) {
        Value node_3996 = _entry24.first;
        put(ctx, { outside_3995, node_3996, Value{true} });
    }
    {
        const Value _table26 = ctx.get(def_3976, Value{"sources"});
        for (int _index27 = 1;; ++_index27) {
            const Value _entry25 = ctx.get(_table26, Value{_index27});
            if (_entry25.isNil()) break;
            Value __3997 = Value{_index27};
            Value node_3998 = _entry25;
            put(ctx, { outside_3995, node_3998, Value{} });
        }
    }
    Value externalDrivers_3999 = ctx.table();
    for (const auto& _entry28 : ctx.pairs(outside_3995)) {
        Value node_4000 = _entry28.first;
        put(ctx, { externalDrivers_3999, Value{(static_cast<double>(ctx.length(externalDrivers_3999)) + 1.0)}, node_4000 });
    }
    return Row{([&] { auto _table29 = ctx.table(); put(ctx, { _table29, Value{"u"}, u_3974 }); put(ctx, { _table29, Value{"w"}, w_3973 }); put(ctx, { _table29, Value{"id"}, id_3975 }); put(ctx, { _table29, Value{"def"}, def_3976 }); put(ctx, { _table29, Value{"step"}, step_3977 }); put(ctx, { _table29, Value{"interpolate"}, ([&] { const Value _operand30 = ([&] { const Value _operand31 = Value{(route_3978 == Value{"curve"})}; return _operand31.truth() ? garmentCurve_3644->value : _operand31; }()); return !_operand30.truth() ? curve_3637->value : _operand30; }()) }); put(ctx, { _table29, Value{"passive"}, passive_3992 }); put(ctx, { _table29, Value{"poseGroups"}, poseGroups_6173_211(ctx, Row{def_3976})[0] }); put(ctx, { _table29, Value{"anchors"}, anchorGroups_6471_220(ctx, Row{ctx.get(def_3976, Value{"chains"})})[0] }); put(ctx, { _table29, Value{"roots"}, roots_3979 }); put(ctx, { _table29, Value{"localRot"}, ctx.table() }); put(ctx, { _table29, Value{"written"}, ctx.table() }); put(ctx, { _table29, Value{"inherited"}, ctx.table() }); put(ctx, { _table29, Value{"shown"}, ctx.table() }); put(ctx, { _table29, Value{"blendScratch"}, ctx.table() }); put(ctx, { _table29, Value{"samples"}, ctx.table(Row{ctx.table(), ctx.table(), ctx.table(), ctx.table(), ctx.table()}) }); put(ctx, { _table29, Value{"warmSlot"}, ([&] { const Value _operand32 = ([&] { const Value _operand33 = Value{(Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(def_3976, Value{"chains"})))})}; return _operand33.truth() ? Value{1.0} : _operand33; }()); return !_operand32.truth() ? Value{} : _operand32; }()) }); put(ctx, { _table29, Value{"ruleScratch"}, ctx.table() }); put(ctx, { _table29, Value{"drivers"}, drivers_3984 }); put(ctx, { _table29, Value{"driverNodes"}, driverNodes_3985 }); put(ctx, { _table29, Value{"externalDrivers"}, externalDrivers_3999 }); put(ctx, { _table29, Value{"rotations"}, ctx.table() }); put(ctx, { _table29, Value{"frame"}, Value{0.0} }); return _table29; }())};
}

// IAS reference, line 6615
Row stepViews_6615_226(Context& ctx, const Row& args) {
    Value s_4002 = args[0];
    Value dt_4003 = args[1];
    Value scope_4004 = args[2];
    Value inputs_4005 = ctx.get(s_4002, Value{"viewInputs"});
    put(ctx, { inputs_4005, Value{"capture"}, Value{true} });
    Value supplied_4006 = ctx.get(s_4002, Value{"sampledInputs"});
    {
        const Value _table2 = ctx.get(ctx.get(s_4002, Value{"def"}), Value{"sources"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __4007 = Value{_index3};
            Value id_4008 = _entry1;
            put(ctx, { inputs_4005, id_4008, ([&] { const Value _operand4 = supplied_4006; return _operand4.truth() ? ctx.get(supplied_4006, id_4008) : _operand4; }()) });
        }
    }
    if ((ctx.get(s_4002, Value{"frameBodies"})).truth()) {
        {
            double _index5 = 1.0;
            const double _limit6 = static_cast<double>(ctx.length(ctx.get(ctx.get(s_4002, Value{"def"}), Value{"cols"})));
            for (; _index5 <= _limit6; ++_index5) {
                Value i_4009 = Value{_index5};
                put(ctx, { ctx.get(s_4002, Value{"frameBodies"}), i_4009, Value{} });
            }
        }
    }
    {
        const Value _table9 = ctx.get(s_4002, Value{"views"});
        for (int _index10 = 1;; ++_index10) {
            const Value _entry8 = ctx.get(_table9, Value{_index10});
            if (_entry8.isNil()) break;
            Value __4010 = Value{_index10};
            Value child_4011 = _entry8;
            {
                const Value _table11 = child_4011;
                const Value _key12 = Value{"sampledInputs"};
                const Value _table13 = child_4011;
                const Value _key14 = Value{"sampledCols"};
                const auto _values15 = Row{inputs_4005, ctx.get(s_4002, Value{"sampledCols"})};
                ctx.set(_table13, _key14, _values15[1]);
                ctx.set(_table11, _key12, _values15[0]);
            }
            call(ctx, { ctx.get(child_4011, Value{"step"}), Row{child_4011, dt_4003, scope_4004} });
        }
    }
    put(ctx, { inputs_4005, Value{"capture"}, Value{} });
    return {};
}

// IAS reference, line 6638
Row garmentProgram_6638_227(Context& ctx, const Row& args, Cell* unpack_1, Cell* garmentKernels_3661, Cell* garmentCurve_3644, Cell* Solver_3569, Cell* atan2_2) {
    auto* s_4013 = ctx.cell(args[0]);
    const auto _values1 = Row{ctx.table(), ctx.table()};
    auto* bones_4014 = ctx.cell(_values1[0]);
    auto* rules_4015 = ctx.cell(_values1[1]);
    {
        const Value _table3 = ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"localBones"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __4016 = Value{_index4};
            Value bone_4017 = _entry2;
            put(ctx, { bones_4014->value, ctx.get(bone_4017, Value{1.0}), bone_4017 });
        }
    }
    const auto _values5 = Row{ctx.table(), ctx.table(), ctx.table()};
    auto* solved_4018 = ctx.cell(_values5[0]);
    auto* output_4019 = ctx.cell(_values5[1]);
    auto* visiting_4020 = ctx.cell(_values5[2]);
    Value pairsByKey_4021 = ctx.table();
    {
        const Value _table7 = ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"rules"});
        for (int _index8 = 1;; ++_index8) {
            const Value _entry6 = ctx.get(_table7, Value{_index8});
            if (_entry6.isNil()) break;
            Value __4022 = Value{_index8};
            Value r_4023 = _entry6;
            Value cache_4024 = ([&] { auto _table9 = ctx.table(); put(ctx, { _table9, Value{"rule"}, r_4023 }); put(ctx, { _table9, Value{"localRotation"}, ctx.table() }); return _table9; }());
            put(ctx, { rules_4015->value, ctx.get(r_4023, Value{"target"}), cache_4024 });
            {
                const Value _table11 = ctx.get(r_4023, Value{"inputs"});
                for (int _index12 = 1;; ++_index12) {
                    const Value _entry10 = ctx.get(_table11, Value{_index12});
                    if (_entry10.isNil()) break;
                    Value i_4025 = Value{_index12};
                    Value input_4026 = _entry10;
                    Value key_4027 = call(ctx, { ctx.get(ctx.global("string"), Value{"format"}), join({ Row{Value{"%d/%d/%.17g/%.17g/%.17g/%.17g"}, ctx.get(input_4026, Value{1.0}), ctx.get(input_4026, Value{2.0})}, call(ctx, { unpack_1->value, Row{ctx.get(input_4026, Value{3.0})} }) }) })[0];
                    Value pair_4028 = ctx.get(pairsByKey_4021, key_4027);
                    if (!((pair_4028).truth())) {
                        pair_4028 = ([&] { auto _table13 = ctx.table(); put(ctx, { _table13, Value{"src"}, ctx.get(input_4026, Value{1.0}) }); put(ctx, { _table13, Value{"ref"}, ctx.get(input_4026, Value{2.0}) }); put(ctx, { _table13, Value{"neutralInv"}, inv_6009_199(ctx, Row{ctx.get(input_4026, Value{3.0})})[0] }); put(ctx, { _table13, Value{"a"}, ctx.table() }); put(ctx, { _table13, Value{"b"}, ctx.table() }); put(ctx, { _table13, Value{"rotation"}, ctx.table() }); put(ctx, { _table13, Value{"revision"}, Value{0.0} }); return _table13; }());
                        put(ctx, { pairsByKey_4021, key_4027, pair_4028 });
                    }
                    put(ctx, { cache_4024, i_4025, pair_4028 });
                }
            }
        }
    }
    auto* raw_4029 = ctx.cell(Value{});
    auto* frames_4030 = ctx.cell(Value{});
    auto* stage_4031 = ctx.cell(Value{});
    auto* pending_4032 = ctx.cell(Value{});
    auto* observed_4033 = ctx.cell(Value{});
    observed_4033->value = ctx.function([solved_4018, bones_4014, raw_4029, observed_4033, rules_4015, visiting_4020, garmentKernels_3661, garmentCurve_3644, unpack_1, atan2_2](Context& host, const Row& args) { return observed_6716_231(host, args, solved_4018, bones_4014, raw_4029, observed_4033, rules_4015, visiting_4020, garmentKernels_3661, garmentCurve_3644, unpack_1, atan2_2); }, {solved_4018, bones_4014, raw_4029, observed_4033, rules_4015, visiting_4020, garmentKernels_3661, garmentCurve_3644, unpack_1, atan2_2});
    Value joint_4068 = ctx.function([pending_4032, frames_4030, bones_4014, raw_4029, stage_4031, rules_4015, solved_4018, observed_4033, visiting_4020, garmentKernels_3661, garmentCurve_3644, unpack_1, atan2_2](Context& host, const Row& args) { return joint_6729_233(host, args, pending_4032, frames_4030, bones_4014, raw_4029, stage_4031, rules_4015, solved_4018, observed_4033, visiting_4020, garmentKernels_3661, garmentCurve_3644, unpack_1, atan2_2); }, {pending_4032, frames_4030, bones_4014, raw_4029, stage_4031, rules_4015, solved_4018, observed_4033, visiting_4020, garmentKernels_3661, garmentCurve_3644, unpack_1, atan2_2});
    auto* api_4075 = ctx.cell(ctx.table());
    if (((ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"links"})).truth() || (ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"dynamic"})).truth())) {
        for (const auto& _entry14 : ctx.pairs(rules_4015->value)) {
            Value __4082 = _entry14.first;
            Value cache_4083 = _entry14.second;
            Value axes_4084 = ctx.get(ctx.get(cache_4083, Value{"rule"}), Value{"axes"});
            Value first_4085 = Value{1.0};
            while (((first_4085 <= Value{static_cast<double>(ctx.length(axes_4084))}) && (zeroAxis_6750_234(ctx, Row{ctx.get(axes_4084, first_4085)})[0]).truth())) {
                first_4085 = Value{((first_4085).number() + 1.0)};
            }
            put(ctx, { cache_4083, Value{"firstAxis"}, first_4085 });
        }
    }
    put(ctx, { api_4075->value, Value{"sameTargets"}, ctx.function([](Context& host, const Row& args) { return sameTargets_6827_238(host, args); }, {}) });
    const auto _values15 = call(ctx, { ctx.get(Solver_3569->value, Value{"canSampleStrips"}), Row{ctx.get(s_4013->value, Value{"def"})} });
    Value direct_4145 = _values15[0];
    Value compact_4146 = _values15[1];
    Value required_4147 = _values15[2];
    if ((direct_4145).truth()) {
        put(ctx, { api_4075->value, Value{"compact"}, compact_4146 });
        auto* sources_4148 = ctx.cell(ctx.table());
        {
            const Value _table16 = s_4013->value;
            const Value _key17 = Value{"sampleSources"};
            const Value _table18 = s_4013->value;
            const Value _key19 = Value{"poseGroups"};
            const auto _values20 = Row{sources_4148->value, ctx.table()};
            ctx.set(_table18, _key19, _values20[1]);
            ctx.set(_table16, _key17, _values20[0]);
        }
        {
            const Value _table22 = ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"sources"});
            for (int _index23 = 1;; ++_index23) {
                const Value _entry21 = ctx.get(_table22, Value{_index23});
                if (_entry21.isNil()) break;
                Value __4149 = Value{_index23};
                Value node_4150 = _entry21;
                if ((ctx.get(required_4147, node_4150)).truth()) {
                    put(ctx, { sources_4148->value, Value{(static_cast<double>(ctx.length(sources_4148->value)) + 1.0)}, node_4150 });
                    put(ctx, { ctx.get(s_4013->value, Value{"poseGroups"}), Value{static_cast<double>(ctx.length(sources_4148->value))}, ([&] { auto _table24 = ctx.table(); put(ctx, { _table24, Value{1}, node_4150 }); put(ctx, { _table24, Value{"bones"}, ctx.table() }); return _table24; }()) });
                }
            }
        }
        put(ctx, { api_4075->value, Value{"targets"}, ctx.function([sources_4148, s_4013, raw_4029, rules_4015, bones_4014, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2](Context& host, const Row& args) { return targets_6904_240(host, args, sources_4148, s_4013, raw_4029, rules_4015, bones_4014, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2); }, {sources_4148, s_4013, raw_4029, rules_4015, bones_4014, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2}) });
        return Row{api_4075->value};
    }
    put(ctx, { api_4075->value, Value{"bindStreams"}, ctx.function([s_4013, api_4075, raw_4029, rules_4015, bones_4014, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2](Context& host, const Row& args) { return bindStreams_6918_241(host, args, s_4013, api_4075, raw_4029, rules_4015, bones_4014, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2); }, {s_4013, api_4075, raw_4029, rules_4015, bones_4014, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2}) });
    auto* mounts_4195 = ctx.cell(ctx.table());
    {
        const Value _table26 = ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"cols"});
        for (int _index27 = 1;; ++_index27) {
            const Value _entry25 = ctx.get(_table26, Value{_index27});
            if (_entry25.isNil()) break;
            Value __4196 = Value{_index27};
            Value c_4197 = _entry25;
            if ((ctx.get(bones_4014->value, ctx.get(c_4197, Value{1.0}))).truth()) {
                put(ctx, { mounts_4195->value, ctx.get(c_4197, Value{1.0}), Value{true} });
            }
            if ((ctx.get(bones_4014->value, ctx.get(c_4197, Value{2.0}))).truth()) {
                put(ctx, { mounts_4195->value, ctx.get(c_4197, Value{2.0}), Value{true} });
            }
        }
    }
    if ((call(ctx, { ctx.global("next"), Row{mounts_4195->value} })[0]).truth()) {
        put(ctx, { api_4075->value, Value{"bindMounts"}, ctx.function([mounts_4195, s_4013](Context& host, const Row& args) { return bindMounts_6987_243(host, args, mounts_4195, s_4013); }, {mounts_4195, s_4013}) });
        put(ctx, { api_4075->value, Value{"colliderPose"}, ctx.function([raw_4029, unpack_1, observed_4033](Context& host, const Row& args) { return colliderPose_7003_245(host, args, raw_4029, unpack_1, observed_4033); }, {raw_4029, unpack_1, observed_4033}) });
    }
    put(ctx, { api_4075->value, Value{"begin"}, ctx.function([raw_4029, pending_4032, api_4075, solved_4018](Context& host, const Row& args) { return begin_7011_246(host, args, raw_4029, pending_4032, api_4075, solved_4018); }, {raw_4029, pending_4032, api_4075, solved_4018}) });
    put(ctx, { api_4075->value, Value{"chain"}, ctx.function([frames_4030, pending_4032, stage_4031](Context& host, const Row& args) { return chain_7019_247(host, args, frames_4030, pending_4032, stage_4031); }, {frames_4030, pending_4032, stage_4031}) });
    put(ctx, { api_4075->value, Value{"joint"}, joint_4068 });
    put(ctx, { api_4075->value, Value{"publish"}, ctx.function([solved_4018](Context& host, const Row& args) { return publish_7025_248(host, args, solved_4018); }, {solved_4018}) });
    put(ctx, { api_4075->value, Value{"finish"}, ctx.function([api_4075, s_4013, output_4019, solved_4018, rules_4015, bones_4014, raw_4029, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2](Context& host, const Row& args) { return finish_7028_249(host, args, api_4075, s_4013, output_4019, solved_4018, rules_4015, bones_4014, raw_4029, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2); }, {api_4075, s_4013, output_4019, solved_4018, rules_4015, bones_4014, raw_4029, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2}) });
    return Row{api_4075->value};
}

// IAS reference, line 6658
Row sameRotation_6658_228(Context& ctx, const Row& args) {
    Value saved_4035 = args[0];
    Value row_4036 = args[1];
    const auto _values1 = Row{ctx.get(row_4036, Value{4.0}), ctx.get(row_4036, Value{5.0}), ctx.get(row_4036, Value{6.0}), ctx.get(row_4036, Value{7.0})};
    Value x_4037 = _values1[0];
    Value y_4038 = _values1[1];
    Value z_4039 = _values1[2];
    Value w_4040 = _values1[3];
    return Row{([&] { const Value _operand2 = ([&] { const Value _operand3 = ([&] { const Value _operand4 = ([&] { const Value _operand5 = ([&] { const Value _operand6 = ([&] { const Value _operand7 = ([&] { const Value _operand8 = Value{(x_4037 == ctx.get(saved_4035, Value{1.0}))}; return _operand8.truth() ? Value{(y_4038 == ctx.get(saved_4035, Value{2.0}))} : _operand8; }()); return _operand7.truth() ? Value{(z_4039 == ctx.get(saved_4035, Value{3.0}))} : _operand7; }()); return _operand6.truth() ? Value{(w_4040 == ctx.get(saved_4035, Value{4.0}))} : _operand6; }()); return _operand5.truth() ? ([&] { const Value _operand9 = Value{(x_4037 != Value{0.0})}; return !_operand9.truth() ? Value{(Value{(1.0 / (x_4037).number())} == Value{(1.0 / (ctx.get(saved_4035, Value{1.0})).number())})} : _operand9; }()) : _operand5; }()); return _operand4.truth() ? ([&] { const Value _operand10 = Value{(y_4038 != Value{0.0})}; return !_operand10.truth() ? Value{(Value{(1.0 / (y_4038).number())} == Value{(1.0 / (ctx.get(saved_4035, Value{2.0})).number())})} : _operand10; }()) : _operand4; }()); return _operand3.truth() ? ([&] { const Value _operand11 = Value{(z_4039 != Value{0.0})}; return !_operand11.truth() ? Value{(Value{(1.0 / (z_4039).number())} == Value{(1.0 / (ctx.get(saved_4035, Value{3.0})).number())})} : _operand11; }()) : _operand3; }()); return _operand2.truth() ? ([&] { const Value _operand12 = Value{(w_4040 != Value{0.0})}; return !_operand12.truth() ? Value{(Value{(1.0 / (w_4040).number())} == Value{(1.0 / (ctx.get(saved_4035, Value{4.0})).number())})} : _operand12; }()) : _operand2; }())};
}

// IAS reference, line 6665
Row relative_6665_229(Context& ctx, const Row& args, Cell* observed_4033, Cell* garmentKernels_3661, Cell* unpack_1, Cell* atan2_2) {
    Value pair_4042 = args[0];
    const auto _values1 = join({ Row{call(ctx, { observed_4033->value, Row{ctx.get(pair_4042, Value{"src"})} })[0]}, call(ctx, { observed_4033->value, Row{ctx.get(pair_4042, Value{"ref"})} }) });
    Value src_4043 = _values1[0];
    Value ref_4044 = _values1[1];
    const auto _values2 = Row{ctx.get(pair_4042, Value{"a"}), ctx.get(pair_4042, Value{"b"})};
    Value a_4045 = _values2[0];
    Value b_4046 = _values2[1];
    if ((!((sameRotation_6658_228(ctx, Row{a_4045, src_4043})[0]).truth()) || !((sameRotation_6658_228(ctx, Row{b_4046, ref_4044})[0]).truth()))) {
        {
            const Value _table3 = a_4045;
            const Value _key4 = Value{1.0};
            const Value _table5 = a_4045;
            const Value _key6 = Value{2.0};
            const Value _table7 = a_4045;
            const Value _key8 = Value{3.0};
            const Value _table9 = a_4045;
            const Value _key10 = Value{4.0};
            const auto _values11 = Row{ctx.get(src_4043, Value{4.0}), ctx.get(src_4043, Value{5.0}), ctx.get(src_4043, Value{6.0}), ctx.get(src_4043, Value{7.0})};
            ctx.set(_table9, _key10, _values11[3]);
            ctx.set(_table7, _key8, _values11[2]);
            ctx.set(_table5, _key6, _values11[1]);
            ctx.set(_table3, _key4, _values11[0]);
        }
        {
            const Value _table12 = b_4046;
            const Value _key13 = Value{1.0};
            const Value _table14 = b_4046;
            const Value _key15 = Value{2.0};
            const Value _table16 = b_4046;
            const Value _key17 = Value{3.0};
            const Value _table18 = b_4046;
            const Value _key19 = Value{4.0};
            const auto _values20 = Row{ctx.get(ref_4044, Value{4.0}), ctx.get(ref_4044, Value{5.0}), ctx.get(ref_4044, Value{6.0}), ctx.get(ref_4044, Value{7.0})};
            ctx.set(_table18, _key19, _values20[3]);
            ctx.set(_table16, _key17, _values20[2]);
            ctx.set(_table14, _key15, _values20[1]);
            ctx.set(_table12, _key13, _values20[0]);
        }
        if ((garmentKernels_3661->value).truth()) {
            put(ctx, { pair_4042, Value{"value"}, call(ctx, { ctx.get(garmentKernels_3661->value, Value{"driverAngles"}), Row{src_4043, ref_4044, ctx.get(pair_4042, Value{"neutralInv"}), ctx.get(pair_4042, Value{"value"}), Value{4.0}} })[0] });
        }
        else {
            Value q_4047 = ctx.get(pair_4042, Value{"rotation"});
            {
                const Value _table21 = q_4047;
                const Value _key22 = Value{1.0};
                const Value _table23 = q_4047;
                const Value _key24 = Value{2.0};
                const Value _table25 = q_4047;
                const Value _key26 = Value{3.0};
                const Value _table27 = q_4047;
                const Value _key28 = Value{4.0};
                const auto _values29 = Row{Value{(-(ctx.get(b_4046, Value{1.0})).number())}, Value{(-(ctx.get(b_4046, Value{2.0})).number())}, Value{(-(ctx.get(b_4046, Value{3.0})).number())}, ctx.get(b_4046, Value{4.0})};
                ctx.set(_table27, _key28, _values29[3]);
                ctx.set(_table25, _key26, _values29[2]);
                ctx.set(_table23, _key24, _values29[1]);
                ctx.set(_table21, _key22, _values29[0]);
            }
            qmul_6002_198(ctx, Row{q_4047, a_4045, q_4047});
            put(ctx, { pair_4042, Value{"value"}, angles_6033_204(ctx, Row{qmul_6002_198(ctx, Row{ctx.get(pair_4042, Value{"neutralInv"}), q_4047, q_4047})[0], ctx.get(pair_4042, Value{"value"})}, unpack_1, atan2_2)[0] });
        }
        put(ctx, { pair_4042, Value{"revision"}, Value{((ctx.get(pair_4042, Value{"revision"})).number() + 1.0)} });
    }
    return Row{ctx.get(pair_4042, Value{"value"})};
}

// IAS reference, line 6687
Row posed_6687_230(Context& ctx, const Row& args, Cell* bones_4014, Cell* raw_4029, Cell* rules_4015, Cell* visiting_4020, Cell* garmentKernels_3661, Cell* garmentCurve_3644, Cell* observed_4033, Cell* unpack_1, Cell* atan2_2) {
    Value node_4049 = args[0];
    Value parent_4050 = args[1];
    Value apply_4051 = args[2];
    Value out_4052 = args[3];
    Value bone_4053 = ctx.get(bones_4014->value, node_4049);
    const auto _values1 = Row{ctx.get(bone_4053, Value{3.0}), ctx.get(bone_4053, Value{4.0})};
    Value p_4054 = _values1[0];
    Value q_4055 = _values1[1];
    if ((ctx.get(bone_4053, Value{7.0})).truth()) {
        Value live_4056 = localPose_6018_201(ctx, Row{ctx.table(), ctx.get(raw_4029->value, ctx.get(bone_4053, Value{2.0})), ctx.get(raw_4029->value, node_4049)})[0];
        {
            const auto _values2 = Row{live_4056, ctx.table(Row{ctx.get(live_4056, Value{4.0}), ctx.get(live_4056, Value{5.0}), ctx.get(live_4056, Value{6.0}), ctx.get(live_4056, Value{7.0})})};
            q_4055 = _values2[1];
            p_4054 = _values2[0];
        }
    }
    Value cache_4057 = ([&] { const Value _operand3 = apply_4051; return _operand3.truth() ? ctx.get(rules_4015->value, node_4049) : _operand3; }());
    if ((cache_4057).truth()) {
        call(ctx, { ctx.global("assert"), Row{Value{!((ctx.get(visiting_4020->value, node_4049)).truth())}, Value{"cyclic garment driver"}} });
        put(ctx, { visiting_4020->value, node_4049, Value{true} });
        const auto _values4 = Row{relative_6665_229(ctx, Row{ctx.get(cache_4057, Value{1.0})}, observed_4033, garmentKernels_3661, unpack_1, atan2_2)[0], ([&] { const Value _operand5 = ctx.get(cache_4057, Value{2.0}); return _operand5.truth() ? relative_6665_229(ctx, Row{ctx.get(cache_4057, Value{2.0})}, observed_4033, garmentKernels_3661, unpack_1, atan2_2)[0] : _operand5; }())};
        Value first_4058 = _values4[0];
        Value second_4059 = _values4[1];
        const auto _values6 = Row{ctx.get(ctx.get(cache_4057, Value{1.0}), Value{"revision"}), ([&] { const Value _operand7 = ctx.get(cache_4057, Value{2.0}); return _operand7.truth() ? ctx.get(ctx.get(cache_4057, Value{2.0}), Value{"revision"}) : _operand7; }())};
        Value a_4060 = _values6[0];
        Value b_4061 = _values6[1];
        if (((a_4060 != ctx.get(cache_4057, Value{"first"})) || (b_4061 != ctx.get(cache_4057, Value{"second"})))) {
            if ((garmentKernels_3661->value).truth()) {
                put(ctx, { cache_4057, Value{"nativeRule"}, ([&] { const Value _operand8 = ctx.get(cache_4057, Value{"nativeRule"}); return !_operand8.truth() ? call(ctx, { ctx.get(garmentKernels_3661->value, Value{"bindRule"}), Row{ctx.get(cache_4057, Value{"rule"}), Value{true}, ctx.get(cache_4057, Value{"firstAxis"})} })[0] : _operand8; }()) });
                put(ctx, { cache_4057, Value{"rotation"}, call(ctx, { ctx.get(cache_4057, Value{"nativeRule"}), Row{first_4058, second_4059, ctx.get(cache_4057, Value{"rotation"})} })[0] });
            }
            else {
                put(ctx, { cache_4057, Value{"rotation"}, mappedRotation_6113_208(ctx, Row{ctx.get(cache_4057, Value{"rule"}), first_4058, second_4059, garmentCurve_3644->value, ctx.get(cache_4057, Value{"firstAxis"}), ctx.get(cache_4057, Value{"rotation"})})[0] });
            }
            {
                const Value _table9 = cache_4057;
                const Value _key10 = Value{"first"};
                const Value _table11 = cache_4057;
                const Value _key12 = Value{"second"};
                const auto _values13 = Row{a_4060, b_4061};
                ctx.set(_table11, _key12, _values13[1]);
                ctx.set(_table9, _key10, _values13[0]);
            }
            if (!((ctx.get(bone_4053, Value{7.0})).truth())) {
                qmul_6002_198(ctx, Row{q_4055, ctx.get(cache_4057, Value{"rotation"}), ctx.get(cache_4057, Value{"localRotation"})});
            }
        }
        q_4055 = ([&] { const Value _operand14 = ([&] { const Value _operand15 = ctx.get(bone_4053, Value{7.0}); return _operand15.truth() ? qmul_6002_198(ctx, Row{q_4055, ctx.get(cache_4057, Value{"rotation"})})[0] : _operand15; }()); return !_operand14.truth() ? ctx.get(cache_4057, Value{"localRotation"}) : _operand14; }());
        put(ctx, { visiting_4020->value, node_4049, Value{} });
    }
    return Row{compose_6167_210(ctx, Row{([&] { const Value _operand16 = out_4052; return !_operand16.truth() ? ctx.table() : _operand16; }()), parent_4050, p_4054, q_4055})[0], q_4055};
}

// IAS reference, line 6716
Row observed_6716_231(Context& ctx, const Row& args, Cell* solved_4018, Cell* bones_4014, Cell* raw_4029, Cell* observed_4033, Cell* rules_4015, Cell* visiting_4020, Cell* garmentKernels_3661, Cell* garmentCurve_3644, Cell* unpack_1, Cell* atan2_2) {
    Value node_4062 = args[0];
    Value hit_4063 = ctx.get(solved_4018->value, node_4062);
    if ((hit_4063).truth()) {
        return Row{hit_4063};
    }
    Value b_4064 = ctx.get(bones_4014->value, node_4062);
    if (!((b_4064).truth())) {
        return call(ctx, { ctx.global("assert"), Row{ctx.get(raw_4029->value, node_4062), Value{"missing garment input"}} });
    }
    return posed_6687_230(ctx, Row{node_4062, call(ctx, { observed_4033->value, Row{ctx.get(b_4064, Value{2.0})} })[0], Value{true}}, bones_4014, raw_4029, rules_4015, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2);
}

// IAS reference, line 6723
Row parentFrame_6723_232(Context& ctx, const Row& args, Cell* frames_4030, Cell* stage_4031, Cell* solved_4018, Cell* bones_4014, Cell* observed_4033, Cell* raw_4029, Cell* rules_4015, Cell* visiting_4020, Cell* garmentKernels_3661, Cell* garmentCurve_3644, Cell* unpack_1, Cell* atan2_2) {
    Value node_4066 = args[0];
    Value hit_4067 = ctx.get(frames_4030->value, node_4066);
    if (((hit_4067).truth() && (ctx.get(hit_4067, Value{"stage"}) == stage_4031->value))) {
        return Row{hit_4067};
    }
    if (((ctx.get(solved_4018->value, node_4066)).truth() || !((ctx.get(bones_4014->value, node_4066)).truth()))) {
        return call(ctx, { observed_4033->value, Row{node_4066} });
    }
    return posed_6687_230(ctx, Row{node_4066, parentFrame_6723_232(ctx, Row{ctx.get(ctx.get(bones_4014->value, node_4066), Value{2.0})}, frames_4030, stage_4031, solved_4018, bones_4014, observed_4033, raw_4029, rules_4015, visiting_4020, garmentKernels_3661, garmentCurve_3644, unpack_1, atan2_2)[0], Value{true}}, bones_4014, raw_4029, rules_4015, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2);
}

// IAS reference, line 6729
Row joint_6729_233(Context& ctx, const Row& args, Cell* pending_4032, Cell* frames_4030, Cell* bones_4014, Cell* raw_4029, Cell* stage_4031, Cell* rules_4015, Cell* solved_4018, Cell* observed_4033, Cell* visiting_4020, Cell* garmentKernels_3661, Cell* garmentCurve_3644, Cell* unpack_1, Cell* atan2_2) {
    Value node_4069 = args[0];
    Value apply_4070 = args[1];
    Value reuse_4071 = pending_4032->value;
    pending_4032->value = Value{};
    if (((apply_4070).truth() && (reuse_4071 == node_4069))) {
        return Row{ctx.get(frames_4030->value, node_4069)};
    }
    Value b_4072 = ctx.get(bones_4014->value, node_4069);
    if (!((b_4072).truth())) {
        put(ctx, { frames_4030->value, node_4069, ctx.get(raw_4029->value, node_4069) });
        return Row{ctx.get(raw_4029->value, node_4069)};
    }
    Value parent_4073 = parentFrame_6723_232(ctx, Row{ctx.get(b_4072, Value{2.0})}, frames_4030, stage_4031, solved_4018, bones_4014, observed_4033, raw_4029, rules_4015, visiting_4020, garmentKernels_3661, garmentCurve_3644, unpack_1, atan2_2)[0];
    Value row_4074 = posed_6687_230(ctx, Row{node_4069, parent_4073, apply_4070, ctx.get(frames_4030->value, node_4069)}, bones_4014, raw_4029, rules_4015, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2)[0];
    put(ctx, { row_4074, Value{"stage"}, stage_4031->value });
    put(ctx, { frames_4030->value, node_4069, row_4074 });
    if (((((!((apply_4070).truth()) && !((ctx.get(rules_4015->value, node_4069)).truth())) && !((ctx.get(b_4072, Value{7.0})).truth())) && (parent_4073 == ctx.get(frames_4030->value, ctx.get(b_4072, Value{2.0})))) && (ctx.get(parent_4073, Value{"stage"}) == stage_4031->value))) {
        pending_4032->value = node_4069;
    }
    return Row{row_4074};
}

// IAS reference, line 6750
Row zeroAxis_6750_234(Context& ctx, const Row& args) {
    Value axis_4077 = args[0];
    {
        const Value _table2 = ctx.get(axis_4077, Value{4.0});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __4078 = Value{_index3};
            Value key_4079 = _entry1;
            if ((((ctx.get(key_4079, Value{2.0}) != Value{0.0}) || (ctx.get(key_4079, Value{3.0}) != Value{0.0})) || (ctx.get(key_4079, Value{4.0}) != Value{0.0}))) {
                return Row{Value{false}};
            }
        }
    }
    {
        const Value _table5 = ([&] { const Value _operand7 = ctx.get(axis_4077, Value{6.0}); return !_operand7.truth() ? ctx.table() : _operand7; }());
        for (int _index6 = 1;; ++_index6) {
            const Value _entry4 = ctx.get(_table5, Value{_index6});
            if (_entry4.isNil()) break;
            Value __4080 = Value{_index6};
            Value slope_4081 = _entry4;
            if ((((ctx.get(slope_4081, Value{1.0}) != Value{0.0}) || (ctx.get(slope_4081, Value{2.0}) != Value{0.0})) || (ctx.get(slope_4081, Value{3.0}) != Value{0.0}))) {
                return Row{Value{false}};
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 6769
Row equalProgramData_6769_235(Context& ctx, const Row& args) {
    Value a_4087 = args[0];
    Value b_4088 = args[1];
    if ((a_4087 == b_4088)) {
        return Row{([&] { const Value _operand1 = Value{(a_4087 != Value{0.0})}; return !_operand1.truth() ? Value{(Value{(1.0 / (a_4087).number())} == Value{(1.0 / (b_4088).number())})} : _operand1; }())};
    }
    if (((call(ctx, { ctx.global("type"), Row{a_4087} })[0] != Value{"table"}) || (call(ctx, { ctx.global("type"), Row{b_4088} })[0] != Value{"table"}))) {
        return Row{Value{false}};
    }
    for (const auto& _entry2 : ctx.pairs(a_4087)) {
        Value k_4089 = _entry2.first;
        Value v_4090 = _entry2.second;
        if (!((equalProgramData_6769_235(ctx, Row{v_4090, ctx.get(b_4088, k_4089)})[0]).truth())) {
            return Row{Value{false}};
        }
    }
    for (const auto& _entry3 : ctx.pairs(b_4088)) {
        Value k_4091 = _entry3.first;
        if ((ctx.get(a_4087, k_4091) == Value{})) {
            return Row{Value{false}};
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 6778
Row targetBranches_6778_236(Context& ctx, const Row& args, Cell* rules_4015) {
    Value order_4093 = args[0];
    const auto _values1 = Row{ctx.table(), ctx.table(), ctx.table()};
    Value list_4094 = _values1[0];
    Value owner_4095 = _values1[1];
    Value slot_4096 = _values1[2];
    {
        const Value _table3 = order_4093;
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __4097 = Value{_index4};
            Value bone_4098 = _entry2;
            const auto _values5 = Row{ctx.get(bone_4098, Value{1.0}), ctx.get(bone_4098, Value{2.0})};
            Value id_4099 = _values5[0];
            Value parent_4100 = _values5[1];
            Value branch_4101 = ctx.get(owner_4095, parent_4100);
            if (!((branch_4101).truth())) {
                branch_4101 = ([&] { auto _table6 = ctx.table(); put(ctx, { _table6, Value{"key"}, concat(ctx, { Value{"guide/"}, ctx.get(bone_4098, Value{6.0}) }) }); put(ctx, { _table6, Value{"sources"}, ctx.table(Row{parent_4100}) }); put(ctx, { _table6, Value{"program"}, ctx.table() }); put(ctx, { _table6, Value{"rows"}, ctx.table() }); return _table6; }());
                put(ctx, { list_4094, Value{(static_cast<double>(ctx.length(list_4094)) + 1.0)}, branch_4101 });
            }
            put(ctx, { owner_4095, id_4099, branch_4101 });
            put(ctx, { branch_4101, Value{(static_cast<double>(ctx.length(branch_4101)) + 1.0)}, bone_4098 });
            put(ctx, { slot_4096, id_4099, Value{static_cast<double>(ctx.length(branch_4101))} });
            Value op_4102 = ([&] { auto _table7 = ctx.table(); put(ctx, { _table7, Value{1}, ctx.get(bone_4098, Value{3.0}) }); put(ctx, { _table7, Value{2}, ctx.get(bone_4098, Value{4.0}) }); put(ctx, { _table7, Value{"parent"}, ctx.get(slot_4096, parent_4100) }); return _table7; }());
            Value cache_4103 = ctx.get(rules_4015->value, id_4099);
            if ((cache_4103).truth()) {
                Value rule_4104 = ctx.get(cache_4103, Value{"rule"});
                {
                    const Value _table8 = op_4102;
                    const Value _key9 = Value{"axes"};
                    const Value _table10 = op_4102;
                    const Value _key11 = Value{"mode"};
                    const Value _table12 = op_4102;
                    const Value _key13 = Value{"influence"};
                    const auto _values14 = Row{ctx.get(rule_4104, Value{"axes"}), ctx.get(rule_4104, Value{"mode"}), ctx.get(rule_4104, Value{"influence"})};
                    ctx.set(_table12, _key13, _values14[2]);
                    ctx.set(_table10, _key11, _values14[1]);
                    ctx.set(_table8, _key9, _values14[0]);
                }
                {
                    const Value _table16 = ctx.get(rule_4104, Value{"inputs"});
                    for (int _index17 = 1;; ++_index17) {
                        const Value _entry15 = ctx.get(_table16, Value{_index17});
                        if (_entry15.isNil()) break;
                        Value __4105 = Value{_index17};
                        Value input_4106 = _entry15;
                        put(ctx, { op_4102, Value{(static_cast<double>(ctx.length(op_4102)) + 1.0)}, ctx.get(input_4106, Value{3.0}) });
                        Value sources_4107 = ctx.get(branch_4101, Value{"sources"});
                        put(ctx, { sources_4107, Value{(static_cast<double>(ctx.length(sources_4107)) + 1.0)}, ctx.get(input_4106, Value{1.0}) });
                        put(ctx, { sources_4107, Value{(static_cast<double>(ctx.length(sources_4107)) + 1.0)}, ctx.get(input_4106, Value{2.0}) });
                    }
                }
            }
            put(ctx, { ctx.get(branch_4101, Value{"program"}), Value{static_cast<double>(ctx.length(branch_4101))}, op_4102 });
        }
    }
    return Row{list_4094};
}

// IAS reference, line 6808
Row matches_6808_237(Context& ctx, const Row& args) {
    Value branch_4109 = args[0];
    Value peer_4110 = args[1];
    Value inputs_4111 = args[2];
    Value other_4112 = args[3];
    if ((ctx.get(branch_4109, Value{"peer"}) != ctx.get(peer_4110, Value{"program"}))) {
        put(ctx, { branch_4109, Value{"peer"}, ctx.get(peer_4110, Value{"program"}) });
        put(ctx, { branch_4109, Value{"equivalent"}, equalProgramData_6769_235(ctx, Row{ctx.get(branch_4109, Value{"program"}), ctx.get(peer_4110, Value{"program"})})[0] });
    }
    if (!((ctx.get(branch_4109, Value{"equivalent"})).truth())) {
        return Row{Value{false}};
    }
    {
        double _index1 = 1.0;
        const double _limit2 = static_cast<double>(ctx.length(ctx.get(branch_4109, Value{"sources"})));
        for (; _index1 <= _limit2; ++_index1) {
            Value i_4113 = Value{_index1};
            const auto _values4 = Row{ctx.get(inputs_4111, ctx.get(ctx.get(branch_4109, Value{"sources"}), i_4113)), ctx.get(other_4112, ctx.get(ctx.get(peer_4110, Value{"sources"}), i_4113))};
            Value a_4114 = _values4[0];
            Value b_4115 = _values4[1];
            if ((((((((ctx.get(a_4114, Value{1.0}) != ctx.get(b_4115, Value{1.0})) || (ctx.get(a_4114, Value{2.0}) != ctx.get(b_4115, Value{2.0}))) || (ctx.get(a_4114, Value{3.0}) != ctx.get(b_4115, Value{3.0}))) || (ctx.get(a_4114, Value{4.0}) != ctx.get(b_4115, Value{4.0}))) || (ctx.get(a_4114, Value{5.0}) != ctx.get(b_4115, Value{5.0}))) || (ctx.get(a_4114, Value{6.0}) != ctx.get(b_4115, Value{6.0}))) || (ctx.get(a_4114, Value{7.0}) != ctx.get(b_4115, Value{7.0})))) {
                return Row{Value{false}};
            }
            {
                double _index5 = 1.0;
                const double _limit6 = 7.0;
                for (; _index5 <= _limit6; ++_index5) {
                    Value j_4116 = Value{_index5};
                    if (((ctx.get(a_4114, j_4116) == Value{0.0}) && (Value{(1.0 / (ctx.get(a_4114, j_4116)).number())} != Value{(1.0 / (ctx.get(b_4115, j_4116)).number())}))) {
                        return Row{Value{false}};
                    }
                }
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 6827
Row sameTargets_6827_238(Context& ctx, const Row& args) {
    Value p_4117 = args[0];
    Value inputs_4118 = args[1];
    Value base_4119 = args[2];
    Value other_4120 = args[3];
    const auto _values1 = Row{ctx.get(p_4117, Value{"targetBranches"}), ctx.get(base_4119, Value{"targetBranches"})};
    Value list_4121 = _values1[0];
    Value peers_4122 = _values1[1];
    if (((!((list_4121).truth()) || !((peers_4122).truth())) || (Value{static_cast<double>(ctx.length(list_4121))} != Value{static_cast<double>(ctx.length(peers_4122))}))) {
        return Row{Value{false}};
    }
    {
        double _index2 = 1.0;
        const double _limit3 = static_cast<double>(ctx.length(list_4121));
        for (; _index2 <= _limit3; ++_index2) {
            Value i_4123 = Value{_index2};
            const auto _values5 = Row{ctx.get(list_4121, i_4123), ctx.get(peers_4122, i_4123)};
            Value branch_4124 = _values5[0];
            Value peer_4125 = _values5[1];
            if ((ctx.get(branch_4124, Value{"namedPeer"}) != ctx.get(peer_4125, Value{"program"}))) {
                if ((Value{static_cast<double>(ctx.length(branch_4124))} != Value{static_cast<double>(ctx.length(peer_4125))})) {
                    return Row{Value{false}};
                }
                {
                    double _index6 = 1.0;
                    const double _limit7 = static_cast<double>(ctx.length(branch_4124));
                    for (; _index6 <= _limit7; ++_index6) {
                        Value j_4126 = Value{_index6};
                        if ((ctx.get(ctx.get(branch_4124, j_4126), Value{6.0}) != ctx.get(ctx.get(peer_4125, j_4126), Value{6.0}))) {
                            return Row{Value{false}};
                        }
                    }
                }
                put(ctx, { branch_4124, Value{"namedPeer"}, ctx.get(peer_4125, Value{"program"}) });
            }
            if (!((matches_6808_237(ctx, Row{branch_4124, peer_4125, inputs_4118, other_4120})[0]).truth())) {
                return Row{Value{false}};
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 6843
Row guide_6843_239(Context& ctx, const Row& args, Cell* raw_4029, Cell* rules_4015, Cell* bones_4014, Cell* visiting_4020, Cell* garmentKernels_3661, Cell* garmentCurve_3644, Cell* observed_4033, Cell* unpack_1, Cell* atan2_2) {
    Value p_4128 = args[0];
    Value inputs_4129 = args[1];
    Value order_4130 = args[2];
    Value targets_4131 = args[3];
    raw_4029->value = inputs_4129;
    Value bucket_4132 = ([&] { const Value _operand1 = Value{!((ctx.get(p_4128, Value{"saveTick"})).truth())}; return _operand1.truth() ? ctx.get(p_4128, Value{"bucket"}) : _operand1; }());
    Value branches_4133 = ctx.get(p_4128, Value{"targetBranches"});
    if ((!((bucket_4132).truth()) && !((branches_4133).truth()))) {
        {
            double _index2 = 1.0;
            const double _limit3 = static_cast<double>(ctx.length(order_4130));
            for (; _index2 <= _limit3; ++_index2) {
                Value i_4134 = Value{_index2};
                Value b_4135 = ctx.get(order_4130, i_4134);
                put(ctx, { targets_4131, ctx.get(b_4135, Value{1.0}), posed_6687_230(ctx, Row{ctx.get(b_4135, Value{1.0}), ctx.get(targets_4131, ctx.get(b_4135, Value{2.0})), Value{true}, ctx.get(targets_4131, ctx.get(b_4135, Value{1.0}))}, bones_4014, raw_4029, rules_4015, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2)[0] });
            }
        }
        return Row{};
    }
    if (!((branches_4133).truth())) {
        branches_4133 = targetBranches_6778_236(ctx, Row{order_4130}, rules_4015)[0];
        put(ctx, { p_4128, Value{"targetBranches"}, branches_4133 });
    }
    {
        double _index5 = 1.0;
        const double _limit6 = static_cast<double>(ctx.length(branches_4133));
        for (; _index5 <= _limit6; ++_index5) {
            Value i_4136 = Value{_index5};
            Value branch_4137 = ctx.get(branches_4133, i_4136);
            Value peer_4138 = ([&] { const Value _operand8 = bucket_4132; return _operand8.truth() ? ctx.get(bucket_4132, ctx.get(branch_4137, Value{"key"})) : _operand8; }());
            if (((peer_4138).truth() && (matches_6808_237(ctx, Row{branch_4137, peer_4138, inputs_4129, ctx.get(peer_4138, Value{"inputs"})})[0]).truth())) {
                {
                    double _index9 = 1.0;
                    const double _limit10 = static_cast<double>(ctx.length(branch_4137));
                    for (; _index9 <= _limit10; ++_index9) {
                        Value j_4139 = Value{_index9};
                        put(ctx, { targets_4131, ctx.get(ctx.get(branch_4137, j_4139), Value{1.0}), ctx.get(ctx.get(peer_4138, Value{"rows"}), j_4139) });
                    }
                }
            }
            else {
                Value rows_4140 = ctx.get(branch_4137, Value{"rows"});
                {
                    double _index12 = 1.0;
                    const double _limit13 = static_cast<double>(ctx.length(branch_4137));
                    for (; _index12 <= _limit13; ++_index12) {
                        Value j_4141 = Value{_index12};
                        Value b_4142 = ctx.get(branch_4137, j_4141);
                        Value id_4143 = ctx.get(b_4142, Value{1.0});
                        Value row_4144 = ([&] { const Value _operand15 = ctx.get(rows_4140, j_4141); return !_operand15.truth() ? ctx.table() : _operand15; }());
                        if ((ctx.get(rules_4015->value, id_4143)).truth()) {
                            posed_6687_230(ctx, Row{id_4143, ctx.get(targets_4131, ctx.get(b_4142, Value{2.0})), Value{true}, row_4144}, bones_4014, raw_4029, rules_4015, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2);
                        }
                        else {
                            compose_6167_210(ctx, Row{row_4144, ctx.get(targets_4131, ctx.get(b_4142, Value{2.0})), ctx.get(b_4142, Value{3.0}), ctx.get(b_4142, Value{4.0})});
                        }
                        {
                            const Value _table16 = rows_4140;
                            const Value _key17 = j_4141;
                            const Value _table18 = targets_4131;
                            const Value _key19 = id_4143;
                            const auto _values20 = Row{row_4144, row_4144};
                            ctx.set(_table18, _key19, _values20[1]);
                            ctx.set(_table16, _key17, _values20[0]);
                        }
                    }
                }
                if (((bucket_4132).truth() && !((peer_4138).truth()))) {
                    put(ctx, { branch_4137, Value{"inputs"}, inputs_4129 });
                    put(ctx, { bucket_4132, ctx.get(branch_4137, Value{"key"}), branch_4137 });
                }
            }
        }
    }
    return {};
}

// IAS reference, line 6904
Row targets_6904_240(Context& ctx, const Row& args, Cell* sources_4148, Cell* s_4013, Cell* raw_4029, Cell* rules_4015, Cell* bones_4014, Cell* visiting_4020, Cell* garmentKernels_3661, Cell* garmentCurve_3644, Cell* observed_4033, Cell* unpack_1, Cell* atan2_2) {
    Value inputs_4151 = args[0];
    Value p_4152 = args[1];
    Value targets_4153 = ([&] { const Value _operand1 = ctx.get(p_4152, Value{"reference"}); return !_operand1.truth() ? ctx.table() : _operand1; }());
    put(ctx, { p_4152, Value{"reference"}, targets_4153 });
    {
        const Value _table3 = sources_4148->value;
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __4154 = Value{_index4};
            Value n_4155 = _entry2;
            put(ctx, { targets_4153, n_4155, ctx.get(inputs_4151, n_4155) });
        }
    }
    guide_6843_239(ctx, Row{p_4152, inputs_4151, ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"localBones"}), targets_4153}, raw_4029, rules_4015, bones_4014, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2);
    return Row{targets_4153};
}

// IAS reference, line 6918
Row bindStreams_6918_241(Context& ctx, const Row& args, Cell* s_4013, Cell* api_4075, Cell* raw_4029, Cell* rules_4015, Cell* bones_4014, Cell* visiting_4020, Cell* garmentKernels_3661, Cell* garmentCurve_3644, Cell* observed_4033, Cell* unpack_1, Cell* atan2_2) {
    Value nodes_4156 = args[0];
    Value all_4157 = args[1];
    const auto _values1 = Row{ctx.table(), ctx.table()};
    auto* order_4158 = ctx.cell(_values1[0]);
    Value roots_4159 = _values1[1];
    {
        const Value _table3 = ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"chains"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __4160 = Value{_index4};
            Value ch_4161 = _entry2;
            put(ctx, { roots_4159, ctx.get(ctx.get(ctx.get(ctx.get(ch_4161, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0}), Value{true} });
        }
    }
    {
        const Value _table6 = ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"localBones"});
        for (int _index7 = 1;; ++_index7) {
            const Value _entry5 = ctx.get(_table6, Value{_index7});
            if (_entry5.isNil()) break;
            Value __4162 = Value{_index7};
            Value b_4163 = _entry5;
            if ((ctx.get(nodes_4156, ctx.get(b_4163, Value{1.0}))).truth()) {
                put(ctx, { order_4158->value, Value{(static_cast<double>(ctx.length(order_4158->value)) + 1.0)}, b_4163 });
            }
        }
    }
    Value omit_4164 = ctx.table();
    for (const auto& _entry8 : ctx.pairs(nodes_4156)) {
        Value id_4165 = _entry8.first;
        if (!((ctx.get(roots_4159, id_4165)).truth())) {
            put(ctx, { omit_4164, id_4165, Value{true} });
        }
    }
    put(ctx, { s_4013->value, Value{"poseGroups"}, selectPoseGroups_6197_212(ctx, Row{ctx.get(s_4013->value, Value{"poseGroups"}), omit_4164})[0] });
    if (((all_4157).truth() || (ctx.get(api_4075->value, Value{"allDriven"})).truth())) {
        Value required_4166 = ctx.table();
        {
            const Value _table10 = ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"chains"});
            for (int _index11 = 1;; ++_index11) {
                const Value _entry9 = ctx.get(_table10, Value{_index11});
                if (_entry9.isNil()) break;
                Value __4167 = Value{_index11};
                Value ch_4168 = _entry9;
                put(ctx, { required_4166, ctx.get(ctx.get(ctx.get(ctx.get(ch_4168, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0}), Value{true} });
            }
        }
        {
            const Value _table13 = ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"localBones"});
            for (int _index14 = 1;; ++_index14) {
                const Value _entry12 = ctx.get(_table13, Value{_index14});
                if (_entry12.isNil()) break;
                Value __4169 = Value{_index14};
                Value b_4170 = _entry12;
                put(ctx, { required_4166, ctx.get(b_4170, Value{2.0}), Value{true} });
            }
        }
        {
            const Value _table16 = ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"rules"});
            for (int _index17 = 1;; ++_index17) {
                const Value _entry15 = ctx.get(_table16, Value{_index17});
                if (_entry15.isNil()) break;
                Value __4171 = Value{_index17};
                Value rule_4172 = _entry15;
                {
                    const Value _table19 = ctx.get(rule_4172, Value{"inputs"});
                    for (int _index20 = 1;; ++_index20) {
                        const Value _entry18 = ctx.get(_table19, Value{_index20});
                        if (_entry18.isNil()) break;
                        Value __4173 = Value{_index20};
                        Value pair_4174 = _entry18;
                        {
                            const Value _table21 = required_4166;
                            const Value _key22 = ctx.get(pair_4174, Value{1.0});
                            const Value _table23 = required_4166;
                            const Value _key24 = ctx.get(pair_4174, Value{2.0});
                            const auto _values25 = Row{Value{true}, Value{true}};
                            ctx.set(_table23, _key24, _values25[1]);
                            ctx.set(_table21, _key22, _values25[0]);
                        }
                    }
                }
            }
        }
        Value profile_4175 = ctx.get(ctx.get(ctx.get(s_4013->value, Value{"sim"}), Value{"profiles"}), Value{1.0});
        {
            const Value _table27 = ctx.get(profile_4175, Value{"colliders"});
            for (int _index28 = 1;; ++_index28) {
                const Value _entry26 = ctx.get(_table27, Value{_index28});
                if (_entry26.isNil()) break;
                Value __4176 = Value{_index28};
                Value index_4177 = _entry26;
                Value c_4178 = ctx.get(ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"cols"}), index_4177);
                {
                    const Value _table29 = required_4166;
                    const Value _key30 = ctx.get(c_4178, Value{1.0});
                    const Value _table31 = required_4166;
                    const Value _key32 = ctx.get(c_4178, Value{2.0});
                    const auto _values33 = Row{Value{true}, Value{true}};
                    ctx.set(_table31, _key32, _values33[1]);
                    ctx.set(_table29, _key30, _values33[0]);
                }
            }
        }
        {
            const Value _table35 = ([&] { const Value _operand37 = ctx.get(profile_4175, Value{"dynamic"}); return !_operand37.truth() ? ctx.table() : _operand37; }());
            for (int _index36 = 1;; ++_index36) {
                const Value _entry34 = ctx.get(_table35, Value{_index36});
                if (_entry34.isNil()) break;
                Value __4179 = Value{_index36};
                Value bar_4180 = _entry34;
                if ((ctx.get(bar_4180, Value{"facing"})).truth()) {
                    put(ctx, { required_4166, ctx.get(ctx.get(bar_4180, Value{"facing"}), Value{1.0}), Value{true} });
                }
            }
        }
        const auto _values38 = Row{ctx.table(), ctx.table()};
        Value sources_4181 = _values38[0];
        Value groups_4182 = _values38[1];
        {
            const Value _table40 = ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"sources"});
            for (int _index41 = 1;; ++_index41) {
                const Value _entry39 = ctx.get(_table40, Value{_index41});
                if (_entry39.isNil()) break;
                Value __4183 = Value{_index41};
                Value id_4184 = _entry39;
                if ((ctx.get(required_4166, id_4184)).truth()) {
                    put(ctx, { sources_4181, Value{(static_cast<double>(ctx.length(sources_4181)) + 1.0)}, id_4184 });
                }
            }
        }
        {
            const Value _table43 = ctx.get(s_4013->value, Value{"poseGroups"});
            for (int _index44 = 1;; ++_index44) {
                const Value _entry42 = ctx.get(_table43, Value{_index44});
                if (_entry42.isNil()) break;
                Value __4185 = Value{_index44};
                Value group_4186 = _entry42;
                if (((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(group_4186, Value{"bones"})))}) || (ctx.get(required_4166, ctx.get(group_4186, Value{1.0}))).truth())) {
                    put(ctx, { groups_4182, Value{(static_cast<double>(ctx.length(groups_4182)) + 1.0)}, group_4186 });
                }
            }
        }
        {
            const Value _table45 = s_4013->value;
            const Value _key46 = Value{"sampleSources"};
            const Value _table47 = s_4013->value;
            const Value _key48 = Value{"poseGroups"};
            const auto _values49 = Row{sources_4181, groups_4182};
            ctx.set(_table47, _key48, _values49[1]);
            ctx.set(_table45, _key46, _values49[0]);
        }
    }
    put(ctx, { api_4075->value, Value{"allStream"}, all_4157 });
    auto* sources_4187 = ctx.cell(([&] { const Value _operand50 = ctx.get(s_4013->value, Value{"sampleSources"}); return !_operand50.truth() ? ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"sources"}) : _operand50; }()));
    Value sampleTargets_4188 = ctx.function([sources_4187, order_4158, raw_4029, rules_4015, bones_4014, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2](Context& host, const Row& args) { return sampleTargets_6963_242(host, args, sources_4187, order_4158, raw_4029, rules_4015, bones_4014, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2); }, {sources_4187, order_4158, raw_4029, rules_4015, bones_4014, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2});
    if ((all_4157).truth()) {
        put(ctx, { api_4075->value, Value{"directInputs"}, sampleTargets_4188 });
    }
    else {
        put(ctx, { api_4075->value, Value{"streamInputs"}, sampleTargets_4188 });
    }
    return {};
}

// IAS reference, line 6963
Row sampleTargets_6963_242(Context& ctx, const Row& args, Cell* sources_4187, Cell* order_4158, Cell* raw_4029, Cell* rules_4015, Cell* bones_4014, Cell* visiting_4020, Cell* garmentKernels_3661, Cell* garmentCurve_3644, Cell* observed_4033, Cell* unpack_1, Cell* atan2_2) {
    Value p_4189 = args[0];
    Value inputs_4190 = args[1];
    Value fixed_4191 = args[2];
    if ((fixed_4191).truth()) {
        put(ctx, { p_4189, Value{"streamTargets"}, ctx.get(fixed_4191, Value{"streamTargets"}) });
        return Row{};
    }
    Value targets_4192 = ([&] { const Value _operand1 = ctx.get(p_4189, Value{"reference"}); return !_operand1.truth() ? ctx.table() : _operand1; }());
    {
        const Value _table2 = p_4189;
        const Value _key3 = Value{"reference"};
        const Value _table4 = p_4189;
        const Value _key5 = Value{"streamTargets"};
        const auto _values6 = Row{targets_4192, targets_4192};
        ctx.set(_table4, _key5, _values6[1]);
        ctx.set(_table2, _key3, _values6[0]);
    }
    {
        double _index7 = 1.0;
        const double _limit8 = static_cast<double>(ctx.length(sources_4187->value));
        for (; _index7 <= _limit8; ++_index7) {
            Value i_4193 = Value{_index7};
            Value id_4194 = ctx.get(sources_4187->value, i_4193);
            put(ctx, { targets_4192, id_4194, ctx.get(inputs_4190, id_4194) });
        }
    }
    guide_6843_239(ctx, Row{p_4189, inputs_4190, order_4158->value, targets_4192}, raw_4029, rules_4015, bones_4014, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2);
    return {};
}

// IAS reference, line 6987
Row bindMounts_6987_243(Context& ctx, const Row& args, Cell* mounts_4195, Cell* s_4013) {
    Value p_4198 = args[0];
    const auto _values1 = Row{ctx.table(), ctx.table()};
    auto* list_4199 = ctx.cell(_values1[0]);
    auto* seen_4200 = ctx.cell(_values1[1]);
    {
        const Value _table3 = ctx.get(p_4198, Value{"colliders"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __4203 = Value{_index4};
            Value id_4204 = _entry2;
            Value c_4205 = ctx.get(ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"cols"}), id_4204);
            keep_6989_244(ctx, Row{ctx.get(c_4205, Value{1.0})}, mounts_4195, seen_4200, list_4199);
            keep_6989_244(ctx, Row{ctx.get(c_4205, Value{2.0})}, mounts_4195, seen_4200, list_4199);
        }
    }
    {
        const Value _table6 = ([&] { const Value _operand8 = ctx.get(p_4198, Value{"dynamic"}); return !_operand8.truth() ? ctx.table() : _operand8; }());
        for (int _index7 = 1;; ++_index7) {
            const Value _entry5 = ctx.get(_table6, Value{_index7});
            if (_entry5.isNil()) break;
            Value __4206 = Value{_index7};
            Value bar_4207 = _entry5;
            if ((ctx.get(bar_4207, Value{"facing"})).truth()) {
                keep_6989_244(ctx, Row{ctx.get(ctx.get(bar_4207, Value{"facing"}), Value{1.0})}, mounts_4195, seen_4200, list_4199);
            }
        }
    }
    if ((ctx.get(p_4198, Value{"tails"})).truth()) {
        {
            const Value _table10 = ctx.get(ctx.get(p_4198, Value{"tails"}), Value{"sites"});
            for (int _index11 = 1;; ++_index11) {
                const Value _entry9 = ctx.get(_table10, Value{_index11});
                if (_entry9.isNil()) break;
                Value __4208 = Value{_index11};
                Value site_4209 = _entry9;
                keep_6989_244(ctx, Row{ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(site_4209, Value{"ch"}), Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0})}, mounts_4195, seen_4200, list_4199);
            }
        }
    }
    put(ctx, { p_4198, Value{"garmentMounts"}, list_4199->value });
    return {};
}

// IAS reference, line 6989
Row keep_6989_244(Context& ctx, const Row& args, Cell* mounts_4195, Cell* seen_4200, Cell* list_4199) {
    Value node_4202 = args[0];
    if (((ctx.get(mounts_4195->value, node_4202)).truth() && !((ctx.get(seen_4200->value, node_4202)).truth()))) {
        put(ctx, { list_4199->value, Value{(static_cast<double>(ctx.length(list_4199->value)) + 1.0)}, node_4202 });
        put(ctx, { seen_4200->value, node_4202, Value{true} });
    }
    return {};
}

// IAS reference, line 7003
Row colliderPose_7003_245(Context& ctx, const Row& args, Cell* raw_4029, Cell* unpack_1, Cell* observed_4033) {
    Value p_4210 = args[0];
    if ((Value{static_cast<double>(ctx.length(ctx.get(p_4210, Value{"garmentMounts"})))} == Value{0.0})) {
        return Row{raw_4029->value};
    }
    Value view_4211 = call(ctx, { ctx.global("setmetatable"), Row{ctx.table(), ([&] { auto _table1 = ctx.table(); put(ctx, { _table1, Value{"__index"}, raw_4029->value }); return _table1; }())} })[0];
    {
        const Value _table3 = ctx.get(p_4210, Value{"garmentMounts"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __4212 = Value{_index4};
            Value node_4213 = _entry2;
            put(ctx, { view_4211, node_4213, ctx.table(call(ctx, { unpack_1->value, Row{call(ctx, { observed_4033->value, Row{node_4213} })[0], Value{1.0}, Value{7.0}} })) });
        }
    }
    return Row{view_4211};
}

// IAS reference, line 7011
Row begin_7011_246(Context& ctx, const Row& args, Cell* raw_4029, Cell* pending_4032, Cell* api_4075, Cell* solved_4018) {
    Value inputs_4214 = args[0];
    Value shown_4215 = args[1];
    {
        const auto _values1 = Row{inputs_4214, Value{}};
        pending_4032->value = _values1[1];
        raw_4029->value = _values1[0];
    }
    if ((ctx.get(api_4075->value, Value{"allStream"})).truth()) {
        return Row{};
    }
    for (const auto& _entry2 : ctx.pairs(solved_4018->value)) {
        Value node_4216 = _entry2.first;
        put(ctx, { solved_4018->value, node_4216, Value{} });
    }
    if ((shown_4215).truth()) {
        for (const auto& _entry3 : ctx.pairs(shown_4215)) {
            Value node_4217 = _entry3.first;
            Value row_4218 = _entry3.second;
            if ((ctx.get(row_4218, Value{4.0})).truth()) {
                put(ctx, { solved_4018->value, node_4217, row_4218 });
            }
        }
    }
    return {};
}

// IAS reference, line 7019
Row chain_7019_247(Context& ctx, const Row& args, Cell* frames_4030, Cell* pending_4032, Cell* stage_4031) {
    Value states_4219 = args[0];
    {
        const auto _values1 = Row{ctx.get(states_4219, Value{"garmentFrames"}), Value{}};
        pending_4032->value = _values1[1];
        frames_4030->value = _values1[0];
    }
    stage_4031->value = Value{((([&] { const Value _operand2 = stage_4031->value; return !_operand2.truth() ? Value{0.0} : _operand2; }())).number() + 1.0)};
    return Row{frames_4030->value};
}

// IAS reference, line 7025
Row publish_7025_248(Context& ctx, const Row& args, Cell* solved_4018) {
    Value node_4220 = args[0];
    Value row_4221 = args[1];
    if (((row_4221).truth() && (ctx.get(row_4221, Value{4.0})).truth())) {
        put(ctx, { solved_4018->value, node_4220, row_4221 });
    }
    return {};
}

// IAS reference, line 7028
Row finish_7028_249(Context& ctx, const Row& args, Cell* api_4075, Cell* s_4013, Cell* output_4019, Cell* solved_4018, Cell* rules_4015, Cell* bones_4014, Cell* raw_4029, Cell* visiting_4020, Cell* garmentKernels_3661, Cell* garmentCurve_3644, Cell* observed_4033, Cell* unpack_1, Cell* atan2_2) {
    Value inputs_4222 = args[0];
    Value over_4223 = args[1];
    call(ctx, { ctx.get(api_4075->value, Value{"begin"}), Row{inputs_4222, over_4223} });
    {
        const Value _table2 = ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"sources"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __4224 = Value{_index3};
            Value n_4225 = _entry1;
            put(ctx, { output_4019->value, n_4225, ctx.get(inputs_4222, n_4225) });
        }
    }
    {
        const Value _table5 = ctx.get(ctx.get(s_4013->value, Value{"def"}), Value{"localBones"});
        for (int _index6 = 1;; ++_index6) {
            const Value _entry4 = ctx.get(_table5, Value{_index6});
            if (_entry4.isNil()) break;
            Value __4226 = Value{_index6};
            Value b_4227 = _entry4;
            Value n_4228 = ctx.get(b_4227, Value{1.0});
            if ((ctx.get(solved_4018->value, n_4228)).truth()) {
                put(ctx, { output_4019->value, n_4228, ctx.get(solved_4018->value, n_4228) });
            }
            else {
                const auto _values7 = posed_6687_230(ctx, Row{n_4228, ctx.get(output_4019->value, ctx.get(b_4227, Value{2.0})), Value{true}, ([&] { const Value _operand8 = ([&] { const Value _operand9 = Value{(ctx.get(output_4019->value, n_4228) != ctx.get(inputs_4222, n_4228))}; return _operand9.truth() ? ctx.get(output_4019->value, n_4228) : _operand9; }()); return !_operand8.truth() ? Value{} : _operand8; }())}, bones_4014, raw_4029, rules_4015, visiting_4020, garmentKernels_3661, garmentCurve_3644, observed_4033, unpack_1, atan2_2);
                Value frame_4229 = _values7[0];
                Value q_4230 = _values7[1];
                put(ctx, { output_4019->value, n_4228, frame_4229 });
                if ((ctx.get(rules_4015->value, n_4228)).truth()) {
                    put(ctx, { ctx.get(s_4013->value, Value{"localRot"}), n_4228, q_4230 });
                }
            }
        }
    }
    return Row{output_4019->value};
}

// IAS reference, line 7046
Row writeDisplay_7046_250(Context& ctx, const Row& args, Cell* writePose_3829) {
    Value s_4232 = args[0];
    Value pose_4233 = args[1];
    Value over_4234 = args[2];
    if (((ctx.get(s_4232, Value{"garment"})).truth() && !(((ctx.get(ctx.get(s_4232, Value{"garment"}), Value{"targets"})).truth() || (ctx.get(ctx.get(s_4232, Value{"garment"}), Value{"allDriven"})).truth())))) {
        pose_4233 = call(ctx, { ctx.get(ctx.get(s_4232, Value{"garment"}), Value{"finish"}), Row{pose_4233, over_4234} })[0];
    }
    Value group_4235 = ([&] { const Value _operand1 = ctx.get(s_4232, Value{"display"}); return _operand1.truth() ? ctx.get(ctx.get(ctx.get(ctx.get(s_4232, Value{"display"}), Value{"profiles"}), Value{1.0}), Value{"whole"}) : _operand1; }());
    call(ctx, { writePose_3829->value, Row{s_4232, pose_4233, over_4234, Value{}, group_4235} });
    return {};
}

// IAS reference, line 7055
Row stepLive_7055_251(Context& ctx, const Row& args, Cell* interpolateInput_3815, Cell* Solver_3569, Cell* writePose_3829) {
    Value s_4237 = args[0];
    Value pose_4238 = args[1];
    Value dt_4239 = args[2];
    Value fixed_4240 = args[3];
    Value steps_4241 = Value{};
    Value ratio_4242 = Value{};
    if ((ctx.global("IASPalClockKernels")).truth()) {
        {
            const Value _table1 = s_4237;
            const Value _key2 = Value{"liveRemainder"};
            const auto _values3 = call(ctx, { ctx.get(ctx.global("IASPalClockKernels"), Value{"live"}), Row{ctx.get(s_4237, Value{"liveRemainder"}), dt_4239, fixed_4240} });
            ratio_4242 = _values3[2];
            ctx.set(_table1, _key2, _values3[1]);
            steps_4241 = _values3[0];
        }
    }
    else {
        Value ticks_4243 = Value{((dt_4239).number() / (fixed_4240).number())};
        Value budget_4244 = Value{((ctx.get(s_4237, Value{"liveRemainder"})).number() + (ticks_4243).number())};
        steps_4241 = Value{std::max(1.0, std::floor(((budget_4244).number() + 1e-7)))};
        put(ctx, { s_4237, Value{"liveRemainder"}, Value{std::max(0.0, ((budget_4244).number() - (steps_4241).number()))} });
        ratio_4242 = Value{std::max(.001, ((ticks_4243).number() / (steps_4241).number()))};
        if ((Value{std::abs(((ratio_4242).number() - 1.0))} < Value{1e-7})) {
            ratio_4242 = Value{};
        }
    }
    put(ctx, { s_4237, Value{"ticks"}, steps_4241 });
    if ((ratio_4242 != ctx.get(ctx.get(s_4237, Value{"sim"}), Value{"ratio"}))) {
        put(ctx, { ctx.get(s_4237, Value{"sim"}), Value{"ratio"}, ratio_4242 });
        {
            const Value _table5 = ctx.get(ctx.get(ctx.get(ctx.get(s_4237, Value{"sim"}), Value{"profiles"}), Value{1.0}), Value{"chains"});
            for (int _index6 = 1;; ++_index6) {
                const Value _entry4 = ctx.get(_table5, Value{_index6});
                if (_entry4.isNil()) break;
                Value __4245 = Value{_index6};
                Value states_4246 = _entry4;
                put(ctx, { states_4246, Value{"timeRatio"}, ratio_4242 });
            }
        }
    }
    Value solved_4247 = Value{};
    if (((Value{1.0} < steps_4241) && !((ctx.get(s_4237, Value{"subA"})).truth()))) {
        reserveSubsteps_6215_213(ctx, Row{s_4237, pose_4238});
    }
    {
        double _index7 = 1.0;
        const double _limit8 = (steps_4241).number();
        for (; _index7 <= _limit8; ++_index7) {
            Value i_4248 = Value{_index7};
            Value input_4249 = pose_4238;
            if ((i_4248 < steps_4241)) {
                Value scratch_4250 = ([&] { const Value _operand10 = ([&] { const Value _operand11 = Value{(ctx.get(s_4237, Value{"lastFixed"}) == ctx.get(s_4237, Value{"subA"}))}; return _operand11.truth() ? ctx.get(s_4237, Value{"subB"}) : _operand11; }()); return !_operand10.truth() ? ctx.get(s_4237, Value{"subA"}) : _operand10; }());
                input_4249 = call(ctx, { interpolateInput_3815->value, Row{ctx.get(s_4237, Value{"poseGroups"}), ctx.get(s_4237, Value{"previous"}), pose_4238, Value{((i_4248).number() / (steps_4241).number())}, scratch_4250} })[0];
            }
            if ((ctx.get(ctx.get(s_4237, Value{"sim"}), Value{"swing"})).truth()) {
                solved_4247 = call(ctx, { ctx.get(ctx.get(s_4237, Value{"sim"}), Value{"swing"}), Row{input_4249, ([&] { const Value _operand12 = Value{(i_4248 == steps_4241)}; return _operand12.truth() ? ctx.get(s_4237, Value{"sampledCols"}) : _operand12; }())} })[0];
            }
            else {
                solved_4247 = call(ctx, { ctx.get(Solver_3569->value, Value{"step"}), Row{ctx.get(s_4237, Value{"sim"}), input_4249, Value{false}, Value{false}} })[0];
            }
            put(ctx, { s_4237, Value{"lastFixed"}, input_4249 });
        }
    }
    put(ctx, { s_4237, Value{"previous"}, pose_4238 });
    writeDisplay_7046_250(ctx, Row{s_4237, pose_4238, solved_4247}, writePose_3829);
    return {};
}

// IAS reference, line 7092
Row step_7092_252(Context& ctx, const Row& args, Cell* sample_3760, Cell* nativeContactStep_4251, Cell* Solver_3569, Cell* anchorLocal_3904, Cell* interpolateInput_3815, Cell* anchorWorld_3934, Cell* writePose_3829) {
    Value s_4253 = args[0];
    Value dt_4254 = args[1];
    Value scope_4255 = args[2];
    Value pose_4256 = call(ctx, { sample_3760->value, Row{s_4253, scope_4255} })[0];
    put(ctx, { s_4253, Value{"frameSample"}, pose_4256 });
    if ((Value{static_cast<double>(ctx.length(ctx.get(ctx.get(s_4253, Value{"def"}), Value{"chains"})))} == Value{0.0})) {
        if ((ctx.get(s_4253, Value{"garment"})).truth()) {
            put(ctx, { s_4253, Value{"previous"}, pose_4256 });
        }
        writeDisplay_7046_250(ctx, Row{s_4253, pose_4256, ctx.table()}, writePose_3829);
        return Row{};
    }
    Value prev_4257 = ctx.get(s_4253, Value{"previous"});
    Value fixed_4258 = ([&] { const Value _operand1 = ctx.get(ctx.get(s_4253, Value{"def"}), Value{"fixed_dt"}); return !_operand1.truth() ? Value{(1.0 / 60.0)} : _operand1; }());
    Value reset_4259 = ([&] { const Value _operand2 = Value{!((prev_4257).truth())}; return !_operand2.truth() ? Value{(Value{(((fixed_4258).number() * 8.0) + 1e-7)} < dt_4254)} : _operand2; }());
    if (!((reset_4259).truth())) {
        {
            double _index3 = 1.0;
            const double _limit4 = static_cast<double>(ctx.length(ctx.get(s_4253, Value{"roots"})));
            for (; _index3 <= _limit4; ++_index3) {
                Value i_4260 = Value{_index3};
                Value j_4261 = ctx.get(ctx.get(s_4253, Value{"roots"}), i_4260);
                const auto _values6 = Row{ctx.get(prev_4257, j_4261), ctx.get(pose_4256, j_4261)};
                Value a_4262 = _values6[0];
                Value b_4263 = _values6[1];
                if ((Value{9.0} < Value{((square(((ctx.get(a_4262, Value{1.0})).number() - (ctx.get(b_4263, Value{1.0})).number())) + square(((ctx.get(a_4262, Value{2.0})).number() - (ctx.get(b_4263, Value{2.0})).number()))) + square(((ctx.get(a_4262, Value{3.0})).number() - (ctx.get(b_4263, Value{3.0})).number())))})) {
                    reset_4259 = Value{true};
                    break;
                }
            }
        }
    }
    if ((!((reset_4259).truth()) && (nativeContactStep_4251->value).truth())) {
        return call(ctx, { nativeContactStep_4251->value, Row{s_4253, dt_4254, scope_4255, pose_4256, prev_4257, fixed_4258} });
    }
    Value aligned_4264 = ([&] { const Value _operand7 = ([&] { const Value _operand8 = ([&] { const Value _operand9 = ([&] { const Value _operand10 = ([&] { const Value _operand11 = ([&] { const Value _operand12 = ([&] { const Value _operand13 = ([&] { const Value _operand14 = Value{!((reset_4259).truth())}; return _operand14.truth() ? scope_4255 : _operand14; }()); return _operand13.truth() ? ctx.get(scope_4255, Value{"components"}) : _operand13; }()); return _operand12.truth() ? ctx.get(ctx.get(s_4253, Value{"def"}), Value{"links"}) : _operand12; }()); return _operand11.truth() ? Value{(dt_4254 == fixed_4258)} : _operand11; }()); return _operand10.truth() ? Value{(ctx.get(s_4253, Value{"acc"}) == Value{0.0})} : _operand10; }()); return _operand9.truth() ? Value{(ctx.get(s_4253, Value{"lastFixed"}) == prev_4257)} : _operand9; }()); return _operand8.truth() ? ctx.get(s_4253, Value{"garment"}) : _operand8; }()); return _operand7.truth() ? ctx.get(ctx.get(s_4253, Value{"garment"}), Value{"allStream"}) : _operand7; }());
    if (((aligned_4264).truth() && (call(ctx, { ctx.get(Solver_3569->value, Value{"followView"}), Row{s_4253, pose_4256, scope_4255} })[0]).truth())) {
        writeDisplay_7046_250(ctx, Row{s_4253, pose_4256, ctx.get(s_4253, Value{"shown"})}, writePose_3829);
        return Row{};
    }
    if ((((ctx.get(s_4253, Value{"sim"})).truth() && (ctx.get(ctx.get(s_4253, Value{"sim"}), Value{"live"})).truth()) && !((reset_4259).truth()))) {
        return stepLive_7055_251(ctx, Row{s_4253, pose_4256, dt_4254, fixed_4258}, interpolateInput_3815, Solver_3569, writePose_3829);
    }
    if ((reset_4259).truth()) {
        {
            const Value _table15 = s_4253;
            const Value _key16 = Value{"ticks"};
            const Value _table17 = s_4253;
            const Value _key18 = Value{"didReset"};
            const auto _values19 = Row{Value{1.0}, Value{true}};
            ctx.set(_table17, _key18, _values19[1]);
            ctx.set(_table15, _key16, _values19[0]);
        }
        if ((ctx.get(s_4253, Value{"sim"})).truth()) {
            call(ctx, { ctx.get(Solver_3569->value, Value{"reset"}), Row{ctx.get(s_4253, Value{"sim"})} });
            call(ctx, { ctx.get(Solver_3569->value, Value{"reset"}), Row{ctx.get(s_4253, Value{"display"})} });
        }
        else {
            put(ctx, { s_4253, Value{"sim"}, call(ctx, { ctx.get(Solver_3569->value, Value{"new"}), Row{ctx.table(Row{ctx.get(s_4253, Value{"def"})}), Value{false}, ctx.get(s_4253, Value{"clockGuard"}), ctx.get(s_4253, Value{"garment"})} })[0] });
            call(ctx, { ctx.get(Solver_3569->value, Value{"prepareSnapshots"}), Row{ctx.get(s_4253, Value{"sim"})} });
            put(ctx, { s_4253, Value{"display"}, call(ctx, { ctx.get(Solver_3569->value, Value{"new"}), Row{ctx.table(Row{ctx.get(s_4253, Value{"def"})}), Value{true}, ctx.get(s_4253, Value{"clockGuard"}), ctx.get(s_4253, Value{"garment"})} })[0] });
            call(ctx, { ctx.get(Solver_3569->value, Value{"bindIndependent"}), Row{s_4253} });
            call(ctx, { ctx.get(Solver_3569->value, Value{"bindLive"}), Row{ctx.get(s_4253, Value{"sim"})} });
            if (((ctx.get(s_4253, Value{"frameBodies"})).truth() || (ctx.get(ctx.get(s_4253, Value{"def"}), Value{"sharedCols"})).truth())) {
                put(ctx, { ctx.get(ctx.get(ctx.get(s_4253, Value{"sim"}), Value{"profiles"}), Value{1.0}), Value{"sampleState"}, s_4253 });
                put(ctx, { ctx.get(ctx.get(ctx.get(s_4253, Value{"display"}), Value{"profiles"}), Value{1.0}), Value{"sampleState"}, s_4253 });
            }
            if (((ctx.get(s_4253, Value{"garment"})).truth() && (ctx.get(ctx.get(s_4253, Value{"garment"}), Value{"bindMounts"})).truth())) {
                call(ctx, { ctx.get(ctx.get(s_4253, Value{"garment"}), Value{"bindMounts"}), Row{ctx.get(ctx.get(ctx.get(s_4253, Value{"sim"}), Value{"profiles"}), Value{1.0})} });
                call(ctx, { ctx.get(ctx.get(s_4253, Value{"garment"}), Value{"bindMounts"}), Row{ctx.get(ctx.get(ctx.get(s_4253, Value{"display"}), Value{"profiles"}), Value{1.0})} });
            }
            put(ctx, { s_4253, Value{"positionSamples"}, ([&] { const Value _operand20 = ctx.get(ctx.get(s_4253, Value{"sim"}), Value{"direct"}); return !_operand20.truth() ? ctx.get(ctx.get(ctx.get(ctx.get(s_4253, Value{"sim"}), Value{"profiles"}), Value{1.0}), Value{"independentFrames"}) : _operand20; }()) });
        }
        {
            const Value _table21 = s_4253;
            const Value _key22 = Value{"acc"};
            const Value _table23 = s_4253;
            const Value _key24 = Value{"liveRemainder"};
            const auto _values25 = Row{Value{0.0}, Value{0.0}};
            ctx.set(_table23, _key24, _values25[1]);
            ctx.set(_table21, _key22, _values25[0]);
        }
        put(ctx, { s_4253, Value{"nearTick"}, Value{(Value{std::abs(((dt_4254).number() - (fixed_4258).number()))} <= Value{((fixed_4258).number() * .125)})} });
        put(ctx, { ctx.get(ctx.get(ctx.get(s_4253, Value{"sim"}), Value{"profiles"}), Value{1.0}), Value{"frameRounds"}, Value{2.0} });
        put(ctx, { ctx.get(ctx.get(ctx.get(s_4253, Value{"display"}), Value{"profiles"}), Value{1.0}), Value{"frameRounds"}, Value{2.0} });
        call(ctx, { ctx.get(Solver_3569->value, Value{"componentTick"}), Row{ctx.get(s_4253, Value{"sim"}), scope_4255, Value{0.0}} });
        call(ctx, { ctx.get(Solver_3569->value, Value{"componentTick"}), Row{ctx.get(s_4253, Value{"display"}), scope_4255, Value{9.0}} });
        Value solved_4265 = call(ctx, { ctx.get(Solver_3569->value, Value{"step"}), Row{ctx.get(s_4253, Value{"sim"}), pose_4256, Value{true}} })[0];
        if ((((ctx.get(ctx.get(s_4253, Value{"sim"}), Value{"live"})).truth() && (ctx.get(s_4253, Value{"ordinary"})).truth()) && !((ctx.get(s_4253, Value{"garment"})).truth()))) {
            call(ctx, { ctx.get(Solver_3569->value, Value{"prepareSwing"}), Row{ctx.get(s_4253, Value{"sim"}), ctx.get(s_4253, Value{"ordinary"})} });
        }
        put(ctx, { s_4253, Value{"current"}, call(ctx, { anchorLocal_3904->value, Row{s_4253, pose_4256, solved_4265, ctx.get(s_4253, Value{"current"})} })[0] });
        {
            const Value _table26 = s_4253;
            const Value _key27 = Value{"prior"};
            const Value _table28 = s_4253;
            const Value _key29 = Value{"older"};
            const auto _values30 = Row{Value{}, Value{}};
            ctx.set(_table28, _key29, _values30[1]);
            ctx.set(_table26, _key27, _values30[0]);
        }
        {
            const Value _table31 = s_4253;
            const Value _key32 = Value{"previous"};
            const Value _table33 = s_4253;
            const Value _key34 = Value{"lastFixed"};
            const auto _values35 = Row{pose_4256, pose_4256};
            ctx.set(_table33, _key34, _values35[1]);
            ctx.set(_table31, _key32, _values35[0]);
        }
        writeDisplay_7046_250(ctx, join({ Row{s_4253, pose_4256}, call(ctx, { ctx.get(Solver_3569->value, Value{"display"}), Row{ctx.get(s_4253, Value{"display"}), pose_4256, solved_4265, Value{true}, ctx.get(s_4253, Value{"sim"})} }) }), writePose_3829);
        return Row{};
    }
    else {
        Value carry_4266 = ctx.get(s_4253, Value{"acc"});
        Value steps_4267 = Value{};
        Value firstFraction_4268 = Value{};
        Value borrow_4269 = Value{};
        if ((ctx.global("IASPalClockKernels")).truth()) {
            {
                const Value _table36 = s_4253;
                const Value _key37 = Value{"acc"};
                const Value _table38 = s_4253;
                const Value _key39 = Value{"nearTick"};
                const auto _values40 = call(ctx, { ctx.get(ctx.global("IASPalClockKernels"), Value{"contact"}), Row{carry_4266, dt_4254, fixed_4258, ctx.get(ctx.get(s_4253, Value{"clockGuard"}), Value{"fixed"}), ctx.get(s_4253, Value{"nearTick"})} });
                firstFraction_4268 = _values40[3];
                ctx.set(_table38, _key39, _values40[2]);
                ctx.set(_table36, _key37, _values40[1]);
                steps_4267 = _values40[0];
            }
        }
        else {
            Value time_4270 = Value{((carry_4266).number() + (dt_4254).number())};
            steps_4267 = Value{std::max(0.0, std::floor((((time_4270).number() / (fixed_4258).number()) + 1e-7)))};
            Value nearTick_4271 = Value{(Value{std::abs(((dt_4254).number() - (fixed_4258).number()))} <= Value{((fixed_4258).number() * .125)})};
            borrow_4269 = ([&] { const Value _operand41 = ([&] { const Value _operand42 = ([&] { const Value _operand43 = ([&] { const Value _operand44 = Value{(steps_4267 == Value{0.0})}; return _operand44.truth() ? Value{!((ctx.get(ctx.get(s_4253, Value{"clockGuard"}), Value{"fixed"})).truth())} : _operand44; }()); return _operand43.truth() ? nearTick_4271 : _operand43; }()); return _operand42.truth() ? ctx.get(s_4253, Value{"nearTick"}) : _operand42; }()); return _operand41.truth() ? Value{(Value{((fixed_4258).number() * .875)} <= time_4270)} : _operand41; }());
            if ((borrow_4269).truth()) {
                steps_4267 = Value{1.0};
            }
            put(ctx, { s_4253, Value{"nearTick"}, nearTick_4271 });
            put(ctx, { s_4253, Value{"acc"}, Value{((time_4270).number() - ((steps_4267).number() * (fixed_4258).number()))} });
        }
        put(ctx, { ctx.get(ctx.get(ctx.get(s_4253, Value{"display"}), Value{"profiles"}), Value{1.0}), Value{"frameRounds"}, ([&] { const Value _operand45 = ([&] { const Value _operand46 = Value{(Value{0.0} < steps_4267)}; return _operand46.truth() ? Value{1.0} : _operand46; }()); return !_operand45.truth() ? Value{2.0} : _operand45; }()) });
        put(ctx, { s_4253, Value{"ticks"}, steps_4267 });
        {
            double _index47 = 1.0;
            const double _limit48 = (steps_4267).number();
            for (; _index47 <= _limit48; ++_index47) {
                Value j_4272 = Value{_index47};
                Value fraction_4273 = ([&] { const Value _operand50 = ([&] { const Value _operand51 = Value{(j_4272 == Value{1.0})}; return _operand51.truth() ? firstFraction_4268 : _operand51; }()); return !_operand50.truth() ? Value{((((fixed_4258).number() * (j_4272).number()) - (carry_4266).number()) / (dt_4254).number())} : _operand50; }());
                if ((!((borrow_4269).truth()) && !(((j_4272 == Value{1.0}) && (firstFraction_4268).truth())))) {
                    fraction_4273 = Value{std::min(1.0, (fraction_4273).number())};
                }
                Value input_4274 = pose_4256;
                if ((fraction_4273 != Value{1.0})) {
                    if (!((ctx.get(s_4253, Value{"subA"})).truth())) {
                        reserveSubsteps_6215_213(ctx, Row{s_4253, pose_4256});
                    }
                    Value scratch_4275 = ([&] { const Value _operand52 = ([&] { const Value _operand53 = Value{(ctx.get(s_4253, Value{"lastFixed"}) == ctx.get(s_4253, Value{"subA"}))}; return _operand53.truth() ? ctx.get(s_4253, Value{"subB"}) : _operand53; }()); return !_operand52.truth() ? ctx.get(s_4253, Value{"subA"}) : _operand52; }());
                    input_4274 = call(ctx, { interpolateInput_3815->value, Row{ctx.get(s_4253, Value{"poseGroups"}), prev_4257, pose_4256, fraction_4273, scratch_4275} })[0];
                }
                put(ctx, { ctx.get(ctx.get(ctx.get(s_4253, Value{"sim"}), Value{"profiles"}), Value{1.0}), Value{"frameRounds"}, ([&] { const Value _operand54 = ([&] { const Value _operand55 = Value{(j_4272 == steps_4267)}; return _operand55.truth() ? Value{1.0} : _operand55; }()); return !_operand54.truth() ? Value{2.0} : _operand54; }()) });
                call(ctx, { ctx.get(Solver_3569->value, Value{"componentTick"}), Row{ctx.get(s_4253, Value{"sim"}), scope_4255, j_4272, ([&] { const Value _operand56 = Value{(j_4272 < steps_4267)}; return !_operand56.truth() ? Value{(input_4274 != pose_4256)} : _operand56; }())} });
                Value solved_4276 = call(ctx, { ctx.get(Solver_3569->value, Value{"step"}), Row{ctx.get(s_4253, Value{"sim"}), input_4274, Value{false}, Value{true}, Value{(j_4272 < Value{((steps_4267).number() - 1.0)})}} })[0];
                if ((Value{((steps_4267).number() - 1.0)} <= j_4272)) {
                    {
                        const Value _table57 = s_4253;
                        const Value _key58 = Value{"older"};
                        const Value _table59 = s_4253;
                        const Value _key60 = Value{"prior"};
                        const Value _table61 = s_4253;
                        const Value _key62 = Value{"current"};
                        const auto _values63 = join({ Row{ctx.get(s_4253, Value{"prior"}), ctx.get(s_4253, Value{"current"})}, call(ctx, { anchorLocal_3904->value, Row{s_4253, input_4274, solved_4276, ctx.get(s_4253, Value{"older"})} }) });
                        ctx.set(_table61, _key62, _values63[2]);
                        ctx.set(_table59, _key60, _values63[1]);
                        ctx.set(_table57, _key58, _values63[0]);
                    }
                }
                put(ctx, { s_4253, Value{"lastFixed"}, input_4274 });
            }
        }
    }
    put(ctx, { s_4253, Value{"previous"}, pose_4256 });
    const auto _values64 = Row{ctx.get(s_4253, Value{"prior"}), ctx.get(s_4253, Value{"current"}), Value{((ctx.get(s_4253, Value{"acc"})).number() / (fixed_4258).number())}};
    Value prior_4277 = _values64[0];
    Value current_4278 = _values64[1];
    Value phase_4279 = _values64[2];
    if (((phase_4279 < Value{(-1e-7)}) && (prior_4277).truth())) {
        {
            const auto _values65 = Row{ctx.get(s_4253, Value{"older"}), prior_4277, Value{((phase_4279).number() + 1.0)}};
            phase_4279 = _values65[2];
            current_4278 = _values65[1];
            prior_4277 = _values65[0];
        }
    }
    Value shown_4280 = call(ctx, { anchorWorld_3934->value, Row{s_4253, pose_4256, prior_4277, current_4278, phase_4279} })[0];
    call(ctx, { ctx.get(Solver_3569->value, Value{"componentTick"}), Row{ctx.get(s_4253, Value{"display"}), scope_4255, Value{10.0}} });
    writeDisplay_7046_250(ctx, join({ Row{s_4253, pose_4256}, call(ctx, { ctx.get(Solver_3569->value, Value{"display"}), Row{ctx.get(s_4253, Value{"display"}), pose_4256, shown_4280, reset_4259, ([&] { const Value _operand66 = Value{(ctx.get(s_4253, Value{"lastFixed"}) == pose_4256)}; return _operand66.truth() ? ctx.get(s_4253, Value{"sim"}) : _operand66; }()), dt_4254} }) }), writePose_3829);
    if ((aligned_4264).truth()) {
        Value fixedGroup_4281 = ctx.get(ctx.get(ctx.get(ctx.get(s_4253, Value{"sim"}), Value{"profiles"}), Value{1.0}), Value{"whole"});
        Value output_4282 = ctx.get(ctx.get(ctx.get(ctx.get(s_4253, Value{"display"}), Value{"profiles"}), Value{1.0}), Value{"whole"});
        if ((((((fixedGroup_4281).truth() && (output_4282).truth()) && (ctx.get(output_4282, Value{"outputMap"})).truth()) && !((ctx.get(output_4282, Value{"borrowed"})).truth())) && !((ctx.get(fixedGroup_4281, Value{"borrowed"})).truth()))) {
            put(ctx, { scope_4255, Value{"completed"}, ([&] { const Value _operand67 = ctx.get(scope_4255, Value{"completed"}); return !_operand67.truth() ? ctx.table() : _operand67; }()) });
            put(ctx, { ctx.get(scope_4255, Value{"completed"}), ctx.get(output_4282, Value{"signature"}), s_4253 });
        }
    }
    return {};
}

// IAS reference, line 7208
Row closure_7208_253(Context& ctx, const Row& args, Cell* U_3, Cell* Solver_3569, Cell* step_4252, Cell* stepViews_4001, Cell* unpack_1, Cell* garmentCurve_3644, Cell* curve_3637, Cell* garmentKernels_3661, Cell* atan2_2) {
    auto* w_4283 = ctx.cell(args[0]);
    auto* u_4284 = ctx.cell(args[1]);
    auto* id_4285 = ctx.cell(args[2]);
    auto* def_4286 = ctx.cell(args[3]);
    auto* route_4287 = ctx.cell(args[4]);
    auto* ordinary_4288 = ctx.cell(args[5]);
    auto* selectRoute_4289 = ctx.cell(args[6]);
    auto* legNodes_4290 = ctx.cell(ctx.table());
    {
        const Value _table2 = ctx.table(Row{Value{"l_thigh"}, Value{"r_thigh"}, Value{"l_knee"}, Value{"r_knee"}, Value{"l_foot"}, Value{"r_foot"}});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __4291 = Value{_index3};
            Value name_4292 = _entry1;
            if ((call(ctx, { ctx.get(U_3->value, Value{"has_node"}), Row{u_4284->value, name_4292} })[0]).truth()) {
                put(ctx, { legNodes_4290->value, call(ctx, { ctx.get(U_3->value, Value{"node"}), Row{u_4284->value, name_4292} })[0], Value{true} });
            }
        }
    }
    Value views_4301 = call(ctx, { ctx.get(Solver_3569->value, Value{"contactViews"}), Row{def_4286->value, ([&] { const Value _operand4 = selectRoute_4289->value; return _operand4.truth() ? u_4284->value : _operand4; }())} })[0];
    if (!((views_4301).truth())) {
        return bindView_7213_254(ctx, Row{def_4286->value}, route_4287, selectRoute_4289, Solver_3569, def_4286, ordinary_4288, u_4284, w_4283, id_4285, step_4252, legNodes_4290, unpack_1, garmentCurve_3644, curve_3637, garmentKernels_3661, atan2_2);
    }
    const auto _values5 = Row{ctx.table(), ctx.table()};
    Value states_4302 = _values5[0];
    Value bodies_4303 = _values5[1];
    {
        const Value _table7 = views_4301;
        for (int _index8 = 1;; ++_index8) {
            const Value _entry6 = ctx.get(_table7, Value{_index8});
            if (_entry6.isNil()) break;
            Value i_4304 = Value{_index8};
            Value part_4305 = _entry6;
            put(ctx, { states_4302, i_4304, bindView_7213_254(ctx, Row{part_4305}, route_4287, selectRoute_4289, Solver_3569, def_4286, ordinary_4288, u_4284, w_4283, id_4285, step_4252, legNodes_4290, unpack_1, garmentCurve_3644, curve_3637, garmentKernels_3661, atan2_2)[0] });
            put(ctx, { ctx.get(states_4302, i_4304), Value{"frameBodies"}, bodies_4303 });
            put(ctx, { ctx.get(states_4302, i_4304), Value{"deferUpdate"}, Value{(i_4304 < Value{static_cast<double>(ctx.length(views_4301))})} });
        }
    }
    return Row{([&] { auto _table9 = ctx.table(); put(ctx, { _table9, Value{"w"}, w_4283->value }); put(ctx, { _table9, Value{"u"}, u_4284->value }); put(ctx, { _table9, Value{"id"}, id_4285->value }); put(ctx, { _table9, Value{"def"}, def_4286->value }); put(ctx, { _table9, Value{"step"}, stepViews_4001->value }); put(ctx, { _table9, Value{"views"}, states_4302 }); put(ctx, { _table9, Value{"viewInputs"}, ctx.table() }); put(ctx, { _table9, Value{"frameBodies"}, bodies_4303 }); return _table9; }())};
}

// IAS reference, line 7213
Row bindView_7213_254(Context& ctx, const Row& args, Cell* route_4287, Cell* selectRoute_4289, Cell* Solver_3569, Cell* def_4286, Cell* ordinary_4288, Cell* u_4284, Cell* w_4283, Cell* id_4285, Cell* step_4252, Cell* legNodes_4290, Cell* unpack_1, Cell* garmentCurve_3644, Cell* curve_3637, Cell* garmentKernels_3661, Cell* atan2_2) {
    Value part_4294 = args[0];
    Value mode_4295 = route_4287->value;
    if ((((selectRoute_4289->value).truth() && ((ctx.get(part_4294, Value{"links"})).truth() || (ctx.get(part_4294, Value{"dynamic"})).truth())) && !((call(ctx, { ctx.get(Solver_3569->value, Value{"canSampleStrips"}), Row{part_4294} })[0]).truth()))) {
        if ((part_4294 != def_4286->value)) {
            {
                const Value _table2 = ([&] { const Value _operand4 = ctx.get(part_4294, Value{"dynamic"}); return !_operand4.truth() ? ctx.table() : _operand4; }());
                for (int _index3 = 1;; ++_index3) {
                    const Value _entry1 = ctx.get(_table2, Value{_index3});
                    if (_entry1.isNil()) break;
                    Value __4296 = Value{_index3};
                    Value entry_4297 = _entry1;
                    if ((call(ctx, { ctx.get(ordinary_4288->value, Value{"sweptBar"}), Row{entry_4297, ctx.get(ctx.get(part_4294, Value{"cols"}), ctx.get(entry_4297, Value{1.0}))} })[0]).truth()) {
                        put(ctx, { part_4294, Value{"contactSolver"}, Value{true} });
                    }
                }
            }
        }
        mode_4295 = call(ctx, { selectRoute_4289->value, Row{u_4284->value, part_4294} })[0];
    }
    Value state_4298 = newPoseState_6574_225(ctx, Row{w_4283->value, u_4284->value, id_4285->value, part_4294, step_4252->value, mode_4295}, unpack_1, garmentCurve_3644, curve_3637)[0];
    {
        const Value _table5 = state_4298;
        const Value _key6 = Value{"clockGuard"};
        const Value _table7 = state_4298;
        const Value _key8 = Value{"ordinary"};
        const auto _values9 = Row{ctx.table(), ordinary_4288->value};
        ctx.set(_table7, _key8, _values9[1]);
        ctx.set(_table5, _key6, _values9[0]);
    }
    {
        const Value _table11 = ctx.get(part_4294, Value{"cols"});
        for (int _index12 = 1;; ++_index12) {
            const Value _entry10 = ctx.get(_table11, Value{_index12});
            if (_entry10.isNil()) break;
            Value i_4299 = Value{_index12};
            Value col_4300 = _entry10;
            put(ctx, { ctx.get(state_4298, Value{"clockGuard"}), i_4299, ([&] { const Value _operand13 = ctx.get(legNodes_4290->value, ctx.get(col_4300, Value{1.0})); return !_operand13.truth() ? ctx.get(legNodes_4290->value, ctx.get(col_4300, Value{2.0})) : _operand13; }()) });
        }
    }
    if ((mode_4295 == Value{"garment"})) {
        put(ctx, { state_4298, Value{"garment"}, garmentProgram_6638_227(ctx, Row{state_4298}, unpack_1, garmentKernels_3661, garmentCurve_3644, Solver_3569, atan2_2)[0] });
    }
    return Row{state_4298};
}

// IAS reference, line 7248
Row closure_7248_255(Context& ctx, const Row& args, Cell* atan2_2, Cell* U_3, Cell* unpack_1) {
    auto* M_4306 = ctx.cell(ctx.table());
    const auto _values1 = Row{ctx.get(ctx.global("math"), Value{"sqrt"}), ctx.get(ctx.global("math"), Value{"max"}), ctx.get(ctx.global("math"), Value{"min"})};
    auto* sqrt_4307 = ctx.cell(_values1[0]);
    auto* max_4308 = ctx.cell(_values1[1]);
    auto* min_4309 = ctx.cell(_values1[2]);
    put(ctx, { M_4306->value, Value{"attachedPose"}, ctx.function([](Context& host, const Row& args) { return attachedPose_7322_264(host, args); }, {}) });
    auto* linkProjection_4608 = ctx.cell(ctx.function([sqrt_4307, min_4309](Context& host, const Row& args) { return linkProjection_7588_288(host, args, sqrt_4307, min_4309); }, {sqrt_4307, min_4309}));
    linkProjection_4608->value = ([&] { const Value _operand2 = ctx.global("IASPalLinkProjection"); return !_operand2.truth() ? linkProjection_4608->value : _operand2; }());
    auto* stripFrames_4704 = ctx.cell(ctx.function([atan2_2, sqrt_4307](Context& host, const Row& args) { return stripFrames_7719_294(host, args, atan2_2, sqrt_4307); }, {atan2_2, sqrt_4307}));
    if ((ctx.global("IASPalStripFrameKernels")).truth()) {
        stripFrames_4704->value = ctx.get(ctx.global("IASPalStripFrameKernels"), Value{"stripFrames"});
    }
    auto* projectBar_4955 = ctx.cell(ctx.function([sqrt_4307, min_4309, max_4308](Context& host, const Row& args) { return projectBar_8123_307(host, args, sqrt_4307, min_4309, max_4308); }, {sqrt_4307, min_4309, max_4308}));
    projectBar_4955->value = ([&] { const Value _operand3 = ctx.global("IASPalProjectBar"); return !_operand3.truth() ? projectBar_4955->value : _operand3; }());
    put(ctx, { M_4306->value, Value{"new"}, ctx.function([](Context& host, const Row& args) { return new_8212_310(host, args); }, {}) });
    auto* integrate_5057 = ctx.cell(ctx.function([sqrt_4307, max_4308, min_4309, atan2_2](Context& host, const Row& args) { return integrate_8259_312(host, args, sqrt_4307, max_4308, min_4309, atan2_2); }, {sqrt_4307, max_4308, min_4309, atan2_2}));
    if ((ctx.global("IASPalChainKernels")).truth()) {
        integrate_5057->value = ctx.get(ctx.global("IASPalChainKernels"), Value{"integrateOrdinary"});
    }
    auto* REFIT_RADIUS_5171 = ctx.cell(Value{.02});
    auto* refitRows_5354 = ctx.cell(ctx.function([integrate_5057, sqrt_4307, REFIT_RADIUS_5171, atan2_2, max_4308, min_4309](Context& host, const Row& args) { return refitRows_8700_323(host, args, integrate_5057, sqrt_4307, REFIT_RADIUS_5171, atan2_2, max_4308, min_4309); }, {integrate_5057, sqrt_4307, REFIT_RADIUS_5171, atan2_2, max_4308, min_4309}));
    put(ctx, { M_4306->value, Value{"sweptBar"}, ctx.function([](Context& host, const Row& args) { return sweptBar_8784_326(host, args); }, {}) });
    auto* LOCAL_PASSES_5396 = ctx.cell(Value{2.0});
    auto* PLANE_PASSES_5397 = ctx.cell(Value{2.0});
    auto* fitCone_5448 = ctx.cell(ctx.function([sqrt_4307](Context& host, const Row& args) { return fitCone_8898_329(host, args, sqrt_4307); }, {sqrt_4307}));
    if ((ctx.global("IASPalStripFrameKernels")).truth()) {
        fitCone_5448->value = ctx.get(ctx.global("IASPalStripFrameKernels"), Value{"fitCone"});
    }
    auto* staticPoints_5482 = ctx.cell(ctx.function([fitCone_5448, sqrt_4307, max_4308, min_4309, atan2_2](Context& host, const Row& args) { return staticPoints_8942_331(host, args, fitCone_5448, sqrt_4307, max_4308, min_4309, atan2_2); }, {fitCone_5448, sqrt_4307, max_4308, min_4309, atan2_2}));
    if ((ctx.global("IASPalBindStaticContacts")).truth()) {
        staticPoints_5482->value = call(ctx, { ctx.global("IASPalBindStaticContacts"), Row{staticPoints_5482->value} })[0];
    }
    auto* fitStrip_5612 = ctx.cell(ctx.function([fitCone_5448, sqrt_4307, staticPoints_5482](Context& host, const Row& args) { return fitStrip_9075_335(host, args, fitCone_5448, sqrt_4307, staticPoints_5482); }, {fitCone_5448, sqrt_4307, staticPoints_5482}));
    if ((ctx.global("IASPalChainKernels")).truth()) {
        fitStrip_5612->value = call(ctx, { ctx.get(ctx.global("IASPalChainKernels"), Value{"bindFitStrip"}), Row{staticPoints_5482->value} })[0];
    }
    put(ctx, { M_4306->value, Value{"beginLocal"}, ctx.function([unpack_1, sqrt_4307, LOCAL_PASSES_5396, PLANE_PASSES_5397, min_4309, max_4308](Context& host, const Row& args) { return beginLocal_9118_337(host, args, unpack_1, sqrt_4307, LOCAL_PASSES_5396, PLANE_PASSES_5397, min_4309, max_4308); }, {unpack_1, sqrt_4307, LOCAL_PASSES_5396, PLANE_PASSES_5397, min_4309, max_4308}) });
    put(ctx, { M_4306->value, Value{"localStep"}, ctx.function([linkProjection_4608, fitStrip_5612, LOCAL_PASSES_5396, stripFrames_4704, sqrt_4307, min_4309, max_4308, unpack_1, fitCone_5448, staticPoints_5482](Context& host, const Row& args) { return localStep_9130_338(host, args, linkProjection_4608, fitStrip_5612, LOCAL_PASSES_5396, stripFrames_4704, sqrt_4307, min_4309, max_4308, unpack_1, fitCone_5448, staticPoints_5482); }, {linkProjection_4608, fitStrip_5612, LOCAL_PASSES_5396, stripFrames_4704, sqrt_4307, min_4309, max_4308, unpack_1, fitCone_5448, staticPoints_5482}) });
    put(ctx, { M_4306->value, Value{"directParents"}, ctx.function([](Context& host, const Row& args) { return directParents_9190_339(host, args); }, {}) });
    put(ctx, { M_4306->value, Value{"splitContacts"}, ctx.function([U_3, M_4306](Context& host, const Row& args) { return splitContacts_9283_344(host, args, U_3, M_4306); }, {U_3, M_4306}) });
    put(ctx, { M_4306->value, Value{"ordinaryViews"}, ctx.function([U_3, M_4306](Context& host, const Row& args) { return ordinaryViews_9292_345(host, args, U_3, M_4306); }, {U_3, M_4306}) });
    put(ctx, { M_4306->value, Value{"bindSwing"}, ctx.function([max_4308](Context& host, const Row& args) { return bindSwing_9315_347(host, args, max_4308); }, {max_4308}) });
    auto* predictLeaf_5750 = ctx.cell(ctx.function([sqrt_4307, fitCone_5448, staticPoints_5482](Context& host, const Row& args) { return predictLeaf_9337_348(host, args, sqrt_4307, fitCone_5448, staticPoints_5482); }, {sqrt_4307, fitCone_5448, staticPoints_5482}));
    auto* fitSwing_5791 = ctx.cell(ctx.function([sqrt_4307, max_4308, min_4309, fitCone_5448, staticPoints_5482](Context& host, const Row& args) { return fitSwing_9382_349(host, args, sqrt_4307, max_4308, min_4309, fitCone_5448, staticPoints_5482); }, {sqrt_4307, max_4308, min_4309, fitCone_5448, staticPoints_5482}));
    put(ctx, { M_4306->value, Value{"bindSwingContacts"}, ctx.function([M_4306, REFIT_RADIUS_5171, max_4308](Context& host, const Row& args) { return bindSwingContacts_9504_352(host, args, M_4306, REFIT_RADIUS_5171, max_4308); }, {M_4306, REFIT_RADIUS_5171, max_4308}) });
    put(ctx, { M_4306->value, Value{"swingStep"}, ctx.function([predictLeaf_5750, fitSwing_5791, linkProjection_4608, stripFrames_4704, min_4309, max_4308, sqrt_4307](Context& host, const Row& args) { return swingStep_9535_353(host, args, predictLeaf_5750, fitSwing_5791, linkProjection_4608, stripFrames_4704, min_4309, max_4308, sqrt_4307); }, {predictLeaf_5750, fitSwing_5791, linkProjection_4608, stripFrames_4704, min_4309, max_4308, sqrt_4307}) });
    auto* fitWorld_5971 = ctx.cell(ctx.function([sqrt_4307, fitCone_5448, staticPoints_5482, max_4308, min_4309, atan2_2](Context& host, const Row& args) { return fitWorld_9715_358(host, args, sqrt_4307, fitCone_5448, staticPoints_5482, max_4308, min_4309, atan2_2); }, {sqrt_4307, fitCone_5448, staticPoints_5482, max_4308, min_4309, atan2_2}));
    if ((ctx.global("IASPalChainKernels")).truth()) {
        {
            const auto _values4 = call(ctx, { ctx.get(ctx.global("IASPalChainKernels"), Value{"bindWorldFitters"}), Row{staticPoints_5482->value} });
            fitWorld_5971->value = _values4[2];
            fitSwing_5791->value = _values4[1];
            predictLeaf_5750->value = _values4[0];
        }
    }
    auto* correctWorld_6034 = ctx.cell(ctx.function([fitSwing_5791, fitWorld_5971, integrate_5057, sqrt_4307, REFIT_RADIUS_5171, atan2_2, max_4308, min_4309](Context& host, const Row& args) { return correctWorld_9817_359(host, args, fitSwing_5791, fitWorld_5971, integrate_5057, sqrt_4307, REFIT_RADIUS_5171, atan2_2, max_4308, min_4309); }, {fitSwing_5791, fitWorld_5971, integrate_5057, sqrt_4307, REFIT_RADIUS_5171, atan2_2, max_4308, min_4309}));
    put(ctx, { M_4306->value, Value{"refitComponents"}, ctx.function([linkProjection_4608, stripFrames_4704, refitRows_5354, sqrt_4307, max_4308, min_4309, integrate_5057, REFIT_RADIUS_5171, atan2_2, projectBar_4955](Context& host, const Row& args) { return refitComponents_9873_362(host, args, linkProjection_4608, stripFrames_4704, refitRows_5354, sqrt_4307, max_4308, min_4309, integrate_5057, REFIT_RADIUS_5171, atan2_2, projectBar_4955); }, {linkProjection_4608, stripFrames_4704, refitRows_5354, sqrt_4307, max_4308, min_4309, integrate_5057, REFIT_RADIUS_5171, atan2_2, projectBar_4955}) });
    put(ctx, { M_4306->value, Value{"bindParts"}, ctx.function([M_4306, unpack_1, sqrt_4307, LOCAL_PASSES_5396, PLANE_PASSES_5397, min_4309, max_4308](Context& host, const Row& args) { return bindParts_9887_363(host, args, M_4306, unpack_1, sqrt_4307, LOCAL_PASSES_5396, PLANE_PASSES_5397, min_4309, max_4308); }, {M_4306, unpack_1, sqrt_4307, LOCAL_PASSES_5396, PLANE_PASSES_5397, min_4309, max_4308}) });
    put(ctx, { M_4306->value, Value{"stepParts"}, ctx.function([M_4306, fitWorld_5971, min_4309, max_4308, fitSwing_5791, stripFrames_4704, correctWorld_6034, sqrt_4307, linkProjection_4608, integrate_5057, REFIT_RADIUS_5171, atan2_2, projectBar_4955](Context& host, const Row& args) { return stepParts_9936_364(host, args, M_4306, fitWorld_5971, min_4309, max_4308, fitSwing_5791, stripFrames_4704, correctWorld_6034, sqrt_4307, linkProjection_4608, integrate_5057, REFIT_RADIUS_5171, atan2_2, projectBar_4955); }, {M_4306, fitWorld_5971, min_4309, max_4308, fitSwing_5791, stripFrames_4704, correctWorld_6034, sqrt_4307, linkProjection_4608, integrate_5057, REFIT_RADIUS_5171, atan2_2, projectBar_4955}) });
    put(ctx, { M_4306->value, Value{"step"}, ctx.function([M_4306, integrate_5057, sqrt_4307, REFIT_RADIUS_5171, max_4308, linkProjection_4608, stripFrames_4704, refitRows_5354, min_4309, atan2_2, projectBar_4955](Context& host, const Row& args) { return step_9968_365(host, args, M_4306, integrate_5057, sqrt_4307, REFIT_RADIUS_5171, max_4308, linkProjection_4608, stripFrames_4704, refitRows_5354, min_4309, atan2_2, projectBar_4955); }, {M_4306, integrate_5057, sqrt_4307, REFIT_RADIUS_5171, max_4308, linkProjection_4608, stripFrames_4704, refitRows_5354, min_4309, atan2_2, projectBar_4955}) });
    return Row{M_4306->value};
}

// IAS reference, line 7252
Row rotate_7252_256(Context& ctx, const Row& args) {
    Value q_4311 = args[0];
    Value x_4312 = args[1];
    Value y_4313 = args[2];
    Value z_4314 = args[3];
    const auto _values1 = Row{ctx.get(q_4311, Value{4.0}), ctx.get(q_4311, Value{5.0}), ctx.get(q_4311, Value{6.0}), ctx.get(q_4311, Value{7.0})};
    Value i_4315 = _values1[0];
    Value j_4316 = _values1[1];
    Value k_4317 = _values1[2];
    Value w_4318 = _values1[3];
    const auto _values2 = Row{Value{(2.0 * (((j_4316).number() * (z_4314).number()) - ((k_4317).number() * (y_4313).number())))}, Value{(2.0 * (((k_4317).number() * (x_4312).number()) - ((i_4315).number() * (z_4314).number())))}, Value{(2.0 * (((i_4315).number() * (y_4313).number()) - ((j_4316).number() * (x_4312).number())))}};
    Value a_4319 = _values2[0];
    Value b_4320 = _values2[1];
    Value c_4321 = _values2[2];
    return Row{Value{((((x_4312).number() + ((w_4318).number() * (a_4319).number())) + ((j_4316).number() * (c_4321).number())) - ((k_4317).number() * (b_4320).number()))}, Value{((((y_4313).number() + ((w_4318).number() * (b_4320).number())) + ((k_4317).number() * (a_4319).number())) - ((i_4315).number() * (c_4321).number()))}, Value{((((z_4314).number() + ((w_4318).number() * (c_4321).number())) + ((i_4315).number() * (b_4320).number())) - ((j_4316).number() * (a_4319).number()))}};
}

// IAS reference, line 7257
Row point_7257_257(Context& ctx, const Row& args) {
    Value q_4323 = args[0];
    Value x_4324 = args[1];
    Value y_4325 = args[2];
    Value z_4326 = args[3];
    const auto _values1 = rotate_7252_256(ctx, Row{q_4323, x_4324, y_4325, z_4326});
    Value a_4327 = _values1[0];
    Value b_4328 = _values1[1];
    Value c_4329 = _values1[2];
    return Row{Value{((a_4327).number() + (ctx.get(q_4323, Value{1.0})).number())}, Value{((b_4328).number() + (ctx.get(q_4323, Value{2.0})).number())}, Value{((c_4329).number() + (ctx.get(q_4323, Value{3.0})).number())}};
}

// IAS reference, line 7261
Row direction_7261_258(Context& ctx, const Row& args, Cell* sqrt_4307) {
    Value x_4331 = args[0];
    Value y_4332 = args[1];
    Value z_4333 = args[2];
    Value fx_4334 = args[3];
    Value fy_4335 = args[4];
    Value fz_4336 = args[5];
    Value d_4337 = Value{((((x_4331).number() * (x_4331).number()) + ((y_4332).number() * (y_4332).number())) + ((z_4333).number() * (z_4333).number()))};
    if ((d_4337 < Value{1e-14})) {
        return Row{fx_4334, fy_4335, fz_4336};
    }
    d_4337 = Value{(1.0 / std::sqrt((d_4337).number()))};
    return Row{Value{((x_4331).number() * (d_4337).number())}, Value{((y_4332).number() * (d_4337).number())}, Value{((z_4333).number() * (d_4337).number())}};
}

// IAS reference, line 7267
Row swing_7267_259(Context& ctx, const Row& args, Cell* sqrt_4307) {
    Value x_4339 = args[0];
    Value y_4340 = args[1];
    Value z_4341 = args[2];
    Value a_4342 = args[3];
    Value b_4343 = args[4];
    Value c_4344 = args[5];
    Value s_4345 = Value{(((1.0 + ((x_4339).number() * (a_4342).number())) + ((y_4340).number() * (b_4343).number())) + ((z_4341).number() * (c_4344).number()))};
    if ((s_4345 < Value{1e-7})) {
        if ((Value{std::abs((x_4339).number())} < Value{.8})) {
            {
                const auto _values1 = direction_7261_258(ctx, Row{Value{0.0}, z_4341, Value{(-(y_4340).number())}, Value{0.0}, Value{0.0}, Value{1.0}}, sqrt_4307);
                c_4344 = _values1[2];
                b_4343 = _values1[1];
                a_4342 = _values1[0];
            }
        }
        else {
            {
                const auto _values2 = direction_7261_258(ctx, Row{Value{(-(z_4341).number())}, Value{0.0}, x_4339, Value{0.0}, Value{0.0}, Value{1.0}}, sqrt_4307);
                c_4344 = _values2[2];
                b_4343 = _values2[1];
                a_4342 = _values2[0];
            }
        }
        return Row{a_4342, b_4343, c_4344, Value{0.0}};
    }
    const auto _values3 = Row{Value{(((y_4340).number() * (c_4344).number()) - ((z_4341).number() * (b_4343).number()))}, Value{(((z_4341).number() * (a_4342).number()) - ((x_4339).number() * (c_4344).number()))}, Value{(((x_4339).number() * (b_4343).number()) - ((y_4340).number() * (a_4342).number()))}};
    Value i_4346 = _values3[0];
    Value j_4347 = _values3[1];
    Value k_4348 = _values3[2];
    Value n_4349 = Value{(1.0 / std::sqrt((((((i_4346).number() * (i_4346).number()) + ((j_4347).number() * (j_4347).number())) + ((k_4348).number() * (k_4348).number())) + ((s_4345).number() * (s_4345).number()))))};
    return Row{Value{((i_4346).number() * (n_4349).number())}, Value{((j_4347).number() * (n_4349).number())}, Value{((k_4348).number() * (n_4349).number())}, Value{((s_4345).number() * (n_4349).number())}};
}

// IAS reference, line 7278
Row multiply_7278_260(Context& ctx, const Row& args) {
    Value out_4351 = args[0];
    Value i_4352 = args[1];
    Value j_4353 = args[2];
    Value k_4354 = args[3];
    Value w_4355 = args[4];
    Value src_4356 = args[5];
    const auto _values1 = Row{ctx.get(src_4356, Value{4.0}), ctx.get(src_4356, Value{5.0}), ctx.get(src_4356, Value{6.0}), ctx.get(src_4356, Value{7.0})};
    Value a_4357 = _values1[0];
    Value b_4358 = _values1[1];
    Value c_4359 = _values1[2];
    Value d_4360 = _values1[3];
    {
        const Value _table2 = out_4351;
        const Value _key3 = Value{4.0};
        const Value _table4 = out_4351;
        const Value _key5 = Value{5.0};
        const Value _table6 = out_4351;
        const Value _key7 = Value{6.0};
        const Value _table8 = out_4351;
        const Value _key9 = Value{7.0};
        const auto _values10 = Row{Value{(((((w_4355).number() * (a_4357).number()) + ((i_4352).number() * (d_4360).number())) + ((j_4353).number() * (c_4359).number())) - ((k_4354).number() * (b_4358).number()))}, Value{(((((w_4355).number() * (b_4358).number()) - ((i_4352).number() * (c_4359).number())) + ((j_4353).number() * (d_4360).number())) + ((k_4354).number() * (a_4357).number()))}, Value{(((((w_4355).number() * (c_4359).number()) + ((i_4352).number() * (b_4358).number())) - ((j_4353).number() * (a_4357).number())) + ((k_4354).number() * (d_4360).number()))}, Value{(((((w_4355).number() * (d_4360).number()) - ((i_4352).number() * (a_4357).number())) - ((j_4353).number() * (b_4358).number())) - ((k_4354).number() * (c_4359).number()))}};
        ctx.set(_table8, _key9, _values10[3]);
        ctx.set(_table6, _key7, _values10[2]);
        ctx.set(_table4, _key5, _values10[1]);
        ctx.set(_table2, _key3, _values10[0]);
    }
    return {};
}

// IAS reference, line 7282
Row collider_points_7282_261(Context& ctx, const Row& args, Cell* sqrt_4307) {
    Value profile_4362 = args[0];
    Value poses_4363 = args[1];
    Value shared_4364 = ctx.get(profile_4362, Value{"frameBodies"});
    {
        const Value _table2 = ctx.get(ctx.get(profile_4362, Value{"def"}), Value{"cols"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value n_4365 = Value{_index3};
            Value s_4366 = _entry1;
            Value c_4367 = ctx.get(ctx.get(profile_4362, Value{"cols"}), n_4365);
            Value id_4368 = ([&] { const Value _operand4 = shared_4364; return _operand4.truth() ? ctx.get(ctx.get(ctx.get(profile_4362, Value{"def"}), Value{"bodyIds"}), n_4365) : _operand4; }());
            Value src_4369 = ([&] { const Value _operand5 = shared_4364; return _operand5.truth() ? ctx.get(shared_4364, id_4368) : _operand5; }());
            if ((src_4369).truth()) {
                {
                    const Value _table6 = c_4367;
                    const Value _key7 = Value{1.0};
                    const Value _table8 = c_4367;
                    const Value _key9 = Value{2.0};
                    const Value _table10 = c_4367;
                    const Value _key11 = Value{3.0};
                    const auto _values12 = Row{ctx.get(src_4369, Value{1.0}), ctx.get(src_4369, Value{2.0}), ctx.get(src_4369, Value{3.0})};
                    ctx.set(_table10, _key11, _values12[2]);
                    ctx.set(_table8, _key9, _values12[1]);
                    ctx.set(_table6, _key7, _values12[0]);
                }
                {
                    const Value _table13 = c_4367;
                    const Value _key14 = Value{4.0};
                    const Value _table15 = c_4367;
                    const Value _key16 = Value{5.0};
                    const Value _table17 = c_4367;
                    const Value _key18 = Value{6.0};
                    const Value _table19 = c_4367;
                    const Value _key20 = Value{7.0};
                    const auto _values21 = Row{ctx.get(src_4369, Value{4.0}), ctx.get(src_4369, Value{5.0}), ctx.get(src_4369, Value{6.0}), ctx.get(src_4369, Value{7.0})};
                    ctx.set(_table19, _key20, _values21[3]);
                    ctx.set(_table17, _key18, _values21[2]);
                    ctx.set(_table15, _key16, _values21[1]);
                    ctx.set(_table13, _key14, _values21[0]);
                }
            }
            else {
                {
                    const Value _table22 = c_4367;
                    const Value _key23 = Value{1.0};
                    const Value _table24 = c_4367;
                    const Value _key25 = Value{2.0};
                    const Value _table26 = c_4367;
                    const Value _key27 = Value{3.0};
                    const auto _values28 = point_7257_257(ctx, Row{ctx.get(poses_4363, ctx.get(s_4366, Value{1.0})), ctx.get(s_4366, Value{3.0}), ctx.get(s_4366, Value{4.0}), ctx.get(s_4366, Value{5.0})});
                    ctx.set(_table26, _key27, _values28[2]);
                    ctx.set(_table24, _key25, _values28[1]);
                    ctx.set(_table22, _key23, _values28[0]);
                }
                const auto _values29 = point_7257_257(ctx, Row{ctx.get(poses_4363, ctx.get(s_4366, Value{2.0})), ctx.get(s_4366, Value{6.0}), ctx.get(s_4366, Value{7.0}), ctx.get(s_4366, Value{8.0})});
                Value bx_4370 = _values29[0];
                Value by_4371 = _values29[1];
                Value bz_4372 = _values29[2];
                {
                    const Value _table30 = c_4367;
                    const Value _key31 = Value{4.0};
                    const Value _table32 = c_4367;
                    const Value _key33 = Value{5.0};
                    const Value _table34 = c_4367;
                    const Value _key35 = Value{6.0};
                    const auto _values36 = Row{Value{((bx_4370).number() - (ctx.get(c_4367, Value{1.0})).number())}, Value{((by_4371).number() - (ctx.get(c_4367, Value{2.0})).number())}, Value{((bz_4372).number() - (ctx.get(c_4367, Value{3.0})).number())}};
                    ctx.set(_table34, _key35, _values36[2]);
                    ctx.set(_table32, _key33, _values36[1]);
                    ctx.set(_table30, _key31, _values36[0]);
                }
                Value length_4373 = Value{((square((ctx.get(c_4367, Value{4.0})).number()) + square((ctx.get(c_4367, Value{5.0})).number())) + square((ctx.get(c_4367, Value{6.0})).number()))};
                put(ctx, { c_4367, Value{7.0}, ([&] { const Value _operand37 = ([&] { const Value _operand38 = ([&] { const Value _operand39 = Value{(ctx.get(s_4366, Value{10.0}) == Value{1.0})}; return _operand39.truth() ? Value{(Value{1e-12} < length_4373)} : _operand39; }()); return _operand38.truth() ? Value{(1.0 / (length_4373).number())} : _operand38; }()); return !_operand37.truth() ? Value{0.0} : _operand37; }()) });
                if ((ctx.get(s_4366, Value{10.0}) == Value{2.0})) {
                    {
                        const Value _table40 = c_4367;
                        const Value _key41 = Value{4.0};
                        const Value _table42 = c_4367;
                        const Value _key43 = Value{5.0};
                        const Value _table44 = c_4367;
                        const Value _key45 = Value{6.0};
                        const auto _values46 = direction_7261_258(ctx, rotate_7252_256(ctx, Row{ctx.get(poses_4363, ctx.get(s_4366, Value{1.0})), ctx.get(s_4366, Value{6.0}), ctx.get(s_4366, Value{7.0}), ctx.get(s_4366, Value{8.0})}), sqrt_4307);
                        ctx.set(_table44, _key45, _values46[2]);
                        ctx.set(_table42, _key43, _values46[1]);
                        ctx.set(_table40, _key41, _values46[0]);
                    }
                }
                if ((shared_4364).truth()) {
                    put(ctx, { shared_4364, id_4368, c_4367 });
                }
            }
            put(ctx, { c_4367, Value{8.0}, ctx.get(s_4366, Value{9.0}) });
            put(ctx, { c_4367, Value{9.0}, ctx.get(s_4366, Value{10.0}) });
            put(ctx, { c_4367, Value{"inside"}, ctx.get(s_4366, Value{11.0}) });
        }
    }
    return {};
}

// IAS reference, line 7308
Row frameDelta_7308_262(Context& ctx, const Row& args) {
    Value src_4375 = args[0];
    Value dst_4376 = args[1];
    Value q_4377 = args[2];
    q_4377 = ([&] { const Value _operand1 = q_4377; return !_operand1.truth() ? ctx.table() : _operand1; }());
    const auto _values2 = Row{ctx.get(dst_4376, Value{4.0}), ctx.get(dst_4376, Value{5.0}), ctx.get(dst_4376, Value{6.0}), ctx.get(dst_4376, Value{7.0})};
    Value i_4378 = _values2[0];
    Value j_4379 = _values2[1];
    Value k_4380 = _values2[2];
    Value w_4381 = _values2[3];
    const auto _values3 = Row{Value{(-(ctx.get(src_4375, Value{4.0})).number())}, Value{(-(ctx.get(src_4375, Value{5.0})).number())}, Value{(-(ctx.get(src_4375, Value{6.0})).number())}, ctx.get(src_4375, Value{7.0})};
    Value a_4382 = _values3[0];
    Value b_4383 = _values3[1];
    Value c_4384 = _values3[2];
    Value d_4385 = _values3[3];
    {
        const Value _table4 = q_4377;
        const Value _key5 = Value{4.0};
        const Value _table6 = q_4377;
        const Value _key7 = Value{5.0};
        const Value _table8 = q_4377;
        const Value _key9 = Value{6.0};
        const Value _table10 = q_4377;
        const Value _key11 = Value{7.0};
        const auto _values12 = Row{Value{(((((w_4381).number() * (a_4382).number()) + ((i_4378).number() * (d_4385).number())) + ((j_4379).number() * (c_4384).number())) - ((k_4380).number() * (b_4383).number()))}, Value{(((((w_4381).number() * (b_4383).number()) - ((i_4378).number() * (c_4384).number())) + ((j_4379).number() * (d_4385).number())) + ((k_4380).number() * (a_4382).number()))}, Value{(((((w_4381).number() * (c_4384).number()) + ((i_4378).number() * (b_4383).number())) - ((j_4379).number() * (a_4382).number())) + ((k_4380).number() * (d_4385).number()))}, Value{(((((w_4381).number() * (d_4385).number()) - ((i_4378).number() * (a_4382).number())) - ((j_4379).number() * (b_4383).number())) - ((k_4380).number() * (c_4384).number()))}};
        ctx.set(_table10, _key11, _values12[3]);
        ctx.set(_table8, _key9, _values12[2]);
        ctx.set(_table6, _key7, _values12[1]);
        ctx.set(_table4, _key5, _values12[0]);
    }
    return Row{q_4377};
}

// IAS reference, line 7315
Row movePose_7315_263(Context& ctx, const Row& args) {
    Value p_4387 = args[0];
    Value src_4388 = args[1];
    Value dst_4389 = args[2];
    Value q_4390 = args[3];
    Value out_4391 = args[4];
    const auto _values1 = rotate_7252_256(ctx, Row{q_4390, Value{((ctx.get(p_4387, Value{1.0})).number() - (ctx.get(src_4388, Value{1.0})).number())}, Value{((ctx.get(p_4387, Value{2.0})).number() - (ctx.get(src_4388, Value{2.0})).number())}, Value{((ctx.get(p_4387, Value{3.0})).number() - (ctx.get(src_4388, Value{3.0})).number())}});
    Value x_4392 = _values1[0];
    Value y_4393 = _values1[1];
    Value z_4394 = _values1[2];
    out_4391 = ([&] { const Value _operand2 = out_4391; return !_operand2.truth() ? ctx.table() : _operand2; }());
    {
        const Value _table3 = out_4391;
        const Value _key4 = Value{1.0};
        const Value _table5 = out_4391;
        const Value _key6 = Value{2.0};
        const Value _table7 = out_4391;
        const Value _key8 = Value{3.0};
        const auto _values9 = Row{Value{((ctx.get(dst_4389, Value{1.0})).number() + (x_4392).number())}, Value{((ctx.get(dst_4389, Value{2.0})).number() + (y_4393).number())}, Value{((ctx.get(dst_4389, Value{3.0})).number() + (z_4394).number())}};
        ctx.set(_table7, _key8, _values9[2]);
        ctx.set(_table5, _key6, _values9[1]);
        ctx.set(_table3, _key4, _values9[0]);
    }
    multiply_7278_260(ctx, Row{out_4391, ctx.get(q_4390, Value{4.0}), ctx.get(q_4390, Value{5.0}), ctx.get(q_4390, Value{6.0}), ctx.get(q_4390, Value{7.0}), p_4387});
    return Row{out_4391};
}

// IAS reference, line 7322
Row attachedPose_7322_264(Context& ctx, const Row& args) {
    Value out_4395 = args[0];
    Value p_4396 = args[1];
    Value src_4397 = args[2];
    Value dst_4398 = args[3];
    Value scratch_4399 = args[4];
    return movePose_7315_263(ctx, Row{p_4396, src_4397, dst_4398, frameDelta_7308_262(ctx, Row{src_4397, dst_4398, scratch_4399})[0], out_4395});
}

// IAS reference, line 7325
Row project_contacts_7325_265(Context& ctx, const Row& args, Cell* max_4308, Cell* min_4309, Cell* sqrt_4307) {
    Value x_4401 = args[0];
    Value y_4402 = args[1];
    Value z_4403 = args[2];
    Value j_4404 = args[3];
    Value cols_4405 = args[4];
    Value fx_4406 = args[5];
    Value fy_4407 = args[6];
    Value fz_4408 = args[7];
    {
        const Value _table2 = ctx.get(j_4404, Value{7.0});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __4409 = Value{_index3};
            Value idx_4410 = _entry1;
            Value c_4411 = ctx.get(cols_4405, idx_4410);
            const auto _values4 = Row{Value{((x_4401).number() - (ctx.get(c_4411, Value{1.0})).number())}, Value{((y_4402).number() - (ctx.get(c_4411, Value{2.0})).number())}, Value{((z_4403).number() - (ctx.get(c_4411, Value{3.0})).number())}};
            Value dx_4412 = _values4[0];
            Value dy_4413 = _values4[1];
            Value dz_4414 = _values4[2];
            if ((ctx.get(c_4411, Value{9.0}) == Value{2.0})) {
                Value push_4415 = Value{(((ctx.get(j_4404, Value{6.0})).number() + (ctx.get(c_4411, Value{8.0})).number()) - ((((dx_4412).number() * (ctx.get(c_4411, Value{4.0})).number()) + ((dy_4413).number() * (ctx.get(c_4411, Value{5.0})).number())) + ((dz_4414).number() * (ctx.get(c_4411, Value{6.0})).number())))};
                if ((Value{0.0} < push_4415)) {
                    {
                        const auto _values5 = Row{Value{((x_4401).number() + ((push_4415).number() * (ctx.get(c_4411, Value{4.0})).number()))}, Value{((y_4402).number() + ((push_4415).number() * (ctx.get(c_4411, Value{5.0})).number()))}, Value{((z_4403).number() + ((push_4415).number() * (ctx.get(c_4411, Value{6.0})).number()))}};
                        z_4403 = _values5[2];
                        y_4402 = _values5[1];
                        x_4401 = _values5[0];
                    }
                }
            }
            else {
                Value t_4416 = Value{std::max(0.0, std::min(1.0, (((((dx_4412).number() * (ctx.get(c_4411, Value{4.0})).number()) + ((dy_4413).number() * (ctx.get(c_4411, Value{5.0})).number())) + ((dz_4414).number() * (ctx.get(c_4411, Value{6.0})).number())) * (ctx.get(c_4411, Value{7.0})).number())))};
                {
                    const auto _values6 = Row{Value{((dx_4412).number() - ((t_4416).number() * (ctx.get(c_4411, Value{4.0})).number()))}, Value{((dy_4413).number() - ((t_4416).number() * (ctx.get(c_4411, Value{5.0})).number()))}, Value{((dz_4414).number() - ((t_4416).number() * (ctx.get(c_4411, Value{6.0})).number()))}};
                    dz_4414 = _values6[2];
                    dy_4413 = _values6[1];
                    dx_4412 = _values6[0];
                }
                Value d2_4417 = Value{((((dx_4412).number() * (dx_4412).number()) + ((dy_4413).number() * (dy_4413).number())) + ((dz_4414).number() * (dz_4414).number()))};
                Value radius_4418 = Value{((ctx.get(j_4404, Value{6.0})).number() + (ctx.get(c_4411, Value{8.0})).number())};
                if ((ctx.get(c_4411, Value{"inside"})).truth()) {
                    radius_4418 = Value{std::max(0.0, ((ctx.get(c_4411, Value{8.0})).number() - (ctx.get(j_4404, Value{6.0})).number()))};
                }
                if ((((ctx.get(c_4411, Value{"inside"})).truth() && (Value{((radius_4418).number() * (radius_4418).number())} < d2_4417)) || (!((ctx.get(c_4411, Value{"inside"})).truth()) && (d2_4417 < Value{((radius_4418).number() * (radius_4418).number())})))) {
                    const auto _values7 = direction_7261_258(ctx, Row{dx_4412, dy_4413, dz_4414, fx_4406, fy_4407, fz_4408}, sqrt_4307);
                    Value nx_4419 = _values7[0];
                    Value ny_4420 = _values7[1];
                    Value nz_4421 = _values7[2];
                    {
                        const auto _values8 = Row{Value{(((x_4401).number() - (dx_4412).number()) + ((nx_4419).number() * (radius_4418).number()))}, Value{(((y_4402).number() - (dy_4413).number()) + ((ny_4420).number() * (radius_4418).number()))}, Value{(((z_4403).number() - (dz_4414).number()) + ((nz_4421).number() * (radius_4418).number()))}};
                        z_4403 = _values8[2];
                        y_4402 = _values8[1];
                        x_4401 = _values8[0];
                    }
                }
            }
        }
    }
    return Row{x_4401, y_4402, z_4403};
}

// IAS reference, line 7345
Row hingeBasis_7345_266(Context& ctx, const Row& args, Cell* sqrt_4307) {
    Value axis_4423 = args[0];
    Value dx_4424 = args[1];
    Value dy_4425 = args[2];
    Value dz_4426 = args[3];
    const auto _values1 = Row{ctx.get(axis_4423, Value{1.0}), ctx.get(axis_4423, Value{2.0}), ctx.get(axis_4423, Value{3.0})};
    Value x_4427 = _values1[0];
    Value y_4428 = _values1[1];
    Value z_4429 = _values1[2];
    Value n_4430 = Value{std::sqrt(((((x_4427).number() * (x_4427).number()) + ((y_4428).number() * (y_4428).number())) + ((z_4429).number() * (z_4429).number())))};
    if ((n_4430 <= Value{1e-7})) {
        {
            const auto _values2 = Row{Value{1.0}, Value{0.0}, Value{0.0}};
            z_4429 = _values2[2];
            y_4428 = _values2[1];
            x_4427 = _values2[0];
        }
    }
    else {
        Value inv_4431 = Value{(1.0 / (n_4430).number())};
        {
            const auto _values3 = Row{Value{((x_4427).number() * (inv_4431).number())}, Value{((y_4428).number() * (inv_4431).number())}, Value{((z_4429).number() * (inv_4431).number())}};
            z_4429 = _values3[2];
            y_4428 = _values3[1];
            x_4427 = _values3[0];
        }
    }
    {
        const Value _table4 = axis_4423;
        const Value _key5 = Value{"x"};
        const Value _table6 = axis_4423;
        const Value _key7 = Value{"y"};
        const Value _table8 = axis_4423;
        const Value _key9 = Value{"z"};
        const auto _values10 = Row{x_4427, y_4428, z_4429};
        ctx.set(_table8, _key9, _values10[2]);
        ctx.set(_table6, _key7, _values10[1]);
        ctx.set(_table4, _key5, _values10[0]);
    }
    Value dot_4432 = Value{((((dx_4424).number() * (x_4427).number()) + ((dy_4425).number() * (y_4428).number())) + ((dz_4426).number() * (z_4429).number()))};
    const auto _values11 = Row{Value{((dx_4424).number() - ((x_4427).number() * (dot_4432).number()))}, Value{((dy_4425).number() - ((y_4428).number() * (dot_4432).number()))}, Value{((dz_4426).number() - ((z_4429).number() * (dot_4432).number()))}};
    Value a_4433 = _values11[0];
    Value b_4434 = _values11[1];
    Value c_4435 = _values11[2];
    n_4430 = Value{std::sqrt(((((a_4433).number() * (a_4433).number()) + ((b_4434).number() * (b_4434).number())) + ((c_4435).number() * (c_4435).number())))};
    if ((n_4430 <= Value{1e-7})) {
        if ((Value{std::abs((x_4427).number())} < Value{.8})) {
            {
                const auto _values12 = Row{Value{0.0}, z_4429, Value{(-(y_4428).number())}};
                c_4435 = _values12[2];
                b_4434 = _values12[1];
                a_4433 = _values12[0];
            }
        }
        else {
            {
                const auto _values13 = Row{Value{(-(z_4429).number())}, Value{0.0}, x_4427};
                c_4435 = _values13[2];
                b_4434 = _values13[1];
                a_4433 = _values13[0];
            }
        }
        n_4430 = Value{std::sqrt(((((a_4433).number() * (a_4433).number()) + ((b_4434).number() * (b_4434).number())) + ((c_4435).number() * (c_4435).number())))};
    }
    Value inv_4436 = Value{(1.0 / (n_4430).number())};
    {
        const auto _values14 = Row{Value{((a_4433).number() * (inv_4436).number())}, Value{((b_4434).number() * (inv_4436).number())}, Value{((c_4435).number() * (inv_4436).number())}};
        c_4435 = _values14[2];
        b_4434 = _values14[1];
        a_4433 = _values14[0];
    }
    {
        const Value _table15 = axis_4423;
        const Value _key16 = Value{"a"};
        const Value _table17 = axis_4423;
        const Value _key18 = Value{"b"};
        const Value _table19 = axis_4423;
        const Value _key20 = Value{"c"};
        const auto _values21 = Row{a_4433, b_4434, c_4435};
        ctx.set(_table19, _key20, _values21[2]);
        ctx.set(_table17, _key18, _values21[1]);
        ctx.set(_table15, _key16, _values21[0]);
    }
    {
        const Value _table22 = axis_4423;
        const Value _key23 = Value{"u"};
        const Value _table24 = axis_4423;
        const Value _key25 = Value{"v"};
        const Value _table26 = axis_4423;
        const Value _key27 = Value{"w"};
        const auto _values28 = Row{Value{(((y_4428).number() * (c_4435).number()) - ((z_4429).number() * (b_4434).number()))}, Value{(((z_4429).number() * (a_4433).number()) - ((x_4427).number() * (c_4435).number()))}, Value{(((x_4427).number() * (b_4434).number()) - ((y_4428).number() * (a_4433).number()))}};
        ctx.set(_table26, _key27, _values28[2]);
        ctx.set(_table24, _key25, _values28[1]);
        ctx.set(_table22, _key23, _values28[0]);
    }
    return {};
}

} // namespace ias::game::secondary::compiled
