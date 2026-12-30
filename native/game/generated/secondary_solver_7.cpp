// IAS secondary motion compiled by tools/native-port/emit.py.
#include "secondary_solver.hpp"

namespace ias::game::secondary::compiled {
// IAS reference, line 9936
Row stepParts_9936_364(Context& ctx, const Row& args, Cell* M_4306, Cell* fitWorld_5971, Cell* min_4309, Cell* max_4308, Cell* fitSwing_5791, Cell* stripFrames_4704, Cell* correctWorld_6034, Cell* sqrt_4307, Cell* linkProjection_4608, Cell* integrate_5057, Cell* REFIT_RADIUS_5171, Cell* atan2_2, Cell* projectBar_4955) {
    Value parts_6096 = args[0];
    Value poses_6097 = args[1];
    Value over_6098 = args[2];
    Value historyOnly_6099 = args[3];
    if ((ctx.get(parts_6096, Value{"swing"})).truth()) {
        call(ctx, { ctx.get(M_4306->value, Value{"swingStep"}), Row{ctx.get(parts_6096, Value{"swing"}), poses_6097, over_6098, historyOnly_6099} });
    }
    else if ((ctx.get(parts_6096, Value{"world"})).truth()) {
        worldBounds_9482_350(ctx, Row{ctx.get(parts_6096, Value{"cols"})}, min_4309, max_4308);
    }
    {
        const Value _table2 = ctx.get(parts_6096, Value{"localGroups"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __6100 = Value{_index3};
            Value g_6101 = _entry1;
            Value plan_6102 = ctx.get(g_6101, Value{"localPlan"});
            Value output_6103 = ([&] { const Value _operand4 = Value{!((historyOnly_6099).truth())}; return _operand4.truth() ? ([&] { const Value _operand5 = ([&] { const Value _operand6 = ctx.get(g_6101, Value{"relative"}); return _operand6.truth() ? over_6098 : _operand6; }()); return !_operand5.truth() ? ctx.get(g_6101, Value{"localOutput"}) : _operand5; }()) : _operand4; }());
            call(ctx, { ctx.get(M_4306->value, Value{"localStep"}), Row{g_6101, plan_6102, poses_6097, output_6103} });
            if (((output_6103).truth() && !((ctx.get(g_6101, Value{"relative"})).truth()))) {
                Value base_6104 = ctx.get(poses_6097, ctx.get(plan_6102, Value{"root"}));
                {
                    const Value _table8 = ctx.get(ctx.get(g_6101, Value{"def"}), Value{"localBones"});
                    for (int _index9 = 1;; ++_index9) {
                        const Value _entry7 = ctx.get(_table8, Value{_index9});
                        if (_entry7.isNil()) break;
                        Value __6105 = Value{_index9};
                        Value bone_6106 = _entry7;
                        Value id_6107 = ctx.get(bone_6106, Value{1.0});
                        const auto _values10 = Row{ctx.get(output_6103, id_6107), ctx.get(over_6098, id_6107)};
                        Value src_6108 = _values10[0];
                        Value dst_6109 = _values10[1];
                        {
                            const Value _table11 = dst_6109;
                            const Value _key12 = Value{1.0};
                            const Value _table13 = dst_6109;
                            const Value _key14 = Value{2.0};
                            const Value _table15 = dst_6109;
                            const Value _key16 = Value{3.0};
                            const auto _values17 = point_7257_257(ctx, Row{base_6104, ctx.get(src_6108, Value{1.0}), ctx.get(src_6108, Value{2.0}), ctx.get(src_6108, Value{3.0})});
                            ctx.set(_table15, _key16, _values17[2]);
                            ctx.set(_table13, _key14, _values17[1]);
                            ctx.set(_table11, _key12, _values17[0]);
                        }
                        multiply_7278_260(ctx, Row{dst_6109, ctx.get(base_6104, Value{4.0}), ctx.get(base_6104, Value{5.0}), ctx.get(base_6104, Value{6.0}), ctx.get(base_6104, Value{7.0}), src_6108});
                    }
                }
            }
        }
    }
    {
        const Value _table19 = ctx.get(parts_6096, Value{"general"});
        for (int _index20 = 1;; ++_index20) {
            const Value _entry18 = ctx.get(_table19, Value{_index20});
            if (_entry18.isNil()) break;
            Value __6110 = Value{_index20};
            Value g_6111 = _entry18;
            if ((ctx.get(g_6111, Value{"world"})).truth()) {
                stepWorld_9828_360(ctx, Row{g_6111, poses_6097, over_6098, historyOnly_6099}, fitSwing_5791, fitWorld_5971, stripFrames_4704, correctWorld_6034, sqrt_4307, max_4308, linkProjection_4608, min_4309, integrate_5057, REFIT_RADIUS_5171, atan2_2, projectBar_4955);
            }
            else {
                {
                    const Value _table22 = ctx.get(g_6111, Value{"refits"});
                    for (int _index23 = 1;; ++_index23) {
                        const Value _entry21 = ctx.get(_table22, Value{_index23});
                        if (_entry21.isNil()) break;
                        Value __6112 = Value{_index23};
                        Value rows_6113 = _entry21;
                        call(ctx, { fitWorld_5971->value, Row{rows_6113, poses_6097, over_6098, Value{false}} });
                        if ((!((ctx.get(rows_6113, Value{"publish"})).truth()) && !((historyOnly_6099).truth()))) {
                            publishChain_8238_311(ctx, Row{ctx.get(rows_6113, Value{"chain"}), ctx.get(rows_6113, Value{"states"}), poses_6097, over_6098}, sqrt_4307);
                        }
                    }
                }
            }
        }
    }
    return {};
}

// IAS reference, line 9968
Row step_9968_365(Context& ctx, const Row& args, Cell* M_4306, Cell* integrate_5057, Cell* sqrt_4307, Cell* REFIT_RADIUS_5171, Cell* max_4308, Cell* linkProjection_4608, Cell* stripFrames_4704, Cell* refitRows_5354, Cell* min_4309, Cell* atan2_2, Cell* projectBar_4955) {
    Value obj_6114 = args[0];
    Value poses_6115 = args[1];
    Value reset_6116 = args[2];
    Value bucket_6117 = args[3];
    Value intermediate_6118 = args[4];
    Value historyOnly_6119 = args[5];
    Value single_6120 = ctx.get(ctx.get(obj_6114, Value{"profiles"}), Value{1.0});
    if ((((single_6120).truth() && !((reset_6116).truth())) && ((ctx.get(single_6120, Value{"swingPlan"})).truth() || (ctx.get(single_6120, Value{"parts"})).truth()))) {
        collider_points_7282_261(ctx, Row{single_6120, poses_6115}, sqrt_4307);
        if ((ctx.get(single_6120, Value{"parts"})).truth()) {
            call(ctx, { ctx.get(M_4306->value, Value{"stepParts"}), Row{ctx.get(single_6120, Value{"parts"}), poses_6115, ctx.get(obj_6114, Value{"overrides"}), historyOnly_6119} });
        }
        else {
            call(ctx, { ctx.get(M_4306->value, Value{"swingStep"}), Row{single_6120, poses_6115, ctx.get(obj_6114, Value{"overrides"}), historyOnly_6119} });
        }
        return Row{ctx.get(obj_6114, Value{"overrides"})};
    }
    {
        const Value _table2 = ctx.get(obj_6114, Value{"profiles"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __6121 = Value{_index3};
            Value p_6122 = _entry1;
            collider_points_7282_261(ctx, Row{p_6122, poses_6115}, sqrt_4307);
            if ((((ctx.get(ctx.get(p_6122, Value{"def"}), Value{"links"})).truth() || (ctx.get(ctx.get(p_6122, Value{"def"}), Value{"dynamic"})).truth()) && !((ctx.get(p_6122, Value{"refits"})).truth()))) {
                put(ctx, { p_6122, Value{"refits"}, bindRefits_8408_316(ctx, Row{p_6122, ctx.get(obj_6114, Value{"overrides"})}, REFIT_RADIUS_5171)[0] });
            }
            {
                const Value _table5 = ctx.get(ctx.get(p_6122, Value{"def"}), Value{"chains"});
                for (int _index6 = 1;; ++_index6) {
                    const Value _entry4 = ctx.get(_table5, Value{_index6});
                    if (_entry4.isNil()) break;
                    Value n_6123 = Value{_index6};
                    Value ch_6124 = _entry4;
                    if ((((bucket_6117).truth() && (ctx.get(ch_6124, Value{"shareKey"})).truth()) && (!((ctx.get(bucket_6117, Value{"scope"})).truth()) || (ctx.get(ctx.get(bucket_6117, Value{"scope"}), ctx.get(ch_6124, Value{"shareKey"}))).truth()))) {
                        sharedIntegrate_8364_315(ctx, Row{p_6122, n_6123, poses_6115, ctx.get(obj_6114, Value{"overrides"}), reset_6116, bucket_6117, intermediate_6118}, integrate_5057, max_4308);
                    }
                    else {
                        if ((ctx.get(p_6122, Value{"history"})).truth()) {
                            put(ctx, { ctx.get(p_6122, Value{"history"}), n_6123, Value{} });
                        }
                        Value defer_6125 = ([&] { const Value _operand7 = ([&] { const Value _operand8 = ctx.get(p_6122, Value{"refits"}); return _operand8.truth() ? Value{!((ctx.get(ctx.get(ctx.get(p_6122, Value{"refits"}), n_6123), Value{"publish"})).truth())} : _operand8; }()); return !_operand7.truth() ? ([&] { const Value _operand9 = historyOnly_6119; return _operand9.truth() ? ctx.get(p_6122, Value{"skipHistory"}) : _operand9; }()) : _operand7; }());
                        call(ctx, { integrate_5057->value, Row{ch_6124, ctx.get(ctx.get(p_6122, Value{"chains"}), n_6123), ctx.get(p_6122, Value{"cols"}), poses_6115, ctx.get(obj_6114, Value{"overrides"}), reset_6116, Value{false}, defer_6125} });
                    }
                }
            }
            if ((ctx.get(ctx.get(p_6122, Value{"def"}), Value{"links"})).truth()) {
                prepareLinks_7525_285(ctx, Row{p_6122, poses_6115}, sqrt_4307, max_4308);
            }
            if (((ctx.get(ctx.get(p_6122, Value{"def"}), Value{"links"})).truth() || (ctx.get(ctx.get(p_6122, Value{"def"}), Value{"dynamic"})).truth())) {
                if (((ctx.get(ctx.get(p_6122, Value{"refits"}), Value{"capsules"})).truth() || (ctx.get(ctx.get(p_6122, Value{"def"}), Value{"dynamic"})).truth())) {
                    call(ctx, { ctx.get(M_4306->value, Value{"refitComponents"}), Row{p_6122, poses_6115, ctx.get(obj_6114, Value{"overrides"})} });
                }
                else {
                    refitLinks_8742_325(ctx, Row{p_6122, poses_6115, ctx.get(obj_6114, Value{"overrides"})}, linkProjection_4608, stripFrames_4704, refitRows_5354, sqrt_4307, max_4308, min_4309, integrate_5057, REFIT_RADIUS_5171, atan2_2, projectBar_4955);
                }
                if ((reset_6116).truth()) {
                    {
                        const Value _table11 = ctx.get(p_6122, Value{"chains"});
                        for (int _index12 = 1;; ++_index12) {
                            const Value _entry10 = ctx.get(_table11, Value{_index12});
                            if (_entry10.isNil()) break;
                            Value __6126 = Value{_index12};
                            Value states_6127 = _entry10;
                            {
                                const Value _table14 = states_6127;
                                for (int _index15 = 1;; ++_index15) {
                                    const Value _entry13 = ctx.get(_table14, Value{_index15});
                                    if (_entry13.isNil()) break;
                                    Value __6128 = Value{_index15};
                                    Value k_6129 = _entry13;
                                    {
                                        const Value _table16 = k_6129;
                                        const Value _key17 = Value{4.0};
                                        const Value _table18 = k_6129;
                                        const Value _key19 = Value{5.0};
                                        const Value _table20 = k_6129;
                                        const Value _key21 = Value{6.0};
                                        const auto _values22 = Row{ctx.get(k_6129, Value{1.0}), ctx.get(k_6129, Value{2.0}), ctx.get(k_6129, Value{3.0})};
                                        ctx.set(_table20, _key21, _values22[2]);
                                        ctx.set(_table18, _key19, _values22[1]);
                                        ctx.set(_table16, _key17, _values22[0]);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return Row{ctx.get(obj_6114, Value{"overrides"})};
}

// IAS reference, line 10012
Row finiteTuple_10012_366(Context& ctx, const Row& args) {
    Value row_6132 = args[0];
    Value width_6133 = args[1];
    if (((call(ctx, { ctx.global("type"), Row{row_6132} })[0] != Value{"table"}) || (Value{static_cast<double>(ctx.length(row_6132))} != width_6133))) {
        return Row{Value{false}};
    }
    {
        double _index1 = 1.0;
        const double _limit2 = (width_6133).number();
        for (; _index1 <= _limit2; ++_index1) {
            Value i_6134 = Value{_index1};
            Value v_6135 = ctx.get(row_6132, i_6134);
            if (((call(ctx, { ctx.global("type"), Row{v_6135} })[0] != Value{"number"}) || !(((Value{(-std::numeric_limits<double>::infinity())} < v_6135) && (v_6135 < Value{std::numeric_limits<double>::infinity()}))))) {
                return Row{Value{false}};
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 10020
Row checkGarmentAxis_10020_367(Context& ctx, const Row& args) {
    Value axis_6137 = args[0];
    const auto _values1 = Row{ctx.get(axis_6137, Value{4.0}), ([&] { const Value _operand2 = ctx.get(axis_6137, Value{5.0}); return !_operand2.truth() ? Value{0.0} : _operand2; }()), ctx.get(axis_6137, Value{6.0})};
    Value points_6138 = _values1[0];
    Value kind_6139 = _values1[1];
    Value tangents_6140 = _values1[2];
    call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand3 = ([&] { const Value _operand4 = ([&] { const Value _operand5 = ([&] { const Value _operand6 = Value{(kind_6139 == Value{0.0})}; return !_operand6.truth() ? Value{(kind_6139 == Value{1.0})} : _operand6; }()); return !_operand5.truth() ? Value{(kind_6139 == Value{2.0})} : _operand5; }()); return !_operand4.truth() ? Value{(kind_6139 == Value{3.0})} : _operand4; }()); return !_operand3.truth() ? Value{(kind_6139 == Value{4.0})} : _operand3; }()), Value{"garment interpolation"}} });
    if (((kind_6139 == Value{3.0}) || (kind_6139 == Value{4.0}))) {
        Value previous_6141 = Value{(-std::numeric_limits<double>::infinity())};
        {
            double _index7 = 1.0;
            const double _limit8 = static_cast<double>(ctx.length(points_6138));
            for (; _index7 <= _limit8; ++_index7) {
                Value i_6142 = Value{_index7};
                Value p_6143 = ctx.get(points_6138, i_6142);
                call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand10 = finiteTuple_10012_366(ctx, Row{p_6143, Value{4.0}})[0]; return _operand10.truth() ? Value{(previous_6141 < ctx.get(p_6143, Value{1.0}))} : _operand10; }()), Value{"garment curve points"}} });
                previous_6141 = ctx.get(p_6143, Value{1.0});
            }
        }
    }
    if (((kind_6139 == Value{2.0}) || (kind_6139 == Value{3.0}))) {
        call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand11 = Value{(call(ctx, { ctx.global("type"), Row{tangents_6140} })[0] == Value{"table"})}; return _operand11.truth() ? Value{(Value{static_cast<double>(ctx.length(tangents_6140))} == Value{static_cast<double>(ctx.length(points_6138))})} : _operand11; }()), Value{"garment curve slopes"}} });
        {
            double _index12 = 1.0;
            const double _limit13 = static_cast<double>(ctx.length(points_6138));
            for (; _index12 <= _limit13; ++_index12) {
                Value i_6144 = Value{_index12};
                call(ctx, { ctx.global("assert"), Row{finiteTuple_10012_366(ctx, Row{ctx.get(tangents_6140, i_6144), Value{3.0}})[0], Value{"garment curve slope XYZ"}} });
            }
        }
    }
    return {};
}

// IAS reference, line 10037
Row usableColliders_10037_368(Context& ctx, const Row& args) {
    Value refs_6146 = args[0];
    Value cols_6147 = args[1];
    Value removed_6148 = Value{0.0};
    {
        double _index1 = 1.0;
        const double _limit2 = static_cast<double>(ctx.length(refs_6146));
        for (; _index1 <= _limit2; ++_index1) {
            Value i_6149 = Value{_index1};
            if ((ctx.get(cols_6147, ctx.get(refs_6146, i_6149))).truth()) {
                if ((Value{0.0} < removed_6148)) {
                    put(ctx, { refs_6146, Value{((i_6149).number() - (removed_6148).number())}, ctx.get(refs_6146, i_6149) });
                }
            }
            else {
                removed_6148 = Value{((removed_6148).number() + 1.0)};
            }
        }
    }
    {
        double _index4 = static_cast<double>(ctx.length(refs_6146));
        const double _limit5 = ((static_cast<double>(ctx.length(refs_6146)) - (removed_6148).number()) + 1.0);
        const double _stride6 = (-1.0);
        if (_stride6 == 0) throw std::runtime_error("zero loop stride");
        for (; _stride6 > 0 ? _index4 <= _limit5 : _index4 >= _limit5; _index4 += _stride6) {
            Value i_6150 = Value{_index4};
            put(ctx, { refs_6146, i_6150, Value{} });
        }
    }
    return Row{removed_6148};
}

// IAS reference, line 10051
Row usableLinks_10051_369(Context& ctx, const Row& args) {
    auto* def_6152 = ctx.cell(args[0]);
    Value id_6153 = args[1];
    if (!((ctx.get(def_6152->value, Value{"links"})).truth())) {
        return Row{};
    }
    auto* particles_6154 = ctx.cell(ctx.table());
    {
        const Value _table2 = ctx.get(def_6152->value, Value{"chains"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __6155 = Value{_index3};
            Value ch_6156 = _entry1;
            Value first_6157 = ([&] { const Value _operand4 = ([&] { const Value _operand5 = ctx.get(ch_6156, Value{"root_swing"}); return _operand5.truth() ? Value{1.0} : _operand5; }()); return !_operand4.truth() ? Value{2.0} : _operand4; }());
            {
                double _index6 = (first_6157).number();
                const double _limit7 = static_cast<double>(ctx.length(ctx.get(ch_6156, Value{"j"})));
                for (; _index6 <= _limit7; ++_index6) {
                    Value i_6158 = Value{_index6};
                    put(ctx, { particles_6154->value, ctx.get(ctx.get(ctx.get(ctx.get(ch_6156, Value{"j"}), i_6158), Value{1.0}), Value{1.0}), Value{true} });
                }
            }
        }
    }
    Value removed_6159 = Value{0.0};
    Value links_6170 = ctx.get(def_6152->value, Value{"links"});
    {
        double _index9 = 1.0;
        const double _limit10 = static_cast<double>(ctx.length(links_6170));
        for (; _index9 <= _limit10; ++_index9) {
            Value i_6171 = Value{_index9};
            if ((valid_10062_371(ctx, Row{ctx.get(links_6170, i_6171)}, def_6152, particles_6154)[0]).truth()) {
                if ((Value{0.0} < removed_6159)) {
                    put(ctx, { links_6170, Value{((i_6171).number() - (removed_6159).number())}, ctx.get(links_6170, i_6171) });
                }
            }
            else {
                removed_6159 = Value{((removed_6159).number() + 1.0)};
            }
        }
    }
    {
        double _index12 = static_cast<double>(ctx.length(links_6170));
        const double _limit13 = ((static_cast<double>(ctx.length(links_6170)) - (removed_6159).number()) + 1.0);
        const double _stride14 = (-1.0);
        if (_stride14 == 0) throw std::runtime_error("zero loop stride");
        for (; _stride14 > 0 ? _index12 <= _limit13 : _index12 >= _limit13; _index12 += _stride14) {
            Value i_6172 = Value{_index12};
            put(ctx, { links_6170, i_6172, Value{} });
        }
    }
    if ((Value{static_cast<double>(ctx.length(links_6170))} == Value{0.0})) {
        put(ctx, { def_6152->value, Value{"links"}, Value{} });
    }
    if ((Value{0.0} < removed_6159)) {
        call(ctx, { ctx.global("print"), Row{concat(ctx, { Value{"[IAS Physics] "}, concat(ctx, { id_6153, concat(ctx, { Value{": skipped invalid chain links: "}, removed_6159 }) }) })} });
    }
    return {};
}

// IAS reference, line 10061
Row finite_10061_370(Context& ctx, const Row& args) {
    Value x_6161 = args[0];
    return Row{([&] { const Value _operand1 = ([&] { const Value _operand2 = Value{(call(ctx, { ctx.global("type"), Row{x_6161} })[0] == Value{"number"})}; return _operand2.truth() ? Value{(Value{(-std::numeric_limits<double>::infinity())} < x_6161)} : _operand2; }()); return _operand1.truth() ? Value{(x_6161 < Value{std::numeric_limits<double>::infinity()})} : _operand1; }())};
}

// IAS reference, line 10062
Row valid_10062_371(Context& ctx, const Row& args, Cell* def_6152, Cell* particles_6154) {
    Value link_6163 = args[0];
    if ((call(ctx, { ctx.global("type"), Row{link_6163} })[0] != Value{"table"})) {
        return Row{Value{false}};
    }
    const auto _values1 = Row{ctx.get(ctx.get(def_6152->value, Value{"chains"}), ctx.get(link_6163, Value{1.0})), ctx.get(ctx.get(def_6152->value, Value{"chains"}), ctx.get(link_6163, Value{2.0}))};
    Value a_6164 = _values1[0];
    Value b_6165 = _values1[1];
    if (((!((a_6164).truth()) || !((b_6165).truth())) || (a_6164 == b_6165))) {
        return Row{Value{false}};
    }
    if ((!((finite_10061_370(ctx, Row{ctx.get(link_6163, Value{3.0})})[0]).truth()) || !((finite_10061_370(ctx, Row{ctx.get(link_6163, Value{4.0})})[0]).truth()))) {
        return Row{Value{false}};
    }
    if ((ctx.get(link_6163, Value{6.0}) == Value{})) {
        put(ctx, { link_6163, Value{6.0}, ctx.table() });
    }
    if ((call(ctx, { ctx.global("type"), Row{ctx.get(link_6163, Value{6.0})} })[0] != Value{"table"})) {
        return Row{Value{false}};
    }
    {
        const Value _table3 = ctx.get(link_6163, Value{6.0});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __6166 = Value{_index4};
            Value cap_6167 = _entry2;
            if ((((((call(ctx, { ctx.global("type"), Row{cap_6167} })[0] != Value{"table"}) || !((ctx.get(ctx.get(a_6164, Value{"j"}), ctx.get(cap_6167, Value{1.0}))).truth())) || !((ctx.get(ctx.get(b_6165, Value{"j"}), ctx.get(cap_6167, Value{1.0}))).truth())) || !((finite_10061_370(ctx, Row{ctx.get(cap_6167, Value{2.0})})[0]).truth())) || (call(ctx, { ctx.global("type"), Row{ctx.get(cap_6167, Value{3.0})} })[0] != Value{"table"}))) {
                return Row{Value{false}};
            }
            {
                const Value _table6 = ctx.get(cap_6167, Value{3.0});
                for (int _index7 = 1;; ++_index7) {
                    const Value _entry5 = ctx.get(_table6, Value{_index7});
                    if (_entry5.isNil()) break;
                    Value __6168 = Value{_index7};
                    Value node_6169 = _entry5;
                    if (!((ctx.get(particles_6154->value, node_6169)).truth())) {
                        return Row{Value{false}};
                    }
                }
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 10089
Row checkResource_10089_372(Context& ctx, const Row& args, Cell* Solver_6130) {
    Value resource_6174 = args[0];
    Value id_6175 = args[1];
    call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand1 = ([&] { const Value _operand2 = Value{(call(ctx, { ctx.global("type"), Row{resource_6174} })[0] == Value{"table"})}; return _operand2.truth() ? ([&] { const Value _operand3 = ([&] { const Value _operand4 = Value{(ctx.get(resource_6174, Value{"version"}) == Value{1.0})}; return !_operand4.truth() ? Value{(ctx.get(resource_6174, Value{"version"}) == Value{2.0})} : _operand4; }()); return !_operand3.truth() ? Value{(ctx.get(resource_6174, Value{"version"}) == Value{3.0})} : _operand3; }()) : _operand2; }()); return _operand1.truth() ? Value{(ctx.get(resource_6174, Value{"unit"}) == id_6175)} : _operand1; }()), Value{"profile version or unit ID"}} });
    auto* def_6176 = ctx.cell(ctx.get(resource_6174, Value{"definition"}));
    call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand5 = ([&] { const Value _operand6 = Value{(call(ctx, { ctx.global("type"), Row{def_6176->value} })[0] == Value{"table"})}; return _operand6.truth() ? Value{(Value{1.0} <= ctx.get(def_6176->value, Value{"count"}))} : _operand6; }()); return _operand5.truth() ? Value{(ctx.get(def_6176->value, Value{"count"}) == Value{std::floor((ctx.get(def_6176->value, Value{"count"})).number())})} : _operand5; }()), Value{"skeleton size"}} });
    call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand7 = Value{(ctx.get(def_6176->value, Value{"count"}) < Value{std::numeric_limits<double>::infinity()})}; return _operand7.truth() ? ([&] { const Value _operand8 = Value{!((ctx.get(def_6176->value, Value{"fixed_dt"})).truth())}; return !_operand8.truth() ? ([&] { const Value _operand9 = Value{(Value{0.0} < ctx.get(def_6176->value, Value{"fixed_dt"}))}; return _operand9.truth() ? Value{(ctx.get(def_6176->value, Value{"fixed_dt"}) < Value{std::numeric_limits<double>::infinity()})} : _operand9; }()) : _operand8; }()) : _operand7; }()), Value{"invalid physics clock or node count"}} });
    call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand10 = ([&] { const Value _operand11 = Value{(ctx.get(resource_6174, Value{"version"}) == Value{3.0})}; return _operand11.truth() ? Value{(ctx.get(def_6176->value, Value{"poseVersion"}) == Value{2.0})} : _operand11; }()); return !_operand10.truth() ? ([&] { const Value _operand12 = Value{(ctx.get(resource_6174, Value{"version"}) != Value{3.0})}; return _operand12.truth() ? Value{(ctx.get(def_6176->value, Value{"poseVersion"}) == Value{})} : _operand12; }()) : _operand10; }()), Value{"unsupported garment pose profile"}} });
    Value known_6179 = ctx.table();
    {
        const Value _table14 = ctx.get(def_6176->value, Value{"sources"});
        for (int _index15 = 1;; ++_index15) {
            const Value _entry13 = ctx.get(_table14, Value{_index15});
            if (_entry13.isNil()) break;
            Value __6180 = Value{_index15};
            Value n_6181 = _entry13;
            put(ctx, { known_6179, node_10097_373(ctx, Row{n_6181}, def_6176)[0], Value{true} });
        }
    }
    {
        const Value _table17 = ctx.get(def_6176->value, Value{"localBones"});
        for (int _index18 = 1;; ++_index18) {
            const Value _entry16 = ctx.get(_table17, Value{_index18});
            if (_entry16.isNil()) break;
            Value __6182 = Value{_index18};
            Value b_6183 = _entry16;
            call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand19 = ([&] { const Value _operand20 = Value{!((ctx.get(known_6179, node_10097_373(ctx, Row{ctx.get(b_6183, Value{1.0})}, def_6176)[0])).truth())}; return _operand20.truth() ? ctx.get(known_6179, ctx.get(b_6183, Value{2.0})) : _operand20; }()); return _operand19.truth() ? Value{(call(ctx, { ctx.global("type"), Row{ctx.get(b_6183, Value{6.0})} })[0] == Value{"string"})} : _operand19; }()), Value{"invalid local hierarchy"}} });
            call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand21 = ([&] { const Value _operand22 = finiteTuple_10012_366(ctx, Row{ctx.get(b_6183, Value{3.0}), Value{3.0}})[0]; return _operand22.truth() ? finiteTuple_10012_366(ctx, Row{ctx.get(b_6183, Value{4.0}), Value{4.0}})[0] : _operand22; }()); return _operand21.truth() ? ([&] { const Value _operand23 = Value{!((ctx.get(b_6183, Value{5.0})).truth())}; return !_operand23.truth() ? ctx.get(ctx.get(def_6176->value, Value{"rules"}), ctx.get(b_6183, Value{5.0})) : _operand23; }()) : _operand21; }()), Value{"invalid rest pose"}} });
            put(ctx, { known_6179, ctx.get(b_6183, Value{1.0}), Value{true} });
        }
    }
    call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand24 = Value{(Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(def_6176->value, Value{"localBones"})))})}; return _operand24.truth() ? ([&] { const Value _operand25 = Value{(Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(def_6176->value, Value{"chains"})))})}; return !_operand25.truth() ? Value{(Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(def_6176->value, Value{"rules"})))})} : _operand25; }()) : _operand24; }()), Value{"empty profile"}} });
    Value owned_6184 = ctx.table();
    Value lostContacts_6185 = Value{0.0};
    {
        const Value _table27 = ctx.get(def_6176->value, Value{"chains"});
        for (int _index28 = 1;; ++_index28) {
            const Value _entry26 = ctx.get(_table27, Value{_index28});
            if (_entry26.isNil()) break;
            Value __6186 = Value{_index28};
            Value ch_6187 = _entry26;
            call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand29 = Value{(Value{2.0} <= Value{static_cast<double>(ctx.length(ctx.get(ch_6187, Value{"j"})))})}; return _operand29.truth() ? finiteTuple_10012_366(ctx, Row{ctx.get(ch_6187, Value{"force"}), Value{3.0}})[0] : _operand29; }()), Value{"invalid chain"}} });
            if (((ctx.get(ch_6187, Value{"segment_start"}) != Value{}) || (ctx.get(ch_6187, Value{"segment_count"}) != Value{}))) {
                const auto _values30 = Row{([&] { const Value _operand31 = ctx.get(ch_6187, Value{"segment_start"}); return !_operand31.truth() ? Value{1.0} : _operand31; }()), ([&] { const Value _operand32 = ctx.get(ch_6187, Value{"segment_count"}); return !_operand32.truth() ? Value{0.0} : _operand32; }())};
                Value first_6188 = _values30[0];
                Value count_6189 = _values30[1];
                call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand33 = ([&] { const Value _operand34 = Value{(call(ctx, { ctx.global("type"), Row{first_6188} })[0] == Value{"number"})}; return _operand34.truth() ? Value{(Value{1.0} <= first_6188)} : _operand34; }()); return _operand33.truth() ? Value{(first_6188 == Value{std::floor((first_6188).number())})} : _operand33; }()), Value{"invalid segment start"}} });
                call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand35 = ([&] { const Value _operand36 = ([&] { const Value _operand37 = Value{(call(ctx, { ctx.global("type"), Row{count_6189} })[0] == Value{"number"})}; return _operand37.truth() ? Value{(Value{0.0} <= count_6189)} : _operand37; }()); return _operand36.truth() ? Value{(count_6189 == Value{std::floor((count_6189).number())})} : _operand36; }()); return _operand35.truth() ? ([&] { const Value _operand38 = Value{(count_6189 == Value{0.0})}; return !_operand38.truth() ? Value{(Value{((first_6188).number() + (count_6189).number())} <= Value{static_cast<double>(ctx.length(ctx.get(ch_6187, Value{"j"})))})} : _operand38; }()) : _operand35; }()), Value{"invalid segment count"}} });
                if ((Value{0.0} < count_6189)) {
                    put(ctx, { def_6176->value, Value{"contactSolver"}, Value{true} });
                }
            }
            if (((ctx.get(def_6176->value, Value{"links"})).truth() || (ctx.get(def_6176->value, Value{"dynamic"})).truth())) {
                put(ctx, { ch_6187, Value{"shareKey"}, Value{} });
            }
            if ((ctx.get(ch_6187, Value{"shareKey"})).truth()) {
                call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand39 = ([&] { const Value _operand40 = ([&] { const Value _operand41 = Value{(call(ctx, { ctx.global("type"), Row{ctx.get(ch_6187, Value{"shareKey"})} })[0] == Value{"string"})}; return _operand41.truth() ? Value{(Value{static_cast<double>(ctx.length(ctx.get(ch_6187, Value{"shareKey"})))} == Value{64.0})} : _operand41; }()); return _operand40.truth() ? Value{(call(ctx, { ctx.global("type"), Row{ctx.get(ch_6187, Value{"shareInputs"})} })[0] == Value{"table"})} : _operand40; }()); return _operand39.truth() ? Value{(Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(ch_6187, Value{"shareInputs"})))})} : _operand39; }()), Value{"invalid shared chain"}} });
                call(ctx, { ctx.global("assert"), Row{Value{!((((ctx.get(def_6176->value, Value{"nested"})).truth() || (ctx.get(def_6176->value, Value{"dynamic"})).truth()) || (ctx.get(ch_6187, Value{"attach"})).truth()))}, Value{"coupled shared chain"}} });
                {
                    const Value _table43 = ctx.get(ch_6187, Value{"shareInputs"});
                    for (int _index44 = 1;; ++_index44) {
                        const Value _entry42 = ctx.get(_table43, Value{_index44});
                        if (_entry42.isNil()) break;
                        Value __6190 = Value{_index44};
                        Value id_6191 = _entry42;
                        call(ctx, { ctx.global("assert"), Row{ctx.get(known_6179, node_10097_373(ctx, Row{id_6191}, def_6176)[0]), Value{"unknown shared input"}} });
                    }
                }
                call(ctx, { ctx.global("assert"), Row{Value{(call(ctx, { ctx.global("type"), Row{ctx.get(ch_6187, Value{"shareColliders"})} })[0] == Value{"table"})}, Value{"missing shared collider map"}} });
                if ((Value{0.0} < usableColliders_10037_368(ctx, Row{ctx.get(ch_6187, Value{"shareColliders"}), ctx.get(def_6176->value, Value{"cols"})})[0])) {
                    put(ctx, { ch_6187, Value{"shareKey"}, Value{} });
                }
                else {
                    put(ctx, { def_6176->value, Value{"shareable"}, Value{true} });
                }
            }
            call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand45 = Value{!((ctx.get(ch_6187, Value{"attach"})).truth())}; return !_operand45.truth() ? ctx.get(owned_6184, ctx.get(ch_6187, Value{"attach"})) : _operand45; }()), Value{"missing parent-chain attachment"}} });
            {
                const Value _table47 = ctx.get(ch_6187, Value{"j"});
                for (int _index48 = 1;; ++_index48) {
                    const Value _entry46 = ctx.get(_table47, Value{_index48});
                    if (_entry46.isNil()) break;
                    Value index_6192 = Value{_index48};
                    Value j_6193 = _entry46;
                    call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand49 = ctx.get(known_6179, ctx.get(ctx.get(j_6193, Value{1.0}), Value{1.0})); return _operand49.truth() ? Value{(Value{static_cast<double>(ctx.length(ctx.get(j_6193, Value{1.0})))} == Value{1.0})} : _operand49; }()), Value{"unknown chain node"}} });
                    {
                        double _index50 = 2.0;
                        const double _limit51 = 6.0;
                        for (; _index50 <= _limit51; ++_index50) {
                            Value n_6194 = Value{_index50};
                            call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand53 = Value{(Value{(-std::numeric_limits<double>::infinity())} < ctx.get(j_6193, n_6194))}; return _operand53.truth() ? Value{(ctx.get(j_6193, n_6194) < Value{std::numeric_limits<double>::infinity()})} : _operand53; }()), Value{"invalid joint value"}} });
                        }
                    }
                    if (((Value{1.0} < index_6192) || (ctx.get(ch_6187, Value{"root_swing"})).truth())) {
                        put(ctx, { owned_6184, ctx.get(ctx.get(j_6193, Value{1.0}), Value{1.0}), Value{true} });
                    }
                    if ((ctx.get(j_6193, Value{7.0}) == Value{})) {
                        put(ctx, { j_6193, Value{7.0}, ctx.table() });
                    }
                    Value removed_6195 = usableColliders_10037_368(ctx, Row{ctx.get(j_6193, Value{7.0}), ctx.get(def_6176->value, Value{"cols"})})[0];
                    if ((Value{0.0} < removed_6195)) {
                        put(ctx, { ch_6187, Value{"shareKey"}, Value{} });
                        lostContacts_6185 = Value{((lostContacts_6185).number() + (removed_6195).number())};
                    }
                }
            }
        }
    }
    {
        const Value _table55 = ctx.get(def_6176->value, Value{"cols"});
        for (int _index56 = 1;; ++_index56) {
            const Value _entry54 = ctx.get(_table55, Value{_index56});
            if (_entry54.isNil()) break;
            Value __6196 = Value{_index56};
            Value c_6197 = _entry54;
            call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand57 = ctx.get(known_6179, ctx.get(c_6197, Value{1.0})); return _operand57.truth() ? ctx.get(known_6179, ctx.get(c_6197, Value{2.0})) : _operand57; }()), Value{"unknown collider node"}} });
            {
                double _index58 = 3.0;
                const double _limit59 = 10.0;
                for (; _index58 <= _limit59; ++_index58) {
                    Value n_6198 = Value{_index58};
                    call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand61 = Value{(Value{(-std::numeric_limits<double>::infinity())} < ctx.get(c_6197, n_6198))}; return _operand61.truth() ? Value{(ctx.get(c_6197, n_6198) < Value{std::numeric_limits<double>::infinity()})} : _operand61; }()), Value{"invalid collider value"}} });
                }
            }
        }
    }
    if ((ctx.get(def_6176->value, Value{"poseVersion"}) == Value{2.0})) {
        Value order_6199 = ([&] { const Value _operand62 = ctx.get(def_6176->value, Value{"poseChainOrder"}); return !_operand62.truth() ? ctx.table() : _operand62; }());
        call(ctx, { ctx.global("assert"), Row{Value{(Value{static_cast<double>(ctx.length(order_6199))} == Value{static_cast<double>(ctx.length(ctx.get(def_6176->value, Value{"chains"})))})}, Value{"missing garment chain schedule"}} });
        Value scheduled_6200 = ctx.table();
        {
            const Value _table64 = order_6199;
            for (int _index65 = 1;; ++_index65) {
                const Value _entry63 = ctx.get(_table64, Value{_index65});
                if (_entry63.isNil()) break;
                Value __6201 = Value{_index65};
                Value index_6202 = _entry63;
                call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand66 = ctx.get(ctx.get(def_6176->value, Value{"chains"}), index_6202); return _operand66.truth() ? Value{!((ctx.get(scheduled_6200, index_6202)).truth())} : _operand66; }()), Value{"invalid garment chain schedule"}} });
                put(ctx, { scheduled_6200, index_6202, Value{true} });
            }
        }
    }
    {
        const Value _table68 = ctx.get(def_6176->value, Value{"rules"});
        for (int _index69 = 1;; ++_index69) {
            const Value _entry67 = ctx.get(_table68, Value{_index69});
            if (_entry67.isNil()) break;
            Value __6203 = Value{_index69};
            Value r_6204 = _entry67;
            call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand70 = ([&] { const Value _operand71 = Value{(Value{1.0} <= Value{static_cast<double>(ctx.length(ctx.get(r_6204, Value{"inputs"})))})}; return _operand71.truth() ? Value{(Value{static_cast<double>(ctx.length(ctx.get(r_6204, Value{"inputs"})))} <= Value{2.0})} : _operand71; }()); return _operand70.truth() ? Value{(Value{static_cast<double>(ctx.length(ctx.get(r_6204, Value{"axes"})))} == Value{3.0})} : _operand70; }()), Value{"invalid pose rule"}} });
            {
                const Value _table73 = ctx.get(r_6204, Value{"inputs"});
                for (int _index74 = 1;; ++_index74) {
                    const Value _entry72 = ctx.get(_table73, Value{_index74});
                    if (_entry72.isNil()) break;
                    Value __6205 = Value{_index74};
                    Value j_6206 = _entry72;
                    node_10097_373(ctx, Row{ctx.get(j_6206, Value{1.0})}, def_6176);
                    node_10097_373(ctx, Row{ctx.get(j_6206, Value{2.0})}, def_6176);
                    call(ctx, { ctx.global("assert"), Row{Value{(Value{static_cast<double>(ctx.length(ctx.get(j_6206, Value{3.0})))} == Value{4.0})}, Value{"neutral rotation"}} });
                }
            }
            {
                const Value _table76 = ctx.get(r_6204, Value{"axes"});
                for (int _index77 = 1;; ++_index77) {
                    const Value _entry75 = ctx.get(_table76, Value{_index77});
                    if (_entry75.isNil()) break;
                    Value __6207 = Value{_index77};
                    Value a_6208 = _entry75;
                    call(ctx, { ctx.global("assert"), Row{Value{(Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(a_6208, Value{4.0})))})}, Value{"empty pose curve"}} });
                    if ((ctx.get(def_6176->value, Value{"poseVersion"}) == Value{2.0})) {
                        checkGarmentAxis_10020_367(ctx, Row{a_6208});
                    }
                }
            }
            if ((ctx.get(def_6176->value, Value{"poseVersion"}) == Value{2.0})) {
                call(ctx, { ctx.global("assert"), Row{ctx.get(known_6179, node_10097_373(ctx, Row{ctx.get(r_6204, Value{"target"})}, def_6176)[0]), Value{"unknown garment target"}} });
                {
                    const Value _table79 = ctx.get(r_6204, Value{"inputs"});
                    for (int _index80 = 1;; ++_index80) {
                        const Value _entry78 = ctx.get(_table79, Value{_index80});
                        if (_entry78.isNil()) break;
                        Value __6209 = Value{_index80};
                        Value input_6210 = _entry78;
                        call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand81 = ctx.get(known_6179, ctx.get(input_6210, Value{1.0})); return _operand81.truth() ? ctx.get(known_6179, ctx.get(input_6210, Value{2.0})) : _operand81; }()), Value{"unknown garment input"}} });
                    }
                }
            }
        }
    }
    {
        const Value _table83 = ([&] { const Value _operand85 = ctx.get(def_6176->value, Value{"dynamic"}); return !_operand85.truth() ? ctx.table() : _operand85; }());
        for (int _index84 = 1;; ++_index84) {
            const Value _entry82 = ctx.get(_table83, Value{_index84});
            if (_entry82.isNil()) break;
            Value __6211 = Value{_index84};
            Value row_6212 = _entry82;
            Value shape_6213 = call(ctx, { ctx.global("assert"), Row{ctx.get(ctx.get(def_6176->value, Value{"cols"}), ctx.get(row_6212, Value{1.0})), Value{"unknown dynamic collider"}} })[0];
            call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand86 = ctx.get(owned_6184, ctx.get(shape_6213, Value{1.0})); return _operand86.truth() ? ctx.get(owned_6184, ctx.get(shape_6213, Value{2.0})) : _operand86; }()), Value{"missing dynamic owner"}} });
            {
                const Value _table88 = ctx.get(row_6212, Value{2.0});
                for (int _index89 = 1;; ++_index89) {
                    const Value _entry87 = ctx.get(_table88, Value{_index89});
                    if (_entry87.isNil()) break;
                    Value __6214 = Value{_index89};
                    Value id_6215 = _entry87;
                    call(ctx, { ctx.global("assert"), Row{ctx.get(owned_6184, id_6215), Value{"missing dynamic target"}} });
                }
            }
            {
                const Value _table91 = ([&] { const Value _operand93 = ctx.get(row_6212, Value{3.0}); return !_operand93.truth() ? ctx.table() : _operand93; }());
                for (int _index92 = 1;; ++_index92) {
                    const Value _entry90 = ctx.get(_table91, Value{_index92});
                    if (_entry90.isNil()) break;
                    Value __6216 = Value{_index92};
                    Value index_6217 = _entry90;
                    call(ctx, { ctx.global("assert"), Row{ctx.get(ctx.get(def_6176->value, Value{"cols"}), index_6217), Value{"missing body collider"}} });
                }
            }
            if ((ctx.get(row_6212, Value{4.0})).truth()) {
                call(ctx, { ctx.global("assert"), Row{ctx.get(known_6179, ctx.get(ctx.get(row_6212, Value{4.0}), Value{1.0})), Value{"unknown dynamic facing node"}} });
            }
            if ((call(ctx, { ctx.get(Solver_6130->value, Value{"sweptBar"}), Row{row_6212, shape_6213} })[0]).truth()) {
                put(ctx, { def_6176->value, Value{"contactSolver"}, Value{true} });
            }
        }
    }
    usableLinks_10051_369(ctx, Row{def_6176->value, id_6175});
    if ((Value{0.0} < lostContacts_6185)) {
        call(ctx, { ctx.global("print"), Row{concat(ctx, { Value{"[IAS Physics] "}, concat(ctx, { id_6175, concat(ctx, { Value{": skipped missing collider references: "}, lostContacts_6185 }) }) })} });
    }
    return Row{def_6176->value};
}

