// IAS secondary motion compiled by tools/native-port/emit.py.
#include "secondary_solver.hpp"

namespace ias::game::secondary::compiled {
// IAS reference, line 8700
Row refitRows_8700_323(Context& ctx, const Row& args, Cell* integrate_5057, Cell* sqrt_4307, Cell* REFIT_RADIUS_5171, Cell* atan2_2, Cell* max_4308, Cell* min_4309) {
    Value rows_5355 = args[0];
    Value p_5356 = args[1];
    Value poses_5357 = args[2];
    Value over_5358 = args[3];
    if ((ctx.get(ctx.get(rows_5355, Value{"chain"}), Value{"attach"})).truth()) {
        call(ctx, { integrate_5057->value, Row{ctx.get(rows_5355, Value{"chain"}), ctx.get(rows_5355, Value{"states"}), ctx.get(p_5356, Value{"cols"}), poses_5357, over_5358, Value{false}, Value{true}} });
    }
    else if ((ctx.get(rows_5355, Value{"first"}) <= Value{static_cast<double>(ctx.length(rows_5355))})) {
        if (((ctx.get(rows_5355, Value{"parent"})).truth() || (ctx.get(rows_5355, Value{"restoreRoot"})).truth())) {
            const auto _values1 = Row{ctx.get(rows_5355, Value{1.0}), ctx.get(ctx.get(rows_5355, Value{"states"}), Value{1.0})};
            Value root_5359 = _values1[0];
            Value k_5360 = _values1[1];
            Value src_5361 = ([&] { const Value _operand2 = ctx.get(rows_5355, Value{"parent"}); return _operand2.truth() ? ctx.get(over_5358, ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(rows_5355, Value{"chain"}), Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0})) : _operand2; }());
            if (((src_5361).truth() && (ctx.get(src_5361, Value{1.0})).truth())) {
                {
                    const Value _table3 = root_5359;
                    const Value _key4 = Value{1.0};
                    const Value _table5 = root_5359;
                    const Value _key6 = Value{2.0};
                    const Value _table7 = root_5359;
                    const Value _key8 = Value{3.0};
                    const auto _values9 = Row{ctx.get(src_5361, Value{1.0}), ctx.get(src_5361, Value{2.0}), ctx.get(src_5361, Value{3.0})};
                    ctx.set(_table7, _key8, _values9[2]);
                    ctx.set(_table5, _key6, _values9[1]);
                    ctx.set(_table3, _key4, _values9[0]);
                }
                put(ctx, { ctx.get(rows_5355, Value{2.0}), Value{"inputX"}, Value{} });
            }
            {
                const Value _table10 = k_5360;
                const Value _key11 = Value{1.0};
                const Value _table12 = k_5360;
                const Value _key13 = Value{2.0};
                const Value _table14 = k_5360;
                const Value _key15 = Value{3.0};
                const auto _values16 = Row{ctx.get(root_5359, Value{1.0}), ctx.get(root_5359, Value{2.0}), ctx.get(root_5359, Value{3.0})};
                ctx.set(_table14, _key15, _values16[2]);
                ctx.set(_table12, _key13, _values16[1]);
                ctx.set(_table10, _key11, _values16[0]);
            }
            {
                const Value _table17 = k_5360;
                const Value _key18 = Value{4.0};
                const Value _table19 = k_5360;
                const Value _key20 = Value{5.0};
                const Value _table21 = k_5360;
                const Value _key22 = Value{6.0};
                const auto _values23 = Row{ctx.get(k_5360, Value{1.0}), ctx.get(k_5360, Value{2.0}), ctx.get(k_5360, Value{3.0})};
                ctx.set(_table21, _key22, _values23[2]);
                ctx.set(_table19, _key20, _values23[1]);
                ctx.set(_table17, _key18, _values23[0]);
            }
        }
        refitChain_8618_322(ctx, Row{rows_5355, ctx.get(p_5356, Value{"cols"})}, sqrt_4307, REFIT_RADIUS_5171, atan2_2, max_4308, min_4309);
        if ((ctx.get(rows_5355, Value{"publish"})).truth()) {
            publishChain_8238_311(ctx, Row{ctx.get(rows_5355, Value{"chain"}), rows_5355, poses_5357, over_5358}, sqrt_4307);
        }
    }
    return {};
}

// IAS reference, line 8722
Row fitBars_8722_324(Context& ctx, const Row& args, Cell* stripFrames_4704, Cell* max_4308, Cell* projectBar_4955) {
    Value p_5363 = args[0];
    Value poses_5364 = args[1];
    Value over_5365 = args[2];
    Value refit_5366 = args[3];
    Value groups_5367 = ctx.get(p_5363, Value{"refits"});
    Value twisted_5368 = ([&] { const Value _operand1 = ctx.get(p_5363, Value{"stripRows"}); return _operand1.truth() ? Value{(Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(p_5363, Value{"stripRows"})))})} : _operand1; }());
    {
        double _index2 = 1.0;
        const double _limit3 = (ctx.get(groups_5367, Value{"passes"})).number();
        for (; _index2 <= _limit3; ++_index2) {
            Value pass_5369 = Value{_index2};
            if ((ctx.get(groups_5367, Value{"mounts"})).truth()) {
                call(ctx, { stripFrames_4704->value, Row{p_5363, poses_5364, over_5365, Value{false}, ctx.get(groups_5367, Value{"mounts"})} });
            }
            Value peak_5370 = Value{0.0};
            {
                const Value _table6 = ctx.get(groups_5367, Value{"bars"});
                for (int _index7 = 1;; ++_index7) {
                    const Value _entry5 = ctx.get(_table6, Value{_index7});
                    if (_entry5.isNil()) break;
                    Value __5371 = Value{_index7};
                    Value bar_5372 = _entry5;
                    peak_5370 = call(ctx, { max_4308->value, join({ Row{peak_5370}, call(ctx, { projectBar_4955->value, Row{bar_5372, ctx.get(over_5365, ctx.get(ctx.get(bar_5372, Value{"shape"}), Value{1.0})), Value{(pass_5369 == Value{2.0})}, twisted_5368} }) }) })[0];
                }
            }
            if ((peak_5370 == Value{0.0})) {
                return Row{ctx.get(groups_5367, Value{"remaining"})};
            }
            {
                const Value _table9 = groups_5367;
                for (int _index10 = 1;; ++_index10) {
                    const Value _entry8 = ctx.get(_table9, Value{_index10});
                    if (_entry8.isNil()) break;
                    Value __5373 = Value{_index10};
                    Value rows_5374 = _entry8;
                    if (((ctx.get(rows_5374, Value{"dirty"})).truth() || ((ctx.get(rows_5374, Value{"source"})).truth() && (ctx.get(ctx.get(rows_5374, Value{"source"}), Value{"dirty"})).truth()))) {
                        put(ctx, { rows_5374, Value{"dirty"}, Value{true} });
                        call(ctx, { refit_5366, Row{rows_5374, p_5363, poses_5364, over_5365} });
                    }
                }
            }
            {
                const Value _table12 = groups_5367;
                for (int _index13 = 1;; ++_index13) {
                    const Value _entry11 = ctx.get(_table12, Value{_index13});
                    if (_entry11.isNil()) break;
                    Value __5375 = Value{_index13};
                    Value rows_5376 = _entry11;
                    put(ctx, { rows_5376, Value{"dirty"}, Value{} });
                }
            }
        }
    }
    return {};
}

// IAS reference, line 8742
Row refitLinks_8742_325(Context& ctx, const Row& args, Cell* linkProjection_4608, Cell* stripFrames_4704, Cell* refitRows_5354, Cell* sqrt_4307, Cell* max_4308, Cell* min_4309, Cell* integrate_5057, Cell* REFIT_RADIUS_5171, Cell* atan2_2, Cell* projectBar_4955) {
    Value p_5378 = args[0];
    Value poses_5379 = args[1];
    Value over_5380 = args[2];
    Value groups_5381 = ctx.get(p_5378, Value{"refits"});
    beginRefits_8493_317(ctx, Row{groups_5381, poses_5379}, sqrt_4307);
    const auto _values1 = Row{ctx.get(groups_5381, Value{"active"}), Value{static_cast<double>(ctx.length(groups_5381))}};
    Value active_5382 = _values1[0];
    Value count_5383 = _values1[1];
    {
        double _index2 = 1.0;
        const double _limit3 = (ctx.get(groups_5381, Value{"passes"})).number();
        for (; _index2 <= _limit3; ++_index2) {
            Value pass_5384 = Value{_index2};
            Value residual_5385 = Value{0.0};
            if ((ctx.get(groups_5381, Value{"capsules"})).truth()) {
                residual_5385 = projectGroups_8181_308(ctx, Row{p_5378, poses_5379}, max_4308, linkProjection_4608, sqrt_4307, min_4309)[0];
            }
            else {
                {
                    double _index5 = 1.0;
                    const double _limit6 = static_cast<double>(ctx.length(ctx.get(p_5378, Value{"links"})));
                    for (; _index5 <= _limit6; ++_index5) {
                        Value i_5386 = Value{_index5};
                        Value correction_5387 = call(ctx, { linkProjection_4608->value, Row{ctx.get(ctx.get(p_5378, Value{"links"}), i_5386), poses_5379} })[0];
                        if ((residual_5385 < correction_5387)) {
                            residual_5385 = correction_5387;
                        }
                    }
                }
            }
            if ((residual_5385 < Value{1e-6})) {
                break;
            }
            Value remaining_5388 = Value{0.0};
            {
                double _index8 = 1.0;
                const double _limit9 = (count_5383).number();
                for (; _index8 <= _limit9; ++_index8) {
                    Value i_5389 = Value{_index8};
                    Value rows_5390 = ctx.get(active_5382, i_5389);
                    refitRows_8700_323(ctx, Row{rows_5390, p_5378, poses_5379, over_5380}, integrate_5057, sqrt_4307, REFIT_RADIUS_5171, atan2_2, max_4308, min_4309);
                    if ((ctx.get(rows_5390, Value{"first"}) <= Value{static_cast<double>(ctx.length(rows_5390))})) {
                        remaining_5388 = Value{((remaining_5388).number() + 1.0)};
                        put(ctx, { active_5382, remaining_5388, rows_5390 });
                    }
                }
            }
            count_5383 = remaining_5388;
            if ((((ctx.get(p_5378, Value{"nested"})).truth() || ((ctx.get(p_5378, Value{"stripFeedback"})).truth() && !((ctx.get(groups_5381, Value{"bars"})).truth()))) && (pass_5384 < ctx.get(groups_5381, Value{"passes"})))) {
                call(ctx, { stripFrames_4704->value, Row{p_5378, poses_5379, over_5380} });
            }
        }
    }
    Value remaining_5391 = Value{};
    if ((ctx.get(groups_5381, Value{"bars"})).truth()) {
        remaining_5391 = fitBars_8722_324(ctx, Row{p_5378, poses_5379, over_5380, refitRows_5354->value}, stripFrames_4704, max_4308, projectBar_4955)[0];
    }
    {
        double _index11 = 1.0;
        const double _limit12 = static_cast<double>(ctx.length(groups_5381));
        for (; _index11 <= _limit12; ++_index11) {
            Value i_5392 = Value{_index11};
            Value rows_5393 = ctx.get(groups_5381, i_5392);
            if (!((ctx.get(rows_5393, Value{"publish"})).truth())) {
                publishChain_8238_311(ctx, Row{ctx.get(rows_5393, Value{"chain"}), rows_5393, poses_5379, over_5380}, sqrt_4307);
            }
        }
    }
    if ((!((remaining_5391).truth()) || (Value{0.0} < Value{static_cast<double>(ctx.length(remaining_5391))}))) {
        call(ctx, { stripFrames_4704->value, Row{p_5378, poses_5379, over_5380, Value{false}, remaining_5391} });
    }
    return {};
}

// IAS reference, line 8784
Row sweptBar_8784_326(Context& ctx, const Row& args) {
    Value row_5394 = args[0];
    Value shape_5395 = args[1];
    return Row{([&] { const Value _operand1 = ([&] { const Value _operand2 = ([&] { const Value _operand3 = ctx.get(row_5394, Value{3.0}); return !_operand3.truth() ? Value{(ctx.get(shape_5395, Value{1.0}) != ctx.get(shape_5395, Value{2.0}))} : _operand3; }()); return !_operand2.truth() ? Value{(ctx.get(shape_5395, Value{10.0}) == Value{2.0})} : _operand2; }()); return !_operand1.truth() ? ctx.get(shape_5395, Value{11.0}) : _operand1; }())};
}

// IAS reference, line 8792
Row localStripPlan_8792_327(Context& ctx, const Row& args, Cell* unpack_1, Cell* sqrt_4307, Cell* LOCAL_PASSES_5396, Cell* PLANE_PASSES_5397, Cell* min_4309, Cell* max_4308) {
    Value p_5399 = args[0];
    Value def_5400 = ctx.get(p_5399, Value{"def"});
    if (((!((ctx.get(ctx.get(p_5399, Value{"refits"}), Value{"localSpace"})).truth()) || !((ctx.get(p_5399, Value{"stripRows"})).truth())) || (Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(def_5400, Value{"rules"})))}))) {
        return Row{};
    }
    Value root_5401 = ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(def_5400, Value{"chains"}), Value{1.0}), Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0});
    Value rest_5402 = ([&] { auto _table1 = ctx.table(); put(ctx, { _table1, root_5401, ctx.table(Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}}) }); return _table1; }());
    Value parents_5403 = ctx.table();
    {
        const Value _table3 = ctx.get(def_5400, Value{"localBones"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __5404 = Value{_index4};
            Value bone_5405 = _entry2;
            Value parent_5406 = ctx.get(rest_5402, ctx.get(bone_5405, Value{2.0}));
            if ((((!((parent_5406).truth()) || (ctx.get(bone_5405, Value{5.0})).truth()) || (ctx.get(bone_5405, Value{7.0})).truth()) || (ctx.get(rest_5402, ctx.get(bone_5405, Value{1.0}))).truth())) {
                return Row{};
            }
            Value q_5407 = ctx.get(bone_5405, Value{4.0});
            Value r_5408 = ctx.table(point_7257_257(ctx, join({ Row{parent_5406}, call(ctx, { unpack_1->value, Row{ctx.get(bone_5405, Value{3.0})} }) })));
            Value tmp_5409 = ctx.table(Row{Value{0.0}, Value{0.0}, Value{0.0}, ctx.get(q_5407, Value{1.0}), ctx.get(q_5407, Value{2.0}), ctx.get(q_5407, Value{3.0}), ctx.get(q_5407, Value{4.0})});
            multiply_7278_260(ctx, Row{r_5408, ctx.get(parent_5406, Value{4.0}), ctx.get(parent_5406, Value{5.0}), ctx.get(parent_5406, Value{6.0}), ctx.get(parent_5406, Value{7.0}), tmp_5409});
            put(ctx, { rest_5402, ctx.get(bone_5405, Value{1.0}), r_5408 });
            put(ctx, { parents_5403, ctx.get(bone_5405, Value{1.0}), ctx.get(bone_5405, Value{2.0}) });
        }
    }
    {
        const Value _table6 = ctx.get(def_5400, Value{"cols"});
        for (int _index7 = 1;; ++_index7) {
            const Value _entry5 = ctx.get(_table6, Value{_index7});
            if (_entry5.isNil()) break;
            Value __5410 = Value{_index7};
            Value c_5411 = _entry5;
            if (((ctx.get(parents_5403, ctx.get(c_5411, Value{1.0}))).truth() || (ctx.get(parents_5403, ctx.get(c_5411, Value{2.0}))).truth())) {
                return Row{};
            }
        }
    }
    Value plan_5412 = ([&] { auto _table8 = ctx.table(); put(ctx, { _table8, Value{"root"}, root_5401 }); put(ctx, { _table8, Value{"rest"}, rest_5402 }); put(ctx, { _table8, Value{"linked"}, ctx.table() }); put(ctx, { _table8, Value{"rigid"}, ctx.table() }); put(ctx, { _table8, Value{"inv"}, ctx.table() }); put(ctx, { _table8, Value{"old"}, ctx.table() }); put(ctx, { _table8, Value{"older"}, ctx.table() }); put(ctx, { _table8, Value{"a"}, ctx.table() }); put(ctx, { _table8, Value{"b"}, ctx.table() }); return _table8; }());
    Value seen_5413 = ctx.table();
    Value count_5414 = Value{0.0};
    {
        const Value _table10 = ctx.get(def_5400, Value{"chains"});
        for (int _index11 = 1;; ++_index11) {
            const Value _entry9 = ctx.get(_table10, Value{_index11});
            if (_entry9.isNil()) break;
            Value i_5415 = Value{_index11};
            Value ch_5416 = _entry9;
            if ((ctx.get(ctx.get(ctx.get(ctx.get(ch_5416, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0}) != root_5401)) {
                return Row{};
            }
            Value states_5417 = ctx.get(ctx.get(p_5399, Value{"chains"}), i_5415);
            Value rows_5418 = ctx.get(ctx.get(p_5399, Value{"refits"}), i_5415);
            Value prev_5419 = ctx.get(rest_5402, root_5401);
            {
                double _index12 = 2.0;
                const double _limit13 = static_cast<double>(ctx.length(states_5417));
                for (; _index12 <= _limit13; ++_index12) {
                    Value n_5420 = Value{_index12};
                    Value j_5421 = ctx.get(ctx.get(ch_5416, Value{"j"}), n_5420);
                    Value id_5422 = ctx.get(ctx.get(j_5421, Value{1.0}), Value{1.0});
                    if ((((Value{static_cast<double>(ctx.length(ctx.get(j_5421, Value{1.0})))} != Value{1.0}) || (ctx.get(seen_5413, id_5422)).truth()) || (ctx.get(parents_5403, id_5422) != ctx.get(ctx.get(ctx.get(ctx.get(ch_5416, Value{"j"}), Value{((n_5420).number() - 1.0)}), Value{1.0}), Value{1.0})))) {
                        return Row{};
                    }
                    put(ctx, { seen_5413, id_5422, Value{true} });
                    const auto _values15 = Row{ctx.get(rest_5402, id_5422), ctx.get(states_5417, n_5420)};
                    Value v_5423 = _values15[0];
                    Value k_5424 = _values15[1];
                    const auto _values16 = Row{Value{((ctx.get(v_5423, Value{1.0})).number() - (ctx.get(prev_5419, Value{1.0})).number())}, Value{((ctx.get(v_5423, Value{2.0})).number() - (ctx.get(prev_5419, Value{2.0})).number())}, Value{((ctx.get(v_5423, Value{3.0})).number() - (ctx.get(prev_5419, Value{3.0})).number())}};
                    Value x_5425 = _values16[0];
                    Value y_5426 = _values16[1];
                    Value z_5427 = _values16[2];
                    put(ctx, { k_5424, Value{"len"}, Value{std::sqrt(((((x_5425).number() * (x_5425).number()) + ((y_5426).number() * (y_5426).number())) + ((z_5427).number() * (z_5427).number())))} });
                    {
                        const Value _table17 = k_5424;
                        const Value _key18 = Value{"ux"};
                        const Value _table19 = k_5424;
                        const Value _key20 = Value{"uy"};
                        const Value _table21 = k_5424;
                        const Value _key22 = Value{"uz"};
                        const auto _values23 = direction_7261_258(ctx, Row{x_5425, y_5426, z_5427, Value{0.0}, Value{0.0}, Value{1.0}}, sqrt_4307);
                        ctx.set(_table21, _key22, _values23[2]);
                        ctx.set(_table19, _key20, _values23[1]);
                        ctx.set(_table17, _key18, _values23[0]);
                    }
                    if ((ctx.get(j_5421, Value{8.0})).truth()) {
                        {
                            const Value _table24 = k_5424;
                            const Value _key25 = Value{"rx"};
                            const Value _table26 = k_5424;
                            const Value _key27 = Value{"ry"};
                            const Value _table28 = k_5424;
                            const Value _key29 = Value{"rz"};
                            const auto _values30 = rotate_7252_256(ctx, Row{prev_5419, ctx.get(j_5421, Value{8.0}), ctx.get(j_5421, Value{9.0}), ctx.get(j_5421, Value{10.0})});
                            ctx.set(_table28, _key29, _values30[2]);
                            ctx.set(_table26, _key27, _values30[1]);
                            ctx.set(_table24, _key25, _values30[0]);
                        }
                    }
                    {
                        const Value _table31 = k_5424;
                        const Value _key32 = Value{"rest"};
                        const Value _table33 = k_5424;
                        const Value _key34 = Value{"node"};
                        const Value _table35 = k_5424;
                        const Value _key36 = Value{"joint"};
                        const Value _table37 = k_5424;
                        const Value _key38 = Value{"contacts"};
                        const auto _values39 = Row{v_5423, id_5422, j_5421, ctx.get(ctx.get(rows_5418, n_5420), Value{"contacts"})};
                        ctx.set(_table37, _key38, _values39[3]);
                        ctx.set(_table35, _key36, _values39[2]);
                        ctx.set(_table33, _key34, _values39[1]);
                        ctx.set(_table31, _key32, _values39[0]);
                    }
                    if ((ctx.get(rows_5418, Value{"linked"})).truth()) {
                        {
                            const Value _table41 = ctx.get(k_5424, Value{"contacts"});
                            for (int _index42 = 1;; ++_index42) {
                                const Value _entry40 = ctx.get(_table41, Value{_index42});
                                if (_entry40.isNil()) break;
                                Value __5428 = Value{_index42};
                                Value row_5429 = _entry40;
                                if ((ctx.get(ctx.get(row_5429, Value{1.0}), Value{9.0}) == Value{2.0})) {
                                    put(ctx, { states_5417, Value{"planeLinked"}, Value{true} });
                                }
                            }
                        }
                    }
                    prev_5419 = v_5423;
                    count_5414 = Value{((count_5414).number() + 1.0)};
                }
            }
            put(ctx, { states_5417, Value{"chain"}, ch_5416 });
            put(ctx, { states_5417, Value{"linked"}, ctx.get(rows_5418, Value{"linked"}) });
            if ((ctx.global("IASPalBindStripKernel")).truth()) {
                put(ctx, { states_5417, Value{"nativeStep"}, call(ctx, { ctx.global("IASPalBindStripKernel"), Row{states_5417} })[0] });
            }
            if ((ctx.get(rows_5418, Value{"linked"})).truth()) {
                put(ctx, { ctx.get(plan_5412, Value{"linked"}), Value{(static_cast<double>(ctx.length(ctx.get(plan_5412, Value{"linked"}))) + 1.0)}, states_5417 });
            }
        }
    }
    if ((count_5414 != Value{static_cast<double>(ctx.length(ctx.get(def_5400, Value{"localBones"})))})) {
        return Row{};
    }
    prepareLinks_7525_285(ctx, Row{p_5399, rest_5402}, sqrt_4307, max_4308);
    put(ctx, { plan_5412, Value{"second"}, ctx.table() });
    {
        const Value _table44 = ([&] { const Value _operand46 = ([&] { const Value _operand47 = ctx.get(p_5399, Value{"indices"}); return _operand47.truth() ? ctx.table(Row{p_5399}) : _operand47; }()); return !_operand46.truth() ? linkComponents_7803_295(ctx, Row{p_5399})[0] : _operand46; }());
        for (int _index45 = 1;; ++_index45) {
            const Value _entry43 = ctx.get(_table44, Value{_index45});
            if (_entry43.isNil()) break;
            Value __5430 = Value{_index45};
            Value g_5431 = _entry43;
            const auto _values48 = Row{Value{false}, Value{false}};
            Value authored_5432 = _values48[0];
            Value plane_5433 = _values48[1];
            {
                const Value _table50 = ctx.get(g_5431, Value{"links"});
                for (int _index51 = 1;; ++_index51) {
                    const Value _entry49 = ctx.get(_table50, Value{_index51});
                    if (_entry49.isNil()) break;
                    Value __5434 = Value{_index51};
                    Value row_5435 = _entry49;
                    Value link_5436 = ctx.get(row_5435, Value{"source"});
                    if (((((!((ctx.get(link_5436, Value{5.0})).truth()) || (ctx.get(link_5436, Value{3.0}) <= Value{1e-5})) || (Value{.25} < ctx.get(link_5436, Value{3.0}))) || (ctx.get(link_5436, Value{4.0}) <= Value{1e-6})) || (Value{static_cast<double>(ctx.length(ctx.get(row_5435, Value{"a"})))} <= Value{3.0}))) {
                        authored_5432 = Value{true};
                    }
                    if (((ctx.get(ctx.get(row_5435, Value{"a"}), Value{"planeLinked"})).truth() || (ctx.get(ctx.get(row_5435, Value{"b"}), Value{"planeLinked"})).truth())) {
                        plane_5433 = Value{true};
                    }
                }
            }
            {
                const Value _table53 = ctx.get(g_5431, Value{"links"});
                for (int _index54 = 1;; ++_index54) {
                    const Value _entry52 = ctx.get(_table53, Value{_index54});
                    if (_entry52.isNil()) break;
                    Value i_5437 = Value{_index54};
                    Value row_5438 = _entry52;
                    put(ctx, { row_5438, Value{"authored"}, authored_5432 });
                    {
                        const Value _table55 = ctx.get(row_5438, Value{"a"});
                        const Value _key56 = Value{"planeLinked"};
                        const Value _table57 = ctx.get(row_5438, Value{"b"});
                        const Value _key58 = Value{"planeLinked"};
                        const auto _values59 = Row{([&] { const Value _operand60 = plane_5433; return !_operand60.truth() ? authored_5432 : _operand60; }()), ([&] { const Value _operand61 = plane_5433; return !_operand61.truth() ? authored_5432 : _operand61; }())};
                        ctx.set(_table57, _key58, _values59[1]);
                        ctx.set(_table55, _key56, _values59[0]);
                    }
                    put(ctx, { ctx.get(plan_5412, Value{"second"}), Value{(static_cast<double>(ctx.length(ctx.get(plan_5412, Value{"second"}))) + 1.0)}, ([&] { const Value _operand62 = ([&] { const Value _operand63 = authored_5432; return _operand63.truth() ? row_5438 : _operand63; }()); return !_operand62.truth() ? ctx.get(ctx.get(g_5431, Value{"links"}), Value{((static_cast<double>(ctx.length(ctx.get(g_5431, Value{"links"}))) + 1.0) - (i_5437).number())}) : _operand62; }()) });
                    if ((authored_5432).truth()) {
                        put(ctx, { plan_5412, Value{"authored"}, Value{true} });
                    }
                }
            }
        }
    }
    put(ctx, { plan_5412, Value{"passes"}, LOCAL_PASSES_5396->value });
    {
        const Value _table65 = ctx.get(p_5399, Value{"links"});
        for (int _index66 = 1;; ++_index66) {
            const Value _entry64 = ctx.get(_table65, Value{_index66});
            if (_entry64.isNil()) break;
            Value __5439 = Value{_index66};
            Value row_5440 = _entry64;
            if ((ctx.get(row_5440, Value{"edges"})).truth()) {
                {
                    const Value _table67 = ctx.get(row_5440, Value{"a"});
                    const Value _key68 = Value{"localStrip"};
                    const Value _table69 = ctx.get(row_5440, Value{"b"});
                    const Value _key70 = Value{"localStrip"};
                    const auto _values71 = Row{Value{true}, Value{true}};
                    ctx.set(_table69, _key70, _values71[1]);
                    ctx.set(_table67, _key68, _values71[0]);
                }
            }
            if ((ctx.get(row_5440, Value{"authored"})).truth()) {
                put(ctx, { row_5440, Value{"passes"}, LOCAL_PASSES_5396->value });
                put(ctx, { row_5440, Value{"combined"}, ctx.get(row_5440, Value{"strength"}) });
            }
            else if ((ctx.get(ctx.get(row_5440, Value{"a"}), Value{"planeLinked"})).truth()) {
                put(ctx, { plan_5412, Value{"passes"}, PLANE_PASSES_5397->value });
                put(ctx, { row_5440, Value{"passes"}, PLANE_PASSES_5397->value });
                if ((PLANE_PASSES_5397->value == Value{2.0})) {
                    put(ctx, { row_5440, Value{"combined"}, Value{(1.0 - std::pow((1.0 - (ctx.get(row_5440, Value{"strength"})).number()), (16.0 / (PLANE_PASSES_5397->value).number())))} });
                }
                else {
                    put(ctx, { row_5440, Value{"combined"}, Value{std::min(.62, (2.0 * (1.0 - std::pow((1.0 - ((ctx.get(row_5440, Value{"strength"})).number() / 2.0)), (16.0 / (PLANE_PASSES_5397->value).number())))))} });
                }
            }
            else {
                put(ctx, { row_5440, Value{"passes"}, LOCAL_PASSES_5396->value });
                put(ctx, { row_5440, Value{"combined"}, Value{std::min(.62, (2.0 * (1.0 - std::pow((1.0 - ((ctx.get(row_5440, Value{"strength"})).number() / 2.0)), (16.0 / (LOCAL_PASSES_5396->value).number())))))} });
            }
        }
    }
    {
        const Value _table73 = ctx.get(p_5399, Value{"stripRows"});
        for (int _index74 = 1;; ++_index74) {
            const Value _entry72 = ctx.get(_table73, Value{_index74});
            if (_entry72.isNil()) break;
            Value __5441 = Value{_index74};
            Value row_5442 = _entry72;
            {
                const Value _table75 = row_5442;
                const Value _key76 = Value{"tx"};
                const Value _table77 = row_5442;
                const Value _key78 = Value{"ty"};
                const Value _table79 = row_5442;
                const Value _key80 = Value{"tz"};
                const Value _table81 = row_5442;
                const Value _key82 = Value{"wx"};
                const Value _table83 = row_5442;
                const Value _key84 = Value{"wy"};
                const Value _table85 = row_5442;
                const Value _key86 = Value{"wz"};
                const auto _values87 = stripAxes_7665_290(ctx, Row{ctx.get(rest_5402, ctx.get(row_5442, Value{5.0})), ctx.get(rest_5402, ctx.get(row_5442, Value{6.0})), ctx.get(rest_5402, ctx.get(row_5442, Value{7.0})), ctx.get(rest_5402, ctx.get(row_5442, Value{8.0})), Value{0.0}, Value{1.0}, Value{0.0}}, sqrt_4307);
                ctx.set(_table85, _key86, _values87[5]);
                ctx.set(_table83, _key84, _values87[4]);
                ctx.set(_table81, _key82, _values87[3]);
                ctx.set(_table79, _key80, _values87[2]);
                ctx.set(_table77, _key78, _values87[1]);
                ctx.set(_table75, _key76, _values87[0]);
            }
        }
    }
    return Row{plan_5412};
}

// IAS reference, line 8891
Row localFrame_8891_328(Context& ctx, const Row& args) {
    Value out_5444 = args[0];
    Value inv_5445 = args[1];
    Value base_5446 = args[2];
    Value prior_5447 = args[3];
    {
        const Value _table1 = out_5444;
        const Value _key2 = Value{1.0};
        const Value _table3 = out_5444;
        const Value _key4 = Value{2.0};
        const Value _table5 = out_5444;
        const Value _key6 = Value{3.0};
        const auto _values7 = rotate_7252_256(ctx, Row{inv_5445, Value{((ctx.get(prior_5447, Value{1.0})).number() - (ctx.get(base_5446, Value{1.0})).number())}, Value{((ctx.get(prior_5447, Value{2.0})).number() - (ctx.get(base_5446, Value{2.0})).number())}, Value{((ctx.get(prior_5447, Value{3.0})).number() - (ctx.get(base_5446, Value{3.0})).number())}});
        ctx.set(_table5, _key6, _values7[2]);
        ctx.set(_table3, _key4, _values7[1]);
        ctx.set(_table1, _key2, _values7[0]);
    }
    multiply_7278_260(ctx, Row{out_5444, ctx.get(inv_5445, Value{4.0}), ctx.get(inv_5445, Value{5.0}), ctx.get(inv_5445, Value{6.0}), ctx.get(inv_5445, Value{7.0}), prior_5447});
    return {};
}

// IAS reference, line 8898
Row fitCone_8898_329(Context& ctx, const Row& args, Cell* sqrt_4307) {
    Value x_5449 = args[0];
    Value y_5450 = args[1];
    Value z_5451 = args[2];
    Value px_5452 = args[3];
    Value py_5453 = args[4];
    Value pz_5454 = args[5];
    Value dx_5455 = args[6];
    Value dy_5456 = args[7];
    Value dz_5457 = args[8];
    Value length_5458 = args[9];
    Value j_5459 = args[10];
    const auto _values1 = Row{Value{((x_5449).number() - (px_5452).number())}, Value{((y_5450).number() - (py_5453).number())}, Value{((z_5451).number() - (pz_5454).number())}};
    Value ax_5460 = _values1[0];
    Value ay_5461 = _values1[1];
    Value az_5462 = _values1[2];
    Value distance_5463 = Value{((((ax_5460).number() * (ax_5460).number()) + ((ay_5461).number() * (ay_5461).number())) + ((az_5462).number() * (az_5462).number()))};
    if ((distance_5463 < Value{1e-14})) {
        {
            const auto _values2 = Row{dx_5455, dy_5456, dz_5457};
            az_5462 = _values2[2];
            ay_5461 = _values2[1];
            ax_5460 = _values2[0];
        }
    }
    else {
        Value inv_5464 = Value{(1.0 / std::sqrt((distance_5463).number()))};
        {
            const auto _values3 = Row{Value{((ax_5460).number() * (inv_5464).number())}, Value{((ay_5461).number() * (inv_5464).number())}, Value{((az_5462).number() * (inv_5464).number())}};
            az_5462 = _values3[2];
            ay_5461 = _values3[1];
            ax_5460 = _values3[0];
        }
    }
    Value cosine_5465 = ctx.get(j_5459, Value{4.0});
    if ((cosine_5465 <= Value{(-1.0)})) {
        return Row{Value{((px_5452).number() + ((ax_5460).number() * (length_5458).number()))}, Value{((py_5453).number() + ((ay_5461).number() * (length_5458).number()))}, Value{((pz_5454).number() + ((az_5462).number() * (length_5458).number()))}};
    }
    Value dot_5466 = Value{((((dx_5455).number() * (ax_5460).number()) + ((dy_5456).number() * (ay_5461).number())) + ((dz_5457).number() * (az_5462).number()))};
    if (((dot_5466 < cosine_5465) || (Value{1.0} < cosine_5465))) {
        if ((dot_5466 < Value{(-1.0)})) {
            dot_5466 = Value{(-1.0)};
        }
        else if ((Value{1.0} < dot_5466)) {
            dot_5466 = Value{1.0};
        }
        const auto _values4 = Row{Value{((ax_5460).number() - ((dx_5455).number() * (dot_5466).number()))}, Value{((ay_5461).number() - ((dy_5456).number() * (dot_5466).number()))}, Value{((az_5462).number() - ((dz_5457).number() * (dot_5466).number()))}};
        Value tx_5467 = _values4[0];
        Value ty_5468 = _values4[1];
        Value tz_5469 = _values4[2];
        Value d_5470 = Value{((((tx_5467).number() * (tx_5467).number()) + ((ty_5468).number() * (ty_5468).number())) + ((tz_5469).number() * (tz_5469).number()))};
        if ((d_5470 < Value{1e-14})) {
            {
                const auto _values5 = Row{dx_5455, dy_5456, dz_5457};
                az_5462 = _values5[2];
                ay_5461 = _values5[1];
                ax_5460 = _values5[0];
            }
        }
        else {
            Value inv_5471 = Value{(1.0 / std::sqrt((d_5470).number()))};
            Value sine_5472 = ctx.get(j_5459, Value{5.0});
            {
                const auto _values6 = Row{Value{(((dx_5455).number() * (cosine_5465).number()) + (((tx_5467).number() * (inv_5471).number()) * (sine_5472).number()))}, Value{(((dy_5456).number() * (cosine_5465).number()) + (((ty_5468).number() * (inv_5471).number()) * (sine_5472).number()))}, Value{(((dz_5457).number() * (cosine_5465).number()) + (((tz_5469).number() * (inv_5471).number()) * (sine_5472).number()))}};
                az_5462 = _values6[2];
                ay_5461 = _values6[1];
                ax_5460 = _values6[0];
            }
        }
    }
    return Row{Value{((px_5452).number() + ((ax_5460).number() * (length_5458).number()))}, Value{((py_5453).number() + ((ay_5461).number() * (length_5458).number()))}, Value{((pz_5454).number() + ((az_5462).number() * (length_5458).number()))}};
}

// IAS reference, line 8928
Row pointBounds_8928_330(Context& ctx, const Row& args, Cell* min_4309, Cell* max_4308) {
    Value c_5474 = args[0];
    Value r_5475 = args[1];
    if (((ctx.get(c_5474, Value{9.0}) == Value{2.0}) || (ctx.get(c_5474, Value{"inside"})).truth())) {
        {
            const Value _table1 = c_5474;
            const Value _key2 = Value{10.0};
            const Value _table3 = c_5474;
            const Value _key4 = Value{11.0};
            const Value _table5 = c_5474;
            const Value _key6 = Value{12.0};
            const auto _values7 = Row{Value{(-std::numeric_limits<double>::infinity())}, Value{(-std::numeric_limits<double>::infinity())}, Value{(-std::numeric_limits<double>::infinity())}};
            ctx.set(_table5, _key6, _values7[2]);
            ctx.set(_table3, _key4, _values7[1]);
            ctx.set(_table1, _key2, _values7[0]);
        }
        {
            const Value _table8 = c_5474;
            const Value _key9 = Value{13.0};
            const Value _table10 = c_5474;
            const Value _key11 = Value{14.0};
            const Value _table12 = c_5474;
            const Value _key13 = Value{15.0};
            const auto _values14 = Row{Value{std::numeric_limits<double>::infinity()}, Value{std::numeric_limits<double>::infinity()}, Value{std::numeric_limits<double>::infinity()}};
            ctx.set(_table12, _key13, _values14[2]);
            ctx.set(_table10, _key11, _values14[1]);
            ctx.set(_table8, _key9, _values14[0]);
        }
    }
    else {
        const auto _values15 = Row{ctx.get(c_5474, Value{1.0}), ctx.get(c_5474, Value{2.0}), ctx.get(c_5474, Value{3.0})};
        Value x_5476 = _values15[0];
        Value y_5477 = _values15[1];
        Value z_5478 = _values15[2];
        const auto _values16 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
        Value u_5479 = _values16[0];
        Value v_5480 = _values16[1];
        Value w_5481 = _values16[2];
        if ((Value{0.0} < ctx.get(c_5474, Value{7.0}))) {
            {
                const auto _values17 = Row{ctx.get(c_5474, Value{4.0}), ctx.get(c_5474, Value{5.0}), ctx.get(c_5474, Value{6.0})};
                w_5481 = _values17[2];
                v_5480 = _values17[1];
                u_5479 = _values17[0];
            }
        }
        {
            const Value _table18 = c_5474;
            const Value _key19 = Value{10.0};
            const Value _table20 = c_5474;
            const Value _key21 = Value{13.0};
            const auto _values22 = Row{Value{(std::min((x_5476).number(), ((x_5476).number() + (u_5479).number())) - (r_5475).number())}, Value{(std::max((x_5476).number(), ((x_5476).number() + (u_5479).number())) + (r_5475).number())}};
            ctx.set(_table20, _key21, _values22[1]);
            ctx.set(_table18, _key19, _values22[0]);
        }
        {
            const Value _table23 = c_5474;
            const Value _key24 = Value{11.0};
            const Value _table25 = c_5474;
            const Value _key26 = Value{14.0};
            const auto _values27 = Row{Value{(std::min((y_5477).number(), ((y_5477).number() + (v_5480).number())) - (r_5475).number())}, Value{(std::max((y_5477).number(), ((y_5477).number() + (v_5480).number())) + (r_5475).number())}};
            ctx.set(_table25, _key26, _values27[1]);
            ctx.set(_table23, _key24, _values27[0]);
        }
        {
            const Value _table28 = c_5474;
            const Value _key29 = Value{12.0};
            const Value _table30 = c_5474;
            const Value _key31 = Value{15.0};
            const auto _values32 = Row{Value{(std::min((z_5478).number(), ((z_5478).number() + (w_5481).number())) - (r_5475).number())}, Value{(std::max((z_5478).number(), ((z_5478).number() + (w_5481).number())) + (r_5475).number())}};
            ctx.set(_table30, _key31, _values32[1]);
            ctx.set(_table28, _key29, _values32[0]);
        }
    }
    return {};
}

// IAS reference, line 8942
Row staticPoints_8942_331(Context& ctx, const Row& args, Cell* fitCone_5448, Cell* sqrt_4307, Cell* max_4308, Cell* min_4309, Cell* atan2_2) {
    Value k_5483 = args[0];
    Value x_5484 = args[1];
    Value y_5485 = args[2];
    Value z_5486 = args[3];
    Value px_5487 = args[4];
    Value py_5488 = args[5];
    Value pz_5489 = args[6];
    Value dx_5490 = args[7];
    Value dy_5491 = args[8];
    Value dz_5492 = args[9];
    Value budget_5493 = args[10];
    Value contacts_5494 = ctx.get(k_5483, Value{"contacts"});
    {
        double _index1 = 1.0;
        const double _limit2 = (budget_5493).number();
        for (; _index1 <= _limit2; ++_index1) {
            Value iteration_5495 = Value{_index1};
            const auto _values4 = Row{x_5484, y_5485, z_5486};
            Value xx_5496 = _values4[0];
            Value yy_5497 = _values4[1];
            Value zz_5498 = _values4[2];
            {
                double _index5 = 1.0;
                const double _limit6 = static_cast<double>(ctx.length(contacts_5494));
                for (; _index5 <= _limit6; ++_index5) {
                    Value i_5499 = Value{_index5};
                    Value row_5500 = ctx.get(contacts_5494, i_5499);
                    Value c_5501 = ctx.get(row_5500, Value{1.0});
                    if (((((((ctx.get(c_5501, Value{10.0}) < xx_5496) && (xx_5496 < ctx.get(c_5501, Value{13.0}))) && (ctx.get(c_5501, Value{12.0}) < zz_5498)) && (zz_5498 < ctx.get(c_5501, Value{15.0}))) && (ctx.get(c_5501, Value{11.0}) < yy_5497)) && (yy_5497 < ctx.get(c_5501, Value{14.0})))) {
                        if ((ctx.get(c_5501, Value{9.0}) == Value{2.0})) {
                            Value push_5502 = Value{((ctx.get(row_5500, Value{2.0})).number() - (((((xx_5496).number() - (ctx.get(c_5501, Value{1.0})).number()) * (ctx.get(c_5501, Value{4.0})).number()) + (((yy_5497).number() - (ctx.get(c_5501, Value{2.0})).number()) * (ctx.get(c_5501, Value{5.0})).number())) + (((zz_5498).number() - (ctx.get(c_5501, Value{3.0})).number()) * (ctx.get(c_5501, Value{6.0})).number())))};
                            if ((Value{0.0} < push_5502)) {
                                {
                                    const auto _values8 = Row{Value{((xx_5496).number() + ((push_5502).number() * (ctx.get(c_5501, Value{4.0})).number()))}, Value{((yy_5497).number() + ((push_5502).number() * (ctx.get(c_5501, Value{5.0})).number()))}, Value{((zz_5498).number() + ((push_5502).number() * (ctx.get(c_5501, Value{6.0})).number()))}};
                                    zz_5498 = _values8[2];
                                    yy_5497 = _values8[1];
                                    xx_5496 = _values8[0];
                                }
                            }
                        }
                        else {
                            const auto _values9 = Row{Value{((xx_5496).number() - (ctx.get(c_5501, Value{1.0})).number())}, Value{((yy_5497).number() - (ctx.get(c_5501, Value{2.0})).number())}, Value{((zz_5498).number() - (ctx.get(c_5501, Value{3.0})).number())}};
                            Value a_5503 = _values9[0];
                            Value b_5504 = _values9[1];
                            Value d_5505 = _values9[2];
                            Value t_5506 = Value{(((((a_5503).number() * (ctx.get(c_5501, Value{4.0})).number()) + ((b_5504).number() * (ctx.get(c_5501, Value{5.0})).number())) + ((d_5505).number() * (ctx.get(c_5501, Value{6.0})).number())) * (ctx.get(c_5501, Value{7.0})).number())};
                            if ((t_5506 < Value{0.0})) {
                                t_5506 = Value{0.0};
                            }
                            else if ((Value{1.0} < t_5506)) {
                                t_5506 = Value{1.0};
                            }
                            {
                                const auto _values10 = Row{Value{((a_5503).number() - ((ctx.get(c_5501, Value{4.0})).number() * (t_5506).number()))}, Value{((b_5504).number() - ((ctx.get(c_5501, Value{5.0})).number() * (t_5506).number()))}, Value{((d_5505).number() - ((ctx.get(c_5501, Value{6.0})).number() * (t_5506).number()))}};
                                d_5505 = _values10[2];
                                b_5504 = _values10[1];
                                a_5503 = _values10[0];
                            }
                            Value d2_5507 = Value{((((a_5503).number() * (a_5503).number()) + ((b_5504).number() * (b_5504).number())) + ((d_5505).number() * (d_5505).number()))};
                            if ((((ctx.get(row_5500, Value{"inside"})).truth() && (ctx.get(row_5500, Value{3.0}) < d2_5507)) || (!((ctx.get(row_5500, Value{"inside"})).truth()) && (d2_5507 < ctx.get(row_5500, Value{3.0}))))) {
                                const auto _values11 = direction_7261_258(ctx, Row{a_5503, b_5504, d_5505, dx_5490, dy_5491, dz_5492}, sqrt_4307);
                                Value u_5508 = _values11[0];
                                Value v_5509 = _values11[1];
                                Value w_5510 = _values11[2];
                                Value r_5511 = ctx.get(row_5500, Value{2.0});
                                {
                                    const auto _values12 = Row{Value{(((xx_5496).number() - (a_5503).number()) + ((u_5508).number() * (r_5511).number()))}, Value{(((yy_5497).number() - (b_5504).number()) + ((v_5509).number() * (r_5511).number()))}, Value{(((zz_5498).number() - (d_5505).number()) + ((w_5510).number() * (r_5511).number()))}};
                                    zz_5498 = _values12[2];
                                    yy_5497 = _values12[1];
                                    xx_5496 = _values12[0];
                                }
                            }
                        }
                    }
                }
            }
            if ((((xx_5496 == x_5484) && (yy_5497 == y_5485)) && (zz_5498 == z_5486))) {
                break;
            }
            if ((Value{((std::abs(((xx_5496).number() - (x_5484).number())) + std::abs(((yy_5497).number() - (y_5485).number()))) + std::abs(((zz_5498).number() - (z_5486).number())))} < Value{1e-6})) {
                break;
            }
            Value ax_5512 = Value{};
            Value ay_5513 = Value{};
            Value az_5514 = Value{};
            if ((ctx.get(k_5483, Value{"axis"})).truth()) {
                {
                    const auto _values13 = constrain_8194_309(ctx, Row{xx_5496, yy_5497, zz_5498, px_5487, py_5488, pz_5489, dx_5490, dy_5491, dz_5492, ctx.get(k_5483, Value{"len"}), ctx.get(k_5483, Value{"joint"}), ctx.get(k_5483, Value{"axis"})}, max_4308, min_4309, sqrt_4307, atan2_2);
                    az_5514 = _values13[2];
                    ay_5513 = _values13[1];
                    ax_5512 = _values13[0];
                }
            }
            else {
                {
                    const auto _values14 = call(ctx, { fitCone_5448->value, Row{xx_5496, yy_5497, zz_5498, px_5487, py_5488, pz_5489, dx_5490, dy_5491, dz_5492, ctx.get(k_5483, Value{"len"}), ctx.get(k_5483, Value{"joint"})} });
                    az_5514 = _values14[2];
                    ay_5513 = _values14[1];
                    ax_5512 = _values14[0];
                }
            }
            if ((((ax_5512 == x_5484) && (ay_5513 == y_5485)) && (az_5514 == z_5486))) {
                break;
            }
            {
                const auto _values15 = Row{ax_5512, ay_5513, az_5514};
                z_5486 = _values15[2];
                y_5485 = _values15[1];
                x_5484 = _values15[0];
            }
        }
    }
    return Row{x_5484, y_5485, z_5486};
}

// IAS reference, line 8988
Row cacheRotation_8988_332(Context& ctx, const Row& args) {
    Value q_5516 = args[0];
    const auto _values1 = Row{ctx.get(q_5516, Value{4.0}), ctx.get(q_5516, Value{5.0}), ctx.get(q_5516, Value{6.0}), ctx.get(q_5516, Value{7.0})};
    Value x_5517 = _values1[0];
    Value y_5518 = _values1[1];
    Value z_5519 = _values1[2];
    Value w_5520 = _values1[3];
    {
        const Value _table2 = q_5516;
        const Value _key3 = Value{8.0};
        const Value _table4 = q_5516;
        const Value _key5 = Value{9.0};
        const Value _table6 = q_5516;
        const Value _key7 = Value{10.0};
        const auto _values8 = Row{Value{(1.0 - (2.0 * (((y_5518).number() * (y_5518).number()) + ((z_5519).number() * (z_5519).number()))))}, Value{(2.0 * (((x_5517).number() * (y_5518).number()) - ((w_5520).number() * (z_5519).number())))}, Value{(2.0 * (((x_5517).number() * (z_5519).number()) + ((w_5520).number() * (y_5518).number())))}};
        ctx.set(_table6, _key7, _values8[2]);
        ctx.set(_table4, _key5, _values8[1]);
        ctx.set(_table2, _key3, _values8[0]);
    }
    {
        const Value _table9 = q_5516;
        const Value _key10 = Value{11.0};
        const Value _table11 = q_5516;
        const Value _key12 = Value{12.0};
        const Value _table13 = q_5516;
        const Value _key14 = Value{13.0};
        const auto _values15 = Row{Value{(2.0 * (((x_5517).number() * (y_5518).number()) + ((w_5520).number() * (z_5519).number())))}, Value{(1.0 - (2.0 * (((x_5517).number() * (x_5517).number()) + ((z_5519).number() * (z_5519).number()))))}, Value{(2.0 * (((y_5518).number() * (z_5519).number()) - ((w_5520).number() * (x_5517).number())))}};
        ctx.set(_table13, _key14, _values15[2]);
        ctx.set(_table11, _key12, _values15[1]);
        ctx.set(_table9, _key10, _values15[0]);
    }
    {
        const Value _table16 = q_5516;
        const Value _key17 = Value{14.0};
        const Value _table18 = q_5516;
        const Value _key19 = Value{15.0};
        const Value _table20 = q_5516;
        const Value _key21 = Value{16.0};
        const auto _values22 = Row{Value{(2.0 * (((x_5517).number() * (z_5519).number()) - ((w_5520).number() * (y_5518).number())))}, Value{(2.0 * (((y_5518).number() * (z_5519).number()) + ((w_5520).number() * (x_5517).number())))}, Value{(1.0 - (2.0 * (((x_5517).number() * (x_5517).number()) + ((y_5518).number() * (y_5518).number()))))}};
        ctx.set(_table20, _key21, _values22[2]);
        ctx.set(_table18, _key19, _values22[1]);
        ctx.set(_table16, _key17, _values22[0]);
    }
    return {};
}

// IAS reference, line 8995
Row simulateLocal_8995_333(Context& ctx, const Row& args, Cell* unpack_1, Cell* fitCone_5448, Cell* staticPoints_5482, Cell* sqrt_4307) {
    Value states_5522 = args[0];
    Value plan_5523 = args[1];
    Value output_5524 = args[2];
    Value ch_5525 = ctx.get(states_5522, Value{"chain"});
    Value force_5526 = ctx.get(ch_5525, Value{"force"});
    const auto _values1 = rotate_7252_256(ctx, Row{ctx.get(plan_5523, Value{"inv"}), ctx.get(force_5526, Value{1.0}), ctx.get(force_5526, Value{2.0}), ctx.get(force_5526, Value{3.0})});
    Value fx_5527 = _values1[0];
    Value fy_5528 = _values1[1];
    Value fz_5529 = _values1[2];
    const auto _values2 = Row{ctx.get(plan_5523, Value{"a"}), ctx.get(plan_5523, Value{"b"})};
    Value a_5530 = _values2[0];
    Value b_5531 = _values2[1];
    const auto _values3 = call(ctx, { unpack_1->value, Row{a_5530, Value{8.0}, Value{16.0}} });
    Value a1_5532 = _values3[0];
    Value a2_5533 = _values3[1];
    Value a3_5534 = _values3[2];
    Value a4_5535 = _values3[3];
    Value a5_5536 = _values3[4];
    Value a6_5537 = _values3[5];
    Value a7_5538 = _values3[6];
    Value a8_5539 = _values3[7];
    Value a9_5540 = _values3[8];
    const auto _values4 = call(ctx, { unpack_1->value, Row{b_5531, Value{8.0}, Value{16.0}} });
    Value b1_5541 = _values4[0];
    Value b2_5542 = _values4[1];
    Value b3_5543 = _values4[2];
    Value b4_5544 = _values4[3];
    Value b5_5545 = _values4[4];
    Value b6_5546 = _values4[5];
    Value b7_5547 = _values4[6];
    Value b8_5548 = _values4[7];
    Value b9_5549 = _values4[8];
    const auto _values5 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
    Value px_5550 = _values5[0];
    Value py_5551 = _values5[1];
    Value pz_5552 = _values5[2];
    const auto _values6 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
    Value ax_5553 = _values6[0];
    Value ay_5554 = _values6[1];
    Value az_5555 = _values6[2];
    Value parent_5556 = ctx.get(states_5522, Value{1.0});
    Value q_5557 = ctx.get(plan_5523, Value{"rigid"});
    {
        const Value _table7 = q_5557;
        const Value _key8 = Value{4.0};
        const Value _table9 = q_5557;
        const Value _key10 = Value{5.0};
        const Value _table11 = q_5557;
        const Value _key12 = Value{6.0};
        const Value _table13 = q_5557;
        const Value _key14 = Value{7.0};
        const auto _values15 = Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}};
        ctx.set(_table13, _key14, _values15[3]);
        ctx.set(_table11, _key12, _values15[2]);
        ctx.set(_table9, _key10, _values15[1]);
        ctx.set(_table7, _key8, _values15[0]);
    }
    {
        double _index16 = 2.0;
        const double _limit17 = static_cast<double>(ctx.length(states_5522));
        for (; _index16 <= _limit17; ++_index16) {
            Value n_5558 = Value{_index16};
            Value k_5559 = ctx.get(states_5522, n_5558);
            Value j_5560 = ctx.get(k_5559, Value{"joint"});
            const auto _values19 = Row{ctx.get(k_5559, Value{1.0}), ctx.get(k_5559, Value{2.0}), ctx.get(k_5559, Value{3.0})};
            Value x_5561 = _values19[0];
            Value y_5562 = _values19[1];
            Value z_5563 = _values19[2];
            const auto _values20 = Row{ctx.get(k_5559, Value{"ux"}), ctx.get(k_5559, Value{"uy"}), ctx.get(k_5559, Value{"uz"})};
            Value ux_5564 = _values20[0];
            Value uy_5565 = _values20[1];
            Value uz_5566 = _values20[2];
            Value length_5567 = ctx.get(k_5559, Value{"len"});
            const auto _values21 = rotate_7252_256(ctx, Row{q_5557, ux_5564, uy_5565, uz_5566});
            Value dx_5568 = _values21[0];
            Value dy_5569 = _values21[1];
            Value dz_5570 = _values21[2];
            {
                Value r_5571 = ctx.get(k_5559, Value{"rest"});
                const auto _values22 = Row{ctx.get(j_5560, Value{3.0}), ctx.get(j_5560, Value{2.0})};
                Value d_5572 = _values22[0];
                Value h_5573 = _values22[1];
                Value inertia_5574 = Value{(1.0 - (d_5572).number())};
                const auto _values23 = Row{Value{(((x_5561).number() * (2.0 - (d_5572).number())) - ((ctx.get(r_5571, Value{1.0})).number() * (d_5572).number()))}, Value{(((y_5562).number() * (2.0 - (d_5572).number())) - ((ctx.get(r_5571, Value{2.0})).number() * (d_5572).number()))}, Value{(((z_5563).number() * (2.0 - (d_5572).number())) - ((ctx.get(r_5571, Value{3.0})).number() * (d_5572).number()))}};
                Value tx_5575 = _values23[0];
                Value ty_5576 = _values23[1];
                Value tz_5577 = _values23[2];
                const auto _values24 = Row{Value{((((a1_5532).number() * (tx_5575).number()) + ((a2_5533).number() * (ty_5576).number())) + ((a3_5534).number() * (tz_5577).number()))}, Value{((((a4_5535).number() * (tx_5575).number()) + ((a5_5536).number() * (ty_5576).number())) + ((a6_5537).number() * (tz_5577).number()))}, Value{((((a7_5538).number() * (tx_5575).number()) + ((a8_5539).number() * (ty_5576).number())) + ((a9_5540).number() * (tz_5577).number()))}};
                Value u_5578 = _values24[0];
                Value v_5579 = _values24[1];
                Value w_5580 = _values24[2];
                const auto _values25 = Row{ctx.get(k_5559, Value{4.0}), ctx.get(k_5559, Value{5.0}), ctx.get(k_5559, Value{6.0})};
                Value bx_5581 = _values25[0];
                Value by_5582 = _values25[1];
                Value bz_5583 = _values25[2];
                const auto _values26 = Row{Value{((((b1_5541).number() * (bx_5581).number()) + ((b2_5542).number() * (by_5582).number())) + ((b3_5543).number() * (bz_5583).number()))}, Value{((((b4_5544).number() * (bx_5581).number()) + ((b5_5545).number() * (by_5582).number())) + ((b6_5546).number() * (bz_5583).number()))}, Value{((((b7_5547).number() * (bx_5581).number()) + ((b8_5548).number() * (by_5582).number())) + ((b9_5549).number() * (bz_5583).number()))}};
                Value sx_5584 = _values26[0];
                Value sy_5585 = _values26[1];
                Value sz_5586 = _values26[2];
                const auto _values27 = Row{ctx.get(r_5571, Value{1.0}), ctx.get(r_5571, Value{2.0}), ctx.get(r_5571, Value{3.0})};
                Value gx_5587 = _values27[0];
                Value gy_5588 = _values27[1];
                Value gz_5589 = _values27[2];
                if ((ctx.get(ch_5525, Value{"bend"})).truth()) {
                    {
                        const auto _values28 = Row{Value{((ax_5553).number() + ((dx_5568).number() * (length_5567).number()))}, Value{((ay_5554).number() + ((dy_5569).number() * (length_5567).number()))}, Value{((az_5555).number() + ((dz_5570).number() * (length_5567).number()))}};
                        gz_5589 = _values28[2];
                        gy_5588 = _values28[1];
                        gx_5587 = _values28[0];
                    }
                }
                {
                    const Value _table29 = k_5559;
                    const Value _key30 = Value{4.0};
                    const Value _table31 = k_5559;
                    const Value _key32 = Value{5.0};
                    const Value _table33 = k_5559;
                    const Value _key34 = Value{6.0};
                    const auto _values35 = Row{x_5561, y_5562, z_5563};
                    ctx.set(_table33, _key34, _values35[2]);
                    ctx.set(_table31, _key32, _values35[1]);
                    ctx.set(_table29, _key30, _values35[0]);
                }
                {
                    const auto _values36 = Row{Value{((((a1_5532).number() * (x_5561).number()) + ((a2_5533).number() * (y_5562).number())) + ((a3_5534).number() * (z_5563).number()))}, Value{((((a4_5535).number() * (x_5561).number()) + ((a5_5536).number() * (y_5562).number())) + ((a6_5537).number() * (z_5563).number()))}, Value{((((a7_5538).number() * (x_5561).number()) + ((a8_5539).number() * (y_5562).number())) + ((a9_5540).number() * (z_5563).number()))}};
                    az_5555 = _values36[2];
                    ay_5554 = _values36[1];
                    ax_5553 = _values36[0];
                }
                x_5561 = Value{((((u_5578).number() + ((inertia_5574).number() * (((2.0 * (ctx.get(a_5530, Value{1.0})).number()) - (ctx.get(b_5531, Value{1.0})).number()) - (sx_5584).number()))) + ((d_5572).number() * (ctx.get(r_5571, Value{1.0})).number())) + (fx_5527).number())};
                y_5562 = Value{((((v_5579).number() + ((inertia_5574).number() * (((2.0 * (ctx.get(a_5530, Value{2.0})).number()) - (ctx.get(b_5531, Value{2.0})).number()) - (sy_5585).number()))) + ((d_5572).number() * (ctx.get(r_5571, Value{2.0})).number())) + (fy_5528).number())};
                z_5563 = Value{((((w_5580).number() + ((inertia_5574).number() * (((2.0 * (ctx.get(a_5530, Value{3.0})).number()) - (ctx.get(b_5531, Value{3.0})).number()) - (sz_5586).number()))) + ((d_5572).number() * (ctx.get(r_5571, Value{3.0})).number())) + (fz_5529).number())};
                {
                    const auto _values37 = Row{Value{((x_5561).number() + (((gx_5587).number() - (x_5561).number()) * (h_5573).number()))}, Value{((y_5562).number() + (((gy_5588).number() - (y_5562).number()) * (h_5573).number()))}, Value{((z_5563).number() + (((gz_5589).number() - (z_5563).number()) * (h_5573).number()))}};
                    z_5563 = _values37[2];
                    y_5562 = _values37[1];
                    x_5561 = _values37[0];
                }
            }
            if ((ctx.get(k_5559, Value{"rx"})).truth()) {
                {
                    const auto _values38 = rotate_7252_256(ctx, Row{q_5557, ctx.get(k_5559, Value{"rx"}), ctx.get(k_5559, Value{"ry"}), ctx.get(k_5559, Value{"rz"})});
                    dz_5570 = _values38[2];
                    dy_5569 = _values38[1];
                    dx_5568 = _values38[0];
                }
                {
                    const auto _values39 = direction_7261_258(ctx, Row{dx_5568, dy_5569, dz_5570, ux_5564, uy_5565, uz_5566}, sqrt_4307);
                    dz_5570 = _values39[2];
                    dy_5569 = _values39[1];
                    dx_5568 = _values39[0];
                }
            }
            {
                const auto _values40 = call(ctx, { fitCone_5448->value, Row{x_5561, y_5562, z_5563, px_5550, py_5551, pz_5552, dx_5568, dy_5569, dz_5570, length_5567, j_5560} });
                z_5563 = _values40[2];
                y_5562 = _values40[1];
                x_5561 = _values40[0];
            }
            if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(k_5559, Value{"contacts"})))})) {
                {
                    const auto _values41 = call(ctx, { staticPoints_5482->value, Row{k_5559, x_5561, y_5562, z_5563, px_5550, py_5551, pz_5552, dx_5568, dy_5569, dz_5570, Value{8.0}} });
                    z_5563 = _values41[2];
                    y_5562 = _values41[1];
                    x_5561 = _values41[0];
                }
            }
            {
                const Value _table42 = k_5559;
                const Value _key43 = Value{1.0};
                const Value _table44 = k_5559;
                const Value _key45 = Value{2.0};
                const Value _table46 = k_5559;
                const Value _key47 = Value{3.0};
                const auto _values48 = Row{x_5561, y_5562, z_5563};
                ctx.set(_table46, _key47, _values48[2]);
                ctx.set(_table44, _key45, _values48[1]);
                ctx.set(_table42, _key43, _values48[0]);
            }
            Value i_5590 = Value{};
            Value jj_5591 = Value{};
            Value l_5592 = Value{};
            Value w_5593 = Value{};
            if ((((ctx.get(ch_5525, Value{"bend"})).truth() && (n_5558 < Value{static_cast<double>(ctx.length(states_5522))})) || ((output_5524).truth() && (Value{2.0} < n_5558)))) {
                const auto _values49 = direction_7261_258(ctx, Row{Value{((x_5561).number() - (px_5550).number())}, Value{((y_5562).number() - (py_5551).number())}, Value{((z_5563).number() - (pz_5552).number())}, ux_5564, uy_5565, uz_5566}, sqrt_4307);
                Value sx_5594 = _values49[0];
                Value sy_5595 = _values49[1];
                Value sz_5596 = _values49[2];
                {
                    const auto _values50 = swing_7267_259(ctx, Row{ux_5564, uy_5565, uz_5566, sx_5594, sy_5595, sz_5596}, sqrt_4307);
                    w_5593 = _values50[3];
                    l_5592 = _values50[2];
                    jj_5591 = _values50[1];
                    i_5590 = _values50[0];
                }
            }
            if (((ctx.get(ch_5525, Value{"bend"})).truth() && (n_5558 < Value{static_cast<double>(ctx.length(states_5522))}))) {
                {
                    const Value _table51 = q_5557;
                    const Value _key52 = Value{4.0};
                    const Value _table53 = q_5557;
                    const Value _key54 = Value{5.0};
                    const Value _table55 = q_5557;
                    const Value _key56 = Value{6.0};
                    const Value _table57 = q_5557;
                    const Value _key58 = Value{7.0};
                    const auto _values59 = Row{i_5590, jj_5591, l_5592, w_5593};
                    ctx.set(_table57, _key58, _values59[3]);
                    ctx.set(_table55, _key56, _values59[2]);
                    ctx.set(_table53, _key54, _values59[1]);
                    ctx.set(_table51, _key52, _values59[0]);
                }
            }
            if ((output_5524).truth()) {
                if ((Value{2.0} < n_5558)) {
                    Value out_5597 = ctx.get(output_5524, ctx.get(parent_5556, Value{"node"}));
                    {
                        const Value _table60 = out_5597;
                        const Value _key61 = Value{1.0};
                        const Value _table62 = out_5597;
                        const Value _key63 = Value{2.0};
                        const Value _table64 = out_5597;
                        const Value _key65 = Value{3.0};
                        const auto _values66 = Row{px_5550, py_5551, pz_5552};
                        ctx.set(_table64, _key65, _values66[2]);
                        ctx.set(_table62, _key63, _values66[1]);
                        ctx.set(_table60, _key61, _values66[0]);
                    }
                    multiply_7278_260(ctx, Row{out_5597, i_5590, jj_5591, l_5592, w_5593, ctx.get(parent_5556, Value{"rest"})});
                }
                if ((n_5558 == Value{static_cast<double>(ctx.length(states_5522))})) {
                    Value out_5598 = ctx.get(output_5524, ctx.get(k_5559, Value{"node"}));
                    {
                        const Value _table67 = out_5598;
                        const Value _key68 = Value{1.0};
                        const Value _table69 = out_5598;
                        const Value _key70 = Value{2.0};
                        const Value _table71 = out_5598;
                        const Value _key72 = Value{3.0};
                        const auto _values73 = Row{x_5561, y_5562, z_5563};
                        ctx.set(_table71, _key72, _values73[2]);
                        ctx.set(_table69, _key70, _values73[1]);
                        ctx.set(_table67, _key68, _values73[0]);
                    }
                    multiply_7278_260(ctx, Row{out_5598, Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}, ctx.get(k_5559, Value{"rest"})});
                }
            }
            {
                const auto _values74 = Row{x_5561, y_5562, z_5563};
                pz_5552 = _values74[2];
                py_5551 = _values74[1];
                px_5550 = _values74[0];
            }
            parent_5556 = k_5559;
        }
    }
    return {};
}