// IAS reference, line 10097
Row node_10097_373(Context& ctx, const Row& args, Cell* def_6176) {
    Value n_6178 = args[0];
    call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand1 = ([&] { const Value _operand2 = ([&] { const Value _operand3 = Value{(call(ctx, { ctx.global("type"), Row{n_6178} })[0] == Value{"number"})}; return _operand3.truth() ? Value{(Value{1.0} <= n_6178)} : _operand3; }()); return _operand2.truth() ? Value{(n_6178 <= ctx.get(def_6176->value, Value{"count"}))} : _operand2; }()); return _operand1.truth() ? Value{(Value{std::floor((n_6178).number())} == n_6178)} : _operand1; }()), Value{"node index"}} });
    return Row{n_6178};
}

// IAS reference, line 10183
Row qmul_10183_374(Context& ctx, const Row& args) {
    Value a_6219 = args[0];
    Value b_6220 = args[1];
    Value out_6221 = args[2];
    const auto _values1 = Row{ctx.get(a_6219, Value{1.0}), ctx.get(a_6219, Value{2.0}), ctx.get(a_6219, Value{3.0}), ctx.get(a_6219, Value{4.0})};
    Value x_6222 = _values1[0];
    Value y_6223 = _values1[1];
    Value z_6224 = _values1[2];
    Value w_6225 = _values1[3];
    const auto _values2 = Row{ctx.get(b_6220, Value{1.0}), ctx.get(b_6220, Value{2.0}), ctx.get(b_6220, Value{3.0}), ctx.get(b_6220, Value{4.0})};
    Value i_6226 = _values2[0];
    Value j_6227 = _values2[1];
    Value k_6228 = _values2[2];
    Value s_6229 = _values2[3];
    out_6221 = ([&] { const Value _operand3 = out_6221; return !_operand3.truth() ? ctx.table() : _operand3; }());
    {
        const Value _table4 = out_6221;
        const Value _key5 = Value{1.0};
        const Value _table6 = out_6221;
        const Value _key7 = Value{2.0};
        const Value _table8 = out_6221;
        const Value _key9 = Value{3.0};
        const Value _table10 = out_6221;
        const Value _key11 = Value{4.0};
        const auto _values12 = Row{Value{(((((w_6225).number() * (i_6226).number()) + ((x_6222).number() * (s_6229).number())) + ((y_6223).number() * (k_6228).number())) - ((z_6224).number() * (j_6227).number()))}, Value{(((((w_6225).number() * (j_6227).number()) - ((x_6222).number() * (k_6228).number())) + ((y_6223).number() * (s_6229).number())) + ((z_6224).number() * (i_6226).number()))}, Value{(((((w_6225).number() * (k_6228).number()) + ((x_6222).number() * (j_6227).number())) - ((y_6223).number() * (i_6226).number())) + ((z_6224).number() * (s_6229).number()))}, Value{(((((w_6225).number() * (s_6229).number()) - ((x_6222).number() * (i_6226).number())) - ((y_6223).number() * (j_6227).number())) - ((z_6224).number() * (k_6228).number()))}};
        ctx.set(_table10, _key11, _values12[3]);
        ctx.set(_table8, _key9, _values12[2]);
        ctx.set(_table6, _key7, _values12[1]);
        ctx.set(_table4, _key5, _values12[0]);
    }
    return Row{out_6221};
}

// IAS reference, line 10190
Row inv_10190_375(Context& ctx, const Row& args) {
    Value q_6231 = args[0];
    return Row{ctx.table(Row{Value{(-(ctx.get(q_6231, Value{1.0})).number())}, Value{(-(ctx.get(q_6231, Value{2.0})).number())}, Value{(-(ctx.get(q_6231, Value{3.0})).number())}, ctx.get(q_6231, Value{4.0})})};
}

// IAS reference, line 10191
Row transform_10191_376(Context& ctx, const Row& args) {
    Value out_6233 = args[0];
    Value px_6234 = args[1];
    Value py_6235 = args[2];
    Value pz_6236 = args[3];
    Value i_6237 = args[4];
    Value j_6238 = args[5];
    Value k_6239 = args[6];
    Value w_6240 = args[7];
    Value x_6241 = args[8];
    Value y_6242 = args[9];
    Value z_6243 = args[10];
    Value qx_6244 = args[11];
    Value qy_6245 = args[12];
    Value qz_6246 = args[13];
    Value qw_6247 = args[14];
    const auto _values1 = Row{Value{(2.0 * (((j_6238).number() * (z_6243).number()) - ((k_6239).number() * (y_6242).number())))}, Value{(2.0 * (((k_6239).number() * (x_6241).number()) - ((i_6237).number() * (z_6243).number())))}, Value{(2.0 * (((i_6237).number() * (y_6242).number()) - ((j_6238).number() * (x_6241).number())))}};
    Value a_6248 = _values1[0];
    Value b_6249 = _values1[1];
    Value c_6250 = _values1[2];
    {
        const Value _table2 = out_6233;
        const Value _key3 = Value{1.0};
        const Value _table4 = out_6233;
        const Value _key5 = Value{2.0};
        const Value _table6 = out_6233;
        const Value _key7 = Value{3.0};
        const auto _values8 = Row{Value{(((((px_6234).number() + (x_6241).number()) + ((w_6240).number() * (a_6248).number())) + ((j_6238).number() * (c_6250).number())) - ((k_6239).number() * (b_6249).number()))}, Value{(((((py_6235).number() + (y_6242).number()) + ((w_6240).number() * (b_6249).number())) + ((k_6239).number() * (a_6248).number())) - ((i_6237).number() * (c_6250).number()))}, Value{(((((pz_6236).number() + (z_6243).number()) + ((w_6240).number() * (c_6250).number())) + ((i_6237).number() * (b_6249).number())) - ((j_6238).number() * (a_6248).number()))}};
        ctx.set(_table6, _key7, _values8[2]);
        ctx.set(_table4, _key5, _values8[1]);
        ctx.set(_table2, _key3, _values8[0]);
    }
    if (!((qx_6244).truth())) {
        put(ctx, { out_6233, Value{4.0}, Value{} });
        return Row{out_6233};
    }
    {
        const Value _table9 = out_6233;
        const Value _key10 = Value{4.0};
        const Value _table11 = out_6233;
        const Value _key12 = Value{5.0};
        const Value _table13 = out_6233;
        const Value _key14 = Value{6.0};
        const Value _table15 = out_6233;
        const Value _key16 = Value{7.0};
        const auto _values17 = Row{Value{(((((w_6240).number() * (qx_6244).number()) + ((i_6237).number() * (qw_6247).number())) + ((j_6238).number() * (qz_6246).number())) - ((k_6239).number() * (qy_6245).number()))}, Value{(((((w_6240).number() * (qy_6245).number()) - ((i_6237).number() * (qz_6246).number())) + ((j_6238).number() * (qw_6247).number())) + ((k_6239).number() * (qx_6244).number()))}, Value{(((((w_6240).number() * (qz_6246).number()) + ((i_6237).number() * (qy_6245).number())) - ((j_6238).number() * (qx_6244).number())) + ((k_6239).number() * (qw_6247).number()))}, Value{(((((w_6240).number() * (qw_6247).number()) - ((i_6237).number() * (qx_6244).number())) - ((j_6238).number() * (qy_6245).number())) - ((k_6239).number() * (qz_6246).number()))}};
        ctx.set(_table15, _key16, _values17[3]);
        ctx.set(_table13, _key14, _values17[2]);
        ctx.set(_table11, _key12, _values17[1]);
        ctx.set(_table9, _key10, _values17[0]);
    }
    return Row{out_6233};
}

// IAS reference, line 10199
Row localPose_10199_377(Context& ctx, const Row& args) {
    Value out_6252 = args[0];
    Value parent_6253 = args[1];
    Value world_6254 = args[2];
    return transform_10191_376(ctx, Row{out_6252, Value{0.0}, Value{0.0}, Value{0.0}, Value{(-(ctx.get(parent_6253, Value{4.0})).number())}, Value{(-(ctx.get(parent_6253, Value{5.0})).number())}, Value{(-(ctx.get(parent_6253, Value{6.0})).number())}, ctx.get(parent_6253, Value{7.0}), Value{((ctx.get(world_6254, Value{1.0})).number() - (ctx.get(parent_6253, Value{1.0})).number())}, Value{((ctx.get(world_6254, Value{2.0})).number() - (ctx.get(parent_6253, Value{2.0})).number())}, Value{((ctx.get(world_6254, Value{3.0})).number() - (ctx.get(parent_6253, Value{3.0})).number())}, ctx.get(world_6254, Value{4.0}), ctx.get(world_6254, Value{5.0}), ctx.get(world_6254, Value{6.0}), ctx.get(world_6254, Value{7.0})});
}

// IAS reference, line 10204
Row qengine_10204_378(Context& ctx, const Row& args) {
    Value x_6256 = args[0];
    Value y_6257 = args[1];
    Value z_6258 = args[2];
    Value w_6259 = args[3];
    Value n_6260 = Value{std::sqrt((((((x_6256).number() * (x_6256).number()) + ((y_6257).number() * (y_6257).number())) + ((z_6258).number() * (z_6258).number())) + ((w_6259).number() * (w_6259).number())))};
    if ((n_6260 < Value{1e-8})) {
        return Row{ctx.table(Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}})};
    }
    return Row{ctx.table(Row{Value{((x_6256).number() / (n_6260).number())}, Value{((y_6257).number() / (n_6260).number())}, Value{((z_6258).number() / (n_6260).number())}, Value{((w_6259).number() / (n_6260).number())}})};
}

// IAS reference, line 10209
Row passivePose_10209_379(Context& ctx, const Row& args) {
    Value s_6262 = args[0];
    Value b_6263 = args[1];
    Value p_6264 = args[2];
    Value q_6265 = args[3];
    Value a_6266 = localPose_10199_377(ctx, Row{ctx.get(ctx.get(s_6262, Value{"u"}), Value{"scratch"}), ctx.get(ctx.get(ctx.get(s_6262, Value{"u"}), Value{"input"}), ctx.get(b_6263, Value{2.0})), ctx.get(ctx.get(ctx.get(s_6262, Value{"u"}), Value{"input"}), ctx.get(b_6263, Value{1.0}))})[0];
    {
        const Value _table1 = p_6264;
        const Value _key2 = Value{1.0};
        const Value _table3 = p_6264;
        const Value _key4 = Value{2.0};
        const Value _table5 = p_6264;
        const Value _key6 = Value{3.0};
        const auto _values7 = Row{ctx.get(a_6266, Value{1.0}), ctx.get(a_6266, Value{2.0}), ctx.get(a_6266, Value{3.0})};
        ctx.set(_table5, _key6, _values7[2]);
        ctx.set(_table3, _key4, _values7[1]);
        ctx.set(_table1, _key2, _values7[0]);
    }
    {
        const Value _table8 = q_6265;
        const Value _key9 = Value{1.0};
        const Value _table10 = q_6265;
        const Value _key11 = Value{2.0};
        const Value _table12 = q_6265;
        const Value _key13 = Value{3.0};
        const Value _table14 = q_6265;
        const Value _key15 = Value{4.0};
        const auto _values16 = Row{ctx.get(a_6266, Value{4.0}), ctx.get(a_6266, Value{5.0}), ctx.get(a_6266, Value{6.0}), ctx.get(a_6266, Value{7.0})};
        ctx.set(_table14, _key15, _values16[3]);
        ctx.set(_table12, _key13, _values16[2]);
        ctx.set(_table10, _key11, _values16[1]);
        ctx.set(_table8, _key9, _values16[0]);
    }
    return {};
}

// IAS reference, line 10214
Row angles_10214_380(Context& ctx, const Row& args, Cell* unpack_1, Cell* atan2_2) {
    Value q_6268 = args[0];
    Value out_6269 = args[1];
    const auto _values1 = call(ctx, { unpack_1->value, Row{q_6268} });
    Value x_6270 = _values1[0];
    Value y_6271 = _values1[1];
    Value z_6272 = _values1[2];
    Value w_6273 = _values1[3];
    Value r11_6274 = Value{(1.0 - (2.0 * (((y_6271).number() * (y_6271).number()) + ((z_6272).number() * (z_6272).number()))))};
    Value r21_6275 = Value{(2.0 * (((x_6270).number() * (y_6271).number()) + ((w_6273).number() * (z_6272).number())))};
    Value r31_6276 = Value{(2.0 * (((x_6270).number() * (z_6272).number()) - ((w_6273).number() * (y_6271).number())))};
    Value cy_6277 = Value{std::sqrt((((r11_6274).number() * (r11_6274).number()) + ((r21_6275).number() * (r21_6275).number())))};
    const auto _values2 = join({ Row{Value{std::atan2((2.0 * (((y_6271).number() * (z_6272).number()) + ((w_6273).number() * (x_6270).number()))), (1.0 - (2.0 * (((x_6270).number() * (x_6270).number()) + ((y_6271).number() * (y_6271).number())))))}, Value{std::atan2((-(r31_6276).number()), (cy_6277).number())}}, Row{Value{std::atan2((r21_6275).number(), (r11_6274).number())}} });
    Value a_6278 = _values2[0];
    Value b_6279 = _values2[1];
    Value c_6280 = _values2[2];
    if ((cy_6277 < Value{.000002})) {
        {
            const auto _values3 = Row{Value{std::atan2(((-2.0) * (((y_6271).number() * (z_6272).number()) - ((w_6273).number() * (x_6270).number()))), (1.0 - (2.0 * (((x_6270).number() * (x_6270).number()) + ((z_6272).number() * (z_6272).number())))))}, Value{0.0}};
            c_6280 = _values3[1];
            a_6278 = _values3[0];
        }
    }
    else {
        Value pi_6281 = Value{pi};
        const auto _values4 = Row{Value{((a_6278).number() + (([&] { const Value _operand5 = ([&] { const Value _operand6 = Value{(Value{0.0} < a_6278)}; return _operand6.truth() ? Value{(-pi)} : _operand6; }()); return !_operand5.truth() ? pi_6281 : _operand5; }())).number())}, Value{((([&] { const Value _operand7 = ([&] { const Value _operand8 = Value{(Value{0.0} <= b_6279)}; return _operand8.truth() ? pi_6281 : _operand8; }()); return !_operand7.truth() ? Value{(-pi)} : _operand7; }())).number() - (b_6279).number())}, Value{((c_6280).number() + (([&] { const Value _operand9 = ([&] { const Value _operand10 = Value{(Value{0.0} < c_6280)}; return _operand10.truth() ? Value{(-pi)} : _operand10; }()); return !_operand9.truth() ? pi_6281 : _operand9; }())).number())}};
        Value aa_6282 = _values4[0];
        Value bb_6283 = _values4[1];
        Value cc_6284 = _values4[2];
        if ((Value{((std::abs((aa_6282).number()) + std::abs((bb_6283).number())) + std::abs((cc_6284).number()))} < Value{((std::abs((a_6278).number()) + std::abs((b_6279).number())) + std::abs((c_6280).number()))})) {
            {
                const auto _values11 = Row{aa_6282, bb_6283, cc_6284};
                c_6280 = _values11[2];
                b_6279 = _values11[1];
                a_6278 = _values11[0];
            }
        }
    }
    out_6269 = ([&] { const Value _operand12 = out_6269; return !_operand12.truth() ? ctx.table() : _operand12; }());
    {
        const Value _table13 = out_6269;
        const Value _key14 = Value{1.0};
        const Value _table15 = out_6269;
        const Value _key16 = Value{2.0};
        const Value _table17 = out_6269;
        const Value _key18 = Value{3.0};
        const auto _values19 = join({ Row{Value{((a_6278).number() * (180.0 / pi))}, Value{((b_6279).number() * (180.0 / pi))}}, Row{Value{((c_6280).number() * (180.0 / pi))}} });
        ctx.set(_table17, _key18, _values19[2]);
        ctx.set(_table15, _key16, _values19[1]);
        ctx.set(_table13, _key14, _values19[0]);
    }
    return Row{out_6269};
}