// IAS reference, line 9063
Row stripAxis_9063_334(Context& ctx, const Row& args, Cell* sqrt_4307) {
    Value states_5600 = args[0];
    Value n_5601 = args[1];
    Value q_5602 = args[2];
    Value k_5603 = ctx.get(states_5600, n_5601);
    const auto _values1 = Row{([&] { const Value _operand2 = ctx.get(k_5603, Value{"rx"}); return !_operand2.truth() ? ctx.get(k_5603, Value{"ux"}) : _operand2; }()), ([&] { const Value _operand3 = ctx.get(k_5603, Value{"ry"}); return !_operand3.truth() ? ctx.get(k_5603, Value{"uy"}) : _operand3; }()), ([&] { const Value _operand4 = ctx.get(k_5603, Value{"rz"}); return !_operand4.truth() ? ctx.get(k_5603, Value{"uz"}) : _operand4; }())};
    Value x_5604 = _values1[0];
    Value y_5605 = _values1[1];
    Value z_5606 = _values1[2];
    if (((Value{2.0} < n_5601) && (ctx.get(ctx.get(states_5600, Value{"chain"}), Value{"bend"})).truth())) {
        const auto _values5 = Row{ctx.get(states_5600, Value{((n_5601).number() - 1.0)}), ctx.get(states_5600, Value{((n_5601).number() - 2.0)})};
        Value p_5607 = _values5[0];
        Value b_5608 = _values5[1];
        const auto _values6 = direction_7261_258(ctx, Row{Value{((ctx.get(p_5607, Value{1.0})).number() - (ctx.get(b_5608, Value{1.0})).number())}, Value{((ctx.get(p_5607, Value{2.0})).number() - (ctx.get(b_5608, Value{2.0})).number())}, Value{((ctx.get(p_5607, Value{3.0})).number() - (ctx.get(b_5608, Value{3.0})).number())}, ctx.get(p_5607, Value{"ux"}), ctx.get(p_5607, Value{"uy"}), ctx.get(p_5607, Value{"uz"})}, sqrt_4307);
        Value dx_5609 = _values6[0];
        Value dy_5610 = _values6[1];
        Value dz_5611 = _values6[2];
        {
            const Value _table7 = q_5602;
            const Value _key8 = Value{4.0};
            const Value _table9 = q_5602;
            const Value _key10 = Value{5.0};
            const Value _table11 = q_5602;
            const Value _key12 = Value{6.0};
            const Value _table13 = q_5602;
            const Value _key14 = Value{7.0};
            const auto _values15 = swing_7267_259(ctx, Row{ctx.get(p_5607, Value{"ux"}), ctx.get(p_5607, Value{"uy"}), ctx.get(p_5607, Value{"uz"}), dx_5609, dy_5610, dz_5611}, sqrt_4307);
            ctx.set(_table13, _key14, _values15[3]);
            ctx.set(_table11, _key12, _values15[2]);
            ctx.set(_table9, _key10, _values15[1]);
            ctx.set(_table7, _key8, _values15[0]);
        }
        {
            const auto _values16 = rotate_7252_256(ctx, Row{q_5602, x_5604, y_5605, z_5606});
            z_5606 = _values16[2];
            y_5605 = _values16[1];
            x_5604 = _values16[0];
        }
    }
    return direction_7261_258(ctx, Row{x_5604, y_5605, z_5606, ctx.get(k_5603, Value{"ux"}), ctx.get(k_5603, Value{"uy"}), ctx.get(k_5603, Value{"uz"})}, sqrt_4307);
}

// IAS reference, line 9075
Row fitStrip_9075_335(Context& ctx, const Row& args, Cell* fitCone_5448, Cell* sqrt_4307, Cell* staticPoints_5482) {
    Value states_5613 = args[0];
    Value plan_5614 = args[1];
    Value budget_5615 = args[2];
    const auto _values1 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
    Value px_5616 = _values1[0];
    Value py_5617 = _values1[1];
    Value pz_5618 = _values1[2];
    {
        double _index2 = 2.0;
        const double _limit3 = static_cast<double>(ctx.length(states_5613));
        for (; _index2 <= _limit3; ++_index2) {
            Value n_5619 = Value{_index2};
            Value k_5620 = ctx.get(states_5613, n_5619);
            const auto _values5 = Row{ctx.get(k_5620, Value{1.0}), ctx.get(k_5620, Value{2.0}), ctx.get(k_5620, Value{3.0})};
            Value x_5621 = _values5[0];
            Value y_5622 = _values5[1];
            Value z_5623 = _values5[2];
            const auto _values6 = Row{Value{((x_5621).number() - (px_5616).number())}, Value{((y_5622).number() - (py_5617).number())}, Value{((z_5623).number() - (pz_5618).number())}};
            Value dx_5624 = _values6[0];
            Value dy_5625 = _values6[1];
            Value dz_5626 = _values6[2];
            Value d_5627 = Value{((((dx_5624).number() * (dx_5624).number()) + ((dy_5625).number() * (dy_5625).number())) + ((dz_5626).number() * (dz_5626).number()))};
            Value j_5628 = ctx.get(k_5620, Value{"joint"});
            Value ax_5629 = Value{};
            Value ay_5630 = Value{};
            Value az_5631 = Value{};
            if (((d_5627 < Value{1e-14}) || (Value{(-1.0)} < ctx.get(j_5628, Value{4.0})))) {
                {
                    const auto _values7 = stripAxis_9063_334(ctx, Row{states_5613, n_5619, ctx.get(plan_5614, Value{"rigid"})}, sqrt_4307);
                    az_5631 = _values7[2];
                    ay_5630 = _values7[1];
                    ax_5629 = _values7[0];
                }
                {
                    const auto _values8 = call(ctx, { fitCone_5448->value, Row{x_5621, y_5622, z_5623, px_5616, py_5617, pz_5618, ax_5629, ay_5630, az_5631, ctx.get(k_5620, Value{"len"}), j_5628} });
                    z_5623 = _values8[2];
                    y_5622 = _values8[1];
                    x_5621 = _values8[0];
                }
            }
            else {
                Value scale_5632 = Value{((ctx.get(k_5620, Value{"len"})).number() / std::sqrt((d_5627).number()))};
                {
                    const auto _values9 = Row{Value{((px_5616).number() + ((dx_5624).number() * (scale_5632).number()))}, Value{((py_5617).number() + ((dy_5625).number() * (scale_5632).number()))}, Value{((pz_5618).number() + ((dz_5626).number() * (scale_5632).number()))}};
                    z_5623 = _values9[2];
                    y_5622 = _values9[1];
                    x_5621 = _values9[0];
                }
            }
            if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(k_5620, Value{"contacts"})))})) {
                {
                    const auto _values10 = call(ctx, { staticPoints_5482->value, Row{k_5620, x_5621, y_5622, z_5623, px_5616, py_5617, pz_5618, ([&] { const Value _operand11 = ax_5629; return !_operand11.truth() ? ctx.get(k_5620, Value{"ux"}) : _operand11; }()), ([&] { const Value _operand12 = ay_5630; return !_operand12.truth() ? ctx.get(k_5620, Value{"uy"}) : _operand12; }()), ([&] { const Value _operand13 = az_5631; return !_operand13.truth() ? ctx.get(k_5620, Value{"uz"}) : _operand13; }()), budget_5615} });
                    z_5623 = _values10[2];
                    y_5622 = _values10[1];
                    x_5621 = _values10[0];
                }
            }
            {
                const Value _table14 = k_5620;
                const Value _key15 = Value{1.0};
                const Value _table16 = k_5620;
                const Value _key17 = Value{2.0};
                const Value _table18 = k_5620;
                const Value _key19 = Value{3.0};
                const auto _values20 = Row{x_5621, y_5622, z_5623};
                ctx.set(_table18, _key19, _values20[2]);
                ctx.set(_table16, _key17, _values20[1]);
                ctx.set(_table14, _key15, _values20[0]);
            }
            {
                const auto _values21 = Row{x_5621, y_5622, z_5623};
                pz_5618 = _values21[2];
                py_5617 = _values21[1];
                px_5616 = _values21[0];
            }
        }
    }
    return {};
}

// IAS reference, line 9100
Row freshLocal_9100_336(Context& ctx, const Row& args, Cell* max_4308) {
    Value p_5634 = args[0];
    Value plan_5635 = args[1];
    Value base_5636 = args[2];
    Value current_5637 = args[3];
    {
        double _index1 = 1.0;
        const double _limit2 = 7.0;
        for (; _index1 <= _limit2; ++_index1) {
            Value i_5638 = Value{_index1};
            {
                const Value _table4 = ctx.get(plan_5635, Value{"old"});
                const Value _key5 = i_5638;
                const Value _table6 = ctx.get(plan_5635, Value{"older"});
                const Value _key7 = i_5638;
                const auto _values8 = Row{ctx.get(base_5636, i_5638), ctx.get(base_5636, i_5638)};
                ctx.set(_table6, _key7, _values8[1]);
                ctx.set(_table4, _key5, _values8[0]);
            }
        }
    }
    {
        const Value _table10 = ctx.get(p_5634, Value{"chains"});
        for (int _index11 = 1;; ++_index11) {
            const Value _entry9 = ctx.get(_table10, Value{_index11});
            if (_entry9.isNil()) break;
            Value __5639 = Value{_index11};
            Value states_5640 = _entry9;
            Value first_5641 = ctx.get(states_5640, Value{1.0});
            {
                const Value _table12 = first_5641;
                const Value _key13 = Value{1.0};
                const Value _table14 = first_5641;
                const Value _key15 = Value{2.0};
                const Value _table16 = first_5641;
                const Value _key17 = Value{3.0};
                const auto _values18 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
                ctx.set(_table16, _key17, _values18[2]);
                ctx.set(_table14, _key15, _values18[1]);
                ctx.set(_table12, _key13, _values18[0]);
            }
            {
                double _index19 = 2.0;
                const double _limit20 = static_cast<double>(ctx.length(states_5640));
                for (; _index19 <= _limit20; ++_index19) {
                    Value i_5642 = Value{_index19};
                    Value k_5643 = ctx.get(states_5640, i_5642);
                    Value v_5644 = ctx.get(current_5637, ctx.get(k_5643, Value{"node"}));
                    {
                        const Value _table22 = k_5643;
                        const Value _key23 = Value{1.0};
                        const Value _table24 = k_5643;
                        const Value _key25 = Value{2.0};
                        const Value _table26 = k_5643;
                        const Value _key27 = Value{3.0};
                        const auto _values28 = Row{ctx.get(v_5644, Value{1.0}), ctx.get(v_5644, Value{2.0}), ctx.get(v_5644, Value{3.0})};
                        ctx.set(_table26, _key27, _values28[2]);
                        ctx.set(_table24, _key25, _values28[1]);
                        ctx.set(_table22, _key23, _values28[0]);
                    }
                    {
                        const Value _table29 = k_5643;
                        const Value _key30 = Value{4.0};
                        const Value _table31 = k_5643;
                        const Value _key32 = Value{5.0};
                        const Value _table33 = k_5643;
                        const Value _key34 = Value{6.0};
                        const auto _values35 = Row{ctx.get(v_5644, Value{1.0}), ctx.get(v_5644, Value{2.0}), ctx.get(v_5644, Value{3.0})};
                        ctx.set(_table33, _key34, _values35[2]);
                        ctx.set(_table31, _key32, _values35[1]);
                        ctx.set(_table29, _key30, _values35[0]);
                    }
                    {
                        const Value _table37 = ctx.get(k_5643, Value{"contacts"});
                        for (int _index38 = 1;; ++_index38) {
                            const Value _entry36 = ctx.get(_table37, Value{_index38});
                            if (_entry36.isNil()) break;
                            Value __5645 = Value{_index38};
                            Value row_5646 = _entry36;
                            Value c_5647 = ctx.get(row_5646, Value{1.0});
                            put(ctx, { c_5647, Value{"extent"}, Value{std::max((([&] { const Value _operand39 = ctx.get(c_5647, Value{"extent"}); return !_operand39.truth() ? Value{0.0} : _operand39; }())).number(), ((ctx.get(row_5646, Value{2.0})).number() + 1e-6))} });
                        }
                    }
                }
            }
        }
    }
    return {};
}

// IAS reference, line 9118
Row beginLocal_9118_337(Context& ctx, const Row& args, Cell* unpack_1, Cell* sqrt_4307, Cell* LOCAL_PASSES_5396, Cell* PLANE_PASSES_5397, Cell* min_4309, Cell* max_4308) {
    Value p_5648 = args[0];
    Value poses_5649 = args[1];
    Value current_5650 = args[2];
    Value plan_5651 = localStripPlan_8792_327(ctx, Row{p_5648}, unpack_1, sqrt_4307, LOCAL_PASSES_5396, PLANE_PASSES_5397, min_4309, max_4308)[0];
    if ((plan_5651).truth()) {
        freshLocal_9100_336(ctx, Row{p_5648, plan_5651, ctx.get(poses_5649, ctx.get(plan_5651, Value{"root"})), current_5650}, max_4308);
        put(ctx, { plan_5651, Value{"groups"}, ctx.table() });
        {
            const Value _table2 = ctx.get(ctx.get(p_5648, Value{"def"}), Value{"sources"});
            for (int _index3 = 1;; ++_index3) {
                const Value _entry1 = ctx.get(_table2, Value{_index3});
                if (_entry1.isNil()) break;
                Value i_5652 = Value{_index3};
                Value node_5653 = _entry1;
                put(ctx, { ctx.get(plan_5651, Value{"groups"}), i_5652, ([&] { auto _table4 = ctx.table(); put(ctx, { _table4, Value{1}, node_5653 }); put(ctx, { _table4, Value{"bones"}, ctx.table() }); return _table4; }()) });
            }
        }
        put(ctx, { plan_5651, Value{"spare"}, ctx.table() });
        {
            const Value _table6 = ctx.get(ctx.get(p_5648, Value{"def"}), Value{"localBones"});
            for (int _index7 = 1;; ++_index7) {
                const Value _entry5 = ctx.get(_table6, Value{_index7});
                if (_entry5.isNil()) break;
                Value __5654 = Value{_index7};
                Value bone_5655 = _entry5;
                put(ctx, { ctx.get(plan_5651, Value{"spare"}), ctx.get(bone_5655, Value{1.0}), ctx.table() });
            }
        }
    }
    return Row{plan_5651};
}

// IAS reference, line 9130
Row localStep_9130_338(Context& ctx, const Row& args, Cell* linkProjection_4608, Cell* fitStrip_5612, Cell* LOCAL_PASSES_5396, Cell* stripFrames_4704, Cell* sqrt_4307, Cell* min_4309, Cell* max_4308, Cell* unpack_1, Cell* fitCone_5448, Cell* staticPoints_5482) {
    Value p_5656 = args[0];
    Value plan_5657 = args[1];
    Value poses_5658 = args[2];
    Value output_5659 = args[3];
    Value base_5660 = ctx.get(poses_5658, ctx.get(plan_5657, Value{"root"}));
    Value inv_5661 = ctx.get(plan_5657, Value{"inv"});
    {
        const Value _table1 = inv_5661;
        const Value _key2 = Value{4.0};
        const Value _table3 = inv_5661;
        const Value _key4 = Value{5.0};
        const Value _table5 = inv_5661;
        const Value _key6 = Value{6.0};
        const Value _table7 = inv_5661;
        const Value _key8 = Value{7.0};
        const auto _values9 = Row{Value{(-(ctx.get(base_5660, Value{4.0})).number())}, Value{(-(ctx.get(base_5660, Value{5.0})).number())}, Value{(-(ctx.get(base_5660, Value{6.0})).number())}, ctx.get(base_5660, Value{7.0})};
        ctx.set(_table7, _key8, _values9[3]);
        ctx.set(_table5, _key6, _values9[2]);
        ctx.set(_table3, _key4, _values9[1]);
        ctx.set(_table1, _key2, _values9[0]);
    }
    localFrame_8891_328(ctx, Row{ctx.get(plan_5657, Value{"a"}), inv_5661, base_5660, ctx.get(plan_5657, Value{"old"})});
    localFrame_8891_328(ctx, Row{ctx.get(plan_5657, Value{"b"}), inv_5661, base_5660, ctx.get(plan_5657, Value{"older"})});
    cacheRotation_8988_332(ctx, Row{ctx.get(plan_5657, Value{"a"})});
    cacheRotation_8988_332(ctx, Row{ctx.get(plan_5657, Value{"b"})});
    {
        const Value _table10 = plan_5657;
        const Value _key11 = Value{"old"};
        const Value _table12 = plan_5657;
        const Value _key13 = Value{"older"};
        const auto _values14 = Row{ctx.get(plan_5657, Value{"older"}), ctx.get(plan_5657, Value{"old"})};
        ctx.set(_table12, _key13, _values14[1]);
        ctx.set(_table10, _key11, _values14[0]);
    }
    {
        double _index15 = 1.0;
        const double _limit16 = 7.0;
        for (; _index15 <= _limit16; ++_index15) {
            Value i_5662 = Value{_index15};
            put(ctx, { ctx.get(plan_5657, Value{"old"}), i_5662, ctx.get(base_5660, i_5662) });
        }
    }
    collider_points_7282_261(ctx, Row{p_5656, poses_5658}, sqrt_4307);
    {
        const Value _table19 = ctx.get(p_5656, Value{"cols"});
        for (int _index20 = 1;; ++_index20) {
            const Value _entry18 = ctx.get(_table19, Value{_index20});
            if (_entry18.isNil()) break;
            Value __5663 = Value{_index20};
            Value c_5664 = _entry18;
            Value r_5665 = ctx.get(c_5664, Value{"extent"});
            if ((r_5665).truth()) {
                const auto _values21 = rotate_7252_256(ctx, Row{inv_5661, Value{((ctx.get(c_5664, Value{1.0})).number() - (ctx.get(base_5660, Value{1.0})).number())}, Value{((ctx.get(c_5664, Value{2.0})).number() - (ctx.get(base_5660, Value{2.0})).number())}, Value{((ctx.get(c_5664, Value{3.0})).number() - (ctx.get(base_5660, Value{3.0})).number())}});
                Value x_5666 = _values21[0];
                Value y_5667 = _values21[1];
                Value z_5668 = _values21[2];
                const auto _values22 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
                Value u_5669 = _values22[0];
                Value v_5670 = _values22[1];
                Value w_5671 = _values22[2];
                if (((Value{0.0} < ctx.get(c_5664, Value{7.0})) || (ctx.get(c_5664, Value{9.0}) == Value{2.0}))) {
                    {
                        const auto _values23 = rotate_7252_256(ctx, Row{inv_5661, ctx.get(c_5664, Value{4.0}), ctx.get(c_5664, Value{5.0}), ctx.get(c_5664, Value{6.0})});
                        w_5671 = _values23[2];
                        v_5670 = _values23[1];
                        u_5669 = _values23[0];
                    }
                }
                {
                    const Value _table24 = c_5664;
                    const Value _key25 = Value{1.0};
                    const Value _table26 = c_5664;
                    const Value _key27 = Value{2.0};
                    const Value _table28 = c_5664;
                    const Value _key29 = Value{3.0};
                    const Value _table30 = c_5664;
                    const Value _key31 = Value{4.0};
                    const Value _table32 = c_5664;
                    const Value _key33 = Value{5.0};
                    const Value _table34 = c_5664;
                    const Value _key35 = Value{6.0};
                    const auto _values36 = Row{x_5666, y_5667, z_5668, u_5669, v_5670, w_5671};
                    ctx.set(_table34, _key35, _values36[5]);
                    ctx.set(_table32, _key33, _values36[4]);
                    ctx.set(_table30, _key31, _values36[3]);
                    ctx.set(_table28, _key29, _values36[2]);
                    ctx.set(_table26, _key27, _values36[1]);
                    ctx.set(_table24, _key25, _values36[0]);
                }
                pointBounds_8928_330(ctx, Row{c_5664, r_5665}, min_4309, max_4308);
            }
        }
    }
    {
        double _index37 = 1.0;
        const double _limit38 = static_cast<double>(ctx.length(ctx.get(p_5656, Value{"chains"})));
        for (; _index37 <= _limit38; ++_index37) {
            Value i_5672 = Value{_index37};
            Value states_5673 = ctx.get(ctx.get(p_5656, Value{"chains"}), i_5672);
            if ((ctx.get(states_5673, Value{"nativeStep"})).truth()) {
                call(ctx, { ctx.get(states_5673, Value{"nativeStep"}), Row{plan_5657, ([&] { const Value _operand40 = Value{!((ctx.get(states_5673, Value{"linked"})).truth())}; return _operand40.truth() ? output_5659 : _operand40; }())} });
            }
            else {
                simulateLocal_8995_333(ctx, Row{states_5673, plan_5657, ([&] { const Value _operand41 = Value{!((ctx.get(states_5673, Value{"linked"})).truth())}; return _operand41.truth() ? output_5659 : _operand41; }())}, unpack_1, fitCone_5448, staticPoints_5482, sqrt_4307);
            }
        }
    }
    Value links_5674 = ctx.get(p_5656, Value{"links"});
    {
        double _index42 = 1.0;
        const double _limit43 = (ctx.get(plan_5657, Value{"passes"})).number();
        for (; _index42 <= _limit43; ++_index42) {
            Value pass_5675 = Value{_index42};
            Value sweep_5676 = ([&] { const Value _operand45 = ([&] { const Value _operand46 = Value{(pass_5675 == Value{1.0})}; return _operand46.truth() ? links_5674 : _operand46; }()); return !_operand45.truth() ? ctx.get(plan_5657, Value{"second"}) : _operand45; }());
            {
                double _index47 = 1.0;
                const double _limit48 = static_cast<double>(ctx.length(links_5674));
                for (; _index47 <= _limit48; ++_index47) {
                    Value i_5677 = Value{_index47};
                    Value row_5678 = ctx.get(sweep_5676, i_5677);
                    if ((pass_5675 <= ctx.get(row_5678, Value{"passes"}))) {
                        call(ctx, { linkProjection_4608->value, Row{row_5678, ctx.get(plan_5657, Value{"rest"}), ctx.get(row_5678, Value{"combined"})} });
                    }
                }
            }
            {
                double _index50 = 1.0;
                const double _limit51 = static_cast<double>(ctx.length(ctx.get(plan_5657, Value{"linked"})));
                for (; _index50 <= _limit51; ++_index50) {
                    Value i_5679 = Value{_index50};
                    Value states_5680 = ctx.get(ctx.get(plan_5657, Value{"linked"}), i_5679);
                    if ((ctx.get(states_5680, Value{"planeLinked"})).truth()) {
                        call(ctx, { fitStrip_5612->value, Row{states_5680, plan_5657, Value{8.0}} });
                    }
                    else if ((pass_5675 <= LOCAL_PASSES_5396->value)) {
                        call(ctx, { fitStrip_5612->value, Row{states_5680, plan_5657, ([&] { const Value _operand53 = ([&] { const Value _operand54 = Value{(pass_5675 == LOCAL_PASSES_5396->value)}; return _operand54.truth() ? Value{8.0} : _operand54; }()); return !_operand53.truth() ? Value{2.0} : _operand53; }())} });
                    }
                }
            }
        }
    }
    if ((output_5659).truth()) {
        call(ctx, { stripFrames_4704->value, Row{p_5656, ctx.get(plan_5657, Value{"rest"}), output_5659, Value{true}} });
        if ((ctx.get(plan_5657, Value{"authored"})).truth()) {
            {
                double _index55 = 1.0;
                const double _limit56 = static_cast<double>(ctx.length(ctx.get(plan_5657, Value{"linked"})));
                for (; _index55 <= _limit56; ++_index55) {
                    Value i_5681 = Value{_index55};
                    Value states_5682 = ctx.get(ctx.get(plan_5657, Value{"linked"}), i_5681);
                    if (!((ctx.get(states_5682, Value{"localStrip"})).truth())) {
                        publishChain_8238_311(ctx, Row{ctx.get(states_5682, Value{"chain"}), states_5682, ctx.get(plan_5657, Value{"rest"}), output_5659}, sqrt_4307);
                    }
                }
            }
        }
    }
    return {};
}

// IAS reference, line 9190
Row directParents_9190_339(Context& ctx, const Row& args) {
    Value def_5683 = args[0];
    Value allowAttached_5684 = args[1];
    if ((((ctx.get(def_5683, Value{"nested"})).truth() && !((allowAttached_5684).truth())) || (Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(def_5683, Value{"rules"})))}))) {
        return Row{};
    }
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value parents_5685 = _values1[0];
    Value seen_5686 = _values1[1];
    Value count_5687 = Value{0.0};
    {
        const Value _table3 = ctx.get(def_5683, Value{"localBones"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __5688 = Value{_index4};
            Value b_5689 = _entry2;
            if (((ctx.get(b_5689, Value{5.0})).truth() || (ctx.get(b_5689, Value{7.0})).truth())) {
                return Row{};
            }
            put(ctx, { parents_5685, ctx.get(b_5689, Value{1.0}), ctx.get(b_5689, Value{2.0}) });
        }
    }
    {
        const Value _table6 = ctx.get(def_5683, Value{"chains"});
        for (int _index7 = 1;; ++_index7) {
            const Value _entry5 = ctx.get(_table6, Value{_index7});
            if (_entry5.isNil()) break;
            Value __5690 = Value{_index7};
            Value ch_5691 = _entry5;
            if (((ctx.get(ch_5691, Value{"shareKey"})).truth() || ((ctx.get(ch_5691, Value{"attach"})).truth() && !((allowAttached_5684).truth())))) {
                return Row{};
            }
            Value root_5692 = ctx.get(ctx.get(ctx.get(ctx.get(ch_5691, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0});
            Value parent_5693 = ctx.get(parents_5685, root_5692);
            if ((ctx.get(ch_5691, Value{"attach"})).truth()) {
                if (((!((ctx.get(ch_5691, Value{"root_swing"})).truth()) || (parent_5693 != ctx.get(ch_5691, Value{"attach"}))) || !((ctx.get(seen_5686, parent_5693)).truth()))) {
                    return Row{};
                }
            }
            else if ((ctx.get(ch_5691, Value{"root_swing"})).truth()) {
                if ((!((parent_5693).truth()) || (ctx.get(parents_5685, parent_5693)).truth())) {
                    return Row{};
                }
            }
            else {
                if ((parent_5693).truth()) {
                    if (((ctx.get(parents_5685, parent_5693)).truth() || (ctx.get(seen_5686, root_5692)).truth())) {
                        return Row{};
                    }
                    put(ctx, { seen_5686, root_5692, Value{true} });
                    count_5687 = Value{((count_5687).number() + 1.0)};
                }
                parent_5693 = root_5692;
            }
            {
                double _index8 = (([&] { const Value _operand11 = ([&] { const Value _operand12 = ctx.get(ch_5691, Value{"root_swing"}); return _operand12.truth() ? Value{1.0} : _operand12; }()); return !_operand11.truth() ? Value{2.0} : _operand11; }())).number();
                const double _limit9 = static_cast<double>(ctx.length(ctx.get(ch_5691, Value{"j"})));
                for (; _index8 <= _limit9; ++_index8) {
                    Value n_5694 = Value{_index8};
                    Value joint_5695 = ctx.get(ctx.get(ch_5691, Value{"j"}), n_5694);
                    Value id_5696 = ctx.get(ctx.get(joint_5695, Value{1.0}), Value{1.0});
                    if ((((Value{static_cast<double>(ctx.length(ctx.get(joint_5695, Value{1.0})))} != Value{1.0}) || (ctx.get(parents_5685, id_5696) != parent_5693)) || (ctx.get(seen_5686, id_5696)).truth())) {
                        return Row{};
                    }
                    put(ctx, { seen_5686, id_5696, Value{true} });
                    count_5687 = Value{((count_5687).number() + 1.0)};
                    parent_5693 = id_5696;
                }
            }
        }
    }
    if ((count_5687 != Value{static_cast<double>(ctx.length(ctx.get(def_5683, Value{"localBones"})))})) {
        return Row{};
    }
    return Row{Value{true}};
}

// IAS reference, line 9231
Row canSwing_9231_340(Context& ctx, const Row& args) {
    Value p_5698 = args[0];
    if (((ctx.get(ctx.get(p_5698, Value{"def"}), Value{"dynamic"})).truth() || (ctx.get(ctx.get(p_5698, Value{"refits"}), Value{"capsules"})).truth())) {
        return Row{};
    }
    {
        const Value _table2 = ctx.get(p_5698, Value{"refits"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __5699 = Value{_index3};
            Value rows_5700 = _entry1;
            if (((((ctx.get(rows_5700, Value{"publish"})).truth() || !((ctx.get(ctx.get(rows_5700, Value{"chain"}), Value{"root_swing"})).truth())) || (ctx.get(ctx.get(rows_5700, Value{"chain"}), Value{"attach"})).truth()) || (ctx.get(ctx.get(rows_5700, Value{"chain"}), Value{"shareKey"})).truth())) {
                return Row{};
            }
            {
                double _index4 = 2.0;
                const double _limit5 = static_cast<double>(ctx.length(rows_5700));
                for (; _index4 <= _limit5; ++_index4) {
                    Value i_5701 = Value{_index4};
                    if ((((ctx.get(ctx.get(rows_5700, i_5701), Value{"axis"})).truth() || (ctx.get(ctx.get(rows_5700, i_5701), Value{"fullContacts"})).truth()) || !((ctx.get(ctx.get(ctx.get(rows_5700, i_5701), Value{"joint"}), Value{8.0})).truth()))) {
                        return Row{};
                    }
                }
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 9242
Row compactColliders_9242_341(Context& ctx, const Row& args) {
    auto* def_5703 = ctx.cell(args[0]);
    auto* ordinary_5704 = ctx.cell(args[1]);
    put(ctx, { ordinary_5704->value, Value{"cols"}, ctx.table() });
    auto* cols_5710 = ctx.cell(ctx.table());
    {
        const Value _table2 = ([&] { const Value _operand4 = ctx.get(ordinary_5704->value, Value{"dynamic"}); return !_operand4.truth() ? ctx.table() : _operand4; }());
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value i_5713 = Value{_index3};
            Value bar_5714 = _entry1;
            Value row_5715 = copy_9245_342(ctx, Row{bar_5714})[0];
            put(ctx, { row_5715, Value{1.0}, collider_9252_343(ctx, Row{ctx.get(bar_5714, Value{1.0})}, cols_5710, ordinary_5704, def_5703)[0] });
            put(ctx, { ctx.get(ordinary_5704->value, Value{"dynamic"}), i_5713, row_5715 });
        }
    }
    {
        const Value _table6 = ctx.get(ordinary_5704->value, Value{"chains"});
        for (int _index7 = 1;; ++_index7) {
            const Value _entry5 = ctx.get(_table6, Value{_index7});
            if (_entry5.isNil()) break;
            Value i_5716 = Value{_index7};
            Value ch_5717 = _entry5;
            Value chain_5718 = copy_9245_342(ctx, Row{ch_5717})[0];
            put(ctx, { chain_5718, Value{"j"}, ctx.table() });
            {
                const Value _table9 = ctx.get(ch_5717, Value{"j"});
                for (int _index10 = 1;; ++_index10) {
                    const Value _entry8 = ctx.get(_table9, Value{_index10});
                    if (_entry8.isNil()) break;
                    Value j_5719 = Value{_index10};
                    Value joint_5720 = _entry8;
                    Value row_5721 = copy_9245_342(ctx, Row{joint_5720})[0];
                    put(ctx, { row_5721, Value{7.0}, ctx.table() });
                    {
                        const Value _table12 = ctx.get(joint_5720, Value{7.0});
                        for (int _index13 = 1;; ++_index13) {
                            const Value _entry11 = ctx.get(_table12, Value{_index13});
                            if (_entry11.isNil()) break;
                            Value slot_5722 = Value{_index13};
                            Value idx_5723 = _entry11;
                            put(ctx, { ctx.get(row_5721, Value{7.0}), slot_5722, collider_9252_343(ctx, Row{idx_5723}, cols_5710, ordinary_5704, def_5703)[0] });
                        }
                    }
                    put(ctx, { ctx.get(chain_5718, Value{"j"}), j_5719, row_5721 });
                }
            }
            put(ctx, { ctx.get(ordinary_5704->value, Value{"chains"}), i_5716, chain_5718 });
        }
    }
    return Row{cols_5710->value};
}

// IAS reference, line 9245
Row copy_9245_342(Context& ctx, const Row& args) {
    Value row_5706 = args[0];
    Value out_5707 = ctx.table();
    for (const auto& _entry1 : ctx.pairs(row_5706)) {
        Value k_5708 = _entry1.first;
        Value v_5709 = _entry1.second;
        put(ctx, { out_5707, k_5708, v_5709 });
    }
    return Row{out_5707};
}

// IAS reference, line 9252
Row collider_9252_343(Context& ctx, const Row& args, Cell* cols_5710, Cell* ordinary_5704, Cell* def_5703) {
    Value idx_5712 = args[0];
    if (!((ctx.get(cols_5710->value, idx_5712)).truth())) {
        put(ctx, { cols_5710->value, idx_5712, Value{(static_cast<double>(ctx.length(ctx.get(ordinary_5704->value, Value{"cols"}))) + 1.0)} });
        put(ctx, { ctx.get(ordinary_5704->value, Value{"cols"}), ctx.get(cols_5710->value, idx_5712), ctx.get(ctx.get(def_5703->value, Value{"cols"}), idx_5712) });
    }
    return Row{ctx.get(cols_5710->value, idx_5712)};
}

// IAS reference, line 9283
Row splitContacts_9283_344(Context& ctx, const Row& args, Cell* U_3, Cell* M_4306) {
    Value def_5724 = args[0];
    if ((!(((ctx.get(def_5724, Value{"dynamic"})).truth() || (ctx.get(def_5724, Value{"links"})).truth())) || (ctx.get(def_5724, Value{"shareable"})).truth())) {
        return Row{};
    }
    const auto _values1 = poseViews_7888_298(ctx, Row{def_5724, Value{true}}, U_3, M_4306);
    Value ordinary_5725 = _values1[0];
    Value swept_5726 = _values1[1];
    if (!((ordinary_5725).truth())) {
        return Row{};
    }
    put(ctx, { swept_5726, Value{"sharedCols"}, compactColliders_9242_341(ctx, Row{def_5724, ordinary_5725})[0] });
    return Row{ordinary_5725, swept_5726};
}

// IAS reference, line 9292
Row ordinaryViews_9292_345(Context& ctx, const Row& args, Cell* U_3, Cell* M_4306) {
    Value def_5727 = args[0];
    if ((!(((ctx.get(def_5727, Value{"links"})).truth() || (ctx.get(def_5727, Value{"dynamic"})).truth())) || (Value{static_cast<double>(ctx.length(ctx.get(def_5727, Value{"chains"})))} < Value{2.0}))) {
        return Row{};
    }
    Value views_5728 = poseViews_7888_298(ctx, Row{def_5727, Value{false}, Value{true}}, U_3, M_4306)[0];
    if (!((views_5728).truth())) {
        return Row{};
    }
    {
        const Value _table2 = views_5728;
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __5729 = Value{_index3};
            Value part_5730 = _entry1;
            Value columns_5731 = compactColliders_9242_341(ctx, Row{def_5727, part_5730})[0];
            put(ctx, { part_5730, Value{"bodyIds"}, ctx.table() });
            for (const auto& _entry4 : ctx.pairs(columns_5731)) {
                Value source_5732 = _entry4.first;
                Value index_5733 = _entry4.second;
                put(ctx, { ctx.get(part_5730, Value{"bodyIds"}), index_5733, source_5732 });
            }
            if ((((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(part_5730, Value{"chains"})))}) && !((ctx.get(part_5730, Value{"dynamic"})).truth())) && !((ctx.get(part_5730, Value{"links"})).truth()))) {
                put(ctx, { part_5730, Value{"links"}, ctx.table() });
            }
        }
    }
    return Row{views_5728};
}

// IAS reference, line 9306
Row bindPredictor_9306_346(Context& ctx, const Row& args) {
    Value rows_5735 = args[0];
    Value states_5736 = ctx.get(rows_5735, Value{"states"});
    put(ctx, { ctx.get(states_5736, Value{1.0}), Value{"node"}, ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(rows_5735, Value{"chain"}), Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0}) });
    {
        double _index1 = 2.0;
        const double _limit2 = static_cast<double>(ctx.length(rows_5735));
        for (; _index1 <= _limit2; ++_index1) {
            Value i_5737 = Value{_index1};
            const auto _values4 = Row{ctx.get(rows_5735, i_5737), ctx.get(states_5736, i_5737)};
            Value edge_5738 = _values4[0];
            Value k_5739 = _values4[1];
            {
                const Value _table5 = k_5739;
                const Value _key6 = Value{"node"};
                const Value _table7 = k_5739;
                const Value _key8 = Value{"joint"};
                const Value _table9 = k_5739;
                const Value _key10 = Value{"contacts"};
                const auto _values11 = Row{ctx.get(ctx.get(ctx.get(edge_5738, Value{"joint"}), Value{1.0}), Value{1.0}), ctx.get(edge_5738, Value{"joint"}), ctx.get(edge_5738, Value{"contacts"})};
                ctx.set(_table9, _key10, _values11[2]);
                ctx.set(_table7, _key8, _values11[1]);
                ctx.set(_table5, _key6, _values11[0]);
            }
        }
    }
    return {};
}