// IAS reference, line 10229
Row curve_10229_381(Context& ctx, const Row& args) {
    Value points_6286 = args[0];
    Value x_6287 = args[1];
    Value previous_6288 = ctx.get(points_6286, Value{1.0});
    {
        const Value _table2 = points_6286;
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __6289 = Value{_index3};
            Value p_6290 = _entry1;
            if ((x_6287 <= ctx.get(p_6290, Value{1.0}))) {
                if ((p_6290 == previous_6288)) {
                    return Row{ctx.get(p_6290, Value{2.0}), ctx.get(p_6290, Value{3.0}), ctx.get(p_6290, Value{4.0})};
                }
                Value t_6291 = Value{(((x_6287).number() - (ctx.get(previous_6288, Value{1.0})).number()) / ((ctx.get(p_6290, Value{1.0})).number() - (ctx.get(previous_6288, Value{1.0})).number()))};
                return Row{Value{((ctx.get(previous_6288, Value{2.0})).number() + ((t_6291).number() * ((ctx.get(p_6290, Value{2.0})).number() - (ctx.get(previous_6288, Value{2.0})).number())))}, Value{((ctx.get(previous_6288, Value{3.0})).number() + ((t_6291).number() * ((ctx.get(p_6290, Value{3.0})).number() - (ctx.get(previous_6288, Value{3.0})).number())))}, Value{((ctx.get(previous_6288, Value{4.0})).number() + ((t_6291).number() * ((ctx.get(p_6290, Value{4.0})).number() - (ctx.get(previous_6288, Value{4.0})).number())))}};
            }
            previous_6288 = p_6290;
        }
    }
    return Row{ctx.get(previous_6288, Value{2.0}), ctx.get(previous_6288, Value{3.0}), ctx.get(previous_6288, Value{4.0})};
}

// IAS reference, line 10242
Row garmentCurve_10242_382(Context& ctx, const Row& args, Cell* unpack_1) {
    Value points_6293 = args[0];
    Value x_6294 = args[1];
    Value kind_6295 = args[2];
    Value tangents_6296 = args[3];
    if ((!((kind_6295).truth()) || (kind_6295 == Value{0.0}))) {
        return curve_10229_381(ctx, Row{points_6293, x_6294});
    }
    const auto _values1 = Row{Value{1.0}, Value{static_cast<double>(ctx.length(points_6293))}};
    Value lo_6297 = _values1[0];
    Value hi_6298 = _values1[1];
    if ((x_6294 <= ctx.get(ctx.get(points_6293, lo_6297), Value{1.0}))) {
        return call(ctx, { unpack_1->value, Row{ctx.get(points_6293, lo_6297), Value{2.0}, Value{4.0}} });
    }
    if ((ctx.get(ctx.get(points_6293, hi_6298), Value{1.0}) <= x_6294)) {
        return call(ctx, { unpack_1->value, Row{ctx.get(points_6293, hi_6298), Value{2.0}, Value{4.0}} });
    }
    while ((Value{1.0} < Value{((hi_6298).number() - (lo_6297).number())})) {
        Value mid_6299 = Value{std::floor((((hi_6298).number() + (lo_6297).number()) / 2.0))};
        if ((x_6294 < ctx.get(ctx.get(points_6293, mid_6299), Value{1.0}))) {
            hi_6298 = mid_6299;
        }
        else {
            lo_6297 = mid_6299;
        }
    }
    const auto _values2 = Row{ctx.get(points_6293, lo_6297), ctx.get(points_6293, hi_6298)};
    Value a_6300 = _values2[0];
    Value b_6301 = _values2[1];
    Value h_6302 = Value{((ctx.get(b_6301, Value{1.0})).number() - (ctx.get(a_6300, Value{1.0})).number())};
    Value t_6303 = Value{(((x_6294).number() - (ctx.get(a_6300, Value{1.0})).number()) / (h_6302).number())};
    Value eased_6304 = Value{};
    if ((kind_6295 == Value{4.0})) {
        eased_6304 = Value{((((t_6303).number() * (t_6303).number()) * (t_6303).number()) * (10.0 + ((t_6303).number() * ((6.0 * (t_6303).number()) - 15.0))))};
    }
    else {
        eased_6304 = Value{(((t_6303).number() * (t_6303).number()) * (3.0 - (2.0 * (t_6303).number())))};
    }
    if (((kind_6295 == Value{1.0}) || (kind_6295 == Value{4.0}))) {
        return Row{Value{((ctx.get(a_6300, Value{2.0})).number() + ((eased_6304).number() * ((ctx.get(b_6301, Value{2.0})).number() - (ctx.get(a_6300, Value{2.0})).number())))}, Value{((ctx.get(a_6300, Value{3.0})).number() + ((eased_6304).number() * ((ctx.get(b_6301, Value{3.0})).number() - (ctx.get(a_6300, Value{3.0})).number())))}, Value{((ctx.get(a_6300, Value{4.0})).number() + ((eased_6304).number() * ((ctx.get(b_6301, Value{4.0})).number() - (ctx.get(a_6300, Value{4.0})).number())))}};
    }
    const auto _values3 = Row{ctx.get(tangents_6296, lo_6297), ctx.get(tangents_6296, hi_6298)};
    Value m_6305 = _values3[0];
    Value n_6306 = _values3[1];
    const auto _values4 = Row{Value{(((h_6302).number() * (t_6303).number()) * square((1.0 - (t_6303).number())))}, Value{((((h_6302).number() * (t_6303).number()) * (t_6303).number()) * ((t_6303).number() - 1.0))}};
    Value left_6307 = _values4[0];
    Value right_6308 = _values4[1];
    return Row{Value{((((ctx.get(a_6300, Value{2.0})).number() + ((eased_6304).number() * ((ctx.get(b_6301, Value{2.0})).number() - (ctx.get(a_6300, Value{2.0})).number()))) + ((left_6307).number() * (ctx.get(m_6305, Value{1.0})).number())) + ((right_6308).number() * (ctx.get(n_6306, Value{1.0})).number()))}, Value{((((ctx.get(a_6300, Value{3.0})).number() + ((eased_6304).number() * ((ctx.get(b_6301, Value{3.0})).number() - (ctx.get(a_6300, Value{3.0})).number()))) + ((left_6307).number() * (ctx.get(m_6305, Value{2.0})).number())) + ((right_6308).number() * (ctx.get(n_6306, Value{2.0})).number()))}, Value{((((ctx.get(a_6300, Value{4.0})).number() + ((eased_6304).number() * ((ctx.get(b_6301, Value{4.0})).number() - (ctx.get(a_6300, Value{4.0})).number()))) + ((left_6307).number() * (ctx.get(m_6305, Value{3.0})).number())) + ((right_6308).number() * (ctx.get(n_6306, Value{3.0})).number()))}};
}

// IAS reference, line 10271
Row driverAngles_10271_383(Context& ctx, const Row& args, Cell* garmentKernels_6309, Cell* unpack_1, Cell* atan2_2) {
    Value s_6311 = args[0];
    Value input_6312 = args[1];
    Value driver_6313 = ctx.get(ctx.get(s_6311, Value{"drivers"}), input_6312);
    if ((ctx.get(driver_6313, Value{"frame"}) != ctx.get(s_6311, Value{"frame"}))) {
        Value q_6314 = ctx.get(s_6311, Value{"rotations"});
        if ((garmentKernels_6309->value).truth()) {
            put(ctx, { driver_6313, Value{"neutral"}, ([&] { const Value _operand1 = ctx.get(driver_6313, Value{"neutral"}); return !_operand1.truth() ? inv_10190_375(ctx, Row{ctx.get(input_6312, Value{3.0})})[0] : _operand1; }()) });
            put(ctx, { driver_6313, Value{"angles"}, call(ctx, { ctx.get(garmentKernels_6309->value, Value{"driverAngles"}), Row{ctx.get(q_6314, ctx.get(input_6312, Value{1.0})), ctx.get(q_6314, ctx.get(input_6312, Value{2.0})), ctx.get(driver_6313, Value{"neutral"}), ctx.get(driver_6313, Value{"angles"}), Value{1.0}} })[0] });
            put(ctx, { driver_6313, Value{"frame"}, ctx.get(s_6311, Value{"frame"}) });
            return Row{ctx.get(driver_6313, Value{"angles"})};
        }
        Value relative_6315 = ([&] { const Value _operand2 = ctx.get(driver_6313, Value{"relative"}); return !_operand2.truth() ? ctx.table() : _operand2; }());
        put(ctx, { driver_6313, Value{"relative"}, relative_6315 });
        Value parent_6316 = ctx.get(q_6314, ctx.get(input_6312, Value{2.0}));
        Value invParent_6317 = ([&] { const Value _operand3 = ctx.get(driver_6313, Value{"invParent"}); return !_operand3.truth() ? ctx.table() : _operand3; }());
        put(ctx, { driver_6313, Value{"invParent"}, invParent_6317 });
        {
            const Value _table4 = invParent_6317;
            const Value _key5 = Value{1.0};
            const Value _table6 = invParent_6317;
            const Value _key7 = Value{2.0};
            const Value _table8 = invParent_6317;
            const Value _key9 = Value{3.0};
            const Value _table10 = invParent_6317;
            const Value _key11 = Value{4.0};
            const auto _values12 = Row{Value{(-(ctx.get(parent_6316, Value{1.0})).number())}, Value{(-(ctx.get(parent_6316, Value{2.0})).number())}, Value{(-(ctx.get(parent_6316, Value{3.0})).number())}, ctx.get(parent_6316, Value{4.0})};
            ctx.set(_table10, _key11, _values12[3]);
            ctx.set(_table8, _key9, _values12[2]);
            ctx.set(_table6, _key7, _values12[1]);
            ctx.set(_table4, _key5, _values12[0]);
        }
        qmul_10183_374(ctx, Row{invParent_6317, ctx.get(q_6314, ctx.get(input_6312, Value{1.0})), relative_6315});
        put(ctx, { driver_6313, Value{"neutral"}, ([&] { const Value _operand13 = ctx.get(driver_6313, Value{"neutral"}); return !_operand13.truth() ? inv_10190_375(ctx, Row{ctx.get(input_6312, Value{3.0})})[0] : _operand13; }()) });
        put(ctx, { driver_6313, Value{"angles"}, angles_10214_380(ctx, Row{qmul_10183_374(ctx, Row{ctx.get(driver_6313, Value{"neutral"}), relative_6315, relative_6315})[0], ctx.get(driver_6313, Value{"angles"})}, unpack_1, atan2_2)[0] });
        put(ctx, { driver_6313, Value{"frame"}, ctx.get(s_6311, Value{"frame"}) });
    }
    return Row{ctx.get(driver_6313, Value{"angles"})};
}

// IAS reference, line 10294
Row mappedRotation_10294_384(Context& ctx, const Row& args) {
    Value r_6319 = args[0];
    Value first_6320 = args[1];
    Value second_6321 = args[2];
    Value interpolate_6322 = args[3];
    Value firstAxis_6323 = args[4];
    Value out_6324 = args[5];
    const auto _values1 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
    Value ax_6325 = _values1[0];
    Value ay_6326 = _values1[1];
    Value az_6327 = _values1[2];
    {
        double _index2 = (([&] { const Value _operand5 = firstAxis_6323; return !_operand5.truth() ? Value{1.0} : _operand5; }())).number();
        const double _limit3 = static_cast<double>(ctx.length(ctx.get(r_6319, Value{"axes"})));
        for (; _index2 <= _limit3; ++_index2) {
            Value i_6328 = Value{_index2};
            Value axis_6329 = ctx.get(ctx.get(r_6319, Value{"axes"}), i_6328);
            const auto _values6 = call(ctx, { interpolate_6322, Row{ctx.get(axis_6329, Value{4.0}), Value{((ctx.get(first_6320, i_6328)).number() * (ctx.get(axis_6329, Value{1.0})).number())}, ctx.get(axis_6329, Value{5.0}), ctx.get(axis_6329, Value{6.0})} });
            Value x_6330 = _values6[0];
            Value y_6331 = _values6[1];
            Value z_6332 = _values6[2];
            if ((second_6321).truth()) {
                const auto _values7 = call(ctx, { interpolate_6322, Row{ctx.get(axis_6329, Value{4.0}), Value{((ctx.get(second_6321, ctx.get(axis_6329, Value{3.0}))).number() * (ctx.get(axis_6329, Value{2.0})).number())}, ctx.get(axis_6329, Value{5.0}), ctx.get(axis_6329, Value{6.0})} });
                Value u_6333 = _values7[0];
                Value v_6334 = _values7[1];
                Value w_6335 = _values7[2];
                if ((ctx.get(r_6319, Value{"mode"}) == Value{1.0})) {
                    {
                        const auto _values8 = join({ Row{Value{std::max((x_6330).number(), (u_6333).number())}, Value{std::max((y_6331).number(), (v_6334).number())}}, Row{Value{std::max((z_6332).number(), (w_6335).number())}} });
                        z_6332 = _values8[2];
                        y_6331 = _values8[1];
                        x_6330 = _values8[0];
                    }
                }
                else if ((ctx.get(r_6319, Value{"mode"}) == Value{3.0})) {
                    x_6330 = Value{std::max((-180.0), std::min(180.0, ((x_6330).number() + (u_6333).number())))};
                    y_6331 = Value{std::max((-180.0), std::min(180.0, ((y_6331).number() + (v_6334).number())))};
                    z_6332 = Value{std::max((-180.0), std::min(180.0, ((z_6332).number() + (w_6335).number())))};
                }
                else {
                    {
                        const auto _values9 = join({ Row{Value{std::min((x_6330).number(), (u_6333).number())}, Value{std::min((y_6331).number(), (v_6334).number())}}, Row{Value{std::min((z_6332).number(), (w_6335).number())}} });
                        z_6332 = _values9[2];
                        y_6331 = _values9[1];
                        x_6330 = _values9[0];
                    }
                }
            }
            {
                const auto _values10 = Row{Value{((ax_6325).number() + (x_6330).number())}, Value{((ay_6326).number() + (y_6331).number())}, Value{((az_6327).number() + (z_6332).number())}};
                az_6327 = _values10[2];
                ay_6326 = _values10[1];
                ax_6325 = _values10[0];
            }
        }
    }
    {
        const auto _values11 = Row{Value{(((ax_6325).number() * (pi / 180.0)) * .5)}, Value{(((ay_6326).number() * (pi / 180.0)) * .5)}, Value{(((az_6327).number() * (pi / 180.0)) * .5)}};
        az_6327 = _values11[2];
        ay_6326 = _values11[1];
        ax_6325 = _values11[0];
    }
    const auto _values12 = join({ Row{Value{std::sin((ax_6325).number())}}, Row{Value{std::cos((ax_6325).number())}} });
    Value sx_6336 = _values12[0];
    Value cx_6337 = _values12[1];
    const auto _values13 = join({ Row{Value{std::sin((ay_6326).number())}}, Row{Value{std::cos((ay_6326).number())}} });
    Value sy_6338 = _values13[0];
    Value cy_6339 = _values13[1];
    const auto _values14 = join({ Row{Value{std::sin((az_6327).number())}}, Row{Value{std::cos((az_6327).number())}} });
    Value sz_6340 = _values14[0];
    Value cz_6341 = _values14[1];
    const auto _values15 = Row{Value{((-(sz_6340).number()) * (sy_6338).number())}, Value{((cz_6341).number() * (sy_6338).number())}, Value{((sz_6340).number() * (cy_6339).number())}, Value{((cz_6341).number() * (cy_6339).number())}};
    Value i_6342 = _values15[0];
    Value j_6343 = _values15[1];
    Value k_6344 = _values15[2];
    Value s_6345 = _values15[3];
    const auto _values16 = Row{Value{(((s_6345).number() * (sx_6336).number()) + ((i_6342).number() * (cx_6337).number()))}, Value{(((j_6343).number() * (cx_6337).number()) + ((k_6344).number() * (sx_6336).number()))}, Value{(((-(j_6343).number()) * (sx_6336).number()) + ((k_6344).number() * (cx_6337).number()))}, Value{(((s_6345).number() * (cx_6337).number()) - ((i_6342).number() * (sx_6336).number()))}};
    Value x_6346 = _values16[0];
    Value y_6347 = _values16[1];
    Value z_6348 = _values16[2];
    Value w_6349 = _values16[3];
    Value t_6350 = ([&] { const Value _operand17 = ctx.get(r_6319, Value{"influence"}); return !_operand17.truth() ? Value{1.0} : _operand17; }());
    if ((t_6350 < Value{1.0})) {
        Value sign_6351 = ([&] { const Value _operand18 = ([&] { const Value _operand19 = Value{(w_6349 < Value{0.0})}; return _operand19.truth() ? Value{(-1.0)} : _operand19; }()); return !_operand18.truth() ? Value{1.0} : _operand18; }());
        Value a_6352 = Value{std::acos(std::min(1.0, std::abs((w_6349).number())))};
        if ((a_6352 < Value{1e-8})) {
            {
                const auto _values20 = Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}};
                w_6349 = _values20[3];
                z_6348 = _values20[2];
                y_6347 = _values20[1];
                x_6346 = _values20[0];
            }
        }
        else {
            Value scale_6353 = Value{(((sign_6351).number() * std::sin(((t_6350).number() * (a_6352).number()))) / std::sin((a_6352).number()))};
            {
                const auto _values21 = join({ Row{Value{((scale_6353).number() * (x_6346).number())}, Value{((scale_6353).number() * (y_6347).number())}, Value{((scale_6353).number() * (z_6348).number())}}, Row{Value{std::cos(((t_6350).number() * (a_6352).number()))}} });
                w_6349 = _values21[3];
                z_6348 = _values21[2];
                y_6347 = _values21[1];
                x_6346 = _values21[0];
            }
        }
    }
    out_6324 = ([&] { const Value _operand22 = out_6324; return !_operand22.truth() ? ctx.table() : _operand22; }());
    {
        const Value _table23 = out_6324;
        const Value _key24 = Value{1.0};
        const Value _table25 = out_6324;
        const Value _key26 = Value{2.0};
        const Value _table27 = out_6324;
        const Value _key28 = Value{3.0};
        const Value _table29 = out_6324;
        const Value _key30 = Value{4.0};
        const auto _values31 = Row{x_6346, y_6347, z_6348, w_6349};
        ctx.set(_table29, _key30, _values31[3]);
        ctx.set(_table27, _key28, _values31[2]);
        ctx.set(_table25, _key26, _values31[1]);
        ctx.set(_table23, _key24, _values31[0]);
    }
    return Row{out_6324};
}

// IAS reference, line 10335
Row ruleRotation_10335_385(Context& ctx, const Row& args, Cell* garmentKernels_6309, Cell* garmentCurve_6292, Cell* unpack_1, Cell* atan2_2) {
    Value s_6355 = args[0];
    Value r_6356 = args[1];
    const auto _values1 = Row{driverAngles_10271_383(ctx, Row{s_6355, ctx.get(ctx.get(r_6356, Value{"inputs"}), Value{1.0})}, garmentKernels_6309, unpack_1, atan2_2)[0], ([&] { const Value _operand2 = ctx.get(ctx.get(r_6356, Value{"inputs"}), Value{2.0}); return _operand2.truth() ? driverAngles_10271_383(ctx, Row{s_6355, ctx.get(ctx.get(r_6356, Value{"inputs"}), Value{2.0})}, garmentKernels_6309, unpack_1, atan2_2)[0] : _operand2; }())};
    Value first_6357 = _values1[0];
    Value second_6358 = _values1[1];
    if ((garmentKernels_6309->value).truth()) {
        put(ctx, { s_6355, Value{"nativeRules"}, ([&] { const Value _operand3 = ctx.get(s_6355, Value{"nativeRules"}); return !_operand3.truth() ? ctx.table() : _operand3; }()) });
        Value apply_6359 = ctx.get(ctx.get(s_6355, Value{"nativeRules"}), r_6356);
        if (!((apply_6359).truth())) {
            apply_6359 = call(ctx, { ctx.get(garmentKernels_6309->value, Value{"bindRule"}), Row{r_6356, Value{(ctx.get(s_6355, Value{"interpolate"}) == garmentCurve_6292->value)}} })[0];
            put(ctx, { ctx.get(s_6355, Value{"nativeRules"}), r_6356, apply_6359 });
        }
        return call(ctx, { apply_6359, Row{first_6357, second_6358, ctx.get(s_6355, Value{"ruleScratch"})} });
    }
    return mappedRotation_10294_384(ctx, Row{r_6356, first_6357, second_6358, ctx.get(s_6355, Value{"interpolate"}), Value{}, ctx.get(s_6355, Value{"ruleScratch"})});
}

// IAS reference, line 10348
Row compose_10348_386(Context& ctx, const Row& args) {
    Value out_6361 = args[0];
    Value parent_6362 = args[1];
    Value p_6363 = args[2];
    Value q_6364 = args[3];
    return transform_10191_376(ctx, Row{out_6361, ctx.get(parent_6362, Value{1.0}), ctx.get(parent_6362, Value{2.0}), ctx.get(parent_6362, Value{3.0}), ctx.get(parent_6362, Value{4.0}), ctx.get(parent_6362, Value{5.0}), ctx.get(parent_6362, Value{6.0}), ctx.get(parent_6362, Value{7.0}), ctx.get(p_6363, Value{1.0}), ctx.get(p_6363, Value{2.0}), ctx.get(p_6363, Value{3.0}), ctx.get(q_6364, Value{1.0}), ctx.get(q_6364, Value{2.0}), ctx.get(q_6364, Value{3.0}), ctx.get(q_6364, Value{4.0})});
}

// IAS reference, line 10354
Row poseGroups_10354_387(Context& ctx, const Row& args) {
    Value def_6366 = args[0];
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value groups_6367 = _values1[0];
    Value owners_6368 = _values1[1];
    {
        const Value _table3 = ctx.get(def_6366, Value{"sources"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __6369 = Value{_index4};
            Value node_6370 = _entry2;
            if (!((ctx.get(owners_6368, node_6370)).truth())) {
                Value group_6371 = ([&] { auto _table5 = ctx.table(); put(ctx, { _table5, Value{1}, node_6370 }); put(ctx, { _table5, Value{"bones"}, ctx.table() }); return _table5; }());
                put(ctx, { groups_6367, Value{(static_cast<double>(ctx.length(groups_6367)) + 1.0)}, group_6371 });
                put(ctx, { owners_6368, node_6370, group_6371 });
            }
        }
    }
    {
        const Value _table7 = ctx.get(def_6366, Value{"localBones"});
        for (int _index8 = 1;; ++_index8) {
            const Value _entry6 = ctx.get(_table7, Value{_index8});
            if (_entry6.isNil()) break;
            Value __6372 = Value{_index8};
            Value bone_6373 = _entry6;
            Value node_6374 = ctx.get(bone_6373, Value{1.0});
            Value group_6375 = ctx.get(owners_6368, ctx.get(bone_6373, Value{2.0}));
            if (((ctx.get(bone_6373, Value{5.0})).truth() || (ctx.get(bone_6373, Value{7.0})).truth())) {
                group_6375 = ([&] { auto _table9 = ctx.table(); put(ctx, { _table9, Value{"bones"}, ctx.table() }); put(ctx, { _table9, Value{"driven"}, Value{true} }); return _table9; }());
                put(ctx, { groups_6367, Value{(static_cast<double>(ctx.length(groups_6367)) + 1.0)}, group_6375 });
            }
            put(ctx, { owners_6368, node_6374, group_6375 });
            put(ctx, { group_6375, Value{(static_cast<double>(ctx.length(group_6375)) + 1.0)}, node_6374 });
            put(ctx, { ctx.get(group_6375, Value{"bones"}), Value{(static_cast<double>(ctx.length(ctx.get(group_6375, Value{"bones"}))) + 1.0)}, bone_6373 });
        }
    }
    return Row{groups_6367};
}

// IAS reference, line 10378
Row selectPoseGroups_10378_388(Context& ctx, const Row& args) {
    Value groups_6377 = args[0];
    Value omit_6378 = args[1];
    Value selected_6379 = ctx.table();
    {
        const Value _table2 = groups_6377;
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __6380 = Value{_index3};
            Value group_6381 = _entry1;
            Value keep_6382 = ([&] { auto _table4 = ctx.table(); put(ctx, { _table4, Value{"bones"}, ctx.table() }); put(ctx, { _table4, Value{"driven"}, ctx.get(group_6381, Value{"driven"}) }); return _table4; }());
            if (!((ctx.get(group_6381, Value{"driven"})).truth())) {
                put(ctx, { keep_6382, Value{1.0}, ctx.get(group_6381, Value{1.0}) });
            }
            {
                const Value _table6 = ctx.get(group_6381, Value{"bones"});
                for (int _index7 = 1;; ++_index7) {
                    const Value _entry5 = ctx.get(_table6, Value{_index7});
                    if (_entry5.isNil()) break;
                    Value __6383 = Value{_index7};
                    Value b_6384 = _entry5;
                    if (!((ctx.get(omit_6378, ctx.get(b_6384, Value{1.0}))).truth())) {
                        put(ctx, { keep_6382, Value{(static_cast<double>(ctx.length(keep_6382)) + 1.0)}, ctx.get(b_6384, Value{1.0}) });
                        put(ctx, { ctx.get(keep_6382, Value{"bones"}), Value{(static_cast<double>(ctx.length(ctx.get(keep_6382, Value{"bones"}))) + 1.0)}, b_6384 });
                    }
                }
            }
            if ((Value{0.0} < Value{static_cast<double>(ctx.length(keep_6382))})) {
                put(ctx, { selected_6379, Value{(static_cast<double>(ctx.length(selected_6379)) + 1.0)}, keep_6382 });
            }
        }
    }
    return Row{selected_6379};
}

// IAS reference, line 10396
Row reserveSubsteps_10396_389(Context& ctx, const Row& args) {
    Value s_6386 = args[0];
    Value live_6387 = args[1];
    Value raw_6388 = ctx.table();
    {
        const Value _table2 = ctx.get(s_6386, Value{"samples"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __6389 = Value{_index3};
            Value sample_6390 = _entry1;
            if (((((sample_6390 == ctx.get(s_6386, Value{"previous"})) || (sample_6390 == ctx.get(s_6386, Value{"lastFixed"}))) || (sample_6390 == live_6387)) || (ctx.get(s_6386, Value{"subB"})).truth())) {
                put(ctx, { raw_6388, Value{(static_cast<double>(ctx.length(raw_6388)) + 1.0)}, sample_6390 });
            }
            else if (!((ctx.get(s_6386, Value{"subA"})).truth())) {
                put(ctx, { s_6386, Value{"subA"}, sample_6390 });
            }
            else {
                put(ctx, { s_6386, Value{"subB"}, sample_6390 });
            }
        }
    }
    {
        const Value _table4 = s_6386;
        const Value _key5 = Value{"samples"};
        const Value _table6 = s_6386;
        const Value _key7 = Value{"warmSlot"};
        const auto _values8 = Row{raw_6388, Value{}};
        ctx.set(_table6, _key7, _values8[1]);
        ctx.set(_table4, _key5, _values8[0]);
    }
    return {};
}

// IAS reference, line 10410
Row sharedSources_10410_390(Context& ctx, const Row& args) {
    Value s_6392 = args[0];
    Value scope_6393 = args[1];
    Value sources_6394 = ctx.get(s_6392, Value{"sourceNames"});
    if (!((sources_6394).truth())) {
        sources_6394 = ctx.table();
        Value names_6395 = ctx.table();
        {
            const Value _table2 = ctx.get(ctx.get(s_6392, Value{"def"}), Value{"localBones"});
            for (int _index3 = 1;; ++_index3) {
                const Value _entry1 = ctx.get(_table2, Value{_index3});
                if (_entry1.isNil()) break;
                Value __6396 = Value{_index3};
                Value bone_6397 = _entry1;
                put(ctx, { names_6395, ctx.get(bone_6397, Value{1.0}), ctx.get(bone_6397, Value{6.0}) });
            }
        }
        Value link_6398 = ctx.get(ctx.get(ctx.get(s_6392, Value{"def"}), Value{"links"}), Value{1.0});
        Value left_6399 = ctx.get(names_6395, ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(s_6392, Value{"def"}), Value{"chains"}), ctx.get(link_6398, Value{1.0})), Value{"j"}), Value{2.0}), Value{1.0}), Value{1.0}));
        Value right_6400 = ctx.get(names_6395, ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(s_6392, Value{"def"}), Value{"chains"}), ctx.get(link_6398, Value{2.0})), Value{"j"}), Value{2.0}), Value{1.0}), Value{1.0}));
        if ((!((left_6399).truth()) || !((right_6400).truth()))) {
            put(ctx, { s_6392, Value{"sourceNames"}, sources_6394 });
            return Row{};
        }
        Value prefix_6401 = concat(ctx, { Value{static_cast<double>(ctx.length(left_6399))}, concat(ctx, { Value{"/"}, concat(ctx, { left_6399, concat(ctx, { Value{static_cast<double>(ctx.length(right_6400))}, concat(ctx, { Value{"/"}, concat(ctx, { right_6400, Value{"/"} }) }) }) }) }) });
        {
            const Value _table5 = ctx.get(ctx.get(s_6392, Value{"def"}), Value{"guards"});
            for (int _index6 = 1;; ++_index6) {
                const Value _entry4 = ctx.get(_table5, Value{_index6});
                if (_entry4.isNil()) break;
                Value __6402 = Value{_index6};
                Value entry_6403 = _entry4;
                if (!((ctx.get(names_6395, ctx.get(entry_6403, Value{1.0}))).truth())) {
                    put(ctx, { sources_6394, ctx.get(entry_6403, Value{1.0}), concat(ctx, { prefix_6401, ctx.get(entry_6403, Value{2.0}) }) });
                }
            }
        }
        {
            const Value _table7 = s_6392;
            const Value _key8 = Value{"sourceNames"};
            const Value _table9 = s_6392;
            const Value _key10 = Value{"rawSources"};
            const auto _values11 = Row{sources_6394, ctx.table()};
            ctx.set(_table9, _key10, _values11[1]);
            ctx.set(_table7, _key8, _values11[0]);
        }
    }
    put(ctx, { scope_6393, Value{"animation"}, ([&] { const Value _operand12 = ctx.get(scope_6393, Value{"animation"}); return !_operand12.truth() ? ctx.table() : _operand12; }()) });
    return Row{sources_6394, ctx.get(scope_6393, Value{"animation"})};
}