// IAS reference, line 9315
Row bindSwing_9315_347(Context& ctx, const Row& args, Cell* max_4308) {
    Value p_5740 = args[0];
    if (!((canSwing_9231_340(ctx, Row{p_5740})[0]).truth())) {
        return Row{};
    }
    Value work_5741 = ctx.table();
    {
        const Value _table2 = ctx.get(p_5740, Value{"refits"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __5742 = Value{_index3};
            Value rows_5743 = _entry1;
            if ((ctx.get(rows_5743, Value{"linked"})).truth()) {
                put(ctx, { work_5741, Value{(static_cast<double>(ctx.length(work_5741)) + 1.0)}, rows_5743 });
            }
            put(ctx, { rows_5743, Value{"leaf"}, ([&] { const Value _operand4 = ([&] { const Value _operand5 = Value{!((ctx.get(ctx.get(rows_5743, Value{"states"}), Value{"bar"})).truth())}; return _operand5.truth() ? Value{!((ctx.get(rows_5743, Value{"linked"})).truth())} : _operand5; }()); return _operand4.truth() ? Value{(Value{static_cast<double>(ctx.length(rows_5743))} == Value{2.0})} : _operand4; }()) });
            bindPredictor_9306_346(ctx, Row{rows_5743});
            {
                double _index6 = 2.0;
                const double _limit7 = static_cast<double>(ctx.length(rows_5743));
                for (; _index6 <= _limit7; ++_index6) {
                    Value i_5744 = Value{_index6};
                    {
                        const Value _table10 = ctx.get(ctx.get(rows_5743, i_5744), Value{"contacts"});
                        for (int _index11 = 1;; ++_index11) {
                            const Value _entry9 = ctx.get(_table10, Value{_index11});
                            if (_entry9.isNil()) break;
                            Value __5745 = Value{_index11};
                            Value r_5746 = _entry9;
                            Value c_5747 = ctx.get(r_5746, Value{1.0});
                            put(ctx, { c_5747, Value{"extent"}, Value{std::max((([&] { const Value _operand12 = ctx.get(c_5747, Value{"extent"}); return !_operand12.truth() ? Value{0.0} : _operand12; }())).number(), ((ctx.get(r_5746, Value{2.0})).number() + 1e-6))} });
                        }
                    }
                }
            }
        }
    }
    {
        const Value _table14 = ctx.get(p_5740, Value{"links"});
        for (int _index15 = 1;; ++_index15) {
            const Value _entry13 = ctx.get(_table14, Value{_index15});
            if (_entry13.isNil()) break;
            Value __5748 = Value{_index15};
            Value row_5749 = _entry13;
            if ((ctx.get(row_5749, Value{"edges"})).truth()) {
                {
                    const Value _table16 = ctx.get(row_5749, Value{"a"});
                    const Value _key17 = Value{"swingStrip"};
                    const Value _table18 = ctx.get(row_5749, Value{"b"});
                    const Value _key19 = Value{"swingStrip"};
                    const auto _values20 = Row{Value{true}, Value{true}};
                    ctx.set(_table18, _key19, _values20[1]);
                    ctx.set(_table16, _key17, _values20[0]);
                }
            }
        }
    }
    return Row{work_5741};
}

// IAS reference, line 9337
Row predictLeaf_9337_348(Context& ctx, const Row& args, Cell* sqrt_4307, Cell* fitCone_5448, Cell* staticPoints_5482) {
    Value rows_5751 = args[0];
    Value poses_5752 = args[1];
    Value output_5753 = args[2];
    const auto _values1 = Row{ctx.get(rows_5751, Value{"states"}), ctx.get(rows_5751, Value{"chain"})};
    Value states_5754 = _values1[0];
    Value ch_5755 = _values1[1];
    const auto _values2 = Row{ctx.get(states_5754, Value{1.0}), ctx.get(states_5754, Value{2.0})};
    Value root_5756 = _values2[0];
    Value k_5757 = _values2[1];
    const auto _values3 = Row{ctx.get(poses_5752, ctx.get(root_5756, Value{"node"})), ctx.get(poses_5752, ctx.get(k_5757, Value{"node"}))};
    Value base_5758 = _values3[0];
    Value target_5759 = _values3[1];
    const auto _values4 = Row{ctx.get(base_5758, Value{1.0}), ctx.get(base_5758, Value{2.0}), ctx.get(base_5758, Value{3.0})};
    Value px_5760 = _values4[0];
    Value py_5761 = _values4[1];
    Value pz_5762 = _values4[2];
    const auto _values5 = Row{ctx.get(target_5759, Value{1.0}), ctx.get(target_5759, Value{2.0}), ctx.get(target_5759, Value{3.0})};
    Value tx_5763 = _values5[0];
    Value ty_5764 = _values5[1];
    Value tz_5765 = _values5[2];
    const auto _values6 = Row{Value{((tx_5763).number() - (px_5760).number())}, Value{((ty_5764).number() - (py_5761).number())}, Value{((tz_5765).number() - (pz_5762).number())}};
    Value ux_5766 = _values6[0];
    Value uy_5767 = _values6[1];
    Value uz_5768 = _values6[2];
    Value length_5769 = Value{std::sqrt(((((ux_5766).number() * (ux_5766).number()) + ((uy_5767).number() * (uy_5767).number())) + ((uz_5768).number() * (uz_5768).number())))};
    if ((length_5769 < Value{1e-7})) {
        {
            const auto _values7 = Row{Value{0.0}, Value{0.0}, Value{1.0}};
            uz_5768 = _values7[2];
            uy_5767 = _values7[1];
            ux_5766 = _values7[0];
        }
    }
    else {
        Value inv_5770 = Value{(1.0 / (length_5769).number())};
        {
            const auto _values8 = Row{Value{((ux_5766).number() * (inv_5770).number())}, Value{((uy_5767).number() * (inv_5770).number())}, Value{((uz_5768).number() * (inv_5770).number())}};
            uz_5768 = _values8[2];
            uy_5767 = _values8[1];
            ux_5766 = _values8[0];
        }
    }
    const auto _values9 = Row{ctx.get(k_5757, Value{"joint"}), ctx.get(ch_5755, Value{"force"})};
    Value j_5771 = _values9[0];
    Value force_5772 = _values9[1];
    const auto _values10 = Row{ctx.get(j_5771, Value{3.0}), ctx.get(j_5771, Value{2.0})};
    Value damping_5773 = _values10[0];
    Value weight_5774 = _values10[1];
    Value retain_5775 = Value{(1.0 - (damping_5773).number())};
    Value x_5776 = Value{((((ctx.get(k_5757, Value{1.0})).number() + (((ctx.get(k_5757, Value{1.0})).number() - (ctx.get(k_5757, Value{4.0})).number()) * (retain_5775).number())) + (((tx_5763).number() - (ctx.get(k_5757, Value{7.0})).number()) * (damping_5773).number())) + (ctx.get(force_5772, Value{1.0})).number())};
    Value y_5777 = Value{((((ctx.get(k_5757, Value{2.0})).number() + (((ctx.get(k_5757, Value{2.0})).number() - (ctx.get(k_5757, Value{5.0})).number()) * (retain_5775).number())) + (((ty_5764).number() - (ctx.get(k_5757, Value{8.0})).number()) * (damping_5773).number())) + (ctx.get(force_5772, Value{2.0})).number())};
    Value z_5778 = Value{((((ctx.get(k_5757, Value{3.0})).number() + (((ctx.get(k_5757, Value{3.0})).number() - (ctx.get(k_5757, Value{6.0})).number()) * (retain_5775).number())) + (((tz_5765).number() - (ctx.get(k_5757, Value{9.0})).number()) * (damping_5773).number())) + (ctx.get(force_5772, Value{3.0})).number())};
    {
        const Value _table11 = k_5757;
        const Value _key12 = Value{4.0};
        const Value _table13 = k_5757;
        const Value _key14 = Value{5.0};
        const Value _table15 = k_5757;
        const Value _key16 = Value{6.0};
        const auto _values17 = Row{ctx.get(k_5757, Value{1.0}), ctx.get(k_5757, Value{2.0}), ctx.get(k_5757, Value{3.0})};
        ctx.set(_table15, _key16, _values17[2]);
        ctx.set(_table13, _key14, _values17[1]);
        ctx.set(_table11, _key12, _values17[0]);
    }
    {
        const Value _table18 = k_5757;
        const Value _key19 = Value{7.0};
        const Value _table20 = k_5757;
        const Value _key21 = Value{8.0};
        const Value _table22 = k_5757;
        const Value _key23 = Value{9.0};
        const auto _values24 = Row{tx_5763, ty_5764, tz_5765};
        ctx.set(_table22, _key23, _values24[2]);
        ctx.set(_table20, _key21, _values24[1]);
        ctx.set(_table18, _key19, _values24[0]);
    }
    if ((ctx.get(ch_5755, Value{"bend"})).truth()) {
        {
            const auto _values25 = Row{Value{((((ctx.get(root_5756, Value{1.0})).number() + (px_5760).number()) - (ctx.get(root_5756, Value{1.0})).number()) + ((ux_5766).number() * (length_5769).number()))}, Value{((((ctx.get(root_5756, Value{2.0})).number() + (py_5761).number()) - (ctx.get(root_5756, Value{2.0})).number()) + ((uy_5767).number() * (length_5769).number()))}, Value{((((ctx.get(root_5756, Value{3.0})).number() + (pz_5762).number()) - (ctx.get(root_5756, Value{3.0})).number()) + ((uz_5768).number() * (length_5769).number()))}};
            tz_5765 = _values25[2];
            ty_5764 = _values25[1];
            tx_5763 = _values25[0];
        }
    }
    {
        const Value _table26 = root_5756;
        const Value _key27 = Value{1.0};
        const Value _table28 = root_5756;
        const Value _key29 = Value{2.0};
        const Value _table30 = root_5756;
        const Value _key31 = Value{3.0};
        const auto _values32 = Row{px_5760, py_5761, pz_5762};
        ctx.set(_table30, _key31, _values32[2]);
        ctx.set(_table28, _key29, _values32[1]);
        ctx.set(_table26, _key27, _values32[0]);
    }
    const auto _values33 = rotate_7252_256(ctx, Row{base_5758, ctx.get(j_5771, Value{8.0}), ctx.get(j_5771, Value{9.0}), ctx.get(j_5771, Value{10.0})});
    Value dx_5779 = _values33[0];
    Value dy_5780 = _values33[1];
    Value dz_5781 = _values33[2];
    {
        const auto _values34 = direction_7261_258(ctx, Row{dx_5779, dy_5780, dz_5781, ux_5766, uy_5767, uz_5768}, sqrt_4307);
        dz_5781 = _values34[2];
        dy_5780 = _values34[1];
        dx_5779 = _values34[0];
    }
    {
        const auto _values35 = call(ctx, { fitCone_5448->value, Row{Value{((x_5776).number() + (((tx_5763).number() - (x_5776).number()) * (weight_5774).number()))}, Value{((y_5777).number() + (((ty_5764).number() - (y_5777).number()) * (weight_5774).number()))}, Value{((z_5778).number() + (((tz_5765).number() - (z_5778).number()) * (weight_5774).number()))}, px_5760, py_5761, pz_5762, dx_5779, dy_5780, dz_5781, length_5769, j_5771} });
        z_5778 = _values35[2];
        y_5777 = _values35[1];
        x_5776 = _values35[0];
    }
    if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(k_5757, Value{"contacts"})))})) {
        put(ctx, { k_5757, Value{"len"}, length_5769 });
        {
            const auto _values36 = call(ctx, { staticPoints_5482->value, Row{k_5757, x_5776, y_5777, z_5778, px_5760, py_5761, pz_5762, dx_5779, dy_5780, dz_5781, Value{8.0}} });
            z_5778 = _values36[2];
            y_5777 = _values36[1];
            x_5776 = _values36[0];
        }
    }
    {
        const Value _table37 = k_5757;
        const Value _key38 = Value{1.0};
        const Value _table39 = k_5757;
        const Value _key40 = Value{2.0};
        const Value _table41 = k_5757;
        const Value _key42 = Value{3.0};
        const auto _values43 = Row{x_5776, y_5777, z_5778};
        ctx.set(_table41, _key42, _values43[2]);
        ctx.set(_table39, _key40, _values43[1]);
        ctx.set(_table37, _key38, _values43[0]);
    }
    if ((output_5753).truth()) {
        const auto _values44 = direction_7261_258(ctx, Row{Value{((x_5776).number() - (px_5760).number())}, Value{((y_5777).number() - (py_5761).number())}, Value{((z_5778).number() - (pz_5762).number())}, ux_5766, uy_5767, uz_5768}, sqrt_4307);
        Value sx_5782 = _values44[0];
        Value sy_5783 = _values44[1];
        Value sz_5784 = _values44[2];
        const auto _values45 = swing_7267_259(ctx, Row{ux_5766, uy_5767, uz_5768, sx_5782, sy_5783, sz_5784}, sqrt_4307);
        Value a_5785 = _values45[0];
        Value b_5786 = _values45[1];
        Value c_5787 = _values45[2];
        Value w_5788 = _values45[3];
        if (((w_5788 == Value{0.0}) || (length_5769 < Value{1e-7}))) {
            return publishChain_8238_311(ctx, Row{ch_5755, states_5754, poses_5752, output_5753}, sqrt_4307);
        }
        const auto _values46 = Row{ctx.get(output_5753, ctx.get(root_5756, Value{"node"})), ctx.get(output_5753, ctx.get(k_5757, Value{"node"}))};
        Value first_5789 = _values46[0];
        Value last_5790 = _values46[1];
        {
            const Value _table47 = first_5789;
            const Value _key48 = Value{1.0};
            const Value _table49 = first_5789;
            const Value _key50 = Value{2.0};
            const Value _table51 = first_5789;
            const Value _key52 = Value{3.0};
            const auto _values53 = Row{px_5760, py_5761, pz_5762};
            ctx.set(_table51, _key52, _values53[2]);
            ctx.set(_table49, _key50, _values53[1]);
            ctx.set(_table47, _key48, _values53[0]);
        }
        {
            const Value _table54 = last_5790;
            const Value _key55 = Value{1.0};
            const Value _table56 = last_5790;
            const Value _key57 = Value{2.0};
            const Value _table58 = last_5790;
            const Value _key59 = Value{3.0};
            const auto _values60 = Row{x_5776, y_5777, z_5778};
            ctx.set(_table58, _key59, _values60[2]);
            ctx.set(_table56, _key57, _values60[1]);
            ctx.set(_table54, _key55, _values60[0]);
        }
        multiply_7278_260(ctx, Row{first_5789, a_5785, b_5786, c_5787, w_5788, base_5758});
        multiply_7278_260(ctx, Row{last_5790, a_5785, b_5786, c_5787, w_5788, target_5759});
    }
    return {};
}

// IAS reference, line 9382
Row fitSwing_9382_349(Context& ctx, const Row& args, Cell* sqrt_4307, Cell* max_4308, Cell* min_4309, Cell* fitCone_5448, Cell* staticPoints_5482) {
    Value rows_5792 = args[0];
    Value poses_5793 = args[1];
    Value predict_5794 = args[2];
    Value output_5795 = args[3];
    const auto _values1 = Row{ctx.get(rows_5792, Value{"chain"}), ctx.get(rows_5792, Value{"states"}), ctx.get(rows_5792, Value{"rotation"})};
    Value ch_5796 = _values1[0];
    Value states_5797 = _values1[1];
    Value q_5798 = _values1[2];
    Value force_5799 = ctx.get(ch_5796, Value{"force"});
    Value parent_5800 = ctx.get(states_5797, Value{1.0});
    Value prev_5801 = ctx.get(poses_5793, ctx.get(parent_5800, Value{"node"}));
    const auto _values2 = Row{ctx.get(prev_5801, Value{1.0}), ctx.get(prev_5801, Value{2.0}), ctx.get(prev_5801, Value{3.0})};
    Value px_5802 = _values2[0];
    Value py_5803 = _values2[1];
    Value pz_5804 = _values2[2];
    const auto _values3 = Row{ctx.get(parent_5800, Value{1.0}), ctx.get(parent_5800, Value{2.0}), ctx.get(parent_5800, Value{3.0})};
    Value ax_5805 = _values3[0];
    Value ay_5806 = _values3[1];
    Value az_5807 = _values3[2];
    const auto _values4 = Row{ax_5805, ay_5806, az_5807};
    Value rx_5808 = _values4[0];
    Value ry_5809 = _values4[1];
    Value rz_5810 = _values4[2];
    const auto _values5 = Row{px_5802, py_5803, pz_5804};
    Value pxRoot_5811 = _values5[0];
    Value pyRoot_5812 = _values5[1];
    Value pzRoot_5813 = _values5[2];
    {
        const Value _table6 = parent_5800;
        const Value _key7 = Value{1.0};
        const Value _table8 = parent_5800;
        const Value _key9 = Value{2.0};
        const Value _table10 = parent_5800;
        const Value _key11 = Value{3.0};
        const auto _values12 = Row{px_5802, py_5803, pz_5804};
        ctx.set(_table10, _key11, _values12[2]);
        ctx.set(_table8, _key9, _values12[1]);
        ctx.set(_table6, _key7, _values12[0]);
    }
    if ((ctx.get(rows_5792, Value{"independent"})).truth()) {
        {
            const Value _table13 = ctx.get(rows_5792, Value{1.0});
            const Value _key14 = Value{1.0};
            const Value _table15 = ctx.get(rows_5792, Value{1.0});
            const Value _key16 = Value{2.0};
            const Value _table17 = ctx.get(rows_5792, Value{1.0});
            const Value _key18 = Value{3.0};
            const auto _values19 = Row{px_5802, py_5803, pz_5804};
            ctx.set(_table17, _key18, _values19[2]);
            ctx.set(_table15, _key16, _values19[1]);
            ctx.set(_table13, _key14, _values19[0]);
        }
    }
    {
        const Value _table20 = q_5798;
        const Value _key21 = Value{4.0};
        const Value _table22 = q_5798;
        const Value _key23 = Value{5.0};
        const Value _table24 = q_5798;
        const Value _key25 = Value{6.0};
        const Value _table26 = q_5798;
        const Value _key27 = Value{7.0};
        const auto _values28 = Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}};
        ctx.set(_table26, _key27, _values28[3]);
        ctx.set(_table24, _key25, _values28[2]);
        ctx.set(_table22, _key23, _values28[1]);
        ctx.set(_table20, _key21, _values28[0]);
    }
    {
        double _index29 = 2.0;
        const double _limit30 = static_cast<double>(ctx.length(states_5797));
        for (; _index29 <= _limit30; ++_index29) {
            Value n_5814 = Value{_index29};
            Value k_5815 = ctx.get(states_5797, n_5814);
            Value j_5816 = ctx.get(k_5815, Value{"joint"});
            Value target_5817 = ctx.get(poses_5793, ctx.get(k_5815, Value{"node"}));
            const auto _values32 = Row{ctx.get(k_5815, Value{1.0}), ctx.get(k_5815, Value{2.0}), ctx.get(k_5815, Value{3.0})};
            Value x_5818 = _values32[0];
            Value y_5819 = _values32[1];
            Value z_5820 = _values32[2];
            if ((predict_5794).truth()) {
                const auto _values33 = Row{ctx.get(target_5817, Value{1.0}), ctx.get(target_5817, Value{2.0}), ctx.get(target_5817, Value{3.0})};
                Value tx_5821 = _values33[0];
                Value ty_5822 = _values33[1];
                Value tz_5823 = _values33[2];
                const auto _values34 = Row{Value{((tx_5821).number() - (ctx.get(prev_5801, Value{1.0})).number())}, Value{((ty_5822).number() - (ctx.get(prev_5801, Value{2.0})).number())}, Value{((tz_5823).number() - (ctx.get(prev_5801, Value{3.0})).number())}};
                Value u_5824 = _values34[0];
                Value v_5825 = _values34[1];
                Value w_5826 = _values34[2];
                Value length2_5827 = Value{((((u_5824).number() * (u_5824).number()) + ((v_5825).number() * (v_5825).number())) + ((w_5826).number() * (w_5826).number()))};
                put(ctx, { k_5815, Value{"len"}, Value{std::sqrt((length2_5827).number())} });
                if ((length2_5827 < Value{1e-14})) {
                    {
                        const Value _table35 = k_5815;
                        const Value _key36 = Value{"ux"};
                        const Value _table37 = k_5815;
                        const Value _key38 = Value{"uy"};
                        const Value _table39 = k_5815;
                        const Value _key40 = Value{"uz"};
                        const auto _values41 = Row{Value{0.0}, Value{0.0}, Value{1.0}};
                        ctx.set(_table39, _key40, _values41[2]);
                        ctx.set(_table37, _key38, _values41[1]);
                        ctx.set(_table35, _key36, _values41[0]);
                    }
                }
                else {
                    Value inv_5828 = Value{(1.0 / (ctx.get(k_5815, Value{"len"})).number())};
                    {
                        const Value _table42 = k_5815;
                        const Value _key43 = Value{"ux"};
                        const Value _table44 = k_5815;
                        const Value _key45 = Value{"uy"};
                        const Value _table46 = k_5815;
                        const Value _key47 = Value{"uz"};
                        const auto _values48 = Row{Value{((u_5824).number() * (inv_5828).number())}, Value{((v_5825).number() * (inv_5828).number())}, Value{((w_5826).number() * (inv_5828).number())}};
                        ctx.set(_table46, _key47, _values48[2]);
                        ctx.set(_table44, _key45, _values48[1]);
                        ctx.set(_table42, _key43, _values48[0]);
                    }
                }
                if ((ctx.get(j_5816, Value{8.0})).truth()) {
                    {
                        const Value _table49 = k_5815;
                        const Value _key50 = Value{"rx"};
                        const Value _table51 = k_5815;
                        const Value _key52 = Value{"ry"};
                        const Value _table53 = k_5815;
                        const Value _key54 = Value{"rz"};
                        const auto _values55 = rotate_7252_256(ctx, Row{prev_5801, ctx.get(j_5816, Value{8.0}), ctx.get(j_5816, Value{9.0}), ctx.get(j_5816, Value{10.0})});
                        ctx.set(_table53, _key54, _values55[2]);
                        ctx.set(_table51, _key52, _values55[1]);
                        ctx.set(_table49, _key50, _values55[0]);
                    }
                }
                const auto _values56 = Row{ctx.get(j_5816, Value{3.0}), ctx.get(j_5816, Value{2.0})};
                Value d_5829 = _values56[0];
                Value h_5830 = _values56[1];
                const auto _values57 = Row{Value{(1.0 - (d_5829).number())}, Value{1.0}};
                Value retain_5831 = _values57[0];
                Value acceleration_5832 = _values57[1];
                if (((ctx.get(states_5797, Value{"timeRatio"})).truth() || (ctx.get(states_5797, Value{"lastRatio"})).truth())) {
                    Value ratio_5833 = ([&] { const Value _operand58 = ctx.get(states_5797, Value{"timeRatio"}); return !_operand58.truth() ? Value{1.0} : _operand58; }());
                    acceleration_5832 = Value{((ratio_5833).number() * (ratio_5833).number())};
                    d_5829 = Value{(1.0 - std::pow(std::max(0.0, std::min(1.0, (retain_5831).number())), (ratio_5833).number()))};
                    retain_5831 = Value{((1.0 - (d_5829).number()) * std::min(2.0, ((ratio_5833).number() / (([&] { const Value _operand59 = ctx.get(states_5797, Value{"lastRatio"}); return !_operand59.truth() ? Value{1.0} : _operand59; }())).number())))};
                    h_5830 = Value{(1.0 - std::pow(std::max(0.0, std::min(1.0, (1.0 - (h_5830).number()))), (acceleration_5832).number()))};
                }
                Value vx_5834 = Value{((((x_5818).number() + (((x_5818).number() - (ctx.get(k_5815, Value{4.0})).number()) * (retain_5831).number())) + (((tx_5821).number() - (ctx.get(k_5815, Value{7.0})).number()) * (d_5829).number())) + ((ctx.get(force_5799, Value{1.0})).number() * (acceleration_5832).number()))};
                Value vy_5835 = Value{((((y_5819).number() + (((y_5819).number() - (ctx.get(k_5815, Value{5.0})).number()) * (retain_5831).number())) + (((ty_5822).number() - (ctx.get(k_5815, Value{8.0})).number()) * (d_5829).number())) + ((ctx.get(force_5799, Value{2.0})).number() * (acceleration_5832).number()))};
                Value vz_5836 = Value{((((z_5820).number() + (((z_5820).number() - (ctx.get(k_5815, Value{6.0})).number()) * (retain_5831).number())) + (((tz_5823).number() - (ctx.get(k_5815, Value{9.0})).number()) * (d_5829).number())) + ((ctx.get(force_5799, Value{3.0})).number() * (acceleration_5832).number()))};
                {
                    const Value _table60 = k_5815;
                    const Value _key61 = Value{4.0};
                    const Value _table62 = k_5815;
                    const Value _key63 = Value{5.0};
                    const Value _table64 = k_5815;
                    const Value _key65 = Value{6.0};
                    const auto _values66 = Row{x_5818, y_5819, z_5820};
                    ctx.set(_table64, _key65, _values66[2]);
                    ctx.set(_table62, _key63, _values66[1]);
                    ctx.set(_table60, _key61, _values66[0]);
                }
                {
                    const Value _table67 = k_5815;
                    const Value _key68 = Value{7.0};
                    const Value _table69 = k_5815;
                    const Value _key70 = Value{8.0};
                    const Value _table71 = k_5815;
                    const Value _key72 = Value{9.0};
                    const auto _values73 = Row{tx_5821, ty_5822, tz_5823};
                    ctx.set(_table71, _key72, _values73[2]);
                    ctx.set(_table69, _key70, _values73[1]);
                    ctx.set(_table67, _key68, _values73[0]);
                }
                if ((ctx.get(ch_5796, Value{"bend"})).truth()) {
                    const auto _values74 = Row{ctx.get(k_5815, Value{"ux"}), ctx.get(k_5815, Value{"uy"}), ctx.get(k_5815, Value{"uz"})};
                    Value dx_5837 = _values74[0];
                    Value dy_5838 = _values74[1];
                    Value dz_5839 = _values74[2];
                    if ((Value{2.0} < n_5814)) {
                        {
                            const auto _values75 = rotate_7252_256(ctx, Row{q_5798, dx_5837, dy_5838, dz_5839});
                            dz_5839 = _values75[2];
                            dy_5838 = _values75[1];
                            dx_5837 = _values75[0];
                        }
                    }
                    {
                        const auto _values76 = Row{Value{((((ax_5805).number() + (pxRoot_5811).number()) - (rx_5808).number()) + ((dx_5837).number() * (ctx.get(k_5815, Value{"len"})).number()))}, Value{((((ay_5806).number() + (pyRoot_5812).number()) - (ry_5809).number()) + ((dy_5838).number() * (ctx.get(k_5815, Value{"len"})).number()))}, Value{((((az_5807).number() + (pzRoot_5813).number()) - (rz_5810).number()) + ((dz_5839).number() * (ctx.get(k_5815, Value{"len"})).number()))}};
                        tz_5823 = _values76[2];
                        ty_5822 = _values76[1];
                        tx_5821 = _values76[0];
                    }
                    {
                        const auto _values77 = Row{x_5818, y_5819, z_5820};
                        az_5807 = _values77[2];
                        ay_5806 = _values77[1];
                        ax_5805 = _values77[0];
                    }
                }
                {
                    const auto _values78 = Row{Value{((vx_5834).number() + (((tx_5821).number() - (vx_5834).number()) * (h_5830).number()))}, Value{((vy_5835).number() + (((ty_5822).number() - (vy_5835).number()) * (h_5830).number()))}, Value{((vz_5836).number() + (((tz_5823).number() - (vz_5836).number()) * (h_5830).number()))}};
                    z_5820 = _values78[2];
                    y_5819 = _values78[1];
                    x_5818 = _values78[0];
                }
            }
            const auto _values79 = Row{ctx.get(k_5815, Value{"ux"}), ctx.get(k_5815, Value{"uy"}), ctx.get(k_5815, Value{"uz"})};
            Value ux_5840 = _values79[0];
            Value uy_5841 = _values79[1];
            Value uz_5842 = _values79[2];
            const auto _values80 = Row{ctx.get(k_5815, Value{"rx"}), ctx.get(k_5815, Value{"ry"}), ctx.get(k_5815, Value{"rz"})};
            Value dx_5843 = _values80[0];
            Value dy_5844 = _values80[1];
            Value dz_5845 = _values80[2];
            if (!((dx_5843).truth())) {
                {
                    const auto _values81 = Row{ux_5840, uy_5841, uz_5842};
                    dz_5845 = _values81[2];
                    dy_5844 = _values81[1];
                    dx_5843 = _values81[0];
                }
                if (((Value{2.0} < n_5814) && (ctx.get(ch_5796, Value{"bend"})).truth())) {
                    {
                        const auto _values82 = rotate_7252_256(ctx, Row{q_5798, dx_5843, dy_5844, dz_5845});
                        dz_5845 = _values82[2];
                        dy_5844 = _values82[1];
                        dx_5843 = _values82[0];
                    }
                }
            }
            else if (((n_5814 == Value{2.0}) || !((ctx.get(ch_5796, Value{"bend"})).truth()))) {
                if ((predict_5794).truth()) {
                    {
                        const auto _values83 = direction_7261_258(ctx, Row{dx_5843, dy_5844, dz_5845, ux_5840, uy_5841, uz_5842}, sqrt_4307);
                        dz_5845 = _values83[2];
                        dy_5844 = _values83[1];
                        dx_5843 = _values83[0];
                    }
                    {
                        const Value _table84 = k_5815;
                        const Value _key85 = Value{"rx"};
                        const Value _table86 = k_5815;
                        const Value _key87 = Value{"ry"};
                        const Value _table88 = k_5815;
                        const Value _key89 = Value{"rz"};
                        const auto _values90 = Row{dx_5843, dy_5844, dz_5845};
                        ctx.set(_table88, _key89, _values90[2]);
                        ctx.set(_table86, _key87, _values90[1]);
                        ctx.set(_table84, _key85, _values90[0]);
                    }
                }
            }
            else {
                {
                    const auto _values91 = rotate_7252_256(ctx, Row{q_5798, dx_5843, dy_5844, dz_5845});
                    dz_5845 = _values91[2];
                    dy_5844 = _values91[1];
                    dx_5843 = _values91[0];
                }
                {
                    const auto _values92 = direction_7261_258(ctx, Row{dx_5843, dy_5844, dz_5845, ux_5840, uy_5841, uz_5842}, sqrt_4307);
                    dz_5845 = _values92[2];
                    dy_5844 = _values92[1];
                    dx_5843 = _values92[0];
                }
            }
            {
                const auto _values93 = call(ctx, { fitCone_5448->value, Row{x_5818, y_5819, z_5820, px_5802, py_5803, pz_5804, dx_5843, dy_5844, dz_5845, ctx.get(k_5815, Value{"len"}), j_5816} });
                z_5820 = _values93[2];
                y_5819 = _values93[1];
                x_5818 = _values93[0];
            }
            if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(k_5815, Value{"contacts"})))})) {
                {
                    const auto _values94 = call(ctx, { staticPoints_5482->value, Row{k_5815, x_5818, y_5819, z_5820, px_5802, py_5803, pz_5804, dx_5843, dy_5844, dz_5845, Value{8.0}} });
                    z_5820 = _values94[2];
                    y_5819 = _values94[1];
                    x_5818 = _values94[0];
                }
            }
            {
                const Value _table95 = k_5815;
                const Value _key96 = Value{1.0};
                const Value _table97 = k_5815;
                const Value _key98 = Value{2.0};
                const Value _table99 = k_5815;
                const Value _key100 = Value{3.0};
                const auto _values101 = Row{x_5818, y_5819, z_5820};
                ctx.set(_table99, _key100, _values101[2]);
                ctx.set(_table97, _key98, _values101[1]);
                ctx.set(_table95, _key96, _values101[0]);
            }
            if ((ctx.get(rows_5792, Value{"independent"})).truth()) {
                Value edge_5846 = ctx.get(rows_5792, n_5814);
                {
                    const Value _table102 = edge_5846;
                    const Value _key103 = Value{1.0};
                    const Value _table104 = edge_5846;
                    const Value _key105 = Value{2.0};
                    const Value _table106 = edge_5846;
                    const Value _key107 = Value{3.0};
                    const auto _values108 = Row{x_5818, y_5819, z_5820};
                    ctx.set(_table106, _key107, _values108[2]);
                    ctx.set(_table104, _key105, _values108[1]);
                    ctx.set(_table102, _key103, _values108[0]);
                }
            }
            if (((output_5795).truth() || ((ctx.get(ch_5796, Value{"bend"})).truth() && (n_5814 < Value{static_cast<double>(ctx.length(states_5797))})))) {
                const auto _values109 = direction_7261_258(ctx, Row{Value{((x_5818).number() - (px_5802).number())}, Value{((y_5819).number() - (py_5803).number())}, Value{((z_5820).number() - (pz_5804).number())}, ux_5840, uy_5841, uz_5842}, sqrt_4307);
                Value sx_5847 = _values109[0];
                Value sy_5848 = _values109[1];
                Value sz_5849 = _values109[2];
                const auto _values110 = swing_7267_259(ctx, Row{ux_5840, uy_5841, uz_5842, sx_5847, sy_5848, sz_5849}, sqrt_4307);
                Value i_5850 = _values110[0];
                Value b_5851 = _values110[1];
                Value c_5852 = _values110[2];
                Value w_5853 = _values110[3];
                if ((ctx.get(ch_5796, Value{"bend"})).truth()) {
                    {
                        const Value _table111 = q_5798;
                        const Value _key112 = Value{4.0};
                        const Value _table113 = q_5798;
                        const Value _key114 = Value{5.0};
                        const Value _table115 = q_5798;
                        const Value _key116 = Value{6.0};
                        const Value _table117 = q_5798;
                        const Value _key118 = Value{7.0};
                        const auto _values119 = Row{i_5850, b_5851, c_5852, w_5853};
                        ctx.set(_table117, _key118, _values119[3]);
                        ctx.set(_table115, _key116, _values119[2]);
                        ctx.set(_table113, _key114, _values119[1]);
                        ctx.set(_table111, _key112, _values119[0]);
                    }
                }
                if ((output_5795).truth()) {
                    Value out_5854 = ctx.get(output_5795, ctx.get(parent_5800, Value{"node"}));
                    {
                        const Value _table120 = out_5854;
                        const Value _key121 = Value{1.0};
                        const Value _table122 = out_5854;
                        const Value _key123 = Value{2.0};
                        const Value _table124 = out_5854;
                        const Value _key125 = Value{3.0};
                        const auto _values126 = Row{px_5802, py_5803, pz_5804};
                        ctx.set(_table124, _key125, _values126[2]);
                        ctx.set(_table122, _key123, _values126[1]);
                        ctx.set(_table120, _key121, _values126[0]);
                    }
                    multiply_7278_260(ctx, Row{out_5854, i_5850, b_5851, c_5852, w_5853, prev_5801});
                    if ((n_5814 == Value{static_cast<double>(ctx.length(states_5797))})) {
                        if (((w_5853 == Value{0.0}) || (ctx.get(k_5815, Value{"len"}) < Value{1e-7}))) {
                            publishChain_8238_311(ctx, Row{ch_5796, states_5797, poses_5793, output_5795}, sqrt_4307);
                        }
                        else {
                            out_5854 = ctx.get(output_5795, ctx.get(k_5815, Value{"node"}));
                            {
                                const Value _table127 = out_5854;
                                const Value _key128 = Value{1.0};
                                const Value _table129 = out_5854;
                                const Value _key130 = Value{2.0};
                                const Value _table131 = out_5854;
                                const Value _key132 = Value{3.0};
                                const auto _values133 = Row{x_5818, y_5819, z_5820};
                                ctx.set(_table131, _key132, _values133[2]);
                                ctx.set(_table129, _key130, _values133[1]);
                                ctx.set(_table127, _key128, _values133[0]);
                            }
                            multiply_7278_260(ctx, Row{out_5854, i_5850, b_5851, c_5852, w_5853, target_5817});
                        }
                    }
                }
            }
            {
                const auto _values134 = Row{k_5815, target_5817};
                prev_5801 = _values134[1];
                parent_5800 = _values134[0];
            }
            {
                const auto _values135 = Row{x_5818, y_5819, z_5820};
                pz_5804 = _values135[2];
                py_5803 = _values135[1];
                px_5802 = _values135[0];
            }
        }
    }
    return {};
}

// IAS reference, line 9482
Row worldBounds_9482_350(Context& ctx, const Row& args, Cell* min_4309, Cell* max_4308) {
    Value cols_5856 = args[0];
    {
        const Value _table2 = cols_5856;
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __5857 = Value{_index3};
            Value c_5858 = _entry1;
            Value r_5859 = ctx.get(c_5858, Value{"extent"});
            if ((r_5859).truth()) {
                pointBounds_8928_330(ctx, Row{c_5858, r_5859}, min_4309, max_4308);
            }
        }
    }
    return {};
}

// IAS reference, line 9492
Row copyBodyColliders_9492_351(Context& ctx, const Row& args) {
    Value fast_5861 = args[0];
    Value p_5862 = ctx.get(fast_5861, Value{"contacts"});
    {
        const Value _table2 = ctx.get(p_5862, Value{"colliders"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __5863 = Value{_index3};
            Value i_5864 = _entry1;
            const auto _values4 = Row{ctx.get(ctx.get(p_5862, Value{"cols"}), i_5864), ctx.get(ctx.get(fast_5861, Value{"cols"}), i_5864)};
            Value src_5865 = _values4[0];
            Value c_5866 = _values4[1];
            {
                const Value _table5 = c_5866;
                const Value _key6 = Value{1.0};
                const Value _table7 = c_5866;
                const Value _key8 = Value{2.0};
                const Value _table9 = c_5866;
                const Value _key10 = Value{3.0};
                const auto _values11 = Row{ctx.get(src_5865, Value{1.0}), ctx.get(src_5865, Value{2.0}), ctx.get(src_5865, Value{3.0})};
                ctx.set(_table9, _key10, _values11[2]);
                ctx.set(_table7, _key8, _values11[1]);
                ctx.set(_table5, _key6, _values11[0]);
            }
            const auto _values12 = Row{ctx.get(src_5865, Value{4.0}), ctx.get(src_5865, Value{5.0}), ctx.get(src_5865, Value{6.0})};
            Value x_5867 = _values12[0];
            Value y_5868 = _values12[1];
            Value z_5869 = _values12[2];
            {
                const Value _table13 = c_5866;
                const Value _key14 = Value{4.0};
                const Value _table15 = c_5866;
                const Value _key16 = Value{5.0};
                const Value _table17 = c_5866;
                const Value _key18 = Value{6.0};
                const auto _values19 = Row{x_5867, y_5868, z_5869};
                ctx.set(_table17, _key18, _values19[2]);
                ctx.set(_table15, _key16, _values19[1]);
                ctx.set(_table13, _key14, _values19[0]);
            }
            Value length_5870 = Value{((((x_5867).number() * (x_5867).number()) + ((y_5868).number() * (y_5868).number())) + ((z_5869).number() * (z_5869).number()))};
            put(ctx, { c_5866, Value{7.0}, ([&] { const Value _operand20 = ([&] { const Value _operand21 = ([&] { const Value _operand22 = Value{(ctx.get(src_5865, Value{9.0}) == Value{1.0})}; return _operand22.truth() ? Value{(Value{1e-12} < length_5870)} : _operand22; }()); return _operand21.truth() ? Value{(1.0 / (length_5870).number())} : _operand21; }()); return !_operand20.truth() ? Value{0.0} : _operand20; }()) });
            {
                const Value _table23 = c_5866;
                const Value _key24 = Value{8.0};
                const Value _table25 = c_5866;
                const Value _key26 = Value{9.0};
                const Value _table27 = c_5866;
                const Value _key28 = Value{"inside"};
                const auto _values29 = Row{ctx.get(src_5865, Value{8.0}), ctx.get(src_5865, Value{9.0}), ctx.get(src_5865, Value{"inside"})};
                ctx.set(_table27, _key28, _values29[2]);
                ctx.set(_table25, _key26, _values29[1]);
                ctx.set(_table23, _key24, _values29[0]);
            }
        }
    }
    return {};
}

// IAS reference, line 9504
Row bindSwingContacts_9504_352(Context& ctx, const Row& args, Cell* M_4306, Cell* REFIT_RADIUS_5171, Cell* max_4308) {
    Value p_5871 = args[0];
    Value over_5872 = args[1];
    if ((!((ctx.get(ctx.get(p_5871, Value{"def"}), Value{"links"})).truth()) || !((call(ctx, { ctx.get(M_4306->value, Value{"directParents"}), Row{ctx.get(p_5871, Value{"def"})} })[0]).truth()))) {
        return Row{};
    }
    Value def_5873 = ([&] { auto _table1 = ctx.table(); put(ctx, { _table1, Value{"chains"}, ctx.get(p_5871, Value{"order"}) }); put(ctx, { _table1, Value{"links"}, ctx.get(ctx.get(p_5871, Value{"def"}), Value{"links"}) }); put(ctx, { _table1, Value{"cols"}, ctx.get(ctx.get(p_5871, Value{"def"}), Value{"cols"}) }); return _table1; }());
    Value g_5874 = ([&] { auto _table2 = ctx.table(); put(ctx, { _table2, Value{"def"}, def_5873 }); put(ctx, { _table2, Value{"chains"}, ctx.get(p_5871, Value{"chains"}) }); put(ctx, { _table2, Value{"cols"}, ctx.table() }); put(ctx, { _table2, Value{"contacts"}, p_5871 }); return _table2; }());
    {
        double _index3 = 1.0;
        const double _limit4 = static_cast<double>(ctx.length(ctx.get(def_5873, Value{"cols"})));
        for (; _index3 <= _limit4; ++_index3) {
            Value i_5875 = Value{_index3};
            put(ctx, { ctx.get(g_5874, Value{"cols"}), i_5875, ctx.table() });
        }
    }
    copyBodyColliders_9492_351(ctx, Row{g_5874});
    put(ctx, { g_5874, Value{"refits"}, bindRefits_8408_316(ctx, Row{g_5874, over_5872}, REFIT_RADIUS_5171)[0] });
    if (!((canSwing_9231_340(ctx, Row{g_5874})[0]).truth())) {
        return Row{};
    }
    bindLinks_7468_283(ctx, Row{g_5874}, max_4308);
    {
        const Value _table7 = ctx.get(p_5871, Value{"activeDynamic"});
        for (int _index8 = 1;; ++_index8) {
            const Value _entry6 = ctx.get(_table7, Value{_index8});
            if (_entry6.isNil()) break;
            Value __5876 = Value{_index8};
            Value bar_5877 = _entry6;
            put(ctx, { ctx.get(ctx.get(bar_5877, Value{"ownerA"}), Value{"dynamicChain"}), Value{"bar"}, Value{true} });
            put(ctx, { ctx.get(ctx.get(bar_5877, Value{"ownerB"}), Value{"dynamicChain"}), Value{"bar"}, Value{true} });
            {
                const Value _table10 = ctx.get(bar_5877, Value{"hits"});
                for (int _index11 = 1;; ++_index11) {
                    const Value _entry9 = ctx.get(_table10, Value{_index11});
                    if (_entry9.isNil()) break;
                    Value __5878 = Value{_index11};
                    Value hit_5879 = _entry9;
                    put(ctx, { ctx.get(ctx.get(hit_5879, Value{"state"}), Value{"dynamicChain"}), Value{"bar"}, Value{true} });
                }
            }
        }
    }
    {
        const Value _table13 = ctx.get(g_5874, Value{"refits"});
        for (int _index14 = 1;; ++_index14) {
            const Value _entry12 = ctx.get(_table13, Value{_index14});
            if (_entry12.isNil()) break;
            Value __5880 = Value{_index14};
            Value rows_5881 = _entry12;
            put(ctx, { ctx.get(rows_5881, Value{"states"}), Value{"lastRatio"}, Value{} });
            {
                double _index15 = 2.0;
                const double _limit16 = static_cast<double>(ctx.length(ctx.get(rows_5881, Value{"states"})));
                for (; _index15 <= _limit16; ++_index15) {
                    Value i_5882 = Value{_index15};
                    Value k_5883 = ctx.get(ctx.get(rows_5881, Value{"states"}), i_5882);
                    {
                        const Value _table18 = k_5883;
                        const Value _key19 = Value{4.0};
                        const Value _table20 = k_5883;
                        const Value _key21 = Value{5.0};
                        const Value _table22 = k_5883;
                        const Value _key23 = Value{6.0};
                        const auto _values24 = Row{ctx.get(k_5883, Value{1.0}), ctx.get(k_5883, Value{2.0}), ctx.get(k_5883, Value{3.0})};
                        ctx.set(_table22, _key23, _values24[2]);
                        ctx.set(_table20, _key21, _values24[1]);
                        ctx.set(_table18, _key19, _values24[0]);
                    }
                }
            }
        }
    }
    put(ctx, { g_5874, Value{"swingPlan"}, call(ctx, { ctx.get(M_4306->value, Value{"bindSwing"}), Row{g_5874} })[0] });
    put(ctx, { g_5874, Value{"barOnly"}, ctx.table() });
    {
        const Value _table26 = ctx.get(g_5874, Value{"refits"});
        for (int _index27 = 1;; ++_index27) {
            const Value _entry25 = ctx.get(_table26, Value{_index27});
            if (_entry25.isNil()) break;
            Value __5884 = Value{_index27};
            Value rows_5885 = _entry25;
            if (((ctx.get(ctx.get(rows_5885, Value{"states"}), Value{"bar"})).truth() && !((ctx.get(rows_5885, Value{"linked"})).truth()))) {
                put(ctx, { ctx.get(g_5874, Value{"barOnly"}), Value{(static_cast<double>(ctx.length(ctx.get(g_5874, Value{"barOnly"}))) + 1.0)}, rows_5885 });
            }
        }
    }
    return Row{g_5874};
}

// IAS reference, line 9535
Row swingStep_9535_353(Context& ctx, const Row& args, Cell* predictLeaf_5750, Cell* fitSwing_5791, Cell* linkProjection_4608, Cell* stripFrames_4704, Cell* min_4309, Cell* max_4308, Cell* sqrt_4307) {
    Value p_5886 = args[0];
    Value poses_5887 = args[1];
    Value over_5888 = args[2];
    Value historyOnly_5889 = args[3];
    Value groups_5890 = ctx.get(p_5886, Value{"refits"});
    if ((ctx.get(p_5886, Value{"projectBars"})).truth()) {
        copyBodyColliders_9492_351(ctx, Row{p_5886});
    }
    worldBounds_9482_350(ctx, Row{ctx.get(p_5886, Value{"cols"})}, min_4309, max_4308);
    {
        double _index1 = 1.0;
        const double _limit2 = static_cast<double>(ctx.length(groups_5890));
        for (; _index1 <= _limit2; ++_index1) {
            Value i_5891 = Value{_index1};
            Value rows_5892 = ctx.get(groups_5890, i_5891);
            if ((((ctx.get(rows_5892, Value{"leaf"})).truth() && !((ctx.get(ctx.get(rows_5892, Value{"states"}), Value{"timeRatio"})).truth())) && !((ctx.get(ctx.get(rows_5892, Value{"states"}), Value{"lastRatio"})).truth()))) {
                call(ctx, { predictLeaf_5750->value, Row{rows_5892, poses_5887, ([&] { const Value _operand4 = Value{!((historyOnly_5889).truth())}; return _operand4.truth() ? over_5888 : _operand4; }())} });
            }
            else {
                call(ctx, { fitSwing_5791->value, Row{rows_5892, poses_5887, Value{true}, ([&] { const Value _operand5 = ([&] { const Value _operand6 = Value{!((historyOnly_5889).truth())}; return _operand6.truth() ? Value{!((ctx.get(rows_5892, Value{"linked"})).truth())} : _operand6; }()); return _operand5.truth() ? over_5888 : _operand5; }())} });
            }
        }
    }
    prepareLinks_7525_285(ctx, Row{p_5886, poses_5887}, sqrt_4307, max_4308);
    Value work_5893 = ctx.get(p_5886, Value{"swingPlan"});
    Value passes_5894 = ctx.get(groups_5890, Value{"passes"});
    {
        double _index7 = 1.0;
        const double _limit8 = (passes_5894).number();
        for (; _index7 <= _limit8; ++_index7) {
            Value pass_5895 = Value{_index7};
            {
                double _index10 = 1.0;
                const double _limit11 = static_cast<double>(ctx.length(ctx.get(p_5886, Value{"links"})));
                for (; _index10 <= _limit11; ++_index10) {
                    Value i_5896 = Value{_index10};
                    call(ctx, { linkProjection_4608->value, Row{ctx.get(ctx.get(p_5886, Value{"links"}), i_5896), poses_5887} });
                }
            }
            if ((ctx.get(p_5886, Value{"projectBars"})).truth()) {
                call(ctx, { ctx.get(p_5886, Value{"projectBars"}), Row{pass_5895} });
                {
                    const Value _table14 = ctx.get(p_5886, Value{"barOnly"});
                    for (int _index15 = 1;; ++_index15) {
                        const Value _entry13 = ctx.get(_table14, Value{_index15});
                        if (_entry13.isNil()) break;
                        Value __5897 = Value{_index15};
                        Value rows_5898 = _entry13;
                        if ((ctx.get(ctx.get(rows_5898, Value{"states"}), Value{"dynamicDirty"})).truth()) {
                            call(ctx, { fitSwing_5791->value, Row{rows_5898, poses_5887, Value{false}, over_5888} });
                            put(ctx, { ctx.get(rows_5898, Value{"states"}), Value{"dynamicDirty"}, Value{} });
                        }
                    }
                }
            }
            {
                double _index16 = 1.0;
                const double _limit17 = static_cast<double>(ctx.length(work_5893));
                for (; _index16 <= _limit17; ++_index16) {
                    Value i_5899 = Value{_index16};
                    Value rows_5900 = ctx.get(work_5893, i_5899);
                    call(ctx, { fitSwing_5791->value, Row{rows_5900, poses_5887, Value{false}, ([&] { const Value _operand19 = ([&] { const Value _operand20 = ([&] { const Value _operand21 = Value{!((historyOnly_5889).truth())}; return _operand21.truth() ? Value{(pass_5895 == passes_5894)} : _operand21; }()); return _operand20.truth() ? Value{!((ctx.get(ctx.get(rows_5900, Value{"states"}), Value{"swingStrip"})).truth())} : _operand20; }()); return _operand19.truth() ? over_5888 : _operand19; }())} });
                }
            }
        }
    }
    if ((ctx.get(p_5886, Value{"projectBars"})).truth()) {
        {
            const Value _table23 = groups_5890;
            for (int _index24 = 1;; ++_index24) {
                const Value _entry22 = ctx.get(_table23, Value{_index24});
                if (_entry22.isNil()) break;
                Value __5901 = Value{_index24};
                Value rows_5902 = _entry22;
                Value states_5903 = ctx.get(rows_5902, Value{"states"});
                put(ctx, { states_5903, Value{"lastRatio"}, ctx.get(states_5903, Value{"timeRatio"}) });
                put(ctx, { states_5903, Value{"dynamicDirty"}, Value{} });
            }
        }
    }
    if ((historyOnly_5889).truth()) {
        return Row{};
    }
    if ((ctx.get(p_5886, Value{"stripRows"})).truth()) {
        call(ctx, { stripFrames_4704->value, Row{p_5886, poses_5887, over_5888, Value{true}} });
    }
    return {};
}

// IAS reference, line 9580
Row bindBarFrames_9580_354(Context& ctx, const Row& args) {
    Value g_5905 = args[0];
    Value rows_5906 = args[1];
    if ((Value{static_cast<double>(ctx.length(ctx.get(g_5905, Value{"stripRows"})))} == Value{0.0})) {
        return Row{};
    }
    Value reads_5907 = ctx.table();
    {
        const Value _table2 = ctx.get(rows_5906, Value{"bars"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __5908 = Value{_index3};
            Value bar_5909 = _entry1;
            Value c_5910 = ctx.get(bar_5909, Value{"shape"});
            if (((((ctx.get(c_5910, Value{3.0}) != Value{0.0}) || (ctx.get(c_5910, Value{4.0}) != Value{0.0})) || (ctx.get(c_5910, Value{5.0}) != Value{0.0})) || ((ctx.get(c_5910, Value{10.0}) == Value{1.0}) && (((ctx.get(c_5910, Value{6.0}) != Value{0.0}) || (ctx.get(c_5910, Value{7.0}) != Value{0.0})) || (ctx.get(c_5910, Value{8.0}) != Value{0.0}))))) {
                put(ctx, { reads_5907, ctx.get(c_5910, Value{1.0}), Value{true} });
            }
        }
    }
    {
        const Value _table5 = ctx.get(g_5905, Value{"order"});
        for (int _index6 = 1;; ++_index6) {
            const Value _entry4 = ctx.get(_table5, Value{_index6});
            if (_entry4.isNil()) break;
            Value __5911 = Value{_index6};
            Value ch_5912 = _entry4;
            if ((ctx.get(ch_5912, Value{"attach"})).truth()) {
                put(ctx, { reads_5907, ctx.get(ch_5912, Value{"attach"}), Value{true} });
            }
        }
    }
    if (!((call(ctx, { ctx.global("next"), Row{reads_5907} })[0]).truth())) {
        return Row{};
    }
    const auto _values7 = Row{ctx.table(), ctx.table()};
    Value mounts_5913 = _values7[0];
    Value remaining_5914 = _values7[1];
    {
        const Value _table9 = ctx.get(g_5905, Value{"stripRows"});
        for (int _index10 = 1;; ++_index10) {
            const Value _entry8 = ctx.get(_table9, Value{_index10});
            if (_entry8.isNil()) break;
            Value __5915 = Value{_index10};
            Value row_5916 = _entry8;
            Value list_5917 = ([&] { const Value _operand11 = ([&] { const Value _operand12 = ctx.get(reads_5907, ctx.get(row_5916, Value{5.0})); return _operand12.truth() ? mounts_5913 : _operand12; }()); return !_operand11.truth() ? remaining_5914 : _operand11; }());
            put(ctx, { list_5917, Value{(static_cast<double>(ctx.length(list_5917)) + 1.0)}, row_5916 });
        }
    }
    if ((Value{0.0} < Value{static_cast<double>(ctx.length(mounts_5913))})) {
        {
            const Value _table13 = rows_5906;
            const Value _key14 = Value{"mounts"};
            const Value _table15 = rows_5906;
            const Value _key16 = Value{"remaining"};
            const auto _values17 = Row{mounts_5913, remaining_5914};
            ctx.set(_table15, _key16, _values17[1]);
            ctx.set(_table13, _key14, _values17[0]);
        }
    }
    return {};
}

// IAS reference, line 9604
Row ordinaryGroup_9604_355(Context& ctx, const Row& args) {
    Value p_5919 = args[0];
    Value g_5920 = args[1];
    Value rows_5921 = ([&] { auto _table1 = ctx.table(); put(ctx, { _table1, Value{"active"}, ctx.table() }); put(ctx, { _table1, Value{"passes"}, ctx.get(ctx.get(p_5919, Value{"refits"}), Value{"passes"}) }); put(ctx, { _table1, Value{"capsules"}, ctx.get(g_5920, Value{"capsules"}) }); put(ctx, { _table1, Value{"localSpace"}, Value{!(((((ctx.get(g_5920, Value{"bars"})).truth() || (ctx.get(g_5920, Value{"nested"})).truth()) || (ctx.get(g_5920, Value{"capsules"})).truth()) || (ctx.get(g_5920, Value{"stripSamples"})).truth()))} }); return _table1; }());
    Value def_5922 = ([&] { auto _table2 = ctx.table(); put(ctx, { _table2, Value{"chains"}, ctx.get(g_5920, Value{"order"}) }); put(ctx, { _table2, Value{"cols"}, ctx.get(ctx.get(p_5919, Value{"def"}), Value{"cols"}) }); put(ctx, { _table2, Value{"localBones"}, ctx.table() }); put(ctx, { _table2, Value{"sources"}, ctx.get(ctx.get(p_5919, Value{"def"}), Value{"sources"}) }); put(ctx, { _table2, Value{"rules"}, ctx.table() }); return _table2; }());
    if ((ctx.get(g_5920, Value{"bars"})).truth()) {
        put(ctx, { def_5922, Value{"dynamic"}, ctx.table() });
        put(ctx, { rows_5921, Value{"bars"}, ctx.table() });
        {
            const Value _table4 = ctx.get(g_5920, Value{"bars"});
            for (int _index5 = 1;; ++_index5) {
                const Value _entry3 = ctx.get(_table4, Value{_index5});
                if (_entry3.isNil()) break;
                Value __5923 = Value{_index5};
                Value i_5924 = _entry3;
                put(ctx, { ctx.get(def_5922, Value{"dynamic"}), Value{(static_cast<double>(ctx.length(ctx.get(def_5922, Value{"dynamic"}))) + 1.0)}, ctx.get(ctx.get(ctx.get(p_5919, Value{"def"}), Value{"dynamic"}), i_5924) });
                put(ctx, { ctx.get(rows_5921, Value{"bars"}), Value{(static_cast<double>(ctx.length(ctx.get(rows_5921, Value{"bars"}))) + 1.0)}, ctx.get(ctx.get(ctx.get(p_5919, Value{"refits"}), Value{"bars"}), i_5924) });
            }
        }
        bindBarFrames_9580_354(ctx, Row{g_5920, rows_5921});
    }
    {
        const Value _table7 = ctx.get(g_5920, Value{"indices"});
        for (int _index8 = 1;; ++_index8) {
            const Value _entry6 = ctx.get(_table7, Value{_index8});
            if (_entry6.isNil()) break;
            Value __5925 = Value{_index8};
            Value i_5926 = _entry6;
            Value row_5927 = ctx.get(ctx.get(p_5919, Value{"refits"}), i_5926);
            put(ctx, { rows_5921, Value{(static_cast<double>(ctx.length(rows_5921)) + 1.0)}, row_5927 });
            if (((ctx.get(row_5927, Value{"publish"})).truth() || (ctx.get(ctx.get(row_5927, Value{"chain"}), Value{"root_swing"})).truth())) {
                put(ctx, { rows_5921, Value{"localSpace"}, Value{false} });
            }
            {
                double _index9 = 2.0;
                const double _limit10 = static_cast<double>(ctx.length(row_5927));
                for (; _index9 <= _limit10; ++_index9) {
                    Value j_5928 = Value{_index9};
                    if (((ctx.get(ctx.get(row_5927, j_5928), Value{"axis"})).truth() || (ctx.get(ctx.get(row_5927, j_5928), Value{"fullContacts"})).truth())) {
                        put(ctx, { rows_5921, Value{"localSpace"}, Value{false} });
                    }
                }
            }
        }
    }
    {
        const Value _table12 = g_5920;
        const Value _key13 = Value{"def"};
        const Value _table14 = g_5920;
        const Value _key15 = Value{"cols"};
        const Value _table16 = g_5920;
        const Value _key17 = Value{"nodes"};
        const Value _table18 = g_5920;
        const Value _key19 = Value{"refits"};
        const auto _values20 = Row{def_5922, ctx.get(p_5919, Value{"cols"}), ctx.get(p_5919, Value{"nodes"}), rows_5921};
        ctx.set(_table18, _key19, _values20[3]);
        ctx.set(_table16, _key17, _values20[2]);
        ctx.set(_table14, _key15, _values20[1]);
        ctx.set(_table12, _key13, _values20[0]);
    }
    put(ctx, { g_5920, Value{"stripFeedback"}, ([&] { const Value _operand21 = ctx.get(def_5922, Value{"dynamic"}); return !_operand21.truth() ? ctx.get(g_5920, Value{"nested"}) : _operand21; }()) });
    return {};
}

// IAS reference, line 9629
Row bindLocalGroup_9629_356(Context& ctx, const Row& args, Cell* unpack_1, Cell* sqrt_4307, Cell* LOCAL_PASSES_5396, Cell* PLANE_PASSES_5397, Cell* min_4309, Cell* max_4308) {
    Value g_5930 = args[0];
    Value poses_5931 = args[1];
    Value current_5932 = args[2];
    if ((!((ctx.get(ctx.get(g_5930, Value{"refits"}), Value{"localSpace"})).truth()) || (Value{static_cast<double>(ctx.length(ctx.get(g_5930, Value{"links"})))} == Value{0.0}))) {
        return Row{};
    }
    const auto _values1 = Row{ctx.table(), ctx.table(), ctx.table()};
    Value definitions_5933 = _values1[0];
    Value localCols_5934 = _values1[1];
    Value byId_5935 = _values1[2];
    {
        const Value _table3 = ctx.get(g_5930, Value{"order"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __5936 = Value{_index4};
            Value ch_5937 = _entry2;
            {
                double _index5 = 2.0;
                const double _limit6 = static_cast<double>(ctx.length(ctx.get(ch_5937, Value{"j"})));
                for (; _index5 <= _limit6; ++_index5) {
                    Value n_5938 = Value{_index5};
                    {
                        const Value _table9 = ctx.get(ctx.get(ctx.get(ch_5937, Value{"j"}), n_5938), Value{7.0});
                        for (int _index10 = 1;; ++_index10) {
                            const Value _entry8 = ctx.get(_table9, Value{_index10});
                            if (_entry8.isNil()) break;
                            Value __5939 = Value{_index10};
                            Value idx_5940 = _entry8;
                            if (!((ctx.get(byId_5935, idx_5940)).truth())) {
                                Value col_5941 = ctx.table();
                                put(ctx, { byId_5935, idx_5940, col_5941 });
                                put(ctx, { localCols_5934, Value{(static_cast<double>(ctx.length(localCols_5934)) + 1.0)}, col_5941 });
                                put(ctx, { definitions_5933, Value{(static_cast<double>(ctx.length(definitions_5933)) + 1.0)}, ctx.get(ctx.get(ctx.get(g_5930, Value{"def"}), Value{"cols"}), idx_5940) });
                            }
                        }
                    }
                }
            }
        }
    }
    Value all_5942 = ctx.get(ctx.get(g_5930, Value{"def"}), Value{"cols"});
    put(ctx, { ctx.get(g_5930, Value{"def"}), Value{"cols"}, definitions_5933 });
    Value plan_5943 = localStripPlan_8792_327(ctx, Row{g_5930}, unpack_1, sqrt_4307, LOCAL_PASSES_5396, PLANE_PASSES_5397, min_4309, max_4308)[0];
    if (!((plan_5943).truth())) {
        put(ctx, { ctx.get(g_5930, Value{"def"}), Value{"cols"}, all_5942 });
        return Row{};
    }
    {
        const Value _table12 = ctx.get(g_5930, Value{"chains"});
        for (int _index13 = 1;; ++_index13) {
            const Value _entry11 = ctx.get(_table12, Value{_index13});
            if (_entry11.isNil()) break;
            Value __5944 = Value{_index13};
            Value states_5945 = _entry11;
            {
                double _index14 = 2.0;
                const double _limit15 = static_cast<double>(ctx.length(states_5945));
                for (; _index14 <= _limit15; ++_index14) {
                    Value n_5946 = Value{_index14};
                    Value k_5947 = ctx.get(states_5945, n_5946);
                    Value contacts_5948 = ctx.table();
                    {
                        const Value _table18 = ctx.get(ctx.get(k_5947, Value{"joint"}), Value{7.0});
                        for (int _index19 = 1;; ++_index19) {
                            const Value _entry17 = ctx.get(_table18, Value{_index19});
                            if (_entry17.isNil()) break;
                            Value i_5949 = Value{_index19};
                            Value idx_5950 = _entry17;
                            Value row_5951 = ctx.get(ctx.get(k_5947, Value{"contacts"}), i_5949);
                            put(ctx, { contacts_5948, i_5949, ctx.table(Row{ctx.get(byId_5935, idx_5950), ctx.get(row_5951, Value{2.0}), ctx.get(row_5951, Value{3.0}), ctx.get(row_5951, Value{4.0})}) });
                        }
                    }
                    put(ctx, { k_5947, Value{"contacts"}, contacts_5948 });
                }
            }
        }
    }
    put(ctx, { g_5930, Value{"cols"}, localCols_5934 });
    freshLocal_9100_336(ctx, Row{g_5930, plan_5943, ctx.get(poses_5931, ctx.get(plan_5943, Value{"root"})), current_5932}, max_4308);
    Value output_5952 = ctx.table();
    {
        const Value _table21 = ctx.get(ctx.get(g_5930, Value{"def"}), Value{"localBones"});
        for (int _index22 = 1;; ++_index22) {
            const Value _entry20 = ctx.get(_table21, Value{_index22});
            if (_entry20.isNil()) break;
            Value __5953 = Value{_index22};
            Value bone_5954 = _entry20;
            put(ctx, { output_5952, ctx.get(bone_5954, Value{1.0}), ctx.table() });
        }
    }
    {
        const Value _table23 = g_5930;
        const Value _key24 = Value{"localOutput"};
        const Value _table25 = g_5930;
        const Value _key26 = Value{"localPlan"};
        const auto _values27 = Row{output_5952, plan_5943};
        ctx.set(_table25, _key26, _values27[1]);
        ctx.set(_table23, _key24, _values27[0]);
    }
    return Row{Value{true}};
}

// IAS reference, line 9675
Row bindWorld_9675_357(Context& ctx, const Row& args, Cell* max_4308) {
    Value g_5956 = args[0];
    put(ctx, { g_5956, Value{"world"}, ([&] { const Value _operand1 = Value{(Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(g_5956, Value{"links"})))})}; return !_operand1.truth() ? Value{(ctx.get(g_5956, Value{"bars"}) != Value{})} : _operand1; }()) });
    {
        const Value _table3 = ctx.get(g_5956, Value{"refits"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __5957 = Value{_index4};
            Value rows_5958 = _entry2;
            Value ch_5959 = ctx.get(rows_5958, Value{"chain"});
            Value independent_5960 = ([&] { const Value _operand5 = ctx.get(rows_5958, Value{"linked"}); return _operand5.truth() ? Value{!(((((ctx.get(rows_5958, Value{"publish"})).truth() || (ctx.get(rows_5958, Value{"parent"})).truth()) || (ctx.get(rows_5958, Value{"restoreRoot"})).truth()) || (ctx.get(ch_5959, Value{"attach"})).truth()))} : _operand5; }());
            if ((ctx.get(ch_5959, Value{"attach"})).truth()) {
                {
                    const Value _table6 = rows_5958;
                    const Value _key7 = Value{"branch"};
                    const Value _table8 = rows_5958;
                    const Value _key9 = Value{"delta"};
                    const Value _table10 = rows_5958;
                    const Value _key11 = Value{"mount"};
                    const auto _values12 = Row{ctx.table(), ctx.table(), ctx.table()};
                    ctx.set(_table10, _key11, _values12[2]);
                    ctx.set(_table8, _key9, _values12[1]);
                    ctx.set(_table6, _key7, _values12[0]);
                }
                {
                    const Value _table14 = ctx.get(ch_5959, Value{"j"});
                    for (int _index15 = 1;; ++_index15) {
                        const Value _entry13 = ctx.get(_table14, Value{_index15});
                        if (_entry13.isNil()) break;
                        Value __5961 = Value{_index15};
                        Value j_5962 = _entry13;
                        put(ctx, { ctx.get(rows_5958, Value{"branch"}), ctx.get(ctx.get(j_5962, Value{1.0}), Value{1.0}), ctx.table() });
                    }
                }
            }
            {
                double _index16 = 2.0;
                const double _limit17 = static_cast<double>(ctx.length(rows_5958));
                for (; _index16 <= _limit17; ++_index16) {
                    Value n_5963 = Value{_index16};
                    Value edge_5964 = ctx.get(rows_5958, n_5963);
                    if ((ctx.get(edge_5964, Value{"axis"})).truth()) {
                        independent_5960 = Value{false};
                    }
                    {
                        const Value _table20 = ctx.get(edge_5964, Value{"contacts"});
                        for (int _index21 = 1;; ++_index21) {
                            const Value _entry19 = ctx.get(_table20, Value{_index21});
                            if (_entry19.isNil()) break;
                            Value __5965 = Value{_index21};
                            Value contact_5966 = _entry19;
                            Value col_5967 = ctx.get(contact_5966, Value{1.0});
                            if (((ctx.get(col_5967, Value{"inside"})).truth() && (ctx.get(col_5967, Value{9.0}) != Value{2.0}))) {
                                put(ctx, { col_5967, Value{"extent"}, Value{0.0} });
                                Value radius_5968 = Value{std::max(0.0, ((ctx.get(col_5967, Value{8.0})).number() - (ctx.get(ctx.get(edge_5964, Value{"joint"}), Value{6.0})).number()))};
                                put(ctx, { contact_5966, Value{"inside"}, Value{true} });
                                {
                                    const Value _table22 = contact_5966;
                                    const Value _key23 = Value{2.0};
                                    const Value _table24 = contact_5966;
                                    const Value _key25 = Value{3.0};
                                    const auto _values26 = Row{radius_5968, Value{((radius_5968).number() * (radius_5968).number())}};
                                    ctx.set(_table24, _key25, _values26[1]);
                                    ctx.set(_table22, _key23, _values26[0]);
                                }
                                put(ctx, { rows_5958, Value{"inside"}, Value{true} });
                            }
                            else {
                                put(ctx, { col_5967, Value{"extent"}, Value{std::max((([&] { const Value _operand27 = ctx.get(col_5967, Value{"extent"}); return !_operand27.truth() ? Value{0.0} : _operand27; }())).number(), (std::abs((ctx.get(contact_5966, Value{2.0})).number()) + 1e-6))} });
                            }
                        }
                    }
                }
            }
            if ((independent_5960).truth()) {
                bindPredictor_9306_346(ctx, Row{rows_5958});
                put(ctx, { rows_5958, Value{"independent"}, Value{true} });
            }
        }
    }
    {
        const Value _table29 = ctx.get(g_5956, Value{"links"});
        for (int _index30 = 1;; ++_index30) {
            const Value _entry28 = ctx.get(_table29, Value{_index30});
            if (_entry28.isNil()) break;
            Value __5969 = Value{_index30};
            Value link_5970 = _entry28;
            if ((ctx.get(link_5970, Value{"edges"})).truth()) {
                {
                    const Value _table31 = ctx.get(link_5970, Value{"a"});
                    const Value _key32 = Value{"worldStrip"};
                    const Value _table33 = ctx.get(link_5970, Value{"b"});
                    const Value _key34 = Value{"worldStrip"};
                    const auto _values35 = Row{Value{true}, Value{true}};
                    ctx.set(_table33, _key34, _values35[1]);
                    ctx.set(_table31, _key32, _values35[0]);
                }
            }
        }
    }
    return {};
}

// IAS reference, line 9715
Row fitWorld_9715_358(Context& ctx, const Row& args, Cell* sqrt_4307, Cell* fitCone_5448, Cell* staticPoints_5482, Cell* max_4308, Cell* min_4309, Cell* atan2_2) {
    Value rows_5972 = args[0];
    Value poses_5973 = args[1];
    Value over_5974 = args[2];
    Value project_5975 = args[3];
    const auto _values1 = Row{ctx.get(rows_5972, Value{"chain"}), ctx.get(rows_5972, Value{"states"}), ctx.get(rows_5972, Value{"rotation"})};
    Value ch_5976 = _values1[0];
    Value states_5977 = _values1[1];
    Value q_5978 = _values1[2];
    if ((ctx.get(ch_5976, Value{"attach"})).truth()) {
        const auto _values2 = Row{ctx.get(poses_5973, ctx.get(ch_5976, Value{"attach"})), ctx.get(over_5974, ctx.get(ch_5976, Value{"attach"}))};
        Value src_5979 = _values2[0];
        Value dst_5980 = _values2[1];
        Value mount_5981 = ctx.get(rows_5972, Value{"mount"});
        if ((!((project_5975).truth()) || !((((((((ctx.get(mount_5981, Value{1.0}) == ctx.get(dst_5980, Value{1.0})) && (ctx.get(mount_5981, Value{2.0}) == ctx.get(dst_5980, Value{2.0}))) && (ctx.get(mount_5981, Value{3.0}) == ctx.get(dst_5980, Value{3.0}))) && (ctx.get(mount_5981, Value{4.0}) == ctx.get(dst_5980, Value{4.0}))) && (ctx.get(mount_5981, Value{5.0}) == ctx.get(dst_5980, Value{5.0}))) && (ctx.get(mount_5981, Value{6.0}) == ctx.get(dst_5980, Value{6.0}))) && (ctx.get(mount_5981, Value{7.0}) == ctx.get(dst_5980, Value{7.0})))))) {
            Value delta_5982 = frameDelta_7308_262(ctx, Row{src_5979, dst_5980, ctx.get(rows_5972, Value{"delta"})})[0];
            for (const auto& _entry3 : ctx.pairs(ctx.get(rows_5972, Value{"branch"}))) {
                Value id_5983 = _entry3.first;
                Value out_5984 = _entry3.second;
                movePose_7315_263(ctx, Row{ctx.get(poses_5973, id_5983), src_5979, dst_5980, delta_5982, out_5984});
            }
            copyValues_8358_314(ctx, Row{mount_5981, dst_5980, Value{7.0}});
        }
        poses_5973 = ctx.get(rows_5972, Value{"branch"});
    }
    Value emit_5985 = ([&] { const Value _operand4 = ctx.get(rows_5972, Value{"publish"}); return _operand4.truth() ? ctx.get(ch_5976, Value{"root_swing"}) : _operand4; }());
    Value node_5986 = ctx.get(ctx.get(ctx.get(ctx.get(ch_5976, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0});
    Value prev_5987 = ctx.get(poses_5973, node_5986);
    Value base_5988 = ([&] { const Value _operand5 = Value{!((ctx.get(ch_5976, Value{"root_swing"})).truth())}; return _operand5.truth() ? ctx.get(over_5974, node_5986) : _operand5; }());
    if (!(((base_5988).truth() && (ctx.get(base_5988, Value{1.0})).truth()))) {
        base_5988 = prev_5987;
    }
    const auto _values6 = Row{ctx.get(base_5988, Value{1.0}), ctx.get(base_5988, Value{2.0}), ctx.get(base_5988, Value{3.0})};
    Value px_5989 = _values6[0];
    Value py_5990 = _values6[1];
    Value pz_5991 = _values6[2];
    Value root_5992 = ctx.get(states_5977, Value{1.0});
    const auto _values7 = Row{ctx.get(root_5992, Value{1.0}), ctx.get(root_5992, Value{2.0}), ctx.get(root_5992, Value{3.0})};
    Value ax_5993 = _values7[0];
    Value ay_5994 = _values7[1];
    Value az_5995 = _values7[2];
    const auto _values8 = Row{ax_5993, ay_5994, az_5995};
    Value rx_5996 = _values8[0];
    Value ry_5997 = _values8[1];
    Value rz_5998 = _values8[2];
    {
        const Value _table9 = root_5992;
        const Value _key10 = Value{1.0};
        const Value _table11 = root_5992;
        const Value _key12 = Value{2.0};
        const Value _table13 = root_5992;
        const Value _key14 = Value{3.0};
        const auto _values15 = Row{px_5989, py_5990, pz_5991};
        ctx.set(_table13, _key14, _values15[2]);
        ctx.set(_table11, _key12, _values15[1]);
        ctx.set(_table9, _key10, _values15[0]);
    }
    {
        const Value _table16 = root_5992;
        const Value _key17 = Value{4.0};
        const Value _table18 = root_5992;
        const Value _key19 = Value{5.0};
        const Value _table20 = root_5992;
        const Value _key21 = Value{6.0};
        const auto _values22 = Row{px_5989, py_5990, pz_5991};
        ctx.set(_table20, _key21, _values22[2]);
        ctx.set(_table18, _key19, _values22[1]);
        ctx.set(_table16, _key17, _values22[0]);
    }
    {
        const Value _table23 = root_5992;
        const Value _key24 = Value{7.0};
        const Value _table25 = root_5992;
        const Value _key26 = Value{8.0};
        const Value _table27 = root_5992;
        const Value _key28 = Value{9.0};
        const auto _values29 = Row{ctx.get(prev_5987, Value{1.0}), ctx.get(prev_5987, Value{2.0}), ctx.get(prev_5987, Value{3.0})};
        ctx.set(_table27, _key28, _values29[2]);
        ctx.set(_table25, _key26, _values29[1]);
        ctx.set(_table23, _key24, _values29[0]);
    }
    {
        const Value _table30 = ctx.get(rows_5972, Value{1.0});
        const Value _key31 = Value{1.0};
        const Value _table32 = ctx.get(rows_5972, Value{1.0});
        const Value _key33 = Value{2.0};
        const Value _table34 = ctx.get(rows_5972, Value{1.0});
        const Value _key35 = Value{3.0};
        const auto _values36 = Row{px_5989, py_5990, pz_5991};
        ctx.set(_table34, _key35, _values36[2]);
        ctx.set(_table32, _key33, _values36[1]);
        ctx.set(_table30, _key31, _values36[0]);
    }
    put(ctx, { rows_5972, Value{"first"}, Value{2.0} });
    {
        const Value _table37 = q_5978;
        const Value _key38 = Value{4.0};
        const Value _table39 = q_5978;
        const Value _key40 = Value{5.0};
        const Value _table41 = q_5978;
        const Value _key42 = Value{6.0};
        const Value _table43 = q_5978;
        const Value _key44 = Value{7.0};
        const auto _values45 = Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}};
        ctx.set(_table43, _key44, _values45[3]);
        ctx.set(_table41, _key42, _values45[2]);
        ctx.set(_table39, _key40, _values45[1]);
        ctx.set(_table37, _key38, _values45[0]);
    }
    Value force_5999 = ctx.get(ch_5976, Value{"force"});
    {
        double _index46 = 2.0;
        const double _limit47 = static_cast<double>(ctx.length(rows_5972));
        for (; _index46 <= _limit47; ++_index46) {
            Value n_6000 = Value{_index46};
            Value edge_6001 = ctx.get(rows_5972, n_6000);
            const auto _values49 = Row{ctx.get(edge_6001, Value{"k"}), ctx.get(edge_6001, Value{"joint"})};
            Value k_6002 = _values49[0];
            Value j_6003 = _values49[1];
            Value target_6004 = ctx.get(poses_5973, ctx.get(ctx.get(j_6003, Value{1.0}), Value{1.0}));
            const auto _values50 = Row{ctx.get(target_6004, Value{1.0}), ctx.get(target_6004, Value{2.0}), ctx.get(target_6004, Value{3.0})};
            Value tx_6005 = _values50[0];
            Value ty_6006 = _values50[1];
            Value tz_6007 = _values50[2];
            const auto _values51 = Row{Value{((tx_6005).number() - (ctx.get(prev_5987, Value{1.0})).number())}, Value{((ty_6006).number() - (ctx.get(prev_5987, Value{2.0})).number())}, Value{((tz_6007).number() - (ctx.get(prev_5987, Value{3.0})).number())}};
            Value u_6008 = _values51[0];
            Value v_6009 = _values51[1];
            Value w_6010 = _values51[2];
            Value length_6011 = Value{std::sqrt(((((u_6008).number() * (u_6008).number()) + ((v_6009).number() * (v_6009).number())) + ((w_6010).number() * (w_6010).number())))};
            const auto _values52 = direction_7261_258(ctx, Row{u_6008, v_6009, w_6010, Value{0.0}, Value{0.0}, Value{1.0}}, sqrt_4307);
            Value ux_6012 = _values52[0];
            Value uy_6013 = _values52[1];
            Value uz_6014 = _values52[2];
            {
                const Value _table53 = edge_6001;
                const Value _key54 = Value{"length"};
                const Value _table55 = edge_6001;
                const Value _key56 = Value{"len"};
                const auto _values57 = Row{length_6011, length_6011};
                ctx.set(_table55, _key56, _values57[1]);
                ctx.set(_table53, _key54, _values57[0]);
            }
            {
                const Value _table58 = edge_6001;
                const Value _key59 = Value{"ux"};
                const Value _table60 = edge_6001;
                const Value _key61 = Value{"uy"};
                const Value _table62 = edge_6001;
                const Value _key63 = Value{"uz"};
                const auto _values64 = Row{ux_6012, uy_6013, uz_6014};
                ctx.set(_table62, _key63, _values64[2]);
                ctx.set(_table60, _key61, _values64[1]);
                ctx.set(_table58, _key59, _values64[0]);
            }
            {
                const Value _table65 = edge_6001;
                const Value _key66 = Value{"inputX"};
                const Value _table67 = edge_6001;
                const Value _key68 = Value{"dx"};
                const Value _table69 = edge_6001;
                const Value _key70 = Value{"count"};
                const auto _values71 = Row{Value{}, Value{}, Value{}};
                ctx.set(_table69, _key70, _values71[2]);
                ctx.set(_table67, _key68, _values71[1]);
                ctx.set(_table65, _key66, _values71[0]);
            }
            const auto _values72 = Row{ux_6012, uy_6013, uz_6014};
            Value dx_6015 = _values72[0];
            Value dy_6016 = _values72[1];
            Value dz_6017 = _values72[2];
            if (((ctx.get(ch_5976, Value{"bend"})).truth() && (Value{2.0} < n_6000))) {
                {
                    const auto _values73 = rotate_7252_256(ctx, Row{q_5978, ux_6012, uy_6013, uz_6014});
                    dz_6017 = _values73[2];
                    dy_6016 = _values73[1];
                    dx_6015 = _values73[0];
                }
            }
            const auto _values74 = Row{ctx.get(k_6002, Value{1.0}), ctx.get(k_6002, Value{2.0}), ctx.get(k_6002, Value{3.0})};
            Value x_6018 = _values74[0];
            Value y_6019 = _values74[1];
            Value z_6020 = _values74[2];
            if (!((project_5975).truth())) {
                const auto _values75 = Row{ctx.get(j_6003, Value{3.0}), ctx.get(j_6003, Value{2.0})};
                Value damping_6021 = _values75[0];
                Value h_6022 = _values75[1];
                Value vx_6023 = Value{((((x_6018).number() + (((x_6018).number() - (ctx.get(k_6002, Value{4.0})).number()) * (1.0 - (damping_6021).number()))) + (((tx_6005).number() - (ctx.get(k_6002, Value{7.0})).number()) * (damping_6021).number())) + (ctx.get(force_5999, Value{1.0})).number())};
                Value vy_6024 = Value{((((y_6019).number() + (((y_6019).number() - (ctx.get(k_6002, Value{5.0})).number()) * (1.0 - (damping_6021).number()))) + (((ty_6006).number() - (ctx.get(k_6002, Value{8.0})).number()) * (damping_6021).number())) + (ctx.get(force_5999, Value{2.0})).number())};
                Value vz_6025 = Value{((((z_6020).number() + (((z_6020).number() - (ctx.get(k_6002, Value{6.0})).number()) * (1.0 - (damping_6021).number()))) + (((tz_6007).number() - (ctx.get(k_6002, Value{9.0})).number()) * (damping_6021).number())) + (ctx.get(force_5999, Value{3.0})).number())};
                {
                    const Value _table76 = k_6002;
                    const Value _key77 = Value{4.0};
                    const Value _table78 = k_6002;
                    const Value _key79 = Value{5.0};
                    const Value _table80 = k_6002;
                    const Value _key81 = Value{6.0};
                    const auto _values82 = Row{x_6018, y_6019, z_6020};
                    ctx.set(_table80, _key81, _values82[2]);
                    ctx.set(_table78, _key79, _values82[1]);
                    ctx.set(_table76, _key77, _values82[0]);
                }
                if ((ctx.get(ch_5976, Value{"bend"})).truth()) {
                    {
                        const auto _values83 = Row{Value{((((ax_5993).number() + (ctx.get(root_5992, Value{1.0})).number()) - (rx_5996).number()) + ((dx_6015).number() * (length_6011).number()))}, Value{((((ay_5994).number() + (ctx.get(root_5992, Value{2.0})).number()) - (ry_5997).number()) + ((dy_6016).number() * (length_6011).number()))}, Value{((((az_5995).number() + (ctx.get(root_5992, Value{3.0})).number()) - (rz_5998).number()) + ((dz_6017).number() * (length_6011).number()))}};
                        tz_6007 = _values83[2];
                        ty_6006 = _values83[1];
                        tx_6005 = _values83[0];
                    }
                    {
                        const auto _values84 = Row{x_6018, y_6019, z_6020};
                        az_5995 = _values84[2];
                        ay_5994 = _values84[1];
                        ax_5993 = _values84[0];
                    }
                }
                {
                    const auto _values85 = Row{Value{((vx_6023).number() + (((tx_6005).number() - (vx_6023).number()) * (h_6022).number()))}, Value{((vy_6024).number() + (((ty_6006).number() - (vy_6024).number()) * (h_6022).number()))}, Value{((vz_6025).number() + (((tz_6007).number() - (vz_6025).number()) * (h_6022).number()))}};
                    z_6020 = _values85[2];
                    y_6019 = _values85[1];
                    x_6018 = _values85[0];
                }
            }
            {
                const Value _table86 = k_6002;
                const Value _key87 = Value{7.0};
                const Value _table88 = k_6002;
                const Value _key89 = Value{8.0};
                const Value _table90 = k_6002;
                const Value _key91 = Value{9.0};
                const auto _values92 = Row{ctx.get(target_6004, Value{1.0}), ctx.get(target_6004, Value{2.0}), ctx.get(target_6004, Value{3.0})};
                ctx.set(_table90, _key91, _values92[2]);
                ctx.set(_table88, _key89, _values92[1]);
                ctx.set(_table86, _key87, _values92[0]);
            }
            if ((ctx.get(j_6003, Value{8.0})).truth()) {
                {
                    const Value _table93 = edge_6001;
                    const Value _key94 = Value{"rx"};
                    const Value _table95 = edge_6001;
                    const Value _key96 = Value{"ry"};
                    const Value _table97 = edge_6001;
                    const Value _key98 = Value{"rz"};
                    const auto _values99 = rotate_7252_256(ctx, Row{prev_5987, ctx.get(j_6003, Value{8.0}), ctx.get(j_6003, Value{9.0}), ctx.get(j_6003, Value{10.0})});
                    ctx.set(_table97, _key98, _values99[2]);
                    ctx.set(_table95, _key96, _values99[1]);
                    ctx.set(_table93, _key94, _values99[0]);
                }
                {
                    const auto _values100 = rotate_7252_256(ctx, Row{q_5978, ctx.get(edge_6001, Value{"rx"}), ctx.get(edge_6001, Value{"ry"}), ctx.get(edge_6001, Value{"rz"})});
                    dz_6017 = _values100[2];
                    dy_6016 = _values100[1];
                    dx_6015 = _values100[0];
                }
                {
                    const auto _values101 = direction_7261_258(ctx, Row{dx_6015, dy_6016, dz_6017, ux_6012, uy_6013, uz_6014}, sqrt_4307);
                    dz_6017 = _values101[2];
                    dy_6016 = _values101[1];
                    dx_6015 = _values101[0];
                }
            }
            if ((ctx.get(edge_6001, Value{"axis"})).truth()) {
                {
                    const Value _table102 = edge_6001;
                    const Value _key103 = Value{"ax"};
                    const Value _table104 = edge_6001;
                    const Value _key105 = Value{"ay"};
                    const Value _table106 = edge_6001;
                    const Value _key107 = Value{"az"};
                    const auto _values108 = rotate_7252_256(ctx, Row{prev_5987, ctx.get(j_6003, Value{14.0}), ctx.get(j_6003, Value{15.0}), ctx.get(j_6003, Value{16.0})});
                    ctx.set(_table106, _key107, _values108[2]);
                    ctx.set(_table104, _key105, _values108[1]);
                    ctx.set(_table102, _key103, _values108[0]);
                }
                {
                    const Value _table109 = ctx.get(edge_6001, Value{"axis"});
                    const Value _key110 = Value{1.0};
                    const Value _table111 = ctx.get(edge_6001, Value{"axis"});
                    const Value _key112 = Value{2.0};
                    const Value _table113 = ctx.get(edge_6001, Value{"axis"});
                    const Value _key114 = Value{3.0};
                    const auto _values115 = rotate_7252_256(ctx, Row{q_5978, ctx.get(edge_6001, Value{"ax"}), ctx.get(edge_6001, Value{"ay"}), ctx.get(edge_6001, Value{"az"})});
                    ctx.set(_table113, _key114, _values115[2]);
                    ctx.set(_table111, _key112, _values115[1]);
                    ctx.set(_table109, _key110, _values115[0]);
                }
                if ((ctx.get(ctx.get(edge_6001, Value{"axis"}), Value{"hinge"})).truth()) {
                    hingeBasis_7345_266(ctx, Row{ctx.get(edge_6001, Value{"axis"}), dx_6015, dy_6016, dz_6017}, sqrt_4307);
                }
                {
                    const auto _values116 = constrain_8194_309(ctx, Row{x_6018, y_6019, z_6020, px_5989, py_5990, pz_5991, dx_6015, dy_6016, dz_6017, length_6011, j_6003, ctx.get(edge_6001, Value{"axis"})}, max_4308, min_4309, sqrt_4307, atan2_2);
                    z_6020 = _values116[2];
                    y_6019 = _values116[1];
                    x_6018 = _values116[0];
                }
            }
            else {
                {
                    const auto _values117 = call(ctx, { fitCone_5448->value, Row{x_6018, y_6019, z_6020, px_5989, py_5990, pz_5991, dx_6015, dy_6016, dz_6017, length_6011, j_6003} });
                    z_6020 = _values117[2];
                    y_6019 = _values117[1];
                    x_6018 = _values117[0];
                }
            }
            if (!((ctx.get(edge_6001, Value{"noContacts"})).truth())) {
                {
                    const auto _values118 = call(ctx, { staticPoints_5482->value, Row{edge_6001, x_6018, y_6019, z_6020, px_5989, py_5990, pz_5991, dx_6015, dy_6016, dz_6017, Value{8.0}} });
                    z_6020 = _values118[2];
                    y_6019 = _values118[1];
                    x_6018 = _values118[0];
                }
            }
            {
                const Value _table119 = edge_6001;
                const Value _key120 = Value{1.0};
                const Value _table121 = edge_6001;
                const Value _key122 = Value{2.0};
                const Value _table123 = edge_6001;
                const Value _key124 = Value{3.0};
                const auto _values125 = Row{x_6018, y_6019, z_6020};
                ctx.set(_table123, _key124, _values125[2]);
                ctx.set(_table121, _key122, _values125[1]);
                ctx.set(_table119, _key120, _values125[0]);
            }
            {
                const Value _table126 = k_6002;
                const Value _key127 = Value{1.0};
                const Value _table128 = k_6002;
                const Value _key129 = Value{2.0};
                const Value _table130 = k_6002;
                const Value _key131 = Value{3.0};
                const auto _values132 = Row{x_6018, y_6019, z_6020};
                ctx.set(_table130, _key131, _values132[2]);
                ctx.set(_table128, _key129, _values132[1]);
                ctx.set(_table126, _key127, _values132[0]);
            }
            if (((emit_5985).truth() || ((ctx.get(ch_5976, Value{"bend"})).truth() && (n_6000 < Value{static_cast<double>(ctx.length(rows_5972))})))) {
                const auto _values133 = direction_7261_258(ctx, Row{Value{((x_6018).number() - (px_5989).number())}, Value{((y_6019).number() - (py_5990).number())}, Value{((z_6020).number() - (pz_5991).number())}, ux_6012, uy_6013, uz_6014}, sqrt_4307);
                Value sx_6026 = _values133[0];
                Value sy_6027 = _values133[1];
                Value sz_6028 = _values133[2];
                const auto _values134 = swing_7267_259(ctx, Row{ux_6012, uy_6013, uz_6014, sx_6026, sy_6027, sz_6028}, sqrt_4307);
                Value i_6029 = _values134[0];
                Value b_6030 = _values134[1];
                Value c_6031 = _values134[2];
                Value w_6032 = _values134[3];
                if ((ctx.get(ch_5976, Value{"bend"})).truth()) {
                    {
                        const Value _table135 = q_5978;
                        const Value _key136 = Value{4.0};
                        const Value _table137 = q_5978;
                        const Value _key138 = Value{5.0};
                        const Value _table139 = q_5978;
                        const Value _key140 = Value{6.0};
                        const Value _table141 = q_5978;
                        const Value _key142 = Value{7.0};
                        const auto _values143 = Row{i_6029, b_6030, c_6031, w_6032};
                        ctx.set(_table141, _key142, _values143[3]);
                        ctx.set(_table139, _key140, _values143[2]);
                        ctx.set(_table137, _key138, _values143[1]);
                        ctx.set(_table135, _key136, _values143[0]);
                    }
                }
                if ((emit_5985).truth()) {
                    Value out_6033 = ctx.get(over_5974, ctx.get(ctx.get(ctx.get(ctx.get(ch_5976, Value{"j"}), Value{((n_6000).number() - 1.0)}), Value{1.0}), Value{1.0}));
                    {
                        const Value _table144 = out_6033;
                        const Value _key145 = Value{1.0};
                        const Value _table146 = out_6033;
                        const Value _key147 = Value{2.0};
                        const Value _table148 = out_6033;
                        const Value _key149 = Value{3.0};
                        const auto _values150 = Row{Value{(((ctx.get(prev_5987, Value{1.0})).number() + (px_5989).number()) - (ctx.get(prev_5987, Value{1.0})).number())}, Value{(((ctx.get(prev_5987, Value{2.0})).number() + (py_5990).number()) - (ctx.get(prev_5987, Value{2.0})).number())}, Value{(((ctx.get(prev_5987, Value{3.0})).number() + (pz_5991).number()) - (ctx.get(prev_5987, Value{3.0})).number())}};
                        ctx.set(_table148, _key149, _values150[2]);
                        ctx.set(_table146, _key147, _values150[1]);
                        ctx.set(_table144, _key145, _values150[0]);
                    }
                    multiply_7278_260(ctx, Row{out_6033, i_6029, b_6030, c_6031, w_6032, prev_5987});
                    if ((n_6000 == Value{static_cast<double>(ctx.length(rows_5972))})) {
                        if (((w_6032 == Value{0.0}) || (length_6011 < Value{1e-7}))) {
                            publishChain_8238_311(ctx, Row{ch_5976, states_5977, poses_5973, over_5974}, sqrt_4307);
                        }
                        else {
                            out_6033 = ctx.get(over_5974, ctx.get(ctx.get(j_6003, Value{1.0}), Value{1.0}));
                            {
                                const Value _table151 = out_6033;
                                const Value _key152 = Value{1.0};
                                const Value _table153 = out_6033;
                                const Value _key154 = Value{2.0};
                                const Value _table155 = out_6033;
                                const Value _key156 = Value{3.0};
                                const auto _values157 = Row{Value{(((ctx.get(target_6004, Value{1.0})).number() + (x_6018).number()) - (ctx.get(target_6004, Value{1.0})).number())}, Value{(((ctx.get(target_6004, Value{2.0})).number() + (y_6019).number()) - (ctx.get(target_6004, Value{2.0})).number())}, Value{(((ctx.get(target_6004, Value{3.0})).number() + (z_6020).number()) - (ctx.get(target_6004, Value{3.0})).number())}};
                                ctx.set(_table155, _key156, _values157[2]);
                                ctx.set(_table153, _key154, _values157[1]);
                                ctx.set(_table151, _key152, _values157[0]);
                            }
                            multiply_7278_260(ctx, Row{out_6033, i_6029, b_6030, c_6031, w_6032, target_6004});
                        }
                    }
                }
            }
            {
                const auto _values158 = Row{target_6004, x_6018, y_6019, z_6020};
                pz_5991 = _values158[3];
                py_5990 = _values158[2];
                px_5989 = _values158[1];
                prev_5987 = _values158[0];
            }
        }
    }
    if (((ctx.get(rows_5972, Value{"publish"})).truth() && !((emit_5985).truth()))) {
        publishChain_8238_311(ctx, Row{ch_5976, states_5977, poses_5973, over_5974}, sqrt_4307);
    }
    return {};
}

// IAS reference, line 9817
Row correctWorld_9817_359(Context& ctx, const Row& args, Cell* fitSwing_5791, Cell* fitWorld_5971, Cell* integrate_5057, Cell* sqrt_4307, Cell* REFIT_RADIUS_5171, Cell* atan2_2, Cell* max_4308, Cell* min_4309) {
    Value rows_6035 = args[0];
    Value g_6036 = args[1];
    Value poses_6037 = args[2];
    Value over_6038 = args[3];
    if ((ctx.get(rows_6035, Value{"independent"})).truth()) {
        call(ctx, { fitSwing_5791->value, Row{rows_6035, poses_6037, Value{false}} });
    }
    else if (((ctx.get(ctx.get(rows_6035, Value{"chain"}), Value{"attach"})).truth() || (ctx.get(rows_6035, Value{"inside"})).truth())) {
        call(ctx, { fitWorld_5971->value, Row{rows_6035, poses_6037, over_6038, Value{true}} });
    }
    else {
        refitRows_8700_323(ctx, Row{rows_6035, g_6036, poses_6037, over_6038}, integrate_5057, sqrt_4307, REFIT_RADIUS_5171, atan2_2, max_4308, min_4309);
    }
    return {};
}

// IAS reference, line 9828
Row stepWorld_9828_360(Context& ctx, const Row& args, Cell* fitSwing_5791, Cell* fitWorld_5971, Cell* stripFrames_4704, Cell* correctWorld_6034, Cell* sqrt_4307, Cell* max_4308, Cell* linkProjection_4608, Cell* min_4309, Cell* integrate_5057, Cell* REFIT_RADIUS_5171, Cell* atan2_2, Cell* projectBar_4955) {
    Value g_6040 = args[0];
    Value poses_6041 = args[1];
    Value over_6042 = args[2];
    Value historyOnly_6043 = args[3];
    Value groups_6044 = ctx.get(g_6040, Value{"refits"});
    {
        double _index1 = 1.0;
        const double _limit2 = static_cast<double>(ctx.length(groups_6044));
        for (; _index1 <= _limit2; ++_index1) {
            Value i_6045 = Value{_index1};
            Value rows_6046 = ctx.get(groups_6044, i_6045);
            if ((ctx.get(rows_6046, Value{"independent"})).truth()) {
                call(ctx, { fitSwing_5791->value, Row{rows_6046, poses_6041, Value{true}} });
            }
            else {
                call(ctx, { fitWorld_5971->value, Row{rows_6046, poses_6041, over_6042, Value{false}} });
            }
        }
    }
    prepareLinks_7525_285(ctx, Row{g_6040, poses_6041}, sqrt_4307, max_4308);
    Value complete_6047 = Value{true};
    {
        double _index4 = 1.0;
        const double _limit5 = (ctx.get(groups_6044, Value{"passes"})).number();
        for (; _index4 <= _limit5; ++_index4) {
            Value pass_6048 = Value{_index4};
            Value residual_6049 = projectGroups_8181_308(ctx, Row{g_6040, poses_6041}, max_4308, linkProjection_4608, sqrt_4307, min_4309)[0];
            if ((residual_6049 < Value{1e-6})) {
                complete_6047 = Value{false};
                break;
            }
            {
                double _index7 = 1.0;
                const double _limit8 = static_cast<double>(ctx.length(groups_6044));
                for (; _index7 <= _limit8; ++_index7) {
                    Value i_6050 = Value{_index7};
                    correctWorld_9817_359(ctx, Row{ctx.get(groups_6044, i_6050), g_6040, poses_6041, over_6042}, fitSwing_5791, fitWorld_5971, integrate_5057, sqrt_4307, REFIT_RADIUS_5171, atan2_2, max_4308, min_4309);
                }
            }
            if (((ctx.get(g_6040, Value{"nested"})).truth() && (pass_6048 < ctx.get(groups_6044, Value{"passes"})))) {
                call(ctx, { stripFrames_4704->value, Row{g_6040, poses_6041, over_6042} });
            }
        }
    }
    Value remaining_6051 = Value{};
    if ((ctx.get(groups_6044, Value{"bars"})).truth()) {
        remaining_6051 = fitBars_8722_324(ctx, Row{g_6040, poses_6041, over_6042, correctWorld_6034->value}, stripFrames_4704, max_4308, projectBar_4955)[0];
    }
    if ((historyOnly_6043).truth()) {
        return Row{};
    }
    Value strips_6052 = ([&] { const Value _operand10 = ([&] { const Value _operand11 = complete_6047; return _operand11.truth() ? Value{!((ctx.get(g_6040, Value{"stripFeedback"})).truth())} : _operand11; }()); return _operand10.truth() ? call(ctx, { stripFrames_4704->value, Row{g_6040, poses_6041, over_6042, Value{true}} })[0] : _operand10; }());
    {
        double _index12 = 1.0;
        const double _limit13 = static_cast<double>(ctx.length(groups_6044));
        for (; _index12 <= _limit13; ++_index12) {
            Value i_6053 = Value{_index12};
            Value rows_6054 = ctx.get(groups_6044, i_6053);
            if ((!((ctx.get(rows_6054, Value{"publish"})).truth()) && !(((strips_6052).truth() && (ctx.get(ctx.get(rows_6054, Value{"states"}), Value{"worldStrip"})).truth())))) {
                publishChain_8238_311(ctx, Row{ctx.get(rows_6054, Value{"chain"}), rows_6054, poses_6041, over_6042}, sqrt_4307);
            }
        }
    }
    if ((!((strips_6052).truth()) && (!((remaining_6051).truth()) || (Value{0.0} < Value{static_cast<double>(ctx.length(remaining_6051))})))) {
        call(ctx, { stripFrames_4704->value, Row{g_6040, poses_6041, over_6042, Value{false}, remaining_6051} });
    }
    return {};
}

// IAS reference, line 9863
Row ordinaryComponents_9863_361(Context& ctx, const Row& args) {
    Value p_6056 = args[0];
    if ((ctx.get(p_6056, Value{"components"})).truth()) {
        return Row{ctx.get(p_6056, Value{"components"}), ctx.get(p_6056, Value{"byChain"}), ctx.get(p_6056, Value{"owner"})};
    }
    const auto _values1 = linkComponents_7803_295(ctx, Row{p_6056});
    Value groups_6057 = _values1[0];
    Value byChain_6058 = _values1[1];
    Value owner_6059 = _values1[2];
    {
        const Value _table3 = groups_6057;
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __6060 = Value{_index4};
            Value g_6061 = _entry2;
            ordinaryGroup_9604_355(ctx, Row{p_6056, g_6061});
        }
    }
    return Row{groups_6057, byChain_6058, owner_6059};
}