// IAS reference, line 10437
Row samePosition_10437_391(Context& ctx, const Row& args) {
    Value a_6405 = args[0];
    Value b_6406 = args[1];
    Value delta_6407 = Value{std::abs(((a_6405).number() - (b_6406).number()))};
    return Row{([&] { const Value _operand1 = Value{(delta_6407 <= Value{1e-6})}; return !_operand1.truth() ? ([&] { const Value _operand2 = Value{(delta_6407 <= Value{1e-4})}; return _operand2.truth() ? Value{(delta_6407 <= Value{(std::abs((a_6405).number()) * std::pow(2.0, (-22.0)))})} : _operand2; }()) : _operand1; }())};
}

// IAS reference, line 10441
Row sample_10441_392(Context& ctx, const Row& args, Cell* unpack_1, Cell* garmentKernels_6309, Cell* garmentCurve_6292, Cell* atan2_2) {
    Value s_6409 = args[0];
    Value scope_6410 = args[1];
    Value poses_6411 = Value{};
    Value warm_6412 = ctx.get(s_6409, Value{"warmSlot"});
    if ((warm_6412).truth()) {
        poses_6411 = ctx.get(ctx.get(s_6409, Value{"samples"}), warm_6412);
    }
    if (((!((poses_6411).truth()) || (poses_6411 == ctx.get(s_6409, Value{"previous"}))) || (poses_6411 == ctx.get(s_6409, Value{"lastFixed"})))) {
        {
            double _index1 = 1.0;
            const double _limit2 = static_cast<double>(ctx.length(ctx.get(s_6409, Value{"samples"})));
            for (; _index1 <= _limit2; ++_index1) {
                Value i_6413 = Value{_index1};
                Value buffer_6414 = ctx.get(ctx.get(s_6409, Value{"samples"}), i_6413);
                if (((buffer_6414 != ctx.get(s_6409, Value{"previous"})) && (buffer_6414 != ctx.get(s_6409, Value{"lastFixed"})))) {
                    poses_6411 = buffer_6414;
                    break;
                }
            }
        }
    }
    put(ctx, { s_6409, Value{"frame"}, Value{((ctx.get(s_6409, Value{"frame"})).number() + 1.0)} });
    Value previous_6415 = ctx.get(s_6409, Value{"previous"});
    Value stationary_6416 = ([&] { const Value _operand4 = Value{(previous_6415 != Value{})}; return _operand4.truth() ? Value{!((ctx.get(s_6409, Value{"passive"})).truth())} : _operand4; }());
    Value inputs_6417 = ctx.get(s_6409, Value{"sampledInputs"});
    Value capture_6418 = ([&] { const Value _operand5 = inputs_6417; return _operand5.truth() ? ctx.get(inputs_6417, Value{"capture"}) : _operand5; }());
    Value names_6419 = Value{};
    Value animation_6420 = Value{};
    if ((((((scope_6410).truth() && (ctx.get(scope_6410, Value{"components"})).truth()) && (ctx.get(ctx.get(s_6409, Value{"def"}), Value{"links"})).truth()) && (ctx.get(ctx.get(ctx.get(s_6409, Value{"def"}), Value{"links"}), Value{1.0})).truth()) && !((ctx.get(ctx.get(s_6409, Value{"def"}), Value{"dynamic"})).truth()))) {
        {
            const auto _values6 = sharedSources_10410_390(ctx, Row{s_6409, scope_6410});
            animation_6420 = _values6[1];
            names_6419 = _values6[0];
        }
    }
    {
        const Value _table8 = ([&] { const Value _operand10 = ctx.get(s_6409, Value{"sampleSources"}); return !_operand10.truth() ? ctx.get(ctx.get(s_6409, Value{"def"}), Value{"sources"}) : _operand10; }());
        for (int _index9 = 1;; ++_index9) {
            const Value _entry7 = ctx.get(_table8, Value{_index9});
            if (_entry7.isNil()) break;
            Value __6421 = Value{_index9};
            Value n_6422 = _entry7;
            Value v_6423 = ([&] { const Value _operand11 = ctx.get(poses_6411, n_6422); return !_operand11.truth() ? ctx.table() : _operand11; }());
            Value input_6424 = ([&] { const Value _operand12 = inputs_6417; return _operand12.truth() ? ctx.get(inputs_6417, n_6422) : _operand12; }());
            if ((input_6424).truth()) {
                {
                    const Value _table13 = v_6423;
                    const Value _key14 = Value{1.0};
                    const Value _table15 = v_6423;
                    const Value _key16 = Value{2.0};
                    const Value _table17 = v_6423;
                    const Value _key18 = Value{3.0};
                    const auto _values19 = Row{ctx.get(input_6424, Value{1.0}), ctx.get(input_6424, Value{2.0}), ctx.get(input_6424, Value{3.0})};
                    ctx.set(_table17, _key18, _values19[2]);
                    ctx.set(_table15, _key16, _values19[1]);
                    ctx.set(_table13, _key14, _values19[0]);
                }
                {
                    const Value _table20 = v_6423;
                    const Value _key21 = Value{4.0};
                    const Value _table22 = v_6423;
                    const Value _key23 = Value{5.0};
                    const Value _table24 = v_6423;
                    const Value _key25 = Value{6.0};
                    const Value _table26 = v_6423;
                    const Value _key27 = Value{7.0};
                    const auto _values28 = Row{ctx.get(input_6424, Value{4.0}), ctx.get(input_6424, Value{5.0}), ctx.get(input_6424, Value{6.0}), ctx.get(input_6424, Value{7.0})};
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
                        Value k_6425 = Value{_index29};
                        put(ctx, { v_6423, k_6425, ctx.get(ctx.get(ctx.get(ctx.get(s_6409, Value{"u"}), Value{"input"}), n_6422), k_6425) });
                    }
                }
            }
            Value name_6426 = ([&] { const Value _operand32 = names_6419; return _operand32.truth() ? ctx.get(names_6419, n_6422) : _operand32; }());
            if ((name_6426).truth()) {
                Value raw_6427 = input_6424;
                if (!((raw_6427).truth())) {
                    raw_6427 = ([&] { const Value _operand33 = ctx.get(ctx.get(s_6409, Value{"rawSources"}), n_6422); return !_operand33.truth() ? ctx.table() : _operand33; }());
                    put(ctx, { ctx.get(s_6409, Value{"rawSources"}), n_6422, raw_6427 });
                    {
                        const Value _table34 = raw_6427;
                        const Value _key35 = Value{1.0};
                        const Value _table36 = raw_6427;
                        const Value _key37 = Value{2.0};
                        const Value _table38 = raw_6427;
                        const Value _key39 = Value{3.0};
                        const auto _values40 = Row{ctx.get(v_6423, Value{1.0}), ctx.get(v_6423, Value{2.0}), ctx.get(v_6423, Value{3.0})};
                        ctx.set(_table38, _key39, _values40[2]);
                        ctx.set(_table36, _key37, _values40[1]);
                        ctx.set(_table34, _key35, _values40[0]);
                    }
                    {
                        const Value _table41 = raw_6427;
                        const Value _key42 = Value{4.0};
                        const Value _table43 = raw_6427;
                        const Value _key44 = Value{5.0};
                        const Value _table45 = raw_6427;
                        const Value _key46 = Value{6.0};
                        const Value _table47 = raw_6427;
                        const Value _key48 = Value{7.0};
                        const auto _values49 = Row{ctx.get(v_6423, Value{4.0}), ctx.get(v_6423, Value{5.0}), ctx.get(v_6423, Value{6.0}), ctx.get(v_6423, Value{7.0})};
                        ctx.set(_table47, _key48, _values49[3]);
                        ctx.set(_table45, _key46, _values49[2]);
                        ctx.set(_table43, _key44, _values49[1]);
                        ctx.set(_table41, _key42, _values49[0]);
                    }
                    if ((capture_6418).truth()) {
                        put(ctx, { inputs_6417, n_6422, raw_6427 });
                    }
                }
                Value a_6428 = ctx.get(animation_6420, name_6426);
                if (!((a_6428).truth())) {
                    put(ctx, { animation_6420, name_6426, raw_6427 });
                }
                else if ((((((((samePosition_10437_391(ctx, Row{ctx.get(a_6428, Value{1.0}), ctx.get(v_6423, Value{1.0})})[0]).truth() && (samePosition_10437_391(ctx, Row{ctx.get(a_6428, Value{2.0}), ctx.get(v_6423, Value{2.0})})[0]).truth()) && (samePosition_10437_391(ctx, Row{ctx.get(a_6428, Value{3.0}), ctx.get(v_6423, Value{3.0})})[0]).truth()) && (Value{std::abs(((ctx.get(a_6428, Value{4.0})).number() - (ctx.get(v_6423, Value{4.0})).number()))} <= Value{1e-6})) && (Value{std::abs(((ctx.get(a_6428, Value{5.0})).number() - (ctx.get(v_6423, Value{5.0})).number()))} <= Value{1e-6})) && (Value{std::abs(((ctx.get(a_6428, Value{6.0})).number() - (ctx.get(v_6423, Value{6.0})).number()))} <= Value{1e-6})) && (Value{std::abs(((ctx.get(a_6428, Value{7.0})).number() - (ctx.get(v_6423, Value{7.0})).number()))} <= Value{1e-6}))) {
                    {
                        const Value _table50 = v_6423;
                        const Value _key51 = Value{1.0};
                        const Value _table52 = v_6423;
                        const Value _key53 = Value{2.0};
                        const Value _table54 = v_6423;
                        const Value _key55 = Value{3.0};
                        const auto _values56 = Row{ctx.get(a_6428, Value{1.0}), ctx.get(a_6428, Value{2.0}), ctx.get(a_6428, Value{3.0})};
                        ctx.set(_table54, _key55, _values56[2]);
                        ctx.set(_table52, _key53, _values56[1]);
                        ctx.set(_table50, _key51, _values56[0]);
                    }
                    {
                        const Value _table57 = v_6423;
                        const Value _key58 = Value{4.0};
                        const Value _table59 = v_6423;
                        const Value _key60 = Value{5.0};
                        const Value _table61 = v_6423;
                        const Value _key62 = Value{6.0};
                        const Value _table63 = v_6423;
                        const Value _key64 = Value{7.0};
                        const auto _values65 = Row{ctx.get(a_6428, Value{4.0}), ctx.get(a_6428, Value{5.0}), ctx.get(a_6428, Value{6.0}), ctx.get(a_6428, Value{7.0})};
                        ctx.set(_table63, _key64, _values65[3]);
                        ctx.set(_table61, _key62, _values65[2]);
                        ctx.set(_table59, _key60, _values65[1]);
                        ctx.set(_table57, _key58, _values65[0]);
                    }
                }
            }
            Value old_6429 = ([&] { const Value _operand66 = previous_6415; return _operand66.truth() ? ctx.get(previous_6415, n_6422) : _operand66; }());
            if (((((((((old_6429).truth() && (ctx.get(v_6423, Value{1.0}) == ctx.get(old_6429, Value{1.0}))) && (ctx.get(v_6423, Value{2.0}) == ctx.get(old_6429, Value{2.0}))) && (ctx.get(v_6423, Value{3.0}) == ctx.get(old_6429, Value{3.0}))) && (ctx.get(v_6423, Value{4.0}) == ctx.get(old_6429, Value{4.0}))) && (ctx.get(v_6423, Value{5.0}) == ctx.get(old_6429, Value{5.0}))) && (ctx.get(v_6423, Value{6.0}) == ctx.get(old_6429, Value{6.0}))) && (ctx.get(v_6423, Value{7.0}) == ctx.get(old_6429, Value{7.0})))) {
                put(ctx, { v_6423, Value{"version"}, ctx.get(old_6429, Value{"version"}) });
            }
            else {
                put(ctx, { v_6423, Value{"version"}, ctx.get(s_6409, Value{"frame"}) });
                stationary_6416 = Value{false};
            }
            if ((((capture_6418).truth() && !((input_6424).truth())) && !((name_6426).truth()))) {
                put(ctx, { inputs_6417, n_6422, ([&] { const Value _operand67 = ([&] { const Value _operand68 = stationary_6416; return _operand68.truth() ? old_6429 : _operand68; }()); return !_operand67.truth() ? v_6423 : _operand67; }()) });
            }
            if ((ctx.get(ctx.get(s_6409, Value{"driverNodes"}), n_6422)).truth()) {
                Value q_6430 = ([&] { const Value _operand69 = ctx.get(ctx.get(s_6409, Value{"rotations"}), n_6422); return !_operand69.truth() ? ctx.table() : _operand69; }());
                {
                    const Value _table70 = q_6430;
                    const Value _key71 = Value{1.0};
                    const Value _table72 = q_6430;
                    const Value _key73 = Value{2.0};
                    const Value _table74 = q_6430;
                    const Value _key75 = Value{3.0};
                    const Value _table76 = q_6430;
                    const Value _key77 = Value{4.0};
                    const auto _values78 = Row{ctx.get(v_6423, Value{4.0}), ctx.get(v_6423, Value{5.0}), ctx.get(v_6423, Value{6.0}), ctx.get(v_6423, Value{7.0})};
                    ctx.set(_table76, _key77, _values78[3]);
                    ctx.set(_table74, _key75, _values78[2]);
                    ctx.set(_table72, _key73, _values78[1]);
                    ctx.set(_table70, _key71, _values78[0]);
                }
                put(ctx, { ctx.get(s_6409, Value{"rotations"}), n_6422, q_6430 });
            }
            put(ctx, { poses_6411, n_6422, v_6423 });
        }
    }
    {
        const Value _table80 = ctx.get(s_6409, Value{"externalDrivers"});
        for (int _index81 = 1;; ++_index81) {
            const Value _entry79 = ctx.get(_table80, Value{_index81});
            if (_entry79.isNil()) break;
            Value __6431 = Value{_index81};
            Value node_6432 = _entry79;
            const auto _values82 = call(ctx, { unpack_1->value, Row{ctx.get(ctx.get(ctx.get(s_6409, Value{"u"}), Value{"input"}), node_6432), Value{4.0}, Value{7.0}} });
            Value x_6433 = _values82[0];
            Value y_6434 = _values82[1];
            Value z_6435 = _values82[2];
            Value w_6436 = _values82[3];
            Value q_6437 = ([&] { const Value _operand83 = ctx.get(ctx.get(s_6409, Value{"rotations"}), node_6432); return !_operand83.truth() ? ctx.table() : _operand83; }());
            if (((((x_6433 != ctx.get(q_6437, Value{1.0})) || (y_6434 != ctx.get(q_6437, Value{2.0}))) || (z_6435 != ctx.get(q_6437, Value{3.0}))) || (w_6436 != ctx.get(q_6437, Value{4.0})))) {
                stationary_6416 = Value{false};
            }
            {
                const Value _table84 = q_6437;
                const Value _key85 = Value{1.0};
                const Value _table86 = q_6437;
                const Value _key87 = Value{2.0};
                const Value _table88 = q_6437;
                const Value _key89 = Value{3.0};
                const Value _table90 = q_6437;
                const Value _key91 = Value{4.0};
                const auto _values92 = Row{x_6433, y_6434, z_6435, w_6436};
                ctx.set(_table90, _key91, _values92[3]);
                ctx.set(_table88, _key89, _values92[2]);
                ctx.set(_table86, _key87, _values92[1]);
                ctx.set(_table84, _key85, _values92[0]);
            }
            put(ctx, { ctx.get(s_6409, Value{"rotations"}), node_6432, q_6437 });
        }
    }
    if ((stationary_6416).truth()) {
        return Row{previous_6415};
    }
    {
        const Value _table94 = ctx.get(s_6409, Value{"poseGroups"});
        for (int _index95 = 1;; ++_index95) {
            const Value _entry93 = ctx.get(_table94, Value{_index95});
            if (_entry93.isNil()) break;
            Value __6438 = Value{_index95};
            Value group_6439 = _entry93;
            Value bones_6440 = ctx.get(group_6439, Value{"bones"});
            if ((Value{0.0} < Value{static_cast<double>(ctx.length(bones_6440))})) {
                Value first_6441 = ctx.get(poses_6411, ctx.get(ctx.get(bones_6440, Value{1.0}), Value{1.0}));
                Value version_6442 = ([&] { const Value _operand96 = ([&] { const Value _operand97 = ctx.get(group_6439, Value{"driven"}); return _operand97.truth() ? ctx.get(s_6409, Value{"frame"}) : _operand97; }()); return !_operand96.truth() ? ctx.get(ctx.get(poses_6411, ctx.get(group_6439, Value{1.0})), Value{"version"}) : _operand96; }());
                if ((!((first_6441).truth()) || (ctx.get(first_6441, Value{"version"}) != version_6442))) {
                    {
                        const Value _table99 = bones_6440;
                        for (int _index100 = 1;; ++_index100) {
                            const Value _entry98 = ctx.get(_table99, Value{_index100});
                            if (_entry98.isNil()) break;
                            Value __6443 = Value{_index100};
                            Value b_6444 = _entry98;
                            const auto _values101 = Row{ctx.get(b_6444, Value{3.0}), ctx.get(b_6444, Value{4.0})};
                            Value p_6445 = _values101[0];
                            Value q_6446 = _values101[1];
                            if ((ctx.get(b_6444, Value{7.0})).truth()) {
                                Value live_6447 = ctx.get(ctx.get(s_6409, Value{"passive"}), ctx.get(b_6444, Value{1.0}));
                                {
                                    const auto _values102 = Row{ctx.get(live_6447, Value{1.0}), ctx.get(live_6447, Value{2.0})};
                                    q_6446 = _values102[1];
                                    p_6445 = _values102[0];
                                }
                                passivePose_10209_379(ctx, Row{s_6409, b_6444, p_6445, q_6446});
                            }
                            if (((ctx.get(b_6444, Value{5.0})).truth() && !((ctx.get(s_6409, Value{"garment"})).truth()))) {
                                q_6446 = qmul_10183_374(ctx, Row{q_6446, ruleRotation_10335_385(ctx, Row{s_6409, ctx.get(ctx.get(ctx.get(s_6409, Value{"def"}), Value{"rules"}), ctx.get(b_6444, Value{5.0}))}, garmentKernels_6309, garmentCurve_6292, unpack_1, atan2_2)[0], ctx.get(ctx.get(s_6409, Value{"localRot"}), ctx.get(b_6444, Value{1.0}))})[0];
                                put(ctx, { ctx.get(s_6409, Value{"localRot"}), ctx.get(b_6444, Value{1.0}), q_6446 });
                            }
                            Value row_6448 = compose_10348_386(ctx, Row{([&] { const Value _operand103 = ctx.get(poses_6411, ctx.get(b_6444, Value{1.0})); return !_operand103.truth() ? ctx.table() : _operand103; }()), ctx.get(poses_6411, ctx.get(b_6444, Value{2.0})), p_6445, q_6446})[0];
                            put(ctx, { row_6448, Value{"version"}, version_6442 });
                            put(ctx, { poses_6411, ctx.get(b_6444, Value{1.0}), row_6448 });
                        }
                    }
                }
            }
        }
    }
    if ((warm_6412).truth()) {
        put(ctx, { s_6409, Value{"warmSlot"}, ([&] { const Value _operand104 = ([&] { const Value _operand105 = Value{(warm_6412 < Value{5.0})}; return _operand105.truth() ? Value{((warm_6412).number() + 1.0)} : _operand105; }()); return !_operand104.truth() ? Value{} : _operand104; }()) });
    }
    return Row{poses_6411};
}

// IAS reference, line 10549
Row blendPose_10549_393(Context& ctx, const Row& args) {
    Value out_6450 = args[0];
    Value a_6451 = args[1];
    Value b_6452 = args[2];
    Value t_6453 = args[3];
    {
        const Value _table1 = out_6450;
        const Value _key2 = Value{1.0};
        const Value _table3 = out_6450;
        const Value _key4 = Value{2.0};
        const Value _table5 = out_6450;
        const Value _key6 = Value{3.0};
        const auto _values7 = Row{Value{((ctx.get(a_6451, Value{1.0})).number() + ((t_6453).number() * ((ctx.get(b_6452, Value{1.0})).number() - (ctx.get(a_6451, Value{1.0})).number())))}, Value{((ctx.get(a_6451, Value{2.0})).number() + ((t_6453).number() * ((ctx.get(b_6452, Value{2.0})).number() - (ctx.get(a_6451, Value{2.0})).number())))}, Value{((ctx.get(a_6451, Value{3.0})).number() + ((t_6453).number() * ((ctx.get(b_6452, Value{3.0})).number() - (ctx.get(a_6451, Value{3.0})).number())))}};
        ctx.set(_table5, _key6, _values7[2]);
        ctx.set(_table3, _key4, _values7[1]);
        ctx.set(_table1, _key2, _values7[0]);
    }
    if (!((ctx.get(b_6452, Value{4.0})).truth())) {
        put(ctx, { out_6450, Value{4.0}, Value{} });
        return Row{out_6450};
    }
    const auto _values8 = Row{ctx.get(a_6451, Value{4.0}), ctx.get(a_6451, Value{5.0}), ctx.get(a_6451, Value{6.0}), ctx.get(a_6451, Value{7.0})};
    Value x_6454 = _values8[0];
    Value y_6455 = _values8[1];
    Value z_6456 = _values8[2];
    Value w_6457 = _values8[3];
    const auto _values9 = Row{ctx.get(b_6452, Value{4.0}), ctx.get(b_6452, Value{5.0}), ctx.get(b_6452, Value{6.0}), ctx.get(b_6452, Value{7.0})};
    Value i_6458 = _values9[0];
    Value j_6459 = _values9[1];
    Value k_6460 = _values9[2];
    Value s_6461 = _values9[3];
    if ((Value{(((((x_6454).number() * (i_6458).number()) + ((y_6455).number() * (j_6459).number())) + ((z_6456).number() * (k_6460).number())) + ((w_6457).number() * (s_6461).number()))} < Value{0.0})) {
        {
            const auto _values10 = Row{Value{(-(i_6458).number())}, Value{(-(j_6459).number())}, Value{(-(k_6460).number())}, Value{(-(s_6461).number())}};
            s_6461 = _values10[3];
            k_6460 = _values10[2];
            j_6459 = _values10[1];
            i_6458 = _values10[0];
        }
    }
    {
        const auto _values11 = Row{Value{((x_6454).number() + ((t_6453).number() * ((i_6458).number() - (x_6454).number())))}, Value{((y_6455).number() + ((t_6453).number() * ((j_6459).number() - (y_6455).number())))}, Value{((z_6456).number() + ((t_6453).number() * ((k_6460).number() - (z_6456).number())))}, Value{((w_6457).number() + ((t_6453).number() * ((s_6461).number() - (w_6457).number())))}};
        w_6457 = _values11[3];
        z_6456 = _values11[2];
        y_6455 = _values11[1];
        x_6454 = _values11[0];
    }
    Value inv_6462 = Value{(1.0 / std::sqrt((((((x_6454).number() * (x_6454).number()) + ((y_6455).number() * (y_6455).number())) + ((z_6456).number() * (z_6456).number())) + ((w_6457).number() * (w_6457).number()))))};
    {
        const Value _table12 = out_6450;
        const Value _key13 = Value{4.0};
        const Value _table14 = out_6450;
        const Value _key15 = Value{5.0};
        const Value _table16 = out_6450;
        const Value _key17 = Value{6.0};
        const Value _table18 = out_6450;
        const Value _key19 = Value{7.0};
        const auto _values20 = Row{Value{((x_6454).number() * (inv_6462).number())}, Value{((y_6455).number() * (inv_6462).number())}, Value{((z_6456).number() * (inv_6462).number())}, Value{((w_6457).number() * (inv_6462).number())}};
        ctx.set(_table18, _key19, _values20[3]);
        ctx.set(_table16, _key17, _values20[2]);
        ctx.set(_table14, _key15, _values20[1]);
        ctx.set(_table12, _key13, _values20[0]);
    }
    return Row{out_6450};
}

// IAS reference, line 10561
Row interpolateInput_10561_394(Context& ctx, const Row& args, Cell* blendPose_6449) {
    Value groups_6464 = args[0];
    Value a_6465 = args[1];
    Value b_6466 = args[2];
    Value t_6467 = args[3];
    Value out_6468 = args[4];
    {
        const Value _table2 = groups_6464;
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __6469 = Value{_index3};
            Value group_6470 = _entry1;
            Value id_6471 = ctx.get(group_6470, Value{1.0});
            const auto _values4 = Row{ctx.get(a_6465, id_6471), ctx.get(b_6466, id_6471), ctx.get(out_6468, id_6471)};
            Value old_6472 = _values4[0];
            Value row_6473 = _values4[1];
            Value dst_6474 = _values4[2];
            Value version_6475 = ([&] { const Value _operand5 = Value{(ctx.get(old_6472, Value{"version"}) == ctx.get(row_6473, Value{"version"}))}; return _operand5.truth() ? Value{(-(ctx.get(row_6473, Value{"version"})).number())} : _operand5; }());
            if (((!((version_6475).truth()) || !((dst_6474).truth())) || (ctx.get(dst_6474, Value{"version"}) != version_6475))) {
                {
                    double _index6 = 1.0;
                    const double _limit7 = static_cast<double>(ctx.length(group_6470));
                    for (; _index6 <= _limit7; ++_index6) {
                        Value i_6476 = Value{_index6};
                        id_6471 = ctx.get(group_6470, i_6476);
                        dst_6474 = call(ctx, { blendPose_6449->value, Row{([&] { const Value _operand9 = ctx.get(out_6468, id_6471); return !_operand9.truth() ? ctx.table() : _operand9; }()), ctx.get(a_6465, id_6471), ctx.get(b_6466, id_6471), t_6467} })[0];
                        put(ctx, { dst_6474, Value{"version"}, version_6475 });
                        put(ctx, { out_6468, id_6471, dst_6474 });
                    }
                }
            }
        }
    }
    return Row{out_6468};
}