// IAS reference, line 9873
Row refitComponents_9873_362(Context& ctx, const Row& args, Cell* linkProjection_4608, Cell* stripFrames_4704, Cell* refitRows_5354, Cell* sqrt_4307, Cell* max_4308, Cell* min_4309, Cell* integrate_5057, Cell* REFIT_RADIUS_5171, Cell* atan2_2, Cell* projectBar_4955) {
    Value p_6062 = args[0];
    Value poses_6063 = args[1];
    Value over_6064 = args[2];
    const auto _values1 = ordinaryComponents_9863_361(ctx, Row{p_6062});
    Value groups_6065 = _values1[0];
    Value byChain_6066 = _values1[1];
    Value owner_6067 = _values1[2];
    {
        const Value _table2 = p_6062;
        const Value _key3 = Value{"components"};
        const Value _table4 = p_6062;
        const Value _key5 = Value{"byChain"};
        const Value _table6 = p_6062;
        const Value _key7 = Value{"owner"};
        const auto _values8 = Row{groups_6065, byChain_6066, owner_6067};
        ctx.set(_table6, _key7, _values8[2]);
        ctx.set(_table4, _key5, _values8[1]);
        ctx.set(_table2, _key3, _values8[0]);
    }
    {
        const Value _table10 = groups_6065;
        for (int _index11 = 1;; ++_index11) {
            const Value _entry9 = ctx.get(_table10, Value{_index11});
            if (_entry9.isNil()) break;
            Value __6068 = Value{_index11};
            Value g_6069 = _entry9;
            if (((ctx.get(g_6069, Value{"bars"})).truth() || (Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(g_6069, Value{"links"})))}))) {
                refitLinks_8742_325(ctx, Row{g_6069, poses_6063, over_6064}, linkProjection_4608, stripFrames_4704, refitRows_5354, sqrt_4307, max_4308, min_4309, integrate_5057, REFIT_RADIUS_5171, atan2_2, projectBar_4955);
            }
            else {
                {
                    const Value _table13 = ctx.get(g_6069, Value{"refits"});
                    for (int _index14 = 1;; ++_index14) {
                        const Value _entry12 = ctx.get(_table13, Value{_index14});
                        if (_entry12.isNil()) break;
                        Value __6070 = Value{_index14};
                        Value rows_6071 = _entry12;
                        if (!((ctx.get(rows_6071, Value{"publish"})).truth())) {
                            publishChain_8238_311(ctx, Row{ctx.get(rows_6071, Value{"chain"}), ctx.get(rows_6071, Value{"states"}), poses_6063, over_6064}, sqrt_4307);
                        }
                    }
                }
            }
        }
    }
    return {};
}

// IAS reference, line 9887
Row bindParts_9887_363(Context& ctx, const Row& args, Cell* M_4306, Cell* unpack_1, Cell* sqrt_4307, Cell* LOCAL_PASSES_5396, Cell* PLANE_PASSES_5397, Cell* min_4309, Cell* max_4308) {
    Value p_6072 = args[0];
    Value poses_6073 = args[1];
    Value current_6074 = args[2];
    const auto _values1 = ordinaryComponents_9863_361(ctx, Row{p_6072});
    Value groups_6075 = _values1[0];
    Value byChain_6076 = _values1[1];
    Value owner_6077 = _values1[2];
    {
        const Value _table2 = p_6072;
        const Value _key3 = Value{"components"};
        const Value _table4 = p_6072;
        const Value _key5 = Value{"byChain"};
        const Value _table6 = p_6072;
        const Value _key7 = Value{"owner"};
        const auto _values8 = Row{Value{}, Value{}, Value{}};
        ctx.set(_table6, _key7, _values8[2]);
        ctx.set(_table4, _key5, _values8[1]);
        ctx.set(_table2, _key3, _values8[0]);
    }
    Value parts_6078 = ([&] { auto _table9 = ctx.table(); put(ctx, { _table9, Value{"localGroups"}, ctx.table() }); put(ctx, { _table9, Value{"general"}, ctx.table() }); put(ctx, { _table9, Value{"cols"}, ctx.get(p_6072, Value{"cols"}) }); return _table9; }());
    {
        const Value _table11 = ctx.get(ctx.get(p_6072, Value{"def"}), Value{"localBones"});
        for (int _index12 = 1;; ++_index12) {
            const Value _entry10 = ctx.get(_table11, Value{_index12});
            if (_entry10.isNil()) break;
            Value __6079 = Value{_index12};
            Value b_6080 = _entry10;
            Value g_6081 = ctx.get(byChain_6076, ctx.get(owner_6077, ctx.get(b_6080, Value{1.0})));
            if ((g_6081).truth()) {
                Value bones_6082 = ctx.get(ctx.get(g_6081, Value{"def"}), Value{"localBones"});
                put(ctx, { bones_6082, Value{(static_cast<double>(ctx.length(bones_6082)) + 1.0)}, b_6080 });
                if (((ctx.get(b_6080, Value{5.0})).truth() || (ctx.get(b_6080, Value{7.0})).truth())) {
                    put(ctx, { ctx.get(g_6081, Value{"refits"}), Value{"localSpace"}, Value{false} });
                }
            }
        }
    }
    Value fast_6083 = ([&] { auto _table13 = ctx.table(); put(ctx, { _table13, Value{"chains"}, ctx.table() }); put(ctx, { _table13, Value{"order"}, ctx.table() }); put(ctx, { _table13, Value{"indices"}, ctx.table() }); put(ctx, { _table13, Value{"links"}, ctx.table() }); put(ctx, { _table13, Value{"stripRows"}, ctx.table() }); return _table13; }());
    {
        const Value _table15 = groups_6075;
        for (int _index16 = 1;; ++_index16) {
            const Value _entry14 = ctx.get(_table15, Value{_index16});
            if (_entry14.isNil()) break;
            Value __6084 = Value{_index16};
            Value g_6085 = _entry14;
            if ((canSwing_9231_340(ctx, Row{g_6085})[0]).truth()) {
                put(ctx, { g_6085, Value{"fast"}, Value{true} });
                {
                    const Value _table18 = ctx.get(g_6085, Value{"links"});
                    for (int _index19 = 1;; ++_index19) {
                        const Value _entry17 = ctx.get(_table18, Value{_index19});
                        if (_entry17.isNil()) break;
                        Value __6086 = Value{_index19};
                        Value row_6087 = _entry17;
                        put(ctx, { ctx.get(fast_6083, Value{"links"}), Value{(static_cast<double>(ctx.length(ctx.get(fast_6083, Value{"links"}))) + 1.0)}, row_6087 });
                    }
                }
                {
                    const Value _table21 = ctx.get(g_6085, Value{"stripRows"});
                    for (int _index22 = 1;; ++_index22) {
                        const Value _entry20 = ctx.get(_table21, Value{_index22});
                        if (_entry20.isNil()) break;
                        Value __6088 = Value{_index22};
                        Value row_6089 = _entry20;
                        put(ctx, { ctx.get(fast_6083, Value{"stripRows"}), Value{(static_cast<double>(ctx.length(ctx.get(fast_6083, Value{"stripRows"}))) + 1.0)}, row_6089 });
                    }
                }
                if ((ctx.get(g_6085, Value{"stripSamples"})).truth()) {
                    put(ctx, { fast_6083, Value{"stripSamples"}, ([&] { const Value _operand23 = ctx.get(fast_6083, Value{"stripSamples"}); return !_operand23.truth() ? ctx.table() : _operand23; }()) });
                    {
                        const Value _table25 = ctx.get(g_6085, Value{"stripSamples"});
                        for (int _index26 = 1;; ++_index26) {
                            const Value _entry24 = ctx.get(_table25, Value{_index26});
                            if (_entry24.isNil()) break;
                            Value __6090 = Value{_index26};
                            Value v_6091 = _entry24;
                            put(ctx, { ctx.get(fast_6083, Value{"stripSamples"}), Value{(static_cast<double>(ctx.length(ctx.get(fast_6083, Value{"stripSamples"}))) + 1.0)}, v_6091 });
                        }
                    }
                }
            }
            else if ((bindLocalGroup_9629_356(ctx, Row{g_6085, poses_6073, current_6074}, unpack_1, sqrt_4307, LOCAL_PASSES_5396, PLANE_PASSES_5397, min_4309, max_4308)[0]).truth()) {
                put(ctx, { ctx.get(parts_6078, Value{"localGroups"}), Value{(static_cast<double>(ctx.length(ctx.get(parts_6078, Value{"localGroups"}))) + 1.0)}, g_6085 });
            }
            else {
                put(ctx, { ctx.get(parts_6078, Value{"general"}), Value{(static_cast<double>(ctx.length(ctx.get(parts_6078, Value{"general"}))) + 1.0)}, g_6085 });
            }
        }
    }
    {
        const Value _table28 = byChain_6076;
        for (int _index29 = 1;; ++_index29) {
            const Value _entry27 = ctx.get(_table28, Value{_index29});
            if (_entry27.isNil()) break;
            Value i_6092 = Value{_index29};
            Value g_6093 = _entry27;
            if ((ctx.get(g_6093, Value{"fast"})).truth()) {
                put(ctx, { ctx.get(fast_6083, Value{"indices"}), Value{(static_cast<double>(ctx.length(ctx.get(fast_6083, Value{"indices"}))) + 1.0)}, i_6092 });
                put(ctx, { ctx.get(fast_6083, Value{"order"}), Value{(static_cast<double>(ctx.length(ctx.get(fast_6083, Value{"order"}))) + 1.0)}, ctx.get(ctx.get(ctx.get(p_6072, Value{"def"}), Value{"chains"}), i_6092) });
                put(ctx, { ctx.get(fast_6083, Value{"chains"}), Value{(static_cast<double>(ctx.length(ctx.get(fast_6083, Value{"chains"}))) + 1.0)}, ctx.get(ctx.get(p_6072, Value{"chains"}), i_6092) });
            }
        }
    }
    if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(fast_6083, Value{"indices"})))})) {
        ordinaryGroup_9604_355(ctx, Row{p_6072, fast_6083});
        put(ctx, { fast_6083, Value{"swingPlan"}, call(ctx, { ctx.get(M_4306->value, Value{"bindSwing"}), Row{fast_6083} })[0] });
        put(ctx, { parts_6078, Value{"swing"}, fast_6083 });
    }
    {
        const Value _table31 = ctx.get(parts_6078, Value{"general"});
        for (int _index32 = 1;; ++_index32) {
            const Value _entry30 = ctx.get(_table31, Value{_index32});
            if (_entry30.isNil()) break;
            Value __6094 = Value{_index32};
            Value g_6095 = _entry30;
            bindWorld_9675_357(ctx, Row{g_6095}, max_4308);
            put(ctx, { parts_6078, Value{"world"}, Value{true} });
        }
    }
    return Row{parts_6078};
}

} // namespace ias::game::secondary::compiled