// IAS reference, line 10581
Row writePose_10581_395(Context& ctx, const Row& args, Cell* U_3, Cell* vector3_16) {
    Value s_6478 = args[0];
    Value poses_6479 = args[1];
    Value over_6480 = args[2];
    Value anchorParents_6481 = args[3];
    Value group_6482 = args[4];
    Value resolved_6483 = ctx.get(s_6478, Value{"written"});
    const auto _values1 = Row{ctx.get(ctx.get(s_6478, Value{"def"}), Value{"localBones"}), ctx.get(s_6478, Value{"u"})};
    Value bones_6484 = _values1[0];
    Value unit_6485 = _values1[1];
    const auto _values2 = Row{ctx.get(U_3->value, Value{"set_local_position"}), ctx.get(U_3->value, Value{"set_local_rotation"}), vector3_16->value};
    Value setPosition_6486 = _values2[0];
    Value setRotation_6487 = _values2[1];
    Value vector_6488 = _values2[2];
    Value indices_6489 = ([&] { const Value _operand3 = group_6482; return _operand3.truth() ? ctx.get(group_6482, Value{"outputMap"}) : _operand3; }());
    Value writes_6490 = Value{};
    if ((indices_6489).truth()) {
        Value replay_6491 = ctx.get(group_6482, Value{"replay"});
        if ((replay_6491).truth()) {
            put(ctx, { group_6482, Value{"replay"}, Value{} });
            {
                double _index4 = 1.0;
                const double _limit5 = static_cast<double>(ctx.length(bones_6484));
                for (; _index4 <= _limit5; ++_index4) {
                    Value index_6492 = Value{_index4};
                    Value id_6493 = ctx.get(ctx.get(bones_6484, index_6492), Value{1.0});
                    Value slot_6494 = ctx.get(indices_6489, id_6493);
                    call(ctx, { setPosition_6486, Row{unit_6485, id_6493, ctx.get(replay_6491, slot_6494)} });
                    call(ctx, { setRotation_6487, Row{unit_6485, id_6493, ctx.get(replay_6491, Value{(-(slot_6494).number())})} });
                }
            }
            return Row{};
        }
        writes_6490 = ([&] { const Value _operand7 = ctx.get(group_6482, Value{"writes"}); return !_operand7.truth() ? ctx.table() : _operand7; }());
        put(ctx, { group_6482, Value{"writes"}, writes_6490 });
    }
    {
        double _index8 = 1.0;
        const double _limit9 = static_cast<double>(ctx.length(bones_6484));
        for (; _index8 <= _limit9; ++_index8) {
            Value index_6495 = Value{_index8};
            Value b_6496 = ctx.get(bones_6484, index_6495);
            const auto _values11 = Row{ctx.get(b_6496, Value{1.0}), ctx.get(b_6496, Value{2.0})};
            Value node_6497 = _values11[0];
            Value parent_6498 = _values11[1];
            Value driven_6499 = ctx.get(over_6480, node_6497);
            if ((ctx.get(b_6496, Value{7.0})).truth()) {
                Value world_6500 = ([&] { const Value _operand12 = ctx.get(resolved_6483, parent_6498); return _operand12.truth() ? ([&] { const Value _operand13 = ctx.get(ctx.get(s_6478, Value{"inherited"}), node_6497); return !_operand13.truth() ? ctx.table() : _operand13; }()) : _operand12; }());
                if ((world_6500).truth()) {
                    Value live_6501 = ctx.get(ctx.get(s_6478, Value{"passive"}), node_6497);
                    put(ctx, { ctx.get(s_6478, Value{"inherited"}), node_6497, world_6500 });
                    compose_10348_386(ctx, Row{world_6500, ctx.get(resolved_6483, parent_6498), ctx.get(live_6501, Value{1.0}), ([&] { const Value _operand14 = ctx.get(ctx.get(s_6478, Value{"localRot"}), node_6497); return !_operand14.truth() ? ctx.get(live_6501, Value{2.0}) : _operand14; }())});
                }
                put(ctx, { resolved_6483, node_6497, world_6500 });
            }
            else if ((driven_6499).truth()) {
                Value frame_6502 = ([&] { const Value _operand15 = ([&] { const Value _operand16 = ctx.get(resolved_6483, parent_6498); return !_operand16.truth() ? ([&] { const Value _operand17 = anchorParents_6481; return _operand17.truth() ? ctx.get(anchorParents_6481, node_6497) : _operand17; }()) : _operand16; }()); return !_operand15.truth() ? ctx.get(poses_6479, parent_6498) : _operand15; }());
                const auto _values18 = Row{Value{((ctx.get(driven_6499, Value{1.0})).number() - (ctx.get(frame_6502, Value{1.0})).number())}, Value{((ctx.get(driven_6499, Value{2.0})).number() - (ctx.get(frame_6502, Value{2.0})).number())}, Value{((ctx.get(driven_6499, Value{3.0})).number() - (ctx.get(frame_6502, Value{3.0})).number())}};
                Value x_6503 = _values18[0];
                Value y_6504 = _values18[1];
                Value z_6505 = _values18[2];
                const auto _values19 = Row{Value{(-(ctx.get(frame_6502, Value{4.0})).number())}, Value{(-(ctx.get(frame_6502, Value{5.0})).number())}, Value{(-(ctx.get(frame_6502, Value{6.0})).number())}, ctx.get(frame_6502, Value{7.0})};
                Value i_6506 = _values19[0];
                Value j_6507 = _values19[1];
                Value k_6508 = _values19[2];
                Value w_6509 = _values19[3];
                const auto _values20 = Row{Value{(2.0 * (((j_6507).number() * (z_6505).number()) - ((k_6508).number() * (y_6504).number())))}, Value{(2.0 * (((k_6508).number() * (x_6503).number()) - ((i_6506).number() * (z_6505).number())))}, Value{(2.0 * (((i_6506).number() * (y_6504).number()) - ((j_6507).number() * (x_6503).number())))}};
                Value ax_6510 = _values20[0];
                Value ay_6511 = _values20[1];
                Value az_6512 = _values20[2];
                Value position_6513 = call(ctx, { vector_6488, Row{Value{((((x_6503).number() + ((w_6509).number() * (ax_6510).number())) + ((j_6507).number() * (az_6512).number())) - ((k_6508).number() * (ay_6511).number()))}, Value{((((y_6504).number() + ((w_6509).number() * (ay_6511).number())) + ((k_6508).number() * (ax_6510).number())) - ((i_6506).number() * (az_6512).number()))}, Value{((((z_6505).number() + ((w_6509).number() * (az_6512).number())) + ((i_6506).number() * (ay_6511).number())) - ((j_6507).number() * (ax_6510).number()))}} })[0];
                call(ctx, { setPosition_6486, Row{unit_6485, node_6497, position_6513} });
                const auto _values21 = Row{ctx.get(driven_6499, Value{4.0}), ctx.get(driven_6499, Value{5.0}), ctx.get(driven_6499, Value{6.0}), ctx.get(driven_6499, Value{7.0})};
                Value qx_6514 = _values21[0];
                Value qy_6515 = _values21[1];
                Value qz_6516 = _values21[2];
                Value qw_6517 = _values21[3];
                Value rotation_6518 = qengine_10204_378(ctx, Row{Value{(((((w_6509).number() * (qx_6514).number()) + ((i_6506).number() * (qw_6517).number())) + ((j_6507).number() * (qz_6516).number())) - ((k_6508).number() * (qy_6515).number()))}, Value{(((((w_6509).number() * (qy_6515).number()) - ((i_6506).number() * (qz_6516).number())) + ((j_6507).number() * (qw_6517).number())) + ((k_6508).number() * (qx_6514).number()))}, Value{(((((w_6509).number() * (qz_6516).number()) + ((i_6506).number() * (qy_6515).number())) - ((j_6507).number() * (qx_6514).number())) + ((k_6508).number() * (qw_6517).number()))}, Value{(((((w_6509).number() * (qw_6517).number()) - ((i_6506).number() * (qx_6514).number())) - ((j_6507).number() * (qy_6515).number())) - ((k_6508).number() * (qz_6516).number()))}})[0];
                call(ctx, { setRotation_6487, Row{unit_6485, node_6497, rotation_6518} });
                if ((writes_6490).truth()) {
                    Value slot_6519 = ctx.get(indices_6489, node_6497);
                    {
                        const Value _table22 = writes_6490;
                        const Value _key23 = slot_6519;
                        const Value _table24 = writes_6490;
                        const Value _key25 = Value{(-(slot_6519).number())};
                        const auto _values26 = Row{position_6513, rotation_6518};
                        ctx.set(_table24, _key25, _values26[1]);
                        ctx.set(_table22, _key23, _values26[0]);
                    }
                }
                put(ctx, { resolved_6483, node_6497, driven_6499 });
            }
            else {
                const auto _values27 = Row{ctx.get(b_6496, Value{3.0}), ([&] { const Value _operand28 = ctx.get(ctx.get(s_6478, Value{"localRot"}), node_6497); return !_operand28.truth() ? ctx.get(b_6496, Value{4.0}) : _operand28; }())};
                Value pos_6520 = _values27[0];
                Value q_6521 = _values27[1];
                call(ctx, { setPosition_6486, join({ Row{unit_6485, node_6497}, call(ctx, { vector_6488, Row{ctx.get(pos_6520, Value{1.0}), ctx.get(pos_6520, Value{2.0}), ctx.get(pos_6520, Value{3.0})} }) }) });
                call(ctx, { setRotation_6487, join({ Row{unit_6485, node_6497}, qengine_10204_378(ctx, Row{ctx.get(q_6521, Value{1.0}), ctx.get(q_6521, Value{2.0}), ctx.get(q_6521, Value{3.0}), ctx.get(q_6521, Value{4.0})}) }) });
                if ((ctx.get(resolved_6483, parent_6498)).truth()) {
                    Value world_6522 = ([&] { const Value _operand29 = ctx.get(ctx.get(s_6478, Value{"inherited"}), node_6497); return !_operand29.truth() ? ctx.table() : _operand29; }());
                    put(ctx, { ctx.get(s_6478, Value{"inherited"}), node_6497, world_6522 });
                    put(ctx, { resolved_6483, node_6497, compose_10348_386(ctx, Row{world_6522, ctx.get(resolved_6483, parent_6498), pos_6520, q_6521})[0] });
                }
                else {
                    put(ctx, { resolved_6483, node_6497, Value{} });
                }
            }
        }
    }
    if ((writes_6490).truth()) {
        put(ctx, { group_6482, Value{"published"}, ctx.get(group_6482, Value{"history"}) });
    }
    return {};
}

// IAS reference, line 10652
Row anchorGroups_10652_396(Context& ctx, const Row& args) {
    Value chains_6524 = args[0];
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value rows_6525 = _values1[0];
    Value roots_6526 = _values1[1];
    {
        const Value _table3 = chains_6524;
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __6527 = Value{_index4};
            Value chain_6528 = _entry2;
            Value root_6529 = ctx.get(ctx.get(ctx.get(ctx.get(chain_6528, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0});
            Value nodes_6530 = ([&] { const Value _operand5 = Value{!((ctx.get(chain_6528, Value{"attach"})).truth())}; return _operand5.truth() ? ctx.get(roots_6526, root_6529) : _operand5; }());
            if (!((nodes_6530).truth())) {
                nodes_6530 = ([&] { auto _table6 = ctx.table(); put(ctx, { _table6, Value{"root"}, root_6529 }); put(ctx, { _table6, Value{"attach"}, ctx.get(chain_6528, Value{"attach"}) }); return _table6; }());
                put(ctx, { rows_6525, Value{(static_cast<double>(ctx.length(rows_6525)) + 1.0)}, nodes_6530 });
                if ((ctx.get(chain_6528, Value{"attach"})).truth()) {
                    {
                        const Value _table7 = nodes_6530;
                        const Value _key8 = Value{"frame"};
                        const Value _table9 = nodes_6530;
                        const Value _key10 = Value{"delta"};
                        const auto _values11 = Row{ctx.table(), ctx.table()};
                        ctx.set(_table9, _key10, _values11[1]);
                        ctx.set(_table7, _key8, _values11[0]);
                    }
                }
                else {
                    put(ctx, { roots_6526, root_6529, nodes_6530 });
                }
            }
            {
                double _index12 = (([&] { const Value _operand15 = ([&] { const Value _operand16 = ctx.get(chain_6528, Value{"root_swing"}); return _operand16.truth() ? Value{1.0} : _operand16; }()); return !_operand15.truth() ? Value{2.0} : _operand15; }())).number();
                const double _limit13 = static_cast<double>(ctx.length(ctx.get(chain_6528, Value{"j"})));
                for (; _index12 <= _limit13; ++_index12) {
                    Value n_6531 = Value{_index12};
                    put(ctx, { nodes_6530, Value{(static_cast<double>(ctx.length(nodes_6530)) + 1.0)}, ctx.get(ctx.get(ctx.get(ctx.get(chain_6528, Value{"j"}), n_6531), Value{1.0}), Value{1.0}) });
                }
            }
        }
    }
    return Row{rows_6525};
}

// IAS reference, line 10666
Row anchorMatrix_10666_397(Context& ctx, const Row& args) {
    Value a_6533 = args[0];
    const auto _values1 = Row{ctx.get(a_6533, Value{4.0}), ctx.get(a_6533, Value{5.0}), ctx.get(a_6533, Value{6.0}), ctx.get(a_6533, Value{7.0})};
    Value x_6534 = _values1[0];
    Value y_6535 = _values1[1];
    Value z_6536 = _values1[2];
    Value w_6537 = _values1[3];
    const auto _values2 = Row{Value{((2.0 * (x_6534).number()) * (x_6534).number())}, Value{((2.0 * (y_6535).number()) * (y_6535).number())}, Value{((2.0 * (z_6536).number()) * (z_6536).number())}};
    Value xx_6538 = _values2[0];
    Value yy_6539 = _values2[1];
    Value zz_6540 = _values2[2];
    const auto _values3 = Row{Value{((2.0 * (x_6534).number()) * (y_6535).number())}, Value{((2.0 * (x_6534).number()) * (z_6536).number())}, Value{((2.0 * (y_6535).number()) * (z_6536).number())}};
    Value xy_6541 = _values3[0];
    Value xz_6542 = _values3[1];
    Value yz_6543 = _values3[2];
    const auto _values4 = Row{Value{((2.0 * (w_6537).number()) * (x_6534).number())}, Value{((2.0 * (w_6537).number()) * (y_6535).number())}, Value{((2.0 * (w_6537).number()) * (z_6536).number())}};
    Value wx_6544 = _values4[0];
    Value wy_6545 = _values4[1];
    Value wz_6546 = _values4[2];
    return Row{Value{((1.0 - (yy_6539).number()) - (zz_6540).number())}, Value{((xy_6541).number() - (wz_6546).number())}, Value{((xz_6542).number() + (wy_6545).number())}, Value{((xy_6541).number() + (wz_6546).number())}, Value{((1.0 - (xx_6538).number()) - (zz_6540).number())}, Value{((yz_6543).number() - (wx_6544).number())}, Value{((xz_6542).number() - (wy_6545).number())}, Value{((yz_6543).number() + (wx_6544).number())}, Value{((1.0 - (xx_6538).number()) - (yy_6539).number())}};
}

// IAS reference, line 10673
Row displayAnchor_10673_398(Context& ctx, const Row& args, Cell* Solver_6130) {
    Value nodes_6548 = args[0];
    Value pose_6549 = args[1];
    Value over_6550 = args[2];
    Value anchor_6551 = ctx.get(pose_6549, ctx.get(nodes_6548, Value{"root"}));
    if ((ctx.get(nodes_6548, Value{"attach"})).truth()) {
        return call(ctx, { ctx.get(Solver_6130->value, Value{"attachedPose"}), Row{ctx.get(nodes_6548, Value{"frame"}), anchor_6551, ctx.get(pose_6549, ctx.get(nodes_6548, Value{"attach"})), ctx.get(over_6550, ctx.get(nodes_6548, Value{"attach"})), ctx.get(nodes_6548, Value{"delta"})} });
    }
    return Row{anchor_6551};
}

// IAS reference, line 10680
Row anchorLocal_10680_399(Context& ctx, const Row& args, Cell* Solver_6130) {
    Value s_6553 = args[0];
    Value pose_6554 = args[1];
    Value over_6555 = args[2];
    Value out_6556 = args[3];
    Value anchors_6557 = args[4];
    out_6556 = ([&] { const Value _operand1 = out_6556; return !_operand1.truth() ? ctx.table() : _operand1; }());
    Value exact_6558 = ([&] { const Value _operand2 = ctx.get(s_6553, Value{"positionSamples"}); return _operand2.truth() ? Value{!((ctx.get(s_6553, Value{"sampleSources"})).truth())} : _operand2; }());
    {
        const Value _table4 = ([&] { const Value _operand6 = ([&] { const Value _operand7 = anchors_6557; return !_operand7.truth() ? ([&] { const Value _operand8 = Value{(out_6556 == over_6555)}; return _operand8.truth() ? ctx.get(s_6553, Value{"reverseAnchors"}) : _operand8; }()) : _operand7; }()); return !_operand6.truth() ? ctx.get(s_6553, Value{"anchors"}) : _operand6; }());
        for (int _index5 = 1;; ++_index5) {
            const Value _entry3 = ctx.get(_table4, Value{_index5});
            if (_entry3.isNil()) break;
            Value __6559 = Value{_index5};
            Value nodes_6560 = _entry3;
            Value a_6561 = displayAnchor_10673_398(ctx, Row{nodes_6560, pose_6554, over_6555}, Solver_6130)[0];
            const auto _values9 = Row{ctx.get(a_6561, Value{1.0}), ctx.get(a_6561, Value{2.0}), ctx.get(a_6561, Value{3.0})};
            Value px_6562 = _values9[0];
            Value py_6563 = _values9[1];
            Value pz_6564 = _values9[2];
            const auto _values10 = anchorMatrix_10666_397(ctx, Row{a_6561});
            Value xx_6565 = _values10[0];
            Value xy_6566 = _values10[1];
            Value xz_6567 = _values10[2];
            Value yx_6568 = _values10[3];
            Value yy_6569 = _values10[4];
            Value yz_6570 = _values10[5];
            Value zx_6571 = _values10[6];
            Value zy_6572 = _values10[7];
            Value zz_6573 = _values10[8];
            {
                double _index11 = 1.0;
                const double _limit12 = static_cast<double>(ctx.length(nodes_6560));
                for (; _index11 <= _limit12; ++_index11) {
                    Value i_6574 = Value{_index11};
                    Value id_6575 = ctx.get(nodes_6560, i_6574);
                    Value v_6576 = ctx.get(over_6555, id_6575);
                    Value row_6577 = ctx.get(out_6556, id_6575);
                    if (!((row_6577).truth())) {
                        row_6577 = ctx.table();
                        put(ctx, { out_6556, id_6575, row_6577 });
                    }
                    if (((ctx.get(s_6553, Value{"localNodes"})).truth() && (ctx.get(ctx.get(s_6553, Value{"localNodes"}), id_6575)).truth())) {
                        if ((row_6577 != v_6576)) {
                            {
                                double _index14 = 1.0;
                                const double _limit15 = 7.0;
                                for (; _index14 <= _limit15; ++_index14) {
                                    Value j_6578 = Value{_index14};
                                    put(ctx, { row_6577, j_6578, ctx.get(v_6576, j_6578) });
                                }
                            }
                        }
                    }
                    else if (((exact_6558).truth() || ((ctx.get(nodes_6560, Value{"positions"})).truth() && (ctx.get(ctx.get(nodes_6560, Value{"positions"}), id_6575) == Value{1.0})))) {
                        transform_10191_376(ctx, Row{row_6577, Value{0.0}, Value{0.0}, Value{0.0}, Value{(-(ctx.get(a_6561, Value{4.0})).number())}, Value{(-(ctx.get(a_6561, Value{5.0})).number())}, Value{(-(ctx.get(a_6561, Value{6.0})).number())}, ctx.get(a_6561, Value{7.0}), Value{((ctx.get(v_6576, Value{1.0})).number() - (px_6562).number())}, Value{((ctx.get(v_6576, Value{2.0})).number() - (py_6563).number())}, Value{((ctx.get(v_6576, Value{3.0})).number() - (pz_6564).number())}});
                    }
                    else if (((ctx.get(v_6576, Value{4.0})).truth() && !((ctx.get(s_6553, Value{"positionSamples"})).truth()))) {
                        localPose_10199_377(ctx, Row{row_6577, a_6561, v_6576});
                    }
                    else {
                        const auto _values17 = Row{Value{((ctx.get(v_6576, Value{1.0})).number() - (px_6562).number())}, Value{((ctx.get(v_6576, Value{2.0})).number() - (py_6563).number())}, Value{((ctx.get(v_6576, Value{3.0})).number() - (pz_6564).number())}};
                        Value x_6579 = _values17[0];
                        Value y_6580 = _values17[1];
                        Value z_6581 = _values17[2];
                        {
                            const Value _table18 = row_6577;
                            const Value _key19 = Value{1.0};
                            const Value _table20 = row_6577;
                            const Value _key21 = Value{2.0};
                            const Value _table22 = row_6577;
                            const Value _key23 = Value{3.0};
                            const Value _table24 = row_6577;
                            const Value _key25 = Value{4.0};
                            const auto _values26 = Row{Value{((((xx_6565).number() * (x_6579).number()) + ((yx_6568).number() * (y_6580).number())) + ((zx_6571).number() * (z_6581).number()))}, Value{((((xy_6566).number() * (x_6579).number()) + ((yy_6569).number() * (y_6580).number())) + ((zy_6572).number() * (z_6581).number()))}, Value{((((xz_6567).number() * (x_6579).number()) + ((yz_6570).number() * (y_6580).number())) + ((zz_6573).number() * (z_6581).number()))}, Value{}};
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
    return Row{out_6556};
}

// IAS reference, line 10705
Row anchorWorld_10705_400(Context& ctx, const Row& args, Cell* blendPose_6449, Cell* Solver_6130) {
    Value s_6583 = args[0];
    Value pose_6584 = args[1];
    Value prior_6585 = args[2];
    Value current_6586 = args[3];
    Value phase_6587 = args[4];
    Value out_6588 = ctx.get(s_6583, Value{"shown"});
    Value lead_6589 = Value{((phase_6587).number() + (1.0 / 3.0))};
    Value exact_6590 = ([&] { const Value _operand1 = ctx.get(s_6583, Value{"positionSamples"}); return _operand1.truth() ? Value{!((ctx.get(s_6583, Value{"sampleSources"})).truth())} : _operand1; }());
    {
        const Value _table3 = ctx.get(s_6583, Value{"anchors"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __6591 = Value{_index4};
            Value nodes_6592 = _entry2;
            if ((ctx.get(nodes_6592, Value{"relative"})).truth()) {
                {
                    double _index5 = 1.0;
                    const double _limit6 = static_cast<double>(ctx.length(nodes_6592));
                    for (; _index5 <= _limit6; ++_index5) {
                        Value i_6593 = Value{_index5};
                        Value id_6594 = ctx.get(nodes_6592, i_6593);
                        if (((prior_6585).truth() && (phase_6587 != Value{0.0}))) {
                            put(ctx, { out_6588, id_6594, call(ctx, { blendPose_6449->value, Row{ctx.get(ctx.get(nodes_6592, Value{"relative"}), i_6593), ctx.get(prior_6585, id_6594), ctx.get(current_6586, id_6594), phase_6587} })[0] });
                        }
                        else {
                            put(ctx, { out_6588, id_6594, ([&] { const Value _operand8 = ([&] { const Value _operand9 = prior_6585; return _operand9.truth() ? ctx.get(prior_6585, id_6594) : _operand9; }()); return !_operand8.truth() ? ctx.get(current_6586, id_6594) : _operand8; }()) });
                        }
                    }
                }
            }
            else {
                Value a_6595 = displayAnchor_10673_398(ctx, Row{nodes_6592, pose_6584, out_6588}, Solver_6130)[0];
                const auto _values10 = Row{ctx.get(a_6595, Value{1.0}), ctx.get(a_6595, Value{2.0}), ctx.get(a_6595, Value{3.0})};
                Value px_6596 = _values10[0];
                Value py_6597 = _values10[1];
                Value pz_6598 = _values10[2];
                const auto _values11 = anchorMatrix_10666_397(ctx, Row{a_6595});
                Value xx_6599 = _values11[0];
                Value xy_6600 = _values11[1];
                Value xz_6601 = _values11[2];
                Value yx_6602 = _values11[3];
                Value yy_6603 = _values11[4];
                Value yz_6604 = _values11[5];
                Value zx_6605 = _values11[6];
                Value zy_6606 = _values11[7];
                Value zz_6607 = _values11[8];
                {
                    double _index12 = 1.0;
                    const double _limit13 = static_cast<double>(ctx.length(nodes_6592));
                    for (; _index12 <= _limit13; ++_index12) {
                        Value i_6608 = Value{_index12};
                        Value id_6609 = ctx.get(nodes_6592, i_6608);
                        Value v_6610 = ctx.get(current_6586, id_6609);
                        Value row_6611 = ctx.get(out_6588, id_6609);
                        if (!((row_6611).truth())) {
                            row_6611 = ctx.table();
                            put(ctx, { out_6588, id_6609, row_6611 });
                        }
                        if (((exact_6590).truth() || ((ctx.get(nodes_6592, Value{"positions"})).truth() && (ctx.get(ctx.get(nodes_6592, Value{"positions"}), id_6609) == Value{1.0})))) {
                            const auto _values15 = Row{ctx.get(v_6610, Value{1.0}), ctx.get(v_6610, Value{2.0}), ctx.get(v_6610, Value{3.0})};
                            Value x_6612 = _values15[0];
                            Value y_6613 = _values15[1];
                            Value z_6614 = _values15[2];
                            if ((prior_6585).truth()) {
                                Value old_6615 = ctx.get(prior_6585, id_6609);
                                {
                                    const auto _values16 = Row{Value{((ctx.get(old_6615, Value{1.0})).number() + ((lead_6589).number() * ((x_6612).number() - (ctx.get(old_6615, Value{1.0})).number())))}, Value{((ctx.get(old_6615, Value{2.0})).number() + ((lead_6589).number() * ((y_6613).number() - (ctx.get(old_6615, Value{2.0})).number())))}, Value{((ctx.get(old_6615, Value{3.0})).number() + ((lead_6589).number() * ((z_6614).number() - (ctx.get(old_6615, Value{3.0})).number())))}};
                                    z_6614 = _values16[2];
                                    y_6613 = _values16[1];
                                    x_6612 = _values16[0];
                                }
                            }
                            transform_10191_376(ctx, Row{row_6611, px_6596, py_6597, pz_6598, ctx.get(a_6595, Value{4.0}), ctx.get(a_6595, Value{5.0}), ctx.get(a_6595, Value{6.0}), ctx.get(a_6595, Value{7.0}), x_6612, y_6613, z_6614});
                        }
                        else if (((ctx.get(v_6610, Value{4.0})).truth() && !((ctx.get(s_6583, Value{"positionSamples"})).truth()))) {
                            if ((prior_6585).truth()) {
                                v_6610 = call(ctx, { blendPose_6449->value, Row{ctx.get(s_6583, Value{"blendScratch"}), ctx.get(prior_6585, id_6609), v_6610, ([&] { const Value _operand17 = ([&] { const Value _operand18 = ([&] { const Value _operand19 = ctx.get(s_6583, Value{"display"}); return _operand19.truth() ? ctx.get(ctx.get(ctx.get(s_6583, Value{"display"}), Value{"collisionNodes"}), id_6609) : _operand19; }()); return _operand18.truth() ? lead_6589 : _operand18; }()); return !_operand17.truth() ? phase_6587 : _operand17; }())} })[0];
                            }
                            transform_10191_376(ctx, Row{row_6611, px_6596, py_6597, pz_6598, ctx.get(a_6595, Value{4.0}), ctx.get(a_6595, Value{5.0}), ctx.get(a_6595, Value{6.0}), ctx.get(a_6595, Value{7.0}), ctx.get(v_6610, Value{1.0}), ctx.get(v_6610, Value{2.0}), ctx.get(v_6610, Value{3.0}), ctx.get(v_6610, Value{4.0}), ctx.get(v_6610, Value{5.0}), ctx.get(v_6610, Value{6.0}), ctx.get(v_6610, Value{7.0})});
                        }
                        else {
                            const auto _values20 = Row{ctx.get(v_6610, Value{1.0}), ctx.get(v_6610, Value{2.0}), ctx.get(v_6610, Value{3.0})};
                            Value x_6616 = _values20[0];
                            Value y_6617 = _values20[1];
                            Value z_6618 = _values20[2];
                            if ((prior_6585).truth()) {
                                Value old_6619 = ctx.get(prior_6585, id_6609);
                                {
                                    const auto _values21 = Row{Value{((ctx.get(old_6619, Value{1.0})).number() + ((lead_6589).number() * ((x_6616).number() - (ctx.get(old_6619, Value{1.0})).number())))}, Value{((ctx.get(old_6619, Value{2.0})).number() + ((lead_6589).number() * ((y_6617).number() - (ctx.get(old_6619, Value{2.0})).number())))}, Value{((ctx.get(old_6619, Value{3.0})).number() + ((lead_6589).number() * ((z_6618).number() - (ctx.get(old_6619, Value{3.0})).number())))}};
                                    z_6618 = _values21[2];
                                    y_6617 = _values21[1];
                                    x_6616 = _values21[0];
                                }
                            }
                            {
                                const Value _table22 = row_6611;
                                const Value _key23 = Value{1.0};
                                const Value _table24 = row_6611;
                                const Value _key25 = Value{2.0};
                                const Value _table26 = row_6611;
                                const Value _key27 = Value{3.0};
                                const Value _table28 = row_6611;
                                const Value _key29 = Value{4.0};
                                const auto _values30 = Row{Value{((((px_6596).number() + ((xx_6599).number() * (x_6616).number())) + ((xy_6600).number() * (y_6617).number())) + ((xz_6601).number() * (z_6618).number()))}, Value{((((py_6597).number() + ((yx_6602).number() * (x_6616).number())) + ((yy_6603).number() * (y_6617).number())) + ((yz_6604).number() * (z_6618).number()))}, Value{((((pz_6598).number() + ((zx_6605).number() * (x_6616).number())) + ((zy_6606).number() * (y_6617).number())) + ((zz_6607).number() * (z_6618).number()))}, Value{}};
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
    return Row{out_6588};
}

// IAS reference, line 10755
Row newPoseState_10755_401(Context& ctx, const Row& args, Cell* unpack_1, Cell* garmentCurve_6292, Cell* curve_6285) {
    Value w_6621 = args[0];
    Value u_6622 = args[1];
    Value id_6623 = args[2];
    Value def_6624 = args[3];
    Value step_6625 = args[4];
    Value route_6626 = args[5];
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value roots_6627 = _values1[0];
    Value seen_6628 = _values1[1];
    {
        const Value _table3 = ctx.get(def_6624, Value{"chains"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __6629 = Value{_index4};
            Value chain_6630 = _entry2;
            Value id_6631 = ctx.get(ctx.get(ctx.get(ctx.get(chain_6630, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0});
            if (!((ctx.get(seen_6628, id_6631)).truth())) {
                put(ctx, { roots_6627, Value{(static_cast<double>(ctx.length(roots_6627)) + 1.0)}, id_6631 });
                put(ctx, { seen_6628, id_6631, Value{true} });
            }
        }
    }
    const auto _values5 = Row{ctx.table(), ctx.table(), ctx.table()};
    Value drivers_6632 = _values5[0];
    Value driverNodes_6633 = _values5[1];
    Value unique_6634 = _values5[2];
    {
        const Value _table7 = ([&] { const Value _operand9 = ([&] { const Value _operand10 = Value{(route_6626 != Value{"garment"})}; return _operand10.truth() ? ctx.get(def_6624, Value{"rules"}) : _operand10; }()); return !_operand9.truth() ? ctx.table() : _operand9; }());
        for (int _index8 = 1;; ++_index8) {
            const Value _entry6 = ctx.get(_table7, Value{_index8});
            if (_entry6.isNil()) break;
            Value __6635 = Value{_index8};
            Value rule_6636 = _entry6;
            {
                const Value _table12 = ctx.get(rule_6636, Value{"inputs"});
                for (int _index13 = 1;; ++_index13) {
                    const Value _entry11 = ctx.get(_table12, Value{_index13});
                    if (_entry11.isNil()) break;
                    Value __6637 = Value{_index13};
                    Value input_6638 = _entry11;
                    Value key_6639 = call(ctx, { ctx.get(ctx.global("string"), Value{"format"}), join({ Row{Value{"%d/%d/%.17g/%.17g/%.17g/%.17g"}, ctx.get(input_6638, Value{1.0}), ctx.get(input_6638, Value{2.0})}, call(ctx, { unpack_1->value, Row{ctx.get(input_6638, Value{3.0})} }) }) })[0];
                    put(ctx, { unique_6634, key_6639, ([&] { const Value _operand14 = ctx.get(unique_6634, key_6639); return !_operand14.truth() ? ctx.table() : _operand14; }()) });
                    put(ctx, { drivers_6632, input_6638, ctx.get(unique_6634, key_6639) });
                    {
                        const Value _table15 = driverNodes_6633;
                        const Value _key16 = ctx.get(input_6638, Value{1.0});
                        const Value _table17 = driverNodes_6633;
                        const Value _key18 = ctx.get(input_6638, Value{2.0});
                        const auto _values19 = Row{Value{true}, Value{true}};
                        ctx.set(_table17, _key18, _values19[1]);
                        ctx.set(_table15, _key16, _values19[0]);
                    }
                }
            }
        }
    }
    Value passive_6640 = Value{};
    {
        const Value _table21 = ctx.get(def_6624, Value{"localBones"});
        for (int _index22 = 1;; ++_index22) {
            const Value _entry20 = ctx.get(_table21, Value{_index22});
            if (_entry20.isNil()) break;
            Value __6641 = Value{_index22};
            Value b_6642 = _entry20;
            if ((ctx.get(b_6642, Value{7.0})).truth()) {
                passive_6640 = ([&] { const Value _operand23 = passive_6640; return !_operand23.truth() ? ctx.table() : _operand23; }());
                put(ctx, { passive_6640, ctx.get(b_6642, Value{1.0}), ctx.table(Row{ctx.table(), ctx.table()}) });
            }
        }
    }
    Value outside_6643 = ctx.table();
    for (const auto& _entry24 : ctx.pairs(driverNodes_6633)) {
        Value node_6644 = _entry24.first;
        put(ctx, { outside_6643, node_6644, Value{true} });
    }
    {
        const Value _table26 = ctx.get(def_6624, Value{"sources"});
        for (int _index27 = 1;; ++_index27) {
            const Value _entry25 = ctx.get(_table26, Value{_index27});
            if (_entry25.isNil()) break;
            Value __6645 = Value{_index27};
            Value node_6646 = _entry25;
            put(ctx, { outside_6643, node_6646, Value{} });
        }
    }
    Value externalDrivers_6647 = ctx.table();
    for (const auto& _entry28 : ctx.pairs(outside_6643)) {
        Value node_6648 = _entry28.first;
        put(ctx, { externalDrivers_6647, Value{(static_cast<double>(ctx.length(externalDrivers_6647)) + 1.0)}, node_6648 });
    }
    return Row{([&] { auto _table29 = ctx.table(); put(ctx, { _table29, Value{"u"}, u_6622 }); put(ctx, { _table29, Value{"w"}, w_6621 }); put(ctx, { _table29, Value{"id"}, id_6623 }); put(ctx, { _table29, Value{"def"}, def_6624 }); put(ctx, { _table29, Value{"step"}, step_6625 }); put(ctx, { _table29, Value{"interpolate"}, ([&] { const Value _operand30 = ([&] { const Value _operand31 = Value{(route_6626 == Value{"curve"})}; return _operand31.truth() ? garmentCurve_6292->value : _operand31; }()); return !_operand30.truth() ? curve_6285->value : _operand30; }()) }); put(ctx, { _table29, Value{"passive"}, passive_6640 }); put(ctx, { _table29, Value{"poseGroups"}, poseGroups_10354_387(ctx, Row{def_6624})[0] }); put(ctx, { _table29, Value{"anchors"}, anchorGroups_10652_396(ctx, Row{ctx.get(def_6624, Value{"chains"})})[0] }); put(ctx, { _table29, Value{"roots"}, roots_6627 }); put(ctx, { _table29, Value{"localRot"}, ctx.table() }); put(ctx, { _table29, Value{"written"}, ctx.table() }); put(ctx, { _table29, Value{"inherited"}, ctx.table() }); put(ctx, { _table29, Value{"shown"}, ctx.table() }); put(ctx, { _table29, Value{"blendScratch"}, ctx.table() }); put(ctx, { _table29, Value{"samples"}, ctx.table(Row{ctx.table(), ctx.table(), ctx.table(), ctx.table(), ctx.table()}) }); put(ctx, { _table29, Value{"warmSlot"}, ([&] { const Value _operand32 = ([&] { const Value _operand33 = Value{(Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(def_6624, Value{"chains"})))})}; return _operand33.truth() ? Value{1.0} : _operand33; }()); return !_operand32.truth() ? Value{} : _operand32; }()) }); put(ctx, { _table29, Value{"ruleScratch"}, ctx.table() }); put(ctx, { _table29, Value{"drivers"}, drivers_6632 }); put(ctx, { _table29, Value{"driverNodes"}, driverNodes_6633 }); put(ctx, { _table29, Value{"externalDrivers"}, externalDrivers_6647 }); put(ctx, { _table29, Value{"rotations"}, ctx.table() }); put(ctx, { _table29, Value{"frame"}, Value{0.0} }); return _table29; }())};
}

// IAS reference, line 10796
Row stepViews_10796_402(Context& ctx, const Row& args) {
    Value s_6650 = args[0];
    Value dt_6651 = args[1];
    Value scope_6652 = args[2];
    Value inputs_6653 = ctx.get(s_6650, Value{"viewInputs"});
    put(ctx, { inputs_6653, Value{"capture"}, Value{true} });
    Value supplied_6654 = ctx.get(s_6650, Value{"sampledInputs"});
    {
        const Value _table2 = ctx.get(ctx.get(s_6650, Value{"def"}), Value{"sources"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __6655 = Value{_index3};
            Value id_6656 = _entry1;
            put(ctx, { inputs_6653, id_6656, ([&] { const Value _operand4 = supplied_6654; return _operand4.truth() ? ctx.get(supplied_6654, id_6656) : _operand4; }()) });
        }
    }
    if ((ctx.get(s_6650, Value{"frameBodies"})).truth()) {
        {
            double _index5 = 1.0;
            const double _limit6 = static_cast<double>(ctx.length(ctx.get(ctx.get(s_6650, Value{"def"}), Value{"cols"})));
            for (; _index5 <= _limit6; ++_index5) {
                Value i_6657 = Value{_index5};
                put(ctx, { ctx.get(s_6650, Value{"frameBodies"}), i_6657, Value{} });
            }
        }
    }
    {
        const Value _table9 = ctx.get(s_6650, Value{"views"});
        for (int _index10 = 1;; ++_index10) {
            const Value _entry8 = ctx.get(_table9, Value{_index10});
            if (_entry8.isNil()) break;
            Value __6658 = Value{_index10};
            Value child_6659 = _entry8;
            {
                const Value _table11 = child_6659;
                const Value _key12 = Value{"sampledInputs"};
                const Value _table13 = child_6659;
                const Value _key14 = Value{"sampledCols"};
                const auto _values15 = Row{inputs_6653, ctx.get(s_6650, Value{"sampledCols"})};
                ctx.set(_table13, _key14, _values15[1]);
                ctx.set(_table11, _key12, _values15[0]);
            }
            call(ctx, { ctx.get(child_6659, Value{"step"}), Row{child_6659, dt_6651, scope_6652} });
        }
    }
    put(ctx, { inputs_6653, Value{"capture"}, Value{} });
    return {};
}

// IAS reference, line 10817
Row tickBucket_10817_403(Context& ctx, const Row& args) {
    Value scope_6661 = args[0];
    Value index_6662 = args[1];
    if ((scope_6661).truth()) {
        Value bucket_6663 = ctx.get(scope_6661, index_6662);
        if (!((bucket_6663).truth())) {
            bucket_6663 = ([&] { auto _table1 = ctx.table(); put(ctx, { _table1, Value{"scope"}, scope_6661 }); return _table1; }());
            put(ctx, { scope_6661, index_6662, bucket_6663 });
        }
        return Row{bucket_6663};
    }
    return {};
}

// IAS reference, line 10826
Row localizeSamples_10826_404(Context& ctx, const Row& args, Cell* anchorLocal_6552) {
    Value s_6665 = args[0];
    if ((ctx.get(s_6665, Value{"priorInput"})).truth()) {
        call(ctx, { anchorLocal_6552->value, Row{s_6665, ctx.get(s_6665, Value{"priorInput"}), ctx.get(s_6665, Value{"prior"}), ctx.get(s_6665, Value{"prior"}), ctx.get(s_6665, Value{"relativeAnchors"})} });
        put(ctx, { s_6665, Value{"priorInput"}, Value{} });
    }
    if ((ctx.get(s_6665, Value{"currentInput"})).truth()) {
        call(ctx, { anchorLocal_6552->value, Row{s_6665, ctx.get(s_6665, Value{"currentInput"}), ctx.get(s_6665, Value{"current"}), ctx.get(s_6665, Value{"current"}), ctx.get(s_6665, Value{"relativeAnchors"})} });
        put(ctx, { s_6665, Value{"currentInput"}, Value{} });
    }
    return {};
}

// IAS reference, line 10839
Row bindRelativeBranches_10839_405(Context& ctx, const Row& args) {
    Value s_6667 = args[0];
    const auto _values1 = Row{ctx.table(), ctx.table(), ctx.table()};
    Value owner_6668 = _values1[0];
    Value bones_6669 = _values1[1];
    Value skip_6670 = _values1[2];
    {
        const Value _table3 = ctx.get(s_6667, Value{"anchors"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __6671 = Value{_index4};
            Value a_6672 = _entry2;
            if ((ctx.get(a_6672, Value{"attach"})).truth()) {
                put(ctx, { skip_6670, a_6672, Value{true} });
            }
            {
                const Value _table6 = a_6672;
                for (int _index7 = 1;; ++_index7) {
                    const Value _entry5 = ctx.get(_table6, Value{_index7});
                    if (_entry5.isNil()) break;
                    Value __6673 = Value{_index7};
                    Value id_6674 = _entry5;
                    if ((ctx.get(owner_6668, id_6674)).truth()) {
                        {
                            const Value _table8 = skip_6670;
                            const Value _key9 = ctx.get(owner_6668, id_6674);
                            const Value _table10 = skip_6670;
                            const Value _key11 = a_6672;
                            const auto _values12 = Row{Value{true}, Value{true}};
                            ctx.set(_table10, _key11, _values12[1]);
                            ctx.set(_table8, _key9, _values12[0]);
                        }
                    }
                    put(ctx, { owner_6668, id_6674, a_6672 });
                }
            }
        }
    }
    {
        const Value _table14 = ctx.get(s_6667, Value{"anchors"});
        for (int _index15 = 1;; ++_index15) {
            const Value _entry13 = ctx.get(_table14, Value{_index15});
            if (_entry13.isNil()) break;
            Value __6675 = Value{_index15};
            Value a_6676 = _entry13;
            Value parent_6677 = ctx.get(owner_6668, ctx.get(a_6676, Value{"attach"}));
            if ((parent_6677).truth()) {
                put(ctx, { skip_6670, parent_6677, Value{true} });
            }
        }
    }
    {
        const Value _table17 = ctx.get(ctx.get(s_6667, Value{"def"}), Value{"localBones"});
        for (int _index18 = 1;; ++_index18) {
            const Value _entry16 = ctx.get(_table17, Value{_index18});
            if (_entry16.isNil()) break;
            Value __6678 = Value{_index18};
            Value b_6679 = _entry16;
            const auto _values19 = Row{ctx.get(owner_6668, ctx.get(b_6679, Value{1.0})), ctx.get(owner_6668, ctx.get(b_6679, Value{2.0}))};
            Value group_6680 = _values19[0];
            Value parent_6681 = _values19[1];
            put(ctx, { bones_6669, ctx.get(b_6679, Value{1.0}), b_6679 });
            if (((parent_6681).truth() && (group_6680 != parent_6681))) {
                put(ctx, { skip_6670, parent_6681, Value{true} });
                if ((group_6680).truth()) {
                    put(ctx, { skip_6670, group_6680, Value{true} });
                }
            }
            if ((group_6680).truth()) {
                Value boundary_6682 = ([&] { const Value _operand20 = Value{!((parent_6681).truth())}; return _operand20.truth() ? ([&] { const Value _operand21 = ctx.get(bones_6669, ctx.get(b_6679, Value{2.0})); return !_operand21.truth() ? ([&] { const Value _operand22 = Value{(ctx.get(b_6679, Value{1.0}) != ctx.get(group_6680, Value{"root"}))}; return _operand22.truth() ? Value{(ctx.get(b_6679, Value{2.0}) != ctx.get(group_6680, Value{"root"}))} : _operand22; }()) : _operand21; }()) : _operand20; }());
                if ((((ctx.get(b_6679, Value{5.0})).truth() || (ctx.get(b_6679, Value{7.0})).truth()) || (boundary_6682).truth())) {
                    put(ctx, { skip_6670, group_6680, Value{true} });
                }
            }
        }
    }
    Value parents_6683 = ctx.table();
    Value identity_6684 = ctx.table(Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}});
    const auto _values23 = Row{ctx.table(), ctx.table(), ctx.table(), ctx.table()};
    Value relative_6685 = _values23[0];
    Value world_6686 = _values23[1];
    Value ids_6687 = _values23[2];
    Value roots_6688 = _values23[3];
    {
        const Value _table25 = ctx.get(s_6667, Value{"anchors"});
        for (int _index26 = 1;; ++_index26) {
            const Value _entry24 = ctx.get(_table25, Value{_index26});
            if (_entry24.isNil()) break;
            Value __6689 = Value{_index26};
            Value a_6690 = _entry24;
            if ((!((ctx.get(skip_6670, a_6690)).truth()) && (!((ctx.get(bones_6669, ctx.get(a_6690, Value{"root"}))).truth()) || (ctx.get(owner_6668, ctx.get(a_6690, Value{"root"})) == a_6690)))) {
                put(ctx, { relative_6685, Value{(static_cast<double>(ctx.length(relative_6685)) + 1.0)}, a_6690 });
                put(ctx, { a_6690, Value{"relative"}, ctx.table() });
                {
                    const Value _table28 = a_6690;
                    for (int _index29 = 1;; ++_index29) {
                        const Value _entry27 = ctx.get(_table28, Value{_index29});
                        if (_entry27.isNil()) break;
                        Value i_6691 = Value{_index29};
                        Value id_6692 = _entry27;
                        put(ctx, { ids_6687, Value{(static_cast<double>(ctx.length(ids_6687)) + 1.0)}, id_6692 });
                        put(ctx, { ctx.get(a_6690, Value{"relative"}), i_6691, ctx.table() });
                        Value b_6693 = ctx.get(bones_6669, id_6692);
                        if (((b_6693).truth() && !((ctx.get(owner_6668, ctx.get(b_6693, Value{2.0}))).truth()))) {
                            put(ctx, { roots_6688, id_6692, ctx.get(b_6693, Value{2.0}) });
                            if ((id_6692 == ctx.get(a_6690, Value{"root"}))) {
                                const auto _values30 = Row{ctx.get(b_6693, Value{3.0}), ctx.get(b_6693, Value{4.0})};
                                Value r_6694 = _values30[0];
                                Value q_6695 = _values30[1];
                                put(ctx, { parents_6683, id_6692, localPose_10199_377(ctx, Row{ctx.table(), ctx.table(Row{ctx.get(r_6694, Value{1.0}), ctx.get(r_6694, Value{2.0}), ctx.get(r_6694, Value{3.0}), ctx.get(q_6695, Value{1.0}), ctx.get(q_6695, Value{2.0}), ctx.get(q_6695, Value{3.0}), ctx.get(q_6695, Value{4.0})}), identity_6684})[0] });
                            }
                            else {
                                put(ctx, { parents_6683, id_6692, identity_6684 });
                            }
                        }
                    }
                }
            }
            else {
                put(ctx, { world_6686, Value{(static_cast<double>(ctx.length(world_6686)) + 1.0)}, a_6690 });
            }
        }
    }
    if ((Value{0.0} < Value{static_cast<double>(ctx.length(relative_6685))})) {
        {
            const Value _table31 = s_6667;
            const Value _key32 = Value{"relativeAnchors"};
            const Value _table33 = s_6667;
            const Value _key34 = Value{"worldAnchors"};
            const auto _values35 = Row{relative_6685, world_6686};
            ctx.set(_table33, _key34, _values35[1]);
            ctx.set(_table31, _key32, _values35[0]);
        }
        {
            const Value _table36 = s_6667;
            const Value _key37 = Value{"relativeIDs"};
            const Value _table38 = s_6667;
            const Value _key39 = Value{"rootInputs"};
            const Value _table40 = s_6667;
            const Value _key41 = Value{"rawParents"};
            const auto _values42 = Row{ids_6687, roots_6688, ctx.table()};
            ctx.set(_table40, _key41, _values42[2]);
            ctx.set(_table38, _key39, _values42[1]);
            ctx.set(_table36, _key37, _values42[0]);
        }
    }
    return Row{parents_6683};
}

// IAS reference, line 10897
Row bindLocalSamples_10897_406(Context& ctx, const Row& args) {
    Value s_6697 = args[0];
    Value parts_6698 = args[1];
    if ((Value{static_cast<double>(ctx.length(ctx.get(parts_6698, Value{"localGroups"})))} == Value{0.0})) {
        return Row{};
    }
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value omit_6699 = _values1[0];
    Value parents_6700 = _values1[1];
    Value identity_6701 = ctx.table(Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}});
    {
        const Value _table3 = ctx.get(parts_6698, Value{"localGroups"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __6702 = Value{_index4};
            Value g_6703 = _entry2;
            {
                const Value _table6 = ctx.get(ctx.get(g_6703, Value{"def"}), Value{"localBones"});
                for (int _index7 = 1;; ++_index7) {
                    const Value _entry5 = ctx.get(_table6, Value{_index7});
                    if (_entry5.isNil()) break;
                    Value __6704 = Value{_index7};
                    Value b_6705 = _entry5;
                    put(ctx, { omit_6699, ctx.get(b_6705, Value{1.0}), Value{true} });
                }
            }
            if ((ctx.get(s_6697, Value{"directParents"})).truth()) {
                put(ctx, { g_6703, Value{"relative"}, Value{true} });
                {
                    const Value _table9 = ctx.get(ctx.get(g_6703, Value{"def"}), Value{"localBones"});
                    for (int _index10 = 1;; ++_index10) {
                        const Value _entry8 = ctx.get(_table9, Value{_index10});
                        if (_entry8.isNil()) break;
                        Value __6706 = Value{_index10};
                        Value b_6707 = _entry8;
                        put(ctx, { parents_6700, ctx.get(b_6707, Value{1.0}), identity_6701 });
                    }
                }
            }
        }
    }
    {
        const Value _table12 = ctx.get(s_6697, Value{"anchors"});
        for (int _index13 = 1;; ++_index13) {
            const Value _entry11 = ctx.get(_table12, Value{_index13});
            if (_entry11.isNil()) break;
            Value __6708 = Value{_index13};
            Value a_6709 = _entry11;
            put(ctx, { omit_6699, ctx.get(a_6709, Value{"root"}), Value{} });
        }
    }
    {
        const Value _table15 = ctx.get(ctx.get(s_6697, Value{"def"}), Value{"cols"});
        for (int _index16 = 1;; ++_index16) {
            const Value _entry14 = ctx.get(_table15, Value{_index16});
            if (_entry14.isNil()) break;
            Value __6710 = Value{_index16};
            Value c_6711 = _entry14;
            {
                const Value _table17 = omit_6699;
                const Value _key18 = ctx.get(c_6711, Value{1.0});
                const Value _table19 = omit_6699;
                const Value _key20 = ctx.get(c_6711, Value{2.0});
                const auto _values21 = Row{Value{}, Value{}};
                ctx.set(_table19, _key20, _values21[1]);
                ctx.set(_table17, _key18, _values21[0]);
            }
        }
    }
    {
        double _index22 = static_cast<double>(ctx.length(ctx.get(ctx.get(s_6697, Value{"def"}), Value{"localBones"})));
        const double _limit23 = 1.0;
        const double _stride24 = (-1.0);
        if (_stride24 == 0) throw std::runtime_error("zero loop stride");
        for (; _stride24 > 0 ? _index22 <= _limit23 : _index22 >= _limit23; _index22 += _stride24) {
            Value i_6712 = Value{_index22};
            Value b_6713 = ctx.get(ctx.get(ctx.get(s_6697, Value{"def"}), Value{"localBones"}), i_6712);
            if (!((ctx.get(omit_6699, ctx.get(b_6713, Value{1.0}))).truth())) {
                put(ctx, { omit_6699, ctx.get(b_6713, Value{2.0}), Value{} });
            }
        }
    }
    put(ctx, { s_6697, Value{"fullPoseGroups"}, ctx.get(s_6697, Value{"poseGroups"}) });
    put(ctx, { s_6697, Value{"poseGroups"}, selectPoseGroups_10378_388(ctx, Row{ctx.get(s_6697, Value{"poseGroups"}), omit_6699})[0] });
    if ((call(ctx, { ctx.global("next"), Row{parents_6700} })[0]).truth()) {
        put(ctx, { s_6697, Value{"localNodes"}, parents_6700 });
    }
    return {};
}

// IAS reference, line 10921
Row step_10921_407(Context& ctx, const Row& args, Cell* sample_6408, Cell* writePose_6477, Cell* Solver_6130, Cell* anchorLocal_6552, Cell* interpolateInput_6463, Cell* anchorWorld_6582, Cell* blendPose_6449) {
    Value s_6715 = args[0];
    Value dt_6716 = args[1];
    Value scope_6717 = args[2];
    if (((((ctx.get(s_6715, Value{"directParents"})).truth() || (ctx.get(s_6715, Value{"relativeAnchors"})).truth()) || (ctx.get(s_6715, Value{"reverseAnchors"})).truth()) && (Value{((ctx.get(s_6715, Value{"acc"})).number() + (dt_6716).number())} < ([&] { const Value _operand1 = ctx.get(ctx.get(s_6715, Value{"def"}), Value{"fixed_dt"}); return !_operand1.truth() ? Value{(1.0 / 60.0)} : _operand1; }())))) {
        localizeSamples_10826_404(ctx, Row{s_6715}, anchorLocal_6552);
    }
    Value pose_6718 = call(ctx, { sample_6408->value, Row{s_6715} })[0];
    if ((Value{static_cast<double>(ctx.length(ctx.get(ctx.get(s_6715, Value{"def"}), Value{"chains"})))} == Value{0.0})) {
        put(ctx, { s_6715, Value{"previous"}, pose_6718 });
        call(ctx, { writePose_6477->value, Row{s_6715, pose_6718, ctx.get(s_6715, Value{"shown"})} });
        return Row{};
    }
    Value prev_6719 = ctx.get(s_6715, Value{"previous"});
    Value fixed_6720 = ([&] { const Value _operand2 = ctx.get(ctx.get(s_6715, Value{"def"}), Value{"fixed_dt"}); return !_operand2.truth() ? Value{(1.0 / 60.0)} : _operand2; }());
    Value reset_6721 = ([&] { const Value _operand3 = Value{!((prev_6719).truth())}; return !_operand3.truth() ? Value{(Value{(((fixed_6720).number() * 8.0) + 1e-7)} < dt_6716)} : _operand3; }());
    if (!((reset_6721).truth())) {
        {
            double _index4 = 1.0;
            const double _limit5 = static_cast<double>(ctx.length(ctx.get(s_6715, Value{"roots"})));
            for (; _index4 <= _limit5; ++_index4) {
                Value i_6722 = Value{_index4};
                Value j_6723 = ctx.get(ctx.get(s_6715, Value{"roots"}), i_6722);
                const auto _values7 = Row{ctx.get(prev_6719, j_6723), ctx.get(pose_6718, j_6723)};
                Value a_6724 = _values7[0];
                Value b_6725 = _values7[1];
                if ((Value{9.0} < Value{((square(((ctx.get(a_6724, Value{1.0})).number() - (ctx.get(b_6725, Value{1.0})).number())) + square(((ctx.get(a_6724, Value{2.0})).number() - (ctx.get(b_6725, Value{2.0})).number()))) + square(((ctx.get(a_6724, Value{3.0})).number() - (ctx.get(b_6725, Value{3.0})).number())))})) {
                    reset_6721 = Value{true};
                    break;
                }
            }
        }
    }
    if ((reset_6721).truth()) {
        {
            const Value _table8 = s_6715;
            const Value _key9 = Value{"ticks"};
            const Value _table10 = s_6715;
            const Value _key11 = Value{"didReset"};
            const auto _values12 = Row{Value{1.0}, Value{true}};
            ctx.set(_table10, _key11, _values12[1]);
            ctx.set(_table8, _key9, _values12[0]);
        }
        if (((ctx.get(s_6715, Value{"fullPoseGroups"})).truth() || (ctx.get(s_6715, Value{"stripPlan"})).truth())) {
            Value sampled_6726 = ctx.table();
            {
                const Value _table14 = ctx.get(s_6715, Value{"poseGroups"});
                for (int _index15 = 1;; ++_index15) {
                    const Value _entry13 = ctx.get(_table14, Value{_index15});
                    if (_entry13.isNil()) break;
                    Value __6727 = Value{_index15};
                    Value group_6728 = _entry13;
                    {
                        const Value _table17 = ctx.get(group_6728, Value{"bones"});
                        for (int _index18 = 1;; ++_index18) {
                            const Value _entry16 = ctx.get(_table17, Value{_index18});
                            if (_entry16.isNil()) break;
                            Value __6729 = Value{_index18};
                            Value b_6730 = _entry16;
                            put(ctx, { sampled_6726, ctx.get(b_6730, Value{1.0}), Value{true} });
                        }
                    }
                }
            }
            put(ctx, { s_6715, Value{"poseGroups"}, ([&] { const Value _operand19 = ctx.get(s_6715, Value{"fullPoseGroups"}); return !_operand19.truth() ? ctx.get(ctx.get(s_6715, Value{"stripPlan"}), Value{"fullGroups"}) : _operand19; }()) });
            {
                const Value _table20 = s_6715;
                const Value _key21 = Value{"fullPoseGroups"};
                const Value _table22 = s_6715;
                const Value _key23 = Value{"stripPlan"};
                const Value _table24 = s_6715;
                const Value _key25 = Value{"localNodes"};
                const auto _values26 = Row{Value{}, Value{}, Value{}};
                ctx.set(_table24, _key25, _values26[2]);
                ctx.set(_table22, _key23, _values26[1]);
                ctx.set(_table20, _key21, _values26[0]);
            }
            {
                const Value _table28 = ctx.get(s_6715, Value{"poseGroups"});
                for (int _index29 = 1;; ++_index29) {
                    const Value _entry27 = ctx.get(_table28, Value{_index29});
                    if (_entry27.isNil()) break;
                    Value __6731 = Value{_index29};
                    Value group_6732 = _entry27;
                    {
                        const Value _table31 = ctx.get(group_6732, Value{"bones"});
                        for (int _index32 = 1;; ++_index32) {
                            const Value _entry30 = ctx.get(_table31, Value{_index32});
                            if (_entry30.isNil()) break;
                            Value __6733 = Value{_index32};
                            Value b_6734 = _entry30;
                            Value id_6735 = ctx.get(b_6734, Value{1.0});
                            if (!((ctx.get(sampled_6726, id_6735)).truth())) {
                                Value parent_6736 = ctx.get(pose_6718, ctx.get(b_6734, Value{2.0}));
                                Value row_6737 = compose_10348_386(ctx, Row{([&] { const Value _operand33 = ctx.get(pose_6718, id_6735); return !_operand33.truth() ? ctx.table() : _operand33; }()), parent_6736, ctx.get(b_6734, Value{3.0}), ctx.get(b_6734, Value{4.0})})[0];
                                put(ctx, { row_6737, Value{"version"}, ctx.get(parent_6736, Value{"version"}) });
                                put(ctx, { pose_6718, id_6735, row_6737 });
                            }
                        }
                    }
                }
            }
        }
        put(ctx, { s_6715, Value{"sim"}, call(ctx, { ctx.get(Solver_6130->value, Value{"new"}), Row{ctx.table(Row{ctx.get(s_6715, Value{"def"})})} })[0] });
        put(ctx, { s_6715, Value{"acc"}, Value{0.0} });
        Value p_6738 = ctx.get(ctx.get(ctx.get(s_6715, Value{"sim"}), Value{"profiles"}), Value{1.0});
        put(ctx, { p_6738, Value{"frameBodies"}, ctx.get(s_6715, Value{"frameBodies"}) });
        Value over_6739 = call(ctx, { ctx.get(Solver_6130->value, Value{"step"}), join({ Row{ctx.get(s_6715, Value{"sim"}), pose_6718, Value{true}}, tickBucket_10817_403(ctx, Row{scope_6717, Value{0.0}}) }) })[0];
        put(ctx, { p_6738, Value{"frameBodies"}, Value{} });
        put(ctx, { s_6715, Value{"current"}, call(ctx, { anchorLocal_6552->value, Row{s_6715, pose_6718, over_6739, ctx.get(s_6715, Value{"current"})} })[0] });
        if (((ctx.get(ctx.get(s_6715, Value{"def"}), Value{"links"})).truth() || (ctx.get(ctx.get(s_6715, Value{"def"}), Value{"dynamic"})).truth())) {
            put(ctx, { s_6715, Value{"stripPlan"}, call(ctx, { ctx.get(Solver_6130->value, Value{"beginLocal"}), Row{p_6738, pose_6718, ctx.get(s_6715, Value{"current"})} })[0] });
            if ((ctx.get(s_6715, Value{"stripPlan"})).truth()) {
                put(ctx, { ctx.get(s_6715, Value{"stripPlan"}), Value{"fullGroups"}, ctx.get(s_6715, Value{"poseGroups"}) });
                put(ctx, { s_6715, Value{"poseGroups"}, ctx.get(ctx.get(s_6715, Value{"stripPlan"}), Value{"groups"}) });
            }
            else {
                put(ctx, { p_6738, Value{"swingPlan"}, call(ctx, { ctx.get(Solver_6130->value, Value{"bindSwing"}), Row{p_6738} })[0] });
                if (!((ctx.get(p_6738, Value{"swingPlan"})).truth())) {
                    put(ctx, { p_6738, Value{"parts"}, call(ctx, { ctx.get(Solver_6130->value, Value{"bindParts"}), Row{p_6738, pose_6718, ctx.get(s_6715, Value{"current"})} })[0] });
                }
            }
            if ((((ctx.get(p_6738, Value{"swingPlan"})).truth() || (ctx.get(p_6738, Value{"parts"})).truth()) && (call(ctx, { ctx.get(Solver_6130->value, Value{"directParents"}), Row{ctx.get(s_6715, Value{"def"})} })[0]).truth())) {
                Value parents_6740 = ctx.table();
                Value identity_6741 = ctx.table(Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}});
                {
                    const Value _table35 = ctx.get(ctx.get(s_6715, Value{"def"}), Value{"localBones"});
                    for (int _index36 = 1;; ++_index36) {
                        const Value _entry34 = ctx.get(_table35, Value{_index36});
                        if (_entry34.isNil()) break;
                        Value __6742 = Value{_index36};
                        Value b_6743 = _entry34;
                        if (((ctx.get(over_6739, ctx.get(b_6743, Value{1.0}))).truth() && !((ctx.get(over_6739, ctx.get(b_6743, Value{2.0}))).truth()))) {
                            const auto _values37 = Row{ctx.get(b_6743, Value{3.0}), ctx.get(b_6743, Value{4.0})};
                            Value r_6744 = _values37[0];
                            Value q_6745 = _values37[1];
                            Value root_6746 = ctx.table(Row{ctx.get(r_6744, Value{1.0}), ctx.get(r_6744, Value{2.0}), ctx.get(r_6744, Value{3.0}), ctx.get(q_6745, Value{1.0}), ctx.get(q_6745, Value{2.0}), ctx.get(q_6745, Value{3.0}), ctx.get(q_6745, Value{4.0})});
                            put(ctx, { parents_6740, ctx.get(b_6743, Value{1.0}), localPose_10199_377(ctx, Row{ctx.table(), root_6746, identity_6741})[0] });
                        }
                    }
                }
                {
                    const Value _table39 = ctx.get(ctx.get(s_6715, Value{"def"}), Value{"chains"});
                    for (int _index40 = 1;; ++_index40) {
                        const Value _entry38 = ctx.get(_table39, Value{_index40});
                        if (_entry38.isNil()) break;
                        Value __6747 = Value{_index40};
                        Value ch_6748 = _entry38;
                        if (!((ctx.get(ch_6748, Value{"root_swing"})).truth())) {
                            put(ctx, { parents_6740, ctx.get(ctx.get(ctx.get(ctx.get(ch_6748, Value{"j"}), Value{2.0}), Value{1.0}), Value{1.0}), identity_6741 });
                        }
                    }
                }
                put(ctx, { s_6715, Value{"directParents"}, parents_6740 });
            }
            else if (((ctx.get(p_6738, Value{"parts"})).truth() && (call(ctx, { ctx.get(Solver_6130->value, Value{"directParents"}), Row{ctx.get(s_6715, Value{"def"}), Value{true}} })[0]).truth())) {
                put(ctx, { s_6715, Value{"reverseAnchors"}, ctx.table() });
                {
                    double _index41 = static_cast<double>(ctx.length(ctx.get(s_6715, Value{"anchors"})));
                    const double _limit42 = 1.0;
                    const double _stride43 = (-1.0);
                    if (_stride43 == 0) throw std::runtime_error("zero loop stride");
                    for (; _stride43 > 0 ? _index41 <= _limit42 : _index41 >= _limit42; _index41 += _stride43) {
                        Value i_6749 = Value{_index41};
                        put(ctx, { ctx.get(s_6715, Value{"reverseAnchors"}), Value{(static_cast<double>(ctx.length(ctx.get(s_6715, Value{"reverseAnchors"}))) + 1.0)}, ctx.get(ctx.get(s_6715, Value{"anchors"}), i_6749) });
                    }
                }
            }
            else if (((ctx.get(p_6738, Value{"parts"})).truth() && !((ctx.get(s_6715, Value{"relativeParents"})).truth()))) {
                put(ctx, { s_6715, Value{"relativeParents"}, bindRelativeBranches_10839_405(ctx, Row{s_6715})[0] });
            }
            if ((ctx.get(p_6738, Value{"parts"})).truth()) {
                bindLocalSamples_10897_406(ctx, Row{s_6715, ctx.get(p_6738, Value{"parts"})});
            }
        }
        put(ctx, { s_6715, Value{"prior"}, Value{} });
        {
            const Value _table44 = s_6715;
            const Value _key45 = Value{"priorInput"};
            const Value _table46 = s_6715;
            const Value _key47 = Value{"currentInput"};
            const auto _values48 = Row{Value{}, Value{}};
            ctx.set(_table46, _key47, _values48[1]);
            ctx.set(_table44, _key45, _values48[0]);
        }
        if (((ctx.get(s_6715, Value{"directParents"})).truth() || (ctx.get(s_6715, Value{"reverseAnchors"})).truth())) {
            put(ctx, { s_6715, Value{"spare"}, ctx.table() });
            for (const auto& _entry49 : ctx.pairs(over_6739)) {
                Value id_6750 = _entry49.first;
                put(ctx, { ctx.get(s_6715, Value{"spare"}), id_6750, ctx.table() });
            }
        }
    }
    else {
        Value carry_6751 = ctx.get(s_6715, Value{"acc"});
        Value steps_6752 = Value{};
        Value firstFraction_6753 = Value{};
        if ((ctx.global("IASPalClockKernels")).truth()) {
            {
                const Value _table50 = s_6715;
                const Value _key51 = Value{"acc"};
                const auto _values52 = call(ctx, { ctx.get(ctx.global("IASPalClockKernels"), Value{"ordinary"}), Row{carry_6751, dt_6716, fixed_6720} });
                firstFraction_6753 = _values52[2];
                ctx.set(_table50, _key51, _values52[1]);
                steps_6752 = _values52[0];
            }
        }
        else {
            steps_6752 = Value{std::floor(((((carry_6751).number() + (dt_6716).number()) / (fixed_6720).number()) + 1e-7))};
            put(ctx, { s_6715, Value{"acc"}, Value{std::max(0.0, (((carry_6751).number() + (dt_6716).number()) - ((steps_6752).number() * (fixed_6720).number())))} });
        }
        put(ctx, { s_6715, Value{"ticks"}, steps_6752 });
        {
            double _index53 = 1.0;
            const double _limit54 = (steps_6752).number();
            for (; _index53 <= _limit54; ++_index53) {
                Value j_6754 = Value{_index53};
                Value fraction_6755 = ([&] { const Value _operand56 = ([&] { const Value _operand57 = Value{(j_6754 == Value{1.0})}; return _operand57.truth() ? firstFraction_6753 : _operand57; }()); return !_operand56.truth() ? Value{std::min(1.0, ((((fixed_6720).number() * (j_6754).number()) - (carry_6751).number()) / (dt_6716).number()))} : _operand56; }());
                Value input_6756 = pose_6718;
                if ((fraction_6755 != Value{1.0})) {
                    if (!((ctx.get(s_6715, Value{"subA"})).truth())) {
                        reserveSubsteps_10396_389(ctx, Row{s_6715, pose_6718});
                    }
                    Value scratch_6757 = ([&] { const Value _operand58 = ([&] { const Value _operand59 = Value{(ctx.get(s_6715, Value{"lastFixed"}) == ctx.get(s_6715, Value{"subA"}))}; return _operand59.truth() ? ctx.get(s_6715, Value{"subB"}) : _operand59; }()); return !_operand58.truth() ? ctx.get(s_6715, Value{"subA"}) : _operand58; }());
                    input_6756 = call(ctx, { interpolateInput_6463->value, Row{ctx.get(s_6715, Value{"poseGroups"}), prev_6719, pose_6718, fraction_6755, scratch_6757} })[0];
                }
                if ((ctx.get(s_6715, Value{"stripPlan"})).truth()) {
                    Value output_6758 = Value{};
                    if ((Value{((steps_6752).number() - 1.0)} <= j_6754)) {
                        output_6758 = ([&] { const Value _operand60 = ctx.get(s_6715, Value{"prior"}); return !_operand60.truth() ? ctx.get(ctx.get(s_6715, Value{"stripPlan"}), Value{"spare"}) : _operand60; }());
                    }
                    call(ctx, { ctx.get(Solver_6130->value, Value{"localStep"}), Row{ctx.get(ctx.get(ctx.get(s_6715, Value{"sim"}), Value{"profiles"}), Value{1.0}), ctx.get(s_6715, Value{"stripPlan"}), input_6756, output_6758} });
                    if ((output_6758).truth()) {
                        {
                            const Value _table61 = s_6715;
                            const Value _key62 = Value{"prior"};
                            const Value _table63 = s_6715;
                            const Value _key64 = Value{"current"};
                            const auto _values65 = Row{ctx.get(s_6715, Value{"current"}), output_6758};
                            ctx.set(_table63, _key64, _values65[1]);
                            ctx.set(_table61, _key62, _values65[0]);
                        }
                    }
                }
                else {
                    if ((ctx.get(s_6715, Value{"frameBodies"})).truth()) {
                        put(ctx, { ctx.get(ctx.get(ctx.get(s_6715, Value{"sim"}), Value{"profiles"}), Value{1.0}), Value{"frameBodies"}, ([&] { const Value _operand66 = Value{(input_6756 == pose_6718)}; return _operand66.truth() ? ctx.get(s_6715, Value{"frameBodies"}) : _operand66; }()) });
                    }
                    Value over_6759 = call(ctx, { ctx.get(Solver_6130->value, Value{"step"}), Row{ctx.get(s_6715, Value{"sim"}), input_6756, Value{false}, tickBucket_10817_403(ctx, Row{scope_6717, j_6754})[0], Value{(j_6754 < steps_6752)}, Value{(j_6754 < Value{((steps_6752).number() - 1.0)})}} })[0];
                    if ((Value{((steps_6752).number() - 1.0)} <= j_6754)) {
                        if (((ctx.get(s_6715, Value{"directParents"})).truth() || (ctx.get(s_6715, Value{"reverseAnchors"})).truth())) {
                            put(ctx, { ctx.get(s_6715, Value{"sim"}), Value{"overrides"}, ([&] { const Value _operand67 = ctx.get(s_6715, Value{"prior"}); return !_operand67.truth() ? ctx.get(s_6715, Value{"spare"}) : _operand67; }()) });
                            {
                                const Value _table68 = s_6715;
                                const Value _key69 = Value{"prior"};
                                const Value _table70 = s_6715;
                                const Value _key71 = Value{"current"};
                                const auto _values72 = Row{ctx.get(s_6715, Value{"current"}), over_6759};
                                ctx.set(_table70, _key71, _values72[1]);
                                ctx.set(_table68, _key69, _values72[0]);
                            }
                            {
                                const Value _table73 = s_6715;
                                const Value _key74 = Value{"priorInput"};
                                const Value _table75 = s_6715;
                                const Value _key76 = Value{"currentInput"};
                                const auto _values77 = Row{ctx.get(s_6715, Value{"currentInput"}), input_6756};
                                ctx.set(_table75, _key76, _values77[1]);
                                ctx.set(_table73, _key74, _values77[0]);
                            }
                            if ((fraction_6755 != Value{1.0})) {
                                call(ctx, { anchorLocal_6552->value, Row{s_6715, input_6756, over_6759, over_6759} });
                                put(ctx, { s_6715, Value{"currentInput"}, Value{} });
                            }
                        }
                        else if (((ctx.get(s_6715, Value{"relativeAnchors"})).truth() && (fraction_6755 == Value{1.0}))) {
                            Value out_6760 = call(ctx, { anchorLocal_6552->value, Row{s_6715, input_6756, over_6759, ctx.get(s_6715, Value{"prior"}), ctx.get(s_6715, Value{"worldAnchors"})} })[0];
                            {
                                const Value _table79 = ctx.get(s_6715, Value{"relativeIDs"});
                                for (int _index80 = 1;; ++_index80) {
                                    const Value _entry78 = ctx.get(_table79, Value{_index80});
                                    if (_entry78.isNil()) break;
                                    Value __6761 = Value{_index80};
                                    Value id_6762 = _entry78;
                                    {
                                        const Value _table81 = out_6760;
                                        const Value _key82 = id_6762;
                                        const Value _table83 = over_6759;
                                        const Value _key84 = id_6762;
                                        const auto _values85 = Row{ctx.get(over_6759, id_6762), ([&] { const Value _operand86 = ctx.get(out_6760, id_6762); return !_operand86.truth() ? ctx.table() : _operand86; }())};
                                        ctx.set(_table83, _key84, _values85[1]);
                                        ctx.set(_table81, _key82, _values85[0]);
                                    }
                                }
                            }
                            {
                                const Value _table87 = s_6715;
                                const Value _key88 = Value{"prior"};
                                const Value _table89 = s_6715;
                                const Value _key90 = Value{"current"};
                                const auto _values91 = Row{ctx.get(s_6715, Value{"current"}), out_6760};
                                ctx.set(_table89, _key90, _values91[1]);
                                ctx.set(_table87, _key88, _values91[0]);
                            }
                            {
                                const Value _table92 = s_6715;
                                const Value _key93 = Value{"priorInput"};
                                const Value _table94 = s_6715;
                                const Value _key95 = Value{"currentInput"};
                                const auto _values96 = Row{ctx.get(s_6715, Value{"currentInput"}), input_6756};
                                ctx.set(_table94, _key95, _values96[1]);
                                ctx.set(_table92, _key93, _values96[0]);
                            }
                        }
                        else {
                            {
                                const Value _table97 = s_6715;
                                const Value _key98 = Value{"prior"};
                                const Value _table99 = s_6715;
                                const Value _key100 = Value{"current"};
                                const auto _values101 = join({ Row{ctx.get(s_6715, Value{"current"})}, call(ctx, { anchorLocal_6552->value, Row{s_6715, input_6756, over_6759, ctx.get(s_6715, Value{"prior"})} }) });
                                ctx.set(_table99, _key100, _values101[1]);
                                ctx.set(_table97, _key98, _values101[0]);
                            }
                            if ((ctx.get(s_6715, Value{"relativeAnchors"})).truth()) {
                                {
                                    const Value _table102 = s_6715;
                                    const Value _key103 = Value{"priorInput"};
                                    const Value _table104 = s_6715;
                                    const Value _key105 = Value{"currentInput"};
                                    const auto _values106 = Row{ctx.get(s_6715, Value{"currentInput"}), Value{}};
                                    ctx.set(_table104, _key105, _values106[1]);
                                    ctx.set(_table102, _key103, _values106[0]);
                                }
                            }
                        }
                    }
                }
                put(ctx, { s_6715, Value{"lastFixed"}, input_6756 });
            }
        }
    }
    put(ctx, { s_6715, Value{"previous"}, pose_6718 });
    Value phase_6763 = Value{((ctx.get(s_6715, Value{"acc"})).number() / (fixed_6720).number())};
    if ((ctx.get(s_6715, Value{"reverseAnchors"})).truth()) {
        if (((phase_6763 == Value{0.0}) && (ctx.get(s_6715, Value{"prior"})).truth())) {
            if ((ctx.get(s_6715, Value{"priorInput"})).truth()) {
                call(ctx, { writePose_6477->value, Row{s_6715, ctx.get(s_6715, Value{"priorInput"}), ctx.get(s_6715, Value{"prior"})} });
            }
            else {
                call(ctx, { writePose_6477->value, join({ Row{s_6715, pose_6718}, call(ctx, { anchorWorld_6582->value, Row{s_6715, pose_6718, Value{}, ctx.get(s_6715, Value{"prior"}), Value{0.0}} }) }) });
            }
            return Row{};
        }
        localizeSamples_10826_404(ctx, Row{s_6715}, anchorLocal_6552);
    }
    else if ((ctx.get(s_6715, Value{"directParents"})).truth()) {
        if (((phase_6763 == Value{0.0}) && (ctx.get(s_6715, Value{"prior"})).truth())) {
            if ((ctx.get(s_6715, Value{"priorInput"})).truth()) {
                call(ctx, { writePose_6477->value, Row{s_6715, ctx.get(s_6715, Value{"priorInput"}), ctx.get(s_6715, Value{"prior"}), ctx.get(s_6715, Value{"localNodes"})} });
            }
            else {
                call(ctx, { writePose_6477->value, Row{s_6715, pose_6718, ctx.get(s_6715, Value{"prior"}), ctx.get(s_6715, Value{"directParents"})} });
            }
            return Row{};
        }
        localizeSamples_10826_404(ctx, Row{s_6715}, anchorLocal_6552);
    }
    if (((ctx.get(s_6715, Value{"stripPlan"})).truth() || (ctx.get(s_6715, Value{"directParents"})).truth())) {
        Value out_6764 = ctx.get(s_6715, Value{"current"});
        if ((ctx.get(s_6715, Value{"prior"})).truth()) {
            if ((phase_6763 == Value{0.0})) {
                out_6764 = ctx.get(s_6715, Value{"prior"});
            }
            else {
                out_6764 = ctx.get(s_6715, Value{"shown"});
                {
                    const Value _table108 = ctx.get(ctx.get(s_6715, Value{"def"}), Value{"localBones"});
                    for (int _index109 = 1;; ++_index109) {
                        const Value _entry107 = ctx.get(_table108, Value{_index109});
                        if (_entry107.isNil()) break;
                        Value __6765 = Value{_index109};
                        Value bone_6766 = _entry107;
                        Value id_6767 = ctx.get(bone_6766, Value{1.0});
                        if ((ctx.get(ctx.get(s_6715, Value{"current"}), id_6767)).truth()) {
                            put(ctx, { out_6764, id_6767, call(ctx, { blendPose_6449->value, Row{([&] { const Value _operand110 = ctx.get(out_6764, id_6767); return !_operand110.truth() ? ctx.table() : _operand110; }()), ctx.get(ctx.get(s_6715, Value{"prior"}), id_6767), ctx.get(ctx.get(s_6715, Value{"current"}), id_6767), phase_6763} })[0] });
                        }
                    }
                }
            }
        }
        call(ctx, { writePose_6477->value, Row{s_6715, ([&] { const Value _operand111 = ([&] { const Value _operand112 = ctx.get(s_6715, Value{"stripPlan"}); return _operand112.truth() ? ctx.get(ctx.get(s_6715, Value{"stripPlan"}), Value{"rest"}) : _operand112; }()); return !_operand111.truth() ? pose_6718 : _operand111; }()), out_6764, ctx.get(s_6715, Value{"directParents"})} });
    }
    else {
        Value parents_6768 = ctx.get(s_6715, Value{"relativeParents"});
        if ((ctx.get(s_6715, Value{"relativeAnchors"})).truth()) {
            if ((phase_6763 != Value{0.0})) {
                localizeSamples_10826_404(ctx, Row{s_6715}, anchorLocal_6552);
            }
            else if ((ctx.get(s_6715, Value{"priorInput"})).truth()) {
                parents_6768 = ctx.get(s_6715, Value{"rawParents"});
                for (const auto& _entry113 : ctx.pairs(ctx.get(s_6715, Value{"rootInputs"}))) {
                    Value id_6769 = _entry113.first;
                    Value parent_6770 = _entry113.second;
                    put(ctx, { parents_6768, id_6769, ctx.get(ctx.get(s_6715, Value{"priorInput"}), parent_6770) });
                }
            }
        }
        call(ctx, { writePose_6477->value, Row{s_6715, pose_6718, call(ctx, { anchorWorld_6582->value, Row{s_6715, pose_6718, ctx.get(s_6715, Value{"prior"}), ctx.get(s_6715, Value{"current"}), phase_6763} })[0], parents_6768} });
    }
    return {};
}

// IAS reference, line 11125
Row v2Route_11125_408(Context& ctx, const Row& args, Cell* U_3) {
    auto* u_6772 = ctx.cell(args[0]);
    auto* def_6773 = ctx.cell(args[1]);
    auto* getParent_6774 = ctx.cell(ctx.get(U_3->value, Value{"scene_graph_parent"}));
    if ((!((getParent_6774->value).truth()) || (!((ctx.get(def_6773->value, Value{"contactSolver"})).truth()) && ((ctx.get(def_6773->value, Value{"dynamic"})).truth() || (ctx.get(def_6773->value, Value{"links"})).truth())))) {
        return Row{Value{"garment"}};
    }
    const auto _values1 = Row{ctx.table(), ctx.table(), ctx.table(), ctx.table(), ctx.table()};
    auto* localRows_6775 = ctx.cell(_values1[0]);
    Value targets_6776 = _values1[1];
    Value drivers_6777 = _values1[2];
    Value solved_6778 = _values1[3];
    Value physics_6779 = _values1[4];
    const auto _values2 = Row{ctx.table(), ctx.table(), ctx.table()};
    Value staticCols_6780 = _values2[0];
    Value localMounts_6781 = _values2[1];
    Value sweepReaders_6782 = _values2[2];
    {
        const Value _table4 = ctx.get(def_6773->value, Value{"localBones"});
        for (int _index5 = 1;; ++_index5) {
            const Value _entry3 = ctx.get(_table4, Value{_index5});
            if (_entry3.isNil()) break;
            Value __6783 = Value{_index5};
            Value b_6784 = _entry3;
            put(ctx, { localRows_6775->value, ctx.get(b_6784, Value{1.0}), b_6784 });
        }
    }
    {
        const Value _table7 = ctx.get(def_6773->value, Value{"cols"});
        for (int _index8 = 1;; ++_index8) {
            const Value _entry6 = ctx.get(_table7, Value{_index8});
            if (_entry6.isNil()) break;
            Value __6785 = Value{_index8};
            Value shape_6786 = _entry6;
            {
                const Value _table9 = localMounts_6781;
                const Value _key10 = ctx.get(shape_6786, Value{1.0});
                const Value _table11 = localMounts_6781;
                const Value _key12 = ctx.get(shape_6786, Value{2.0});
                const auto _values13 = Row{ctx.get(localRows_6775->value, ctx.get(shape_6786, Value{1.0})), ctx.get(localRows_6775->value, ctx.get(shape_6786, Value{2.0}))};
                ctx.set(_table11, _key12, _values13[1]);
                ctx.set(_table9, _key10, _values13[0]);
            }
        }
    }
    Value nonlinear_6787 = Value{};
    {
        const Value _table15 = ctx.get(def_6773->value, Value{"rules"});
        for (int _index16 = 1;; ++_index16) {
            const Value _entry14 = ctx.get(_table15, Value{_index16});
            if (_entry14.isNil()) break;
            Value i_6788 = Value{_index16};
            Value r_6789 = _entry14;
            Value target_6790 = ctx.get(r_6789, Value{"target"});
            Value b_6791 = ctx.get(localRows_6775->value, target_6790);
            if ((((((ctx.get(r_6789, Value{"physical"})).truth() || !((b_6791).truth())) || (ctx.get(b_6791, Value{5.0}) != i_6788)) || (ctx.get(b_6791, Value{7.0})).truth()) || (ctx.get(targets_6776, target_6790)).truth())) {
                return Row{Value{"garment"}};
            }
            put(ctx, { targets_6776, target_6790, Value{true} });
            {
                const Value _table18 = ctx.get(r_6789, Value{"axes"});
                for (int _index19 = 1;; ++_index19) {
                    const Value _entry17 = ctx.get(_table18, Value{_index19});
                    if (_entry17.isNil()) break;
                    Value __6792 = Value{_index19};
                    Value axis_6793 = _entry17;
                    if ((([&] { const Value _operand20 = ctx.get(axis_6793, Value{5.0}); return !_operand20.truth() ? Value{0.0} : _operand20; }()) != Value{0.0})) {
                        nonlinear_6787 = Value{true};
                    }
                }
            }
            {
                const Value _table22 = ctx.get(r_6789, Value{"inputs"});
                for (int _index23 = 1;; ++_index23) {
                    const Value _entry21 = ctx.get(_table22, Value{_index23});
                    if (_entry21.isNil()) break;
                    Value __6794 = Value{_index23};
                    Value pair_6795 = _entry21;
                    {
                        double _index24 = 1.0;
                        const double _limit25 = 2.0;
                        for (; _index24 <= _limit25; ++_index24) {
                            Value j_6796 = Value{_index24};
                            Value n_6797 = ctx.get(pair_6795, j_6796);
                            if ((ctx.get(localRows_6775->value, n_6797)).truth()) {
                                return Row{Value{"garment"}};
                            }
                            put(ctx, { drivers_6777, n_6797, Value{true} });
                        }
                    }
                }
            }
        }
    }
    {
        const Value _table28 = ctx.get(def_6773->value, Value{"localBones"});
        for (int _index29 = 1;; ++_index29) {
            const Value _entry27 = ctx.get(_table28, Value{_index29});
            if (_entry27.isNil()) break;
            Value __6798 = Value{_index29};
            Value b_6799 = _entry27;
            if (((ctx.get(b_6799, Value{5.0})).truth() && !((ctx.get(targets_6776, ctx.get(b_6799, Value{1.0}))).truth()))) {
                return Row{Value{"garment"}};
            }
        }
    }
    {
        const Value _table31 = ctx.get(def_6773->value, Value{"chains"});
        for (int _index32 = 1;; ++_index32) {
            const Value _entry30 = ctx.get(_table31, Value{_index32});
            if (_entry30.isNil()) break;
            Value i_6800 = Value{_index32};
            Value ch_6801 = _entry30;
            if ((ctx.get(ctx.get(def_6773->value, Value{"poseChainOrder"}), i_6800) != i_6800)) {
                return Row{Value{"garment"}};
            }
            if ((ctx.get(ch_6801, Value{"attach"})).truth()) {
                put(ctx, { physics_6779, ctx.get(ch_6801, Value{"attach"}), Value{true} });
            }
            {
                const Value _table34 = ctx.get(ch_6801, Value{"j"});
                for (int _index35 = 1;; ++_index35) {
                    const Value _entry33 = ctx.get(_table34, Value{_index35});
                    if (_entry33.isNil()) break;
                    Value j_6802 = Value{_index35};
                    Value joint_6803 = _entry33;
                    Value n_6804 = ctx.get(ctx.get(joint_6803, Value{1.0}), Value{1.0});
                    put(ctx, { physics_6779, n_6804, Value{true} });
                    if (((Value{1.0} < j_6802) || (ctx.get(ch_6801, Value{"root_swing"})).truth())) {
                        put(ctx, { solved_6778, n_6804, Value{true} });
                    }
                    if ((Value{1.0} < j_6802)) {
                        {
                            const Value _table37 = ctx.get(joint_6803, Value{7.0});
                            for (int _index38 = 1;; ++_index38) {
                                const Value _entry36 = ctx.get(_table37, Value{_index38});
                                if (_entry36.isNil()) break;
                                Value __6805 = Value{_index38};
                                Value c_6806 = _entry36;
                                put(ctx, { staticCols_6780, c_6806, Value{true} });
                            }
                        }
                    }
                }
            }
        }
    }
    {
        const Value _table40 = ([&] { const Value _operand42 = ctx.get(def_6773->value, Value{"dynamic"}); return !_operand42.truth() ? ctx.table() : _operand42; }());
        for (int _index41 = 1;; ++_index41) {
            const Value _entry39 = ctx.get(_table40, Value{_index41});
            if (_entry39.isNil()) break;
            Value __6807 = Value{_index41};
            Value bar_6808 = _entry39;
            {
                const Value _table44 = ([&] { const Value _operand46 = ctx.get(bar_6808, Value{3.0}); return !_operand46.truth() ? ctx.table() : _operand46; }());
                for (int _index45 = 1;; ++_index45) {
                    const Value _entry43 = ctx.get(_table44, Value{_index45});
                    if (_entry43.isNil()) break;
                    Value __6809 = Value{_index45};
                    Value c_6810 = _entry43;
                    put(ctx, { staticCols_6780, c_6810, Value{true} });
                }
            }
            if ((ctx.get(bar_6808, Value{4.0})).truth()) {
                Value n_6811 = ctx.get(ctx.get(bar_6808, Value{4.0}), Value{1.0});
                put(ctx, { physics_6779, n_6811, Value{true} });
                if ((ctx.get(localMounts_6781, n_6811)).truth()) {
                    put(ctx, { sweepReaders_6782, n_6811, Value{true} });
                }
            }
        }
    }
    if (((ctx.get(def_6773->value, Value{"dynamic"})).truth() && !((ctx.get(def_6773->value, Value{"links"})).truth()))) {
        {
            const Value _table48 = ([&] { const Value _operand50 = ctx.get(def_6773->value, Value{"tailRecovery"}); return !_operand50.truth() ? ctx.table() : _operand50; }());
            for (int _index49 = 1;; ++_index49) {
                const Value _entry47 = ctx.get(_table48, Value{_index49});
                if (_entry47.isNil()) break;
                Value __6812 = Value{_index49};
                Value i_6813 = _entry47;
                Value n_6814 = ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(def_6773->value, Value{"chains"}), i_6813), Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0});
                if ((ctx.get(localMounts_6781, n_6814)).truth()) {
                    put(ctx, { sweepReaders_6782, n_6814, Value{true} });
                }
            }
        }
    }
    for (const auto& _entry51 : ctx.pairs(staticCols_6780)) {
        Value c_6815 = _entry51.first;
        Value shape_6816 = ctx.get(ctx.get(def_6773->value, Value{"cols"}), c_6815);
        {
            const Value _table52 = physics_6779;
            const Value _key53 = ctx.get(shape_6816, Value{1.0});
            const Value _table54 = physics_6779;
            const Value _key55 = ctx.get(shape_6816, Value{2.0});
            const auto _values56 = Row{Value{true}, Value{true}};
            ctx.set(_table54, _key55, _values56[1]);
            ctx.set(_table52, _key53, _values56[0]);
        }
        {
            const Value _table57 = sweepReaders_6782;
            const Value _key58 = ctx.get(shape_6816, Value{1.0});
            const Value _table59 = sweepReaders_6782;
            const Value _key60 = ctx.get(shape_6816, Value{2.0});
            const auto _values61 = Row{Value{true}, Value{true}};
            ctx.set(_table59, _key60, _values61[1]);
            ctx.set(_table57, _key58, _values61[0]);
        }
    }
    auto* parents_6817 = ctx.cell(ctx.table());
    for (const auto& _entry62 : ctx.pairs(drivers_6777)) {
        Value n_6826 = _entry62.first;
        if (!((clear_11188_409(ctx, Row{n_6826, solved_6778, targets_6776}, parents_6817, getParent_6774, u_6772, def_6773, localRows_6775)[0]).truth())) {
            return Row{Value{"garment"}};
        }
    }
    for (const auto& _entry63 : ctx.pairs(targets_6776)) {
        Value n_6827 = _entry63.first;
        if (!((clear_11188_409(ctx, Row{n_6827, solved_6778}, parents_6817, getParent_6774, u_6772, def_6773, localRows_6775)[0]).truth())) {
            return Row{Value{"garment"}};
        }
    }
    for (const auto& _entry64 : ctx.pairs(physics_6779)) {
        Value n_6828 = _entry64.first;
        if (!((clear_11188_409(ctx, Row{n_6828, targets_6776}, parents_6817, getParent_6774, u_6772, def_6773, localRows_6775)[0]).truth())) {
            return Row{Value{"garment"}};
        }
    }
    for (const auto& _entry65 : ctx.pairs(sweepReaders_6782)) {
        Value n_6829 = _entry65.first;
        if (!((clear_11188_409(ctx, Row{n_6829, solved_6778}, parents_6817, getParent_6774, u_6772, def_6773, localRows_6775)[0]).truth())) {
            return Row{Value{"garment"}};
        }
    }
    return Row{([&] { const Value _operand66 = ([&] { const Value _operand67 = nonlinear_6787; return _operand67.truth() ? Value{"curve"} : _operand67; }()); return !_operand66.truth() ? Value{} : _operand66; }())};
}

// IAS reference, line 11188
Row clear_11188_409(Context& ctx, const Row& args, Cell* parents_6817, Cell* getParent_6774, Cell* u_6772, Cell* def_6773, Cell* localRows_6775) {
    Value n_6819 = args[0];
    Value forbidden_6820 = args[1];
    Value other_6821 = args[2];
    Value seen_6822 = ctx.table();
    while ((n_6819 != Value{0.0})) {
        if ((((ctx.get(forbidden_6820, n_6819)).truth() || ((other_6821).truth() && (ctx.get(other_6821, n_6819)).truth())) || (ctx.get(seen_6822, n_6819)).truth())) {
            return Row{Value{false}};
        }
        put(ctx, { seen_6822, n_6819, Value{true} });
        Value parent_6823 = ctx.get(parents_6817->value, n_6819);
        if ((parent_6823 == Value{})) {
            const auto _values1 = call(ctx, { ctx.global("pcall"), Row{getParent_6774->value, u_6772->value, n_6819} });
            Value ok_6824 = _values1[0];
            Value v_6825 = _values1[1];
            if (((((!((ok_6824).truth()) || (call(ctx, { ctx.global("type"), Row{v_6825} })[0] != Value{"number"})) || (v_6825 < Value{(-1.0)})) || (ctx.get(def_6773->value, Value{"count"}) < v_6825)) || (v_6825 != Value{std::floor((v_6825).number())}))) {
                return Row{Value{false}};
            }
            parent_6823 = ([&] { const Value _operand2 = ([&] { const Value _operand3 = Value{(v_6825 == Value{(-1.0)})}; return _operand3.truth() ? Value{0.0} : _operand3; }()); return !_operand2.truth() ? v_6825 : _operand2; }());
            if (((ctx.get(localRows_6775->value, n_6819)).truth() && (ctx.get(ctx.get(localRows_6775->value, n_6819), Value{2.0}) != parent_6823))) {
                return Row{Value{false}};
            }
            put(ctx, { parents_6817->value, n_6819, parent_6823 });
        }
        n_6819 = parent_6823;
    }
    return Row{Value{true}};
}

// IAS reference, line 11215
Row bindOrdinary_11215_410(Context& ctx, const Row& args, Cell* Solver_6130, Cell* step_6714, Cell* stepViews_6649, Cell* unpack_1, Cell* garmentCurve_6292, Cell* curve_6285) {
    Value w_6831 = args[0];
    Value u_6832 = args[1];
    Value id_6833 = args[2];
    Value def_6834 = args[3];
    Value route_6835 = args[4];
    Value defer_6836 = args[5];
    Value parts_6837 = call(ctx, { ctx.get(Solver_6130->value, Value{"ordinaryViews"}), Row{def_6834} })[0];
    if (!((parts_6837).truth())) {
        Value state_6838 = newPoseState_10755_401(ctx, Row{w_6831, u_6832, id_6833, def_6834, step_6714->value, route_6835}, unpack_1, garmentCurve_6292, curve_6285)[0];
        put(ctx, { state_6838, Value{"deferUpdate"}, defer_6836 });
        return Row{state_6838};
    }
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value states_6839 = _values1[0];
    Value bodies_6840 = _values1[1];
    {
        const Value _table3 = parts_6837;
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value i_6841 = Value{_index4};
            Value part_6842 = _entry2;
            Value child_6843 = newPoseState_10755_401(ctx, Row{w_6831, u_6832, id_6833, part_6842, step_6714->value, route_6835}, unpack_1, garmentCurve_6292, curve_6285)[0];
            put(ctx, { child_6843, Value{"frameBodies"}, bodies_6840 });
            put(ctx, { child_6843, Value{"deferUpdate"}, ([&] { const Value _operand5 = defer_6836; return !_operand5.truth() ? Value{(i_6841 < Value{static_cast<double>(ctx.length(parts_6837))})} : _operand5; }()) });
            put(ctx, { states_6839, i_6841, child_6843 });
        }
    }
    return Row{([&] { auto _table6 = ctx.table(); put(ctx, { _table6, Value{"w"}, w_6831 }); put(ctx, { _table6, Value{"u"}, u_6832 }); put(ctx, { _table6, Value{"id"}, id_6833 }); put(ctx, { _table6, Value{"def"}, def_6834 }); put(ctx, { _table6, Value{"step"}, stepViews_6649->value }); put(ctx, { _table6, Value{"views"}, states_6839 }); put(ctx, { _table6, Value{"viewInputs"}, ctx.table() }); put(ctx, { _table6, Value{"frameBodies"}, bodies_6840 }); return _table6; }())};
}

// IAS reference, line 11232
Row stepSplit_11232_411(Context& ctx, const Row& args) {
    Value s_6845 = args[0];
    Value dt_6846 = args[1];
    Value scope_6847 = args[2];
    Value a_6848 = ctx.get(s_6845, Value{"ordinary"});
    call(ctx, { ctx.get(a_6848, Value{"step"}), Row{a_6848, dt_6846, scope_6847} });
    put(ctx, { ctx.get(s_6845, Value{"contact"}), Value{"sampledInputs"}, ([&] { const Value _operand1 = ctx.get(a_6848, Value{"viewInputs"}); return !_operand1.truth() ? ctx.get(a_6848, Value{"previous"}) : _operand1; }()) });
    put(ctx, { ctx.get(s_6845, Value{"contact"}), Value{"sampledCols"}, ([&] { const Value _operand2 = ctx.get(a_6848, Value{"frameBodies"}); return !_operand2.truth() ? ([&] { const Value _operand3 = ([&] { const Value _operand4 = Value{!((ctx.get(a_6848, Value{"stripPlan"})).truth())}; return _operand4.truth() ? Value{(ctx.get(a_6848, Value{"lastFixed"}) == ctx.get(a_6848, Value{"previous"}))} : _operand4; }()); return _operand3.truth() ? ctx.get(ctx.get(ctx.get(ctx.get(a_6848, Value{"sim"}), Value{"profiles"}), Value{1.0}), Value{"cols"}) : _operand3; }()) : _operand2; }()) });
    call(ctx, { ctx.get(ctx.get(s_6845, Value{"contact"}), Value{"step"}), Row{ctx.get(s_6845, Value{"contact"}), dt_6846, scope_6847} });
    return {};
}

// IAS reference, line 11243
Row bind_11243_412(Context& ctx, const Row& args, Cell* v2Route_6771, Cell* bindContacts_6849, Cell* Solver_6130, Cell* stepSplit_6844, Cell* U_3, Cell* atan2_2, Cell* unpack_1, Cell* vector3_16, Cell* step_6714, Cell* stepViews_6649, Cell* garmentCurve_6292, Cell* curve_6285) {
    Value w_6851 = args[0];
    Value u_6852 = args[1];
    Value id_6853 = args[2];
    Value def_6854 = args[3];
    Value route_6855 = Value{};
    Value selectRoute_6856 = Value{};
    if (((ctx.get(def_6854, Value{"poseVersion"}) == Value{2.0}) && ((ctx.get(def_6854, Value{"links"})).truth() || (ctx.get(def_6854, Value{"dynamic"})).truth()))) {
        {
            const auto _values1 = Row{Value{"garment"}, v2Route_6771->value};
            selectRoute_6856 = _values1[1];
            route_6855 = _values1[0];
        }
    }
    else if ((ctx.get(def_6854, Value{"poseVersion"}) == Value{2.0})) {
        route_6855 = v2Route_11125_408(ctx, Row{u_6852, def_6854}, U_3)[0];
    }
    if (((ctx.get(def_6854, Value{"contactSolver"})).truth() || (route_6855 == Value{"garment"}))) {
        bindContacts_6849->value = ([&] { const Value _operand2 = bindContacts_6849->value; return !_operand2.truth() ? contacts_11_7(ctx, Row{}, atan2_2, U_3, unpack_1, vector3_16)[0] : _operand2; }());
        if ((route_6855 != Value{"garment"})) {
            const auto _values3 = call(ctx, { ctx.get(Solver_6130->value, Value{"splitContacts"}), Row{def_6854} });
            Value ordinary_6857 = _values3[0];
            Value swept_6858 = _values3[1];
            if ((ordinary_6857).truth()) {
                Value state_6859 = bindOrdinary_11215_410(ctx, Row{w_6851, u_6852, id_6853, ordinary_6857, route_6855, Value{true}}, Solver_6130, step_6714, stepViews_6649, unpack_1, garmentCurve_6292, curve_6285)[0];
                return Row{([&] { auto _table4 = ctx.table(); put(ctx, { _table4, Value{"w"}, w_6851 }); put(ctx, { _table4, Value{"u"}, u_6852 }); put(ctx, { _table4, Value{"id"}, id_6853 }); put(ctx, { _table4, Value{"def"}, def_6854 }); put(ctx, { _table4, Value{"step"}, stepSplit_6844->value }); put(ctx, { _table4, Value{"ordinary"}, state_6859 }); put(ctx, { _table4, Value{"contact"}, call(ctx, { bindContacts_6849->value, Row{w_6851, u_6852, id_6853, swept_6858, route_6855, Solver_6130->value} })[0] }); return _table4; }())};
            }
        }
        return call(ctx, { bindContacts_6849->value, Row{w_6851, u_6852, id_6853, def_6854, route_6855, Solver_6130->value, selectRoute_6856} });
    }
    else {
        return bindOrdinary_11215_410(ctx, Row{w_6851, u_6852, id_6853, def_6854, route_6855}, Solver_6130, step_6714, stepViews_6649, unpack_1, garmentCurve_6292, curve_6285);
    }
    return {};
}

// IAS reference, line 11269
Row collect_11269_413(Context& ctx, const Row& args) {
    Value s_6861 = args[0];
    Value leaves_6862 = args[1];
    if ((ctx.get(s_6861, Value{"views"})).truth()) {
        {
            const Value _table2 = ctx.get(s_6861, Value{"views"});
            for (int _index3 = 1;; ++_index3) {
                const Value _entry1 = ctx.get(_table2, Value{_index3});
                if (_entry1.isNil()) break;
                Value __6863 = Value{_index3};
                Value child_6864 = _entry1;
                collect_11269_413(ctx, Row{child_6864, leaves_6862});
            }
        }
    }
    else if ((ctx.get(s_6861, Value{"contact"})).truth()) {
        collect_11269_413(ctx, Row{ctx.get(s_6861, Value{"ordinary"}), leaves_6862});
        collect_11269_413(ctx, Row{ctx.get(s_6861, Value{"contact"}), leaves_6862});
    }
    else {
        put(ctx, { leaves_6862, Value{(static_cast<double>(ctx.length(leaves_6862)) + 1.0)}, s_6861 });
    }
    return {};
}

// IAS reference, line 11279
Row advance_11279_414(Context& ctx, const Row& args) {
    Value state_6866 = args[0];
    Value dt_6867 = args[1];
    Value scope_6868 = args[2];
    Value u_6869 = ctx.get(state_6866, Value{"u"});
    {
        const Value _table2 = ctx.get(state_6866, Value{"leaves"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __6870 = Value{_index3};
            Value leaf_6871 = _entry1;
            if (!((ctx.get(state_6866, Value{"previous"})).truth())) {
                put(ctx, { leaf_6871, Value{"previous"}, Value{} });
            }
            {
                const Value _table4 = leaf_6871;
                const Value _key5 = Value{"ticks"};
                const Value _table6 = leaf_6871;
                const Value _key7 = Value{"didReset"};
                const auto _values8 = Row{Value{0.0}, Value{false}};
                ctx.set(_table6, _key7, _values8[1]);
                ctx.set(_table4, _key5, _values8[0]);
            }
        }
    }
    call(ctx, { ctx.get(ctx.get(state_6866, Value{"root"}), Value{"step"}), Row{ctx.get(state_6866, Value{"root"}), dt_6867, scope_6868} });
    const auto _values9 = Row{Value{0.0}, Value{false}};
    Value ticks_6872 = _values9[0];
    Value reset_6873 = _values9[1];
    {
        const Value _table11 = ctx.get(state_6866, Value{"leaves"});
        for (int _index12 = 1;; ++_index12) {
            const Value _entry10 = ctx.get(_table11, Value{_index12});
            if (_entry10.isNil()) break;
            Value __6874 = Value{_index12};
            Value leaf_6875 = _entry10;
            ticks_6872 = Value{std::max((ticks_6872).number(), (ctx.get(leaf_6875, Value{"ticks"})).number())};
            reset_6873 = ([&] { const Value _operand13 = reset_6873; return !_operand13.truth() ? ctx.get(leaf_6875, Value{"didReset"}) : _operand13; }());
            put(ctx, { state_6866, Value{"display"}, ([&] { const Value _operand14 = ctx.get(state_6866, Value{"display"}); return !_operand14.truth() ? ctx.get(leaf_6875, Value{"display"}) : _operand14; }()) });
        }
    }
    {
        const Value _table15 = state_6866;
        const Value _key16 = Value{"previous"};
        const Value _table17 = state_6866;
        const Value _key18 = Value{"ticks"};
        const auto _values19 = Row{Value{true}, ticks_6872};
        ctx.set(_table17, _key18, _values19[1]);
        ctx.set(_table15, _key16, _values19[0]);
    }
    if ((reset_6873).truth()) {
        put(ctx, { state_6866, Value{"resets"}, Value{((ctx.get(state_6866, Value{"resets"})).number() + 1.0)} });
    }
    Value out_6876 = ctx.get(state_6866, Value{"written"});
    {
        const Value _table21 = ctx.get(ctx.get(state_6866, Value{"def"}), Value{"localBones"});
        for (int _index22 = 1;; ++_index22) {
            const Value _entry20 = ctx.get(_table21, Value{_index22});
            if (_entry20.isNil()) break;
            Value __6877 = Value{_index22};
            Value b_6878 = _entry20;
            const auto _values23 = Row{ctx.get(b_6878, Value{1.0}), ctx.get(b_6878, Value{2.0})};
            Value n_6879 = _values23[0];
            Value parent_6880 = _values23[1];
            const auto _values24 = Row{ctx.get(ctx.get(u_6869, Value{"positions"}), n_6879), ctx.get(ctx.get(u_6869, Value{"rotations"}), n_6879)};
            Value p_6881 = _values24[0];
            Value q_6882 = _values24[1];
            if (!((p_6881).truth())) {
                Value a_6883 = localPose_10199_377(ctx, Row{ctx.get(u_6869, Value{"scratch"}), ctx.get(ctx.get(u_6869, Value{"input"}), parent_6880), ctx.get(ctx.get(u_6869, Value{"input"}), n_6879)})[0];
                {
                    const auto _values25 = Row{a_6883, ctx.get(u_6869, Value{"passiveQ"})};
                    q_6882 = _values25[1];
                    p_6881 = _values25[0];
                }
                {
                    const Value _table26 = q_6882;
                    const Value _key27 = Value{1.0};
                    const Value _table28 = q_6882;
                    const Value _key29 = Value{2.0};
                    const Value _table30 = q_6882;
                    const Value _key31 = Value{3.0};
                    const Value _table32 = q_6882;
                    const Value _key33 = Value{4.0};
                    const auto _values34 = Row{ctx.get(a_6883, Value{4.0}), ctx.get(a_6883, Value{5.0}), ctx.get(a_6883, Value{6.0}), ctx.get(a_6883, Value{7.0})};
                    ctx.set(_table32, _key33, _values34[3]);
                    ctx.set(_table30, _key31, _values34[2]);
                    ctx.set(_table28, _key29, _values34[1]);
                    ctx.set(_table26, _key27, _values34[0]);
                }
            }
            put(ctx, { out_6876, n_6879, compose_10348_386(ctx, Row{([&] { const Value _operand35 = ctx.get(out_6876, n_6879); return !_operand35.truth() ? ctx.table() : _operand35; }()), ([&] { const Value _operand36 = ctx.get(out_6876, parent_6880); return !_operand36.truth() ? ctx.get(ctx.get(u_6869, Value{"input"}), parent_6880) : _operand36; }()), p_6881, q_6882})[0] });
        }
    }
    return {};
}

// IAS reference, line 11308
Row bindProfile_11308_415(Context& ctx, const Row& args, Cell* advance_6865, Cell* Solver_6130, Cell* v2Route_6771, Cell* bindContacts_6849, Cell* stepSplit_6844, Cell* U_3, Cell* atan2_2, Cell* unpack_1, Cell* vector3_16, Cell* step_6714, Cell* stepViews_6649, Cell* garmentCurve_6292, Cell* curve_6285) {
    Value def_6884 = args[0];
    Value input_6885 = args[1];
    Value names_6886 = args[2];
    Value id_6887 = args[3];
    Value parents_6888 = args[4];
    Value version_6889 = args[5];
    Value h_6890 = ([&] { const Value _operand1 = ctx.get(def_6884, Value{"fixed_dt"}); return !_operand1.truth() ? Value{(1.0 / 60.0)} : _operand1; }());
    call(ctx, { ctx.global("assert"), Row{([&] { const Value _operand2 = Value{(Value{((1.0 / 240.0) - 1e-9)} <= h_6890)}; return _operand2.truth() ? Value{(h_6890 <= Value{((1.0 / 15.0) + 1e-8)})} : _operand2; }()), Value{"invalid IAS fixed_dt"}} });
    Value u_6891 = ([&] { auto _table3 = ctx.table(); put(ctx, { _table3, Value{"input"}, input_6885 }); put(ctx, { _table3, Value{"names"}, names_6886 }); put(ctx, { _table3, Value{"parents"}, parents_6888 }); put(ctx, { _table3, Value{"positions"}, ctx.table() }); put(ctx, { _table3, Value{"rotations"}, ctx.table() }); put(ctx, { _table3, Value{"scratch"}, ctx.table() }); put(ctx, { _table3, Value{"passiveQ"}, ctx.table() }); return _table3; }());
    id_6887 = ([&] { const Value _operand4 = id_6887; return !_operand4.truth() ? Value{"avatar"} : _operand4; }());
    version_6889 = ([&] { const Value _operand5 = version_6889; return !_operand5.truth() ? ([&] { const Value _operand6 = ([&] { const Value _operand7 = ([&] { const Value _operand8 = Value{(ctx.get(def_6884, Value{"poseVersion"}) == Value{2.0})}; return _operand8.truth() ? Value{3.0} : _operand8; }()); return !_operand7.truth() ? ctx.get(def_6884, Value{"revision"}) : _operand7; }()); return !_operand6.truth() ? Value{1.0} : _operand6; }()) : _operand5; }());
    put(ctx, { def_6884, Value{"guards"}, ([&] { const Value _operand9 = ctx.get(def_6884, Value{"guards"}); return !_operand9.truth() ? ctx.table() : _operand9; }()) });
    checkResource_10089_372(ctx, Row{([&] { auto _table10 = ctx.table(); put(ctx, { _table10, Value{"definition"}, def_6884 }); put(ctx, { _table10, Value{"unit"}, id_6887 }); put(ctx, { _table10, Value{"version"}, version_6889 }); return _table10; }()), id_6887}, Solver_6130);
    Value root_6892 = bind_11243_412(ctx, Row{Value{}, u_6891, id_6887, def_6884}, v2Route_6771, bindContacts_6849, Solver_6130, stepSplit_6844, U_3, atan2_2, unpack_1, vector3_16, step_6714, stepViews_6649, garmentCurve_6292, curve_6285)[0];
    Value leaves_6893 = ctx.table();
    collect_11269_413(ctx, Row{root_6892, leaves_6893});
    Value state_6894 = ([&] { auto _table11 = ctx.table(); put(ctx, { _table11, Value{"root"}, root_6892 }); put(ctx, { _table11, Value{"u"}, u_6891 }); put(ctx, { _table11, Value{"def"}, def_6884 }); put(ctx, { _table11, Value{"leaves"}, leaves_6893 }); put(ctx, { _table11, Value{"step"}, advance_6865->value }); put(ctx, { _table11, Value{"written"}, ctx.table() }); put(ctx, { _table11, Value{"resets"}, Value{0.0} }); put(ctx, { _table11, Value{"ticks"}, Value{0.0} }); return _table11; }());
    if ((ctx.global("IASPalBindHost")).truth()) {
        put(ctx, { state_6894, Value{"step"}, call(ctx, { ctx.global("IASPalBindHost"), Row{state_6894} })[0] });
    }
    return Row{state_6894};
}

} // namespace ias::game::secondary::compiled

namespace ias::game::secondary {
Value loadSolver(Context& ctx) {
    using namespace compiled;
    return ([&]() -> Row {
        auto* unpack_1 = ctx.cell(([&] { const Value _operand1 = ctx.get(ctx.global("table"), Value{"unpack"}); return !_operand1.truth() ? ctx.global("unpack") : _operand1; }()));
        auto* atan2_2 = ctx.cell(([&] { const Value _operand2 = ctx.get(ctx.global("math"), Value{"atan2"}); return !_operand2.truth() ? ctx.get(ctx.global("math"), Value{"atan"}) : _operand2; }()));
        auto* U_3 = ctx.cell(ctx.table());
        put(ctx, { U_3->value, Value{"has_node"}, ctx.function([](Context& host, const Row& args) { return has_node_5_1(host, args); }, {}) });
        put(ctx, { U_3->value, Value{"node"}, ctx.function([](Context& host, const Row& args) { return node_6_2(host, args); }, {}) });
        put(ctx, { U_3->value, Value{"scene_graph_parent"}, ctx.function([](Context& host, const Row& args) { return scene_graph_parent_7_3(host, args); }, {}) });
        put(ctx, { U_3->value, Value{"set_local_position"}, ctx.function([](Context& host, const Row& args) { return set_local_position_8_4(host, args); }, {}) });
        put(ctx, { U_3->value, Value{"set_local_rotation"}, ctx.function([](Context& host, const Row& args) { return set_local_rotation_9_5(host, args); }, {}) });
        auto* vector3_16 = ctx.cell(ctx.function([](Context& host, const Row& args) { return vector3_10_6(host, args); }, {}));
        auto* Solver_6130 = ctx.cell(call(ctx, { ctx.function([atan2_2, U_3, unpack_1](Context& host, const Row& args) { return closure_7248_255(host, args, atan2_2, U_3, unpack_1); }, {atan2_2, U_3, unpack_1}), Row{} })[0]);
        auto* curve_6285 = ctx.cell(ctx.function([](Context& host, const Row& args) { return curve_10229_381(host, args); }, {}));
        auto* garmentCurve_6292 = ctx.cell(ctx.function([unpack_1](Context& host, const Row& args) { return garmentCurve_10242_382(host, args, unpack_1); }, {unpack_1}));
        auto* garmentKernels_6309 = ctx.cell(ctx.global("IASPalGarmentKernels"));
        Value ruleRotation_6354 = ctx.function([garmentKernels_6309, garmentCurve_6292, unpack_1, atan2_2](Context& host, const Row& args) { return ruleRotation_10335_385(host, args, garmentKernels_6309, garmentCurve_6292, unpack_1, atan2_2); }, {garmentKernels_6309, garmentCurve_6292, unpack_1, atan2_2});
        Value reserveSubsteps_6385 = ctx.function([](Context& host, const Row& args) { return reserveSubsteps_10396_389(host, args); }, {});
        Value sharedSources_6391 = ctx.function([](Context& host, const Row& args) { return sharedSources_10410_390(host, args); }, {});
        auto* sample_6408 = ctx.cell(ctx.function([unpack_1, garmentKernels_6309, garmentCurve_6292, atan2_2](Context& host, const Row& args) { return sample_10441_392(host, args, unpack_1, garmentKernels_6309, garmentCurve_6292, atan2_2); }, {unpack_1, garmentKernels_6309, garmentCurve_6292, atan2_2}));
        if ((ctx.global("IASPalBindSampleKernel")).truth()) {
            sample_6408->value = call(ctx, { ctx.global("IASPalBindSampleKernel"), Row{sharedSources_6391, ruleRotation_6354} })[0];
        }
        auto* blendPose_6449 = ctx.cell(ctx.function([](Context& host, const Row& args) { return blendPose_10549_393(host, args); }, {}));
        auto* interpolateInput_6463 = ctx.cell(ctx.function([blendPose_6449](Context& host, const Row& args) { return interpolateInput_10561_394(host, args, blendPose_6449); }, {blendPose_6449}));
        if ((ctx.global("IASPalInterpolationKernels")).truth()) {
            blendPose_6449->value = ctx.get(ctx.global("IASPalInterpolationKernels"), Value{"blendPose"});
            interpolateInput_6463->value = ctx.get(ctx.global("IASPalInterpolationKernels"), Value{"interpolateInput"});
        }
        auto* writePose_6477 = ctx.cell(ctx.function([U_3, vector3_16](Context& host, const Row& args) { return writePose_10581_395(host, args, U_3, vector3_16); }, {U_3, vector3_16}));
        if ((ctx.global("IASPalWritePose")).truth()) {
            writePose_6477->value = ctx.global("IASPalWritePose");
        }
        auto* anchorLocal_6552 = ctx.cell(ctx.function([Solver_6130](Context& host, const Row& args) { return anchorLocal_10680_399(host, args, Solver_6130); }, {Solver_6130}));
        auto* anchorWorld_6582 = ctx.cell(ctx.function([blendPose_6449, Solver_6130](Context& host, const Row& args) { return anchorWorld_10705_400(host, args, blendPose_6449, Solver_6130); }, {blendPose_6449, Solver_6130}));
        if ((ctx.global("IASPalAnchorKernels")).truth()) {
            {
                const auto _values3 = Row{ctx.get(ctx.global("IASPalAnchorKernels"), Value{"anchorLocal"}), ctx.get(ctx.global("IASPalAnchorKernels"), Value{"anchorWorld"})};
                anchorWorld_6582->value = _values3[1];
                anchorLocal_6552->value = _values3[0];
            }
        }
        auto* stepViews_6649 = ctx.cell(ctx.function([](Context& host, const Row& args) { return stepViews_10796_402(host, args); }, {}));
        if ((ctx.global("IASPalHostKernels")).truth()) {
            stepViews_6649->value = ctx.get(ctx.global("IASPalHostKernels"), Value{"views"});
        }
        Value localizeSamples_6664 = ctx.function([anchorLocal_6552](Context& host, const Row& args) { return localizeSamples_10826_404(host, args, anchorLocal_6552); }, {anchorLocal_6552});
        Value bindRelativeBranches_6666 = ctx.function([](Context& host, const Row& args) { return bindRelativeBranches_10839_405(host, args); }, {});
        Value bindLocalSamples_6696 = ctx.function([](Context& host, const Row& args) { return bindLocalSamples_10897_406(host, args); }, {});
        auto* step_6714 = ctx.cell(ctx.function([sample_6408, writePose_6477, Solver_6130, anchorLocal_6552, interpolateInput_6463, anchorWorld_6582, blendPose_6449](Context& host, const Row& args) { return step_10921_407(host, args, sample_6408, writePose_6477, Solver_6130, anchorLocal_6552, interpolateInput_6463, anchorWorld_6582, blendPose_6449); }, {sample_6408, writePose_6477, Solver_6130, anchorLocal_6552, interpolateInput_6463, anchorWorld_6582, blendPose_6449}));
        if ((ctx.global("IASPalHostKernels")).truth()) {
            step_6714->value = call(ctx, { ctx.get(ctx.global("IASPalHostKernels"), Value{"bindOrdinary"}), Row{sample_6408->value, localizeSamples_6664, writePose_6477->value, reserveSubsteps_6385, interpolateInput_6463->value, anchorLocal_6552->value, anchorWorld_6582->value, blendPose_6449->value, Solver_6130->value, bindRelativeBranches_6666, bindLocalSamples_6696} })[0];
        }
        auto* v2Route_6771 = ctx.cell(ctx.function([U_3](Context& host, const Row& args) { return v2Route_11125_408(host, args, U_3); }, {U_3}));
        auto* stepSplit_6844 = ctx.cell(ctx.function([](Context& host, const Row& args) { return stepSplit_11232_411(host, args); }, {}));
        if ((ctx.global("IASPalHostKernels")).truth()) {
            stepSplit_6844->value = ctx.get(ctx.global("IASPalHostKernels"), Value{"split"});
        }
        auto* bindContacts_6849 = ctx.cell(Value{});
        auto* advance_6865 = ctx.cell(ctx.function([](Context& host, const Row& args) { return advance_11279_414(host, args); }, {}));
        put(ctx, { Solver_6130->value, Value{"bindProfile"}, ctx.function([advance_6865, Solver_6130, v2Route_6771, bindContacts_6849, stepSplit_6844, U_3, atan2_2, unpack_1, vector3_16, step_6714, stepViews_6649, garmentCurve_6292, curve_6285](Context& host, const Row& args) { return bindProfile_11308_415(host, args, advance_6865, Solver_6130, v2Route_6771, bindContacts_6849, stepSplit_6844, U_3, atan2_2, unpack_1, vector3_16, step_6714, stepViews_6649, garmentCurve_6292, curve_6285); }, {advance_6865, Solver_6130, v2Route_6771, bindContacts_6849, stepSplit_6844, U_3, atan2_2, unpack_1, vector3_16, step_6714, stepViews_6649, garmentCurve_6292, curve_6285}) });
        return Row{Solver_6130->value};
    }())[0];
}
} // namespace ias::game::secondary
