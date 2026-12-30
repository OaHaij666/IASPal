// IAS secondary motion compiled by tools/native-port/emit.py.
#include "secondary_solver.hpp"

namespace ias::game::secondary::compiled {
// IAS reference, line 7367
Row fitHinge_7367_267(Context& ctx, const Row& args, Cell* sqrt_4307, Cell* atan2_2, Cell* max_4308, Cell* min_4309) {
    Value axis_4438 = args[0];
    Value dx_4439 = args[1];
    Value dy_4440 = args[2];
    Value dz_4441 = args[3];
    Value limit_4442 = args[4];
    const auto _values1 = Row{ctx.get(axis_4438, Value{"x"}), ctx.get(axis_4438, Value{"y"}), ctx.get(axis_4438, Value{"z"})};
    Value x_4443 = _values1[0];
    Value y_4444 = _values1[1];
    Value z_4445 = _values1[2];
    const auto _values2 = Row{ctx.get(axis_4438, Value{"a"}), ctx.get(axis_4438, Value{"b"}), ctx.get(axis_4438, Value{"c"})};
    Value a_4446 = _values2[0];
    Value b_4447 = _values2[1];
    Value c_4448 = _values2[2];
    Value dot_4449 = Value{((((dx_4439).number() * (x_4443).number()) + ((dy_4440).number() * (y_4444).number())) + ((dz_4441).number() * (z_4445).number()))};
    const auto _values3 = Row{Value{((dx_4439).number() - ((x_4443).number() * (dot_4449).number()))}, Value{((dy_4440).number() - ((y_4444).number() * (dot_4449).number()))}, Value{((dz_4441).number() - ((z_4445).number() * (dot_4449).number()))}};
    Value u_4450 = _values3[0];
    Value v_4451 = _values3[1];
    Value w_4452 = _values3[2];
    Value n_4453 = Value{std::sqrt(((((u_4450).number() * (u_4450).number()) + ((v_4451).number() * (v_4451).number())) + ((w_4452).number() * (w_4452).number())))};
    if ((n_4453 <= Value{1e-7})) {
        return Row{a_4446, b_4447, c_4448};
    }
    Value inv_4454 = Value{(1.0 / (n_4453).number())};
    {
        const auto _values4 = Row{Value{((u_4450).number() * (inv_4454).number())}, Value{((v_4451).number() * (inv_4454).number())}, Value{((w_4452).number() * (inv_4454).number())}};
        w_4452 = _values4[2];
        v_4451 = _values4[1];
        u_4450 = _values4[0];
    }
    Value angle_4455 = Value{std::atan2(((((x_4443).number() * (((b_4447).number() * (w_4452).number()) - ((c_4448).number() * (v_4451).number()))) + ((y_4444).number() * (((c_4448).number() * (u_4450).number()) - ((a_4446).number() * (w_4452).number())))) + ((z_4445).number() * (((a_4446).number() * (v_4451).number()) - ((b_4447).number() * (u_4450).number())))), ((((a_4446).number() * (u_4450).number()) + ((b_4447).number() * (v_4451).number())) + ((c_4448).number() * (w_4452).number())))};
    angle_4455 = Value{std::max((-(limit_4442).number()), std::min((angle_4455).number(), (limit_4442).number()))};
    const auto _values5 = join({ Row{Value{std::cos((angle_4455).number())}}, Row{Value{std::sin((angle_4455).number())}} });
    Value cosine_4456 = _values5[0];
    Value sine_4457 = _values5[1];
    return Row{Value{(((a_4446).number() * (cosine_4456).number()) + ((ctx.get(axis_4438, Value{"u"})).number() * (sine_4457).number()))}, Value{(((b_4447).number() * (cosine_4456).number()) + ((ctx.get(axis_4438, Value{"v"})).number() * (sine_4457).number()))}, Value{(((c_4448).number() * (cosine_4456).number()) + ((ctx.get(axis_4438, Value{"w"})).number() * (sine_4457).number()))}};
}

// IAS reference, line 7382
Row sub_7382_268(Context& ctx, const Row& args) {
    Value a_4459 = args[0];
    Value b_4460 = args[1];
    return Row{ctx.table(Row{Value{((ctx.get(a_4459, Value{1.0})).number() - (ctx.get(b_4460, Value{1.0})).number())}, Value{((ctx.get(a_4459, Value{2.0})).number() - (ctx.get(b_4460, Value{2.0})).number())}, Value{((ctx.get(a_4459, Value{3.0})).number() - (ctx.get(b_4460, Value{3.0})).number())}})};
}

// IAS reference, line 7383
Row add_7383_269(Context& ctx, const Row& args) {
    Value a_4462 = args[0];
    Value b_4463 = args[1];
    return Row{ctx.table(Row{Value{((ctx.get(a_4462, Value{1.0})).number() + (ctx.get(b_4463, Value{1.0})).number())}, Value{((ctx.get(a_4462, Value{2.0})).number() + (ctx.get(b_4463, Value{2.0})).number())}, Value{((ctx.get(a_4462, Value{3.0})).number() + (ctx.get(b_4463, Value{3.0})).number())}})};
}

// IAS reference, line 7384
Row scale_7384_270(Context& ctx, const Row& args) {
    Value v_4465 = args[0];
    Value s_4466 = args[1];
    return Row{ctx.table(Row{Value{((ctx.get(v_4465, Value{1.0})).number() * (s_4466).number())}, Value{((ctx.get(v_4465, Value{2.0})).number() * (s_4466).number())}, Value{((ctx.get(v_4465, Value{3.0})).number() * (s_4466).number())}})};
}

// IAS reference, line 7385
Row dot_7385_271(Context& ctx, const Row& args) {
    Value a_4468 = args[0];
    Value b_4469 = args[1];
    return Row{Value{((((ctx.get(a_4468, Value{1.0})).number() * (ctx.get(b_4469, Value{1.0})).number()) + ((ctx.get(a_4468, Value{2.0})).number() * (ctx.get(b_4469, Value{2.0})).number())) + ((ctx.get(a_4468, Value{3.0})).number() * (ctx.get(b_4469, Value{3.0})).number()))}};
}

// IAS reference, line 7386
Row cross_7386_272(Context& ctx, const Row& args) {
    Value a_4471 = args[0];
    Value b_4472 = args[1];
    return Row{ctx.table(Row{Value{(((ctx.get(a_4471, Value{2.0})).number() * (ctx.get(b_4472, Value{3.0})).number()) - ((ctx.get(a_4471, Value{3.0})).number() * (ctx.get(b_4472, Value{2.0})).number()))}, Value{(((ctx.get(a_4471, Value{3.0})).number() * (ctx.get(b_4472, Value{1.0})).number()) - ((ctx.get(a_4471, Value{1.0})).number() * (ctx.get(b_4472, Value{3.0})).number()))}, Value{(((ctx.get(a_4471, Value{1.0})).number() * (ctx.get(b_4472, Value{2.0})).number()) - ((ctx.get(a_4471, Value{2.0})).number() * (ctx.get(b_4472, Value{1.0})).number()))}})};
}

// IAS reference, line 7389
Row norm_7389_273(Context& ctx, const Row& args, Cell* sqrt_4307) {
    Value v_4474 = args[0];
    return Row{Value{std::sqrt((dot_7385_271(ctx, Row{v_4474, v_4474})[0]).number())}};
}

// IAS reference, line 7390
Row unit_7390_274(Context& ctx, const Row& args, Cell* sqrt_4307) {
    Value v_4476 = args[0];
    Value fallback_4477 = args[1];
    Value n_4478 = norm_7389_273(ctx, Row{v_4476}, sqrt_4307)[0];
    return Row{([&] { const Value _operand1 = ([&] { const Value _operand2 = Value{(Value{1e-7} < n_4478)}; return _operand2.truth() ? scale_7384_270(ctx, Row{v_4476, Value{(1.0 / (n_4478).number())}})[0] : _operand2; }()); return !_operand1.truth() ? fallback_4477 : _operand1; }())};
}

// IAS reference, line 7394
Row orthogonal_7394_275(Context& ctx, const Row& args, Cell* sqrt_4307) {
    Value v_4480 = args[0];
    return unit_7390_274(ctx, Row{cross_7386_272(ctx, Row{v_4480, ([&] { const Value _operand1 = ([&] { const Value _operand2 = Value{(Value{std::abs((ctx.get(v_4480, Value{1.0})).number())} < Value{.8})}; return _operand2.truth() ? ctx.table(Row{Value{1.0}, Value{0.0}, Value{0.0}}) : _operand2; }()); return !_operand1.truth() ? ctx.table(Row{Value{0.0}, Value{1.0}, Value{0.0}}) : _operand1; }())})[0], ctx.table(Row{Value{0.0}, Value{0.0}, Value{1.0}})}, sqrt_4307);
}

// IAS reference, line 7397
Row planar_7397_276(Context& ctx, const Row& args) {
    Value v_4482 = args[0];
    Value n_4483 = args[1];
    return sub_7382_268(ctx, join({ Row{v_4482}, scale_7384_270(ctx, join({ Row{n_4483}, dot_7385_271(ctx, Row{v_4482, n_4483}) })) }));
}

// IAS reference, line 7398
Row clamp_7398_277(Context& ctx, const Row& args, Cell* max_4308, Cell* min_4309) {
    Value x_4485 = args[0];
    Value lo_4486 = args[1];
    Value hi_4487 = args[2];
    return Row{Value{std::max((lo_4486).number(), std::min((x_4485).number(), (hi_4487).number()))}};
}

// IAS reference, line 7399
Row orientedLimit_7399_278(Context& ctx, const Row& args, Cell* atan2_2, Cell* min_4309, Cell* sqrt_4307, Cell* max_4308) {
    Value desired_4489 = args[0];
    Value candidate_4490 = args[1];
    Value axis_4491 = args[2];
    Value j_4492 = args[3];
    axis_4491 = unit_7390_274(ctx, Row{axis_4491, ctx.table(Row{Value{1.0}, Value{0.0}, Value{0.0}})}, sqrt_4307)[0];
    if ((ctx.get(j_4492, Value{11.0}) == Value{"HINGE"})) {
        desired_4489 = unit_7390_274(ctx, join({ Row{planar_7397_276(ctx, Row{desired_4489, axis_4491})[0]}, orthogonal_7394_275(ctx, Row{axis_4491}, sqrt_4307) }), sqrt_4307)[0];
        candidate_4490 = unit_7390_274(ctx, Row{planar_7397_276(ctx, Row{candidate_4490, axis_4491})[0], desired_4489}, sqrt_4307)[0];
        Value angle_4493 = clamp_7398_277(ctx, Row{call(ctx, { atan2_2->value, join({ Row{dot_7385_271(ctx, join({ Row{axis_4491}, cross_7386_272(ctx, Row{desired_4489, candidate_4490}) }))[0]}, dot_7385_271(ctx, Row{desired_4489, candidate_4490}) }) })[0], Value{(-(ctx.get(j_4492, Value{12.0})).number())}, ctx.get(j_4492, Value{12.0})}, max_4308, min_4309)[0];
        return add_7383_269(ctx, join({ Row{scale_7384_270(ctx, join({ Row{desired_4489}, Row{Value{std::cos((angle_4493).number())}} }))[0]}, scale_7384_270(ctx, join({ Row{cross_7386_272(ctx, Row{axis_4491, desired_4489})[0]}, Row{Value{std::sin((angle_4493).number())}} })) }));
    }
    Value cosine_4494 = clamp_7398_277(ctx, Row{dot_7385_271(ctx, Row{desired_4489, candidate_4490})[0], Value{(-1.0)}, Value{1.0}}, max_4308, min_4309)[0];
    Value tx_4495 = unit_7390_274(ctx, join({ Row{planar_7397_276(ctx, Row{axis_4491, desired_4489})[0]}, orthogonal_7394_275(ctx, Row{desired_4489}, sqrt_4307) }), sqrt_4307)[0];
    Value radial_4496 = unit_7390_274(ctx, Row{planar_7397_276(ctx, Row{candidate_4490, desired_4489})[0], tx_4495}, sqrt_4307)[0];
    const auto _values1 = join({ Row{dot_7385_271(ctx, Row{radial_4496, tx_4495})[0]}, dot_7385_271(ctx, join({ Row{radial_4496}, cross_7386_272(ctx, Row{desired_4489, tx_4495}) })) });
    Value x_4497 = _values1[0];
    Value y_4498 = _values1[1];
    Value denom_4499 = Value{0.0};
    {
        const Value _table3 = ctx.table(Row{x_4497, y_4498});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value i_4500 = Value{_index4};
            Value v_4501 = _entry2;
            if ((Value{1e-6} < Value{std::abs((v_4501).number())})) {
                if ((ctx.get(j_4492, Value{(11.0 + (i_4500).number())}) <= Value{1e-6})) {
                    return Row{desired_4489};
                }
                denom_4499 = Value{((denom_4499).number() + square(((v_4501).number() / (ctx.get(j_4492, Value{(11.0 + (i_4500).number())})).number())))};
            }
        }
    }
    Value limit_4502 = ([&] { const Value _operand5 = ([&] { const Value _operand6 = Value{(Value{0.0} < denom_4499)}; return _operand6.truth() ? Value{std::min(pi, (1.0 / std::sqrt((denom_4499).number())))} : _operand6; }()); return !_operand5.truth() ? Value{pi} : _operand5; }());
    if ((Value{std::acos((cosine_4494).number())} <= limit_4502)) {
        return Row{candidate_4490};
    }
    return add_7383_269(ctx, join({ Row{scale_7384_270(ctx, join({ Row{desired_4489}, Row{Value{std::cos((limit_4502).number())}} }))[0]}, scale_7384_270(ctx, join({ Row{radial_4496}, Row{Value{std::sin((limit_4502).number())}} })) }));
}

// IAS reference, line 7423
Row shift_7423_279(Context& ctx, const Row& args) {
    Value state_4504 = args[0];
    Value offset_4505 = args[1];
    Value weight_4506 = args[2];
    {
        double _index1 = 1.0;
        const double _limit2 = 3.0;
        for (; _index1 <= _limit2; ++_index1) {
            Value i_4507 = Value{_index1};
            put(ctx, { state_4504, i_4507, Value{((ctx.get(state_4504, i_4507)).number() + ((ctx.get(offset_4505, i_4507)).number() * (weight_4506).number()))} });
        }
    }
    return {};
}

// IAS reference, line 7428
Row samplePosition_7428_280(Context& ctx, const Row& args) {
    Value out_4509 = args[0];
    Value a_4510 = args[1];
    Value b_4511 = args[2];
    Value t_4512 = args[3];
    put(ctx, { out_4509, Value{1.0}, Value{((ctx.get(a_4510, Value{1.0})).number() + (((ctx.get(b_4511, Value{1.0})).number() - (ctx.get(a_4510, Value{1.0})).number()) * (t_4512).number()))} });
    put(ctx, { out_4509, Value{2.0}, Value{((ctx.get(a_4510, Value{2.0})).number() + (((ctx.get(b_4511, Value{2.0})).number() - (ctx.get(a_4510, Value{2.0})).number()) * (t_4512).number()))} });
    put(ctx, { out_4509, Value{3.0}, Value{((ctx.get(a_4510, Value{3.0})).number() + (((ctx.get(b_4511, Value{3.0})).number() - (ctx.get(a_4510, Value{3.0})).number()) * (t_4512).number()))} });
    return {};
}

// IAS reference, line 7436
Row stripGrid_7436_281(Context& ctx, const Row& args) {
    Value p_4514 = args[0];
    Value states_4515 = args[1];
    Value joints_4516 = args[2];
    Value count_4517 = args[3];
    if ((Value{static_cast<double>(ctx.length(states_4515))} == count_4517)) {
        return Row{states_4515, joints_4516};
    }
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value points_4518 = _values1[0];
    Value ids_4519 = _values1[1];
    {
        double _index2 = 1.0;
        const double _limit3 = (count_4517).number();
        for (; _index2 <= _limit3; ++_index2) {
            Value n_4520 = Value{_index2};
            Value numerator_4521 = Value{(((n_4520).number() - 1.0) * (static_cast<double>(ctx.length(states_4515)) - 1.0))};
            Value index_4522 = Value{(1.0 + std::floor(((numerator_4521).number() / ((count_4517).number() - 1.0))))};
            Value t_4523 = Value{(modulo((numerator_4521).number(), ((count_4517).number() - 1.0)) / ((count_4517).number() - 1.0))};
            if ((t_4523 == Value{0.0})) {
                {
                    const Value _table5 = points_4518;
                    const Value _key6 = n_4520;
                    const Value _table7 = ids_4519;
                    const Value _key8 = n_4520;
                    const auto _values9 = Row{ctx.get(states_4515, index_4522), ctx.get(joints_4516, index_4522)};
                    ctx.set(_table7, _key8, _values9[1]);
                    ctx.set(_table5, _key6, _values9[0]);
                }
            }
            else {
                Value u_4524 = ([&] { const Value _operand10 = ([&] { const Value _operand11 = Value{(index_4522 == Value{1.0})}; return _operand11.truth() ? Value{0.0} : _operand11; }()); return !_operand10.truth() ? Value{(1.0 - (t_4523).number())} : _operand10; }());
                Value v_4525 = ([&] { auto _table12 = ctx.table(); put(ctx, { _table12, Value{"a"}, ctx.get(states_4515, index_4522) }); put(ctx, { _table12, Value{"b"}, ctx.get(states_4515, Value{((index_4522).number() + 1.0)}) }); put(ctx, { _table12, Value{"t"}, t_4523 }); put(ctx, { _table12, Value{"u"}, u_4524 }); put(ctx, { _table12, Value{"mass"}, Value{(((u_4524).number() * (u_4524).number()) + ((t_4523).number() * (t_4523).number()))} }); put(ctx, { _table12, Value{"idA"}, ctx.get(ctx.get(ctx.get(joints_4516, index_4522), Value{1.0}), Value{1.0}) }); put(ctx, { _table12, Value{"idB"}, ctx.get(ctx.get(ctx.get(joints_4516, Value{((index_4522).number() + 1.0)}), Value{1.0}), Value{1.0}) }); put(ctx, { _table12, Value{"samplePose"}, ctx.table() }); return _table12; }());
                {
                    const Value _table13 = points_4518;
                    const Value _key14 = n_4520;
                    const Value _table15 = ids_4519;
                    const Value _key16 = n_4520;
                    const auto _values17 = Row{v_4525, ctx.get(joints_4516, index_4522)};
                    ctx.set(_table15, _key16, _values17[1]);
                    ctx.set(_table13, _key14, _values17[0]);
                }
                put(ctx, { p_4514, Value{"stripSamples"}, ([&] { const Value _operand18 = ctx.get(p_4514, Value{"stripSamples"}); return !_operand18.truth() ? ctx.table() : _operand18; }()) });
                put(ctx, { ctx.get(p_4514, Value{"stripSamples"}), Value{(static_cast<double>(ctx.length(ctx.get(p_4514, Value{"stripSamples"}))) + 1.0)}, v_4525 });
            }
        }
    }
    return Row{points_4518, ids_4519};
}

// IAS reference, line 7458
Row moveSample_7458_282(Context& ctx, const Row& args) {
    Value k_4527 = args[0];
    Value x_4528 = args[1];
    Value y_4529 = args[2];
    Value z_4530 = args[3];
    const auto _values1 = Row{ctx.get(k_4527, Value{"a"}), ctx.get(k_4527, Value{"b"}), ctx.get(k_4527, Value{"u"}), ctx.get(k_4527, Value{"t"})};
    Value a_4531 = _values1[0];
    Value b_4532 = _values1[1];
    Value u_4533 = _values1[2];
    Value t_4534 = _values1[3];
    {
        const Value _table2 = a_4531;
        const Value _key3 = Value{1.0};
        const Value _table4 = a_4531;
        const Value _key5 = Value{2.0};
        const Value _table6 = a_4531;
        const Value _key7 = Value{3.0};
        const auto _values8 = Row{Value{((ctx.get(a_4531, Value{1.0})).number() + ((x_4528).number() * (u_4533).number()))}, Value{((ctx.get(a_4531, Value{2.0})).number() + ((y_4529).number() * (u_4533).number()))}, Value{((ctx.get(a_4531, Value{3.0})).number() + ((z_4530).number() * (u_4533).number()))}};
        ctx.set(_table6, _key7, _values8[2]);
        ctx.set(_table4, _key5, _values8[1]);
        ctx.set(_table2, _key3, _values8[0]);
    }
    {
        const Value _table9 = b_4532;
        const Value _key10 = Value{1.0};
        const Value _table11 = b_4532;
        const Value _key12 = Value{2.0};
        const Value _table13 = b_4532;
        const Value _key14 = Value{3.0};
        const auto _values15 = Row{Value{((ctx.get(b_4532, Value{1.0})).number() + ((x_4528).number() * (t_4534).number()))}, Value{((ctx.get(b_4532, Value{2.0})).number() + ((y_4529).number() * (t_4534).number()))}, Value{((ctx.get(b_4532, Value{3.0})).number() + ((z_4530).number() * (t_4534).number()))}};
        ctx.set(_table13, _key14, _values15[2]);
        ctx.set(_table11, _key12, _values15[1]);
        ctx.set(_table9, _key10, _values15[0]);
    }
    if (((ctx.get(a_4531, Value{"revision"})).truth() && (u_4533 != Value{0.0}))) {
        put(ctx, { a_4531, Value{"revision"}, Value{((ctx.get(a_4531, Value{"revision"})).number() + 1.0)} });
    }
    if ((ctx.get(b_4532, Value{"revision"})).truth()) {
        put(ctx, { b_4532, Value{"revision"}, Value{((ctx.get(b_4532, Value{"revision"})).number() + 1.0)} });
    }
    return {};
}

// IAS reference, line 7468
Row bindLinks_7468_283(Context& ctx, const Row& args, Cell* max_4308) {
    Value p_4536 = args[0];
    Value chains_4537 = ([&] { const Value _operand1 = ctx.get(p_4536, Value{"authoredChains"}); return !_operand1.truth() ? ctx.get(p_4536, Value{"chains"}) : _operand1; }());
    const auto _values2 = Row{ctx.table(), ctx.table(), ctx.table()};
    Value links_4538 = _values2[0];
    Value frames_4539 = _values2[1];
    Value seen_4540 = _values2[2];
    {
        const Value _table3 = p_4536;
        const Value _key4 = Value{"links"};
        const Value _table5 = p_4536;
        const Value _key6 = Value{"stripRows"};
        const auto _values7 = Row{links_4538, frames_4539};
        ctx.set(_table5, _key6, _values7[1]);
        ctx.set(_table3, _key4, _values7[0]);
    }
    {
        const Value _table9 = ctx.get(ctx.get(p_4536, Value{"def"}), Value{"links"});
        for (int _index10 = 1;; ++_index10) {
            const Value _entry8 = ctx.get(_table9, Value{_index10});
            if (_entry8.isNil()) break;
            Value index_4541 = Value{_index10};
            Value link_4542 = _entry8;
            const auto _values11 = Row{ctx.get(chains_4537, ctx.get(link_4542, Value{1.0})), ctx.get(chains_4537, ctx.get(link_4542, Value{2.0}))};
            auto* a_4543 = ctx.cell(_values11[0]);
            auto* b_4544 = ctx.cell(_values11[1]);
            const auto _values12 = Row{ctx.get(ctx.get(ctx.get(ctx.get(p_4536, Value{"def"}), Value{"chains"}), ctx.get(link_4542, Value{1.0})), Value{"j"}), ctx.get(ctx.get(ctx.get(ctx.get(p_4536, Value{"def"}), Value{"chains"}), ctx.get(link_4542, Value{2.0})), Value{"j"})};
            auto* ja_4545 = ctx.cell(_values12[0]);
            auto* jb_4546 = ctx.cell(_values12[1]);
            Value row_4547 = ([&] { auto _table13 = ctx.table(); put(ctx, { _table13, Value{"source"}, link_4542 }); put(ctx, { _table13, Value{"a"}, a_4543->value }); put(ctx, { _table13, Value{"b"}, b_4544->value }); put(ctx, { _table13, Value{"strength"}, ctx.get(link_4542, Value{3.0}) }); put(ctx, { _table13, Value{"limit"}, ctx.get(link_4542, Value{4.0}) }); return _table13; }());
            put(ctx, { links_4538, index_4541, row_4547 });
            put(ctx, { row_4547, Value{"segmentVisits"}, ([&] { const Value _operand14 = Value{(Value{0.0} < ([&] { const Value _operand15 = ctx.get(ctx.get(ctx.get(ctx.get(p_4536, Value{"def"}), Value{"chains"}), ctx.get(link_4542, Value{1.0})), Value{"segment_count"}); return !_operand15.truth() ? Value{0.0} : _operand15; }()))}; return !_operand14.truth() ? Value{(Value{0.0} < ([&] { const Value _operand16 = ctx.get(ctx.get(ctx.get(ctx.get(p_4536, Value{"def"}), Value{"chains"}), ctx.get(link_4542, Value{2.0})), Value{"segment_count"}); return !_operand16.truth() ? Value{0.0} : _operand16; }()))} : _operand14; }()) });
            if ((ctx.get(link_4542, Value{5.0})).truth()) {
                auto* edges_4548 = ctx.cell(ctx.table());
                put(ctx, { row_4547, Value{"edges"}, edges_4548->value });
                Value count_4549 = Value{std::max(static_cast<double>(ctx.length(a_4543->value)), static_cast<double>(ctx.length(b_4544->value)))};
                {
                    const auto _values17 = stripGrid_7436_281(ctx, Row{p_4536, a_4543->value, ja_4545->value, count_4549});
                    ja_4545->value = _values17[1];
                    a_4543->value = _values17[0];
                }
                {
                    const auto _values18 = stripGrid_7436_281(ctx, Row{p_4536, b_4544->value, jb_4546->value, count_4549});
                    jb_4546->value = _values18[1];
                    b_4544->value = _values18[0];
                }
                {
                    double _index19 = 2.0;
                    const double _limit20 = static_cast<double>(ctx.length(a_4543->value));
                    for (; _index19 <= _limit20; ++_index19) {
                        Value i_4556 = Value{_index19};
                        edge_7484_284(ctx, Row{i_4556, i_4556, Value{.05}}, edges_4548, a_4543, b_4544, ja_4545, jb_4546);
                        edge_7484_284(ctx, Row{Value{((i_4556).number() - 1.0)}, i_4556, Value{.08}}, edges_4548, a_4543, b_4544, ja_4545, jb_4546);
                        edge_7484_284(ctx, Row{i_4556, Value{((i_4556).number() - 1.0)}, Value{.08}}, edges_4548, a_4543, b_4544, ja_4545, jb_4546);
                    }
                }
                {
                    double _index22 = 1.0;
                    const double _limit23 = 2.0;
                    for (; _index22 <= _limit23; ++_index22) {
                        Value side_4557 = Value{_index22};
                        const auto _values25 = Row{ctx.get(link_4542, side_4557), ctx.get(link_4542, Value{(3.0 - (side_4557).number())})};
                        Value ci_4558 = _values25[0];
                        Value peer_4559 = _values25[1];
                        if (!((ctx.get(seen_4540, ci_4558)).truth())) {
                            put(ctx, { seen_4540, ci_4558, Value{true} });
                            Value ch_4560 = ctx.get(ctx.get(ctx.get(p_4536, Value{"def"}), Value{"chains"}), ci_4558);
                            const auto _values26 = stripGrid_7436_281(ctx, Row{p_4536, ctx.get(chains_4537, peer_4559), ctx.get(ctx.get(ctx.get(ctx.get(p_4536, Value{"def"}), Value{"chains"}), peer_4559), Value{"j"}), Value{static_cast<double>(ctx.length(ctx.get(ch_4560, Value{"j"})))}});
                            Value across_4561 = _values26[0];
                            Value other_4562 = _values26[1];
                            Value start_4563 = ([&] { const Value _operand27 = ([&] { const Value _operand28 = ctx.get(ch_4560, Value{"root_swing"}); return _operand28.truth() ? Value{1.0} : _operand28; }()); return !_operand27.truth() ? Value{2.0} : _operand27; }());
                            {
                                double _index29 = (start_4563).number();
                                const double _limit30 = static_cast<double>(ctx.length(ctx.get(ch_4560, Value{"j"})));
                                for (; _index29 <= _limit30; ++_index29) {
                                    Value i_4564 = Value{_index29};
                                    Value j_4565 = ([&] { const Value _operand32 = ([&] { const Value _operand33 = Value{(i_4564 < Value{static_cast<double>(ctx.length(ctx.get(ch_4560, Value{"j"})))})}; return _operand33.truth() ? Value{((i_4564).number() + 1.0)} : _operand33; }()); return !_operand32.truth() ? Value{((i_4564).number() - 1.0)} : _operand32; }());
                                    put(ctx, { frames_4539, Value{(static_cast<double>(ctx.length(frames_4539)) + 1.0)}, ([&] { auto _table34 = ctx.table(); put(ctx, { _table34, Value{1}, ctx.get(ctx.get(chains_4537, ci_4558), i_4564) }); put(ctx, { _table34, Value{2}, ctx.get(ctx.get(chains_4537, ci_4558), j_4565) }); put(ctx, { _table34, Value{3}, ctx.get(across_4561, i_4564) }); put(ctx, { _table34, Value{4}, ctx.get(across_4561, j_4565) }); put(ctx, { _table34, Value{5}, ctx.get(ctx.get(ctx.get(ctx.get(ch_4560, Value{"j"}), i_4564), Value{1.0}), Value{1.0}) }); put(ctx, { _table34, Value{6}, ctx.get(ctx.get(ctx.get(ctx.get(ch_4560, Value{"j"}), j_4565), Value{1.0}), Value{1.0}) }); put(ctx, { _table34, Value{7}, ctx.get(ctx.get(ctx.get(other_4562, i_4564), Value{1.0}), Value{1.0}) }); put(ctx, { _table34, Value{8}, ctx.get(ctx.get(ctx.get(other_4562, j_4565), Value{1.0}), Value{1.0}) }); put(ctx, { _table34, Value{"states"}, ctx.get(chains_4537, ci_4558) }); put(ctx, { _table34, Value{"tip"}, Value{(i_4564 == Value{static_cast<double>(ctx.length(ctx.get(ch_4560, Value{"j"})))})} }); put(ctx, { _table34, Value{"swingRoot"}, ctx.get(ch_4560, Value{"root_swing"}) }); put(ctx, { _table34, Value{"reverse"}, ([&] { const Value _operand35 = Value{(i_4564 == Value{static_cast<double>(ctx.length(ctx.get(ch_4560, Value{"j"})))})}; return _operand35.truth() ? Value{(start_4563 < i_4564)} : _operand35; }()) }); return _table34; }()) });
                                }
                            }
                        }
                    }
                }
            }
            else {
                Value count_4566 = Value{((static_cast<double>(ctx.length(a_4543->value)) + static_cast<double>(ctx.length(b_4544->value))) - 2.0)};
                {
                    const Value _table36 = row_4547;
                    const Value _key37 = Value{"weightA"};
                    const Value _table38 = row_4547;
                    const Value _key39 = Value{"weightB"};
                    const auto _values40 = Row{Value{((static_cast<double>(ctx.length(b_4544->value)) - 1.0) / (count_4566).number())}, Value{((-(static_cast<double>(ctx.length(a_4543->value)) - 1.0)) / (count_4566).number())}};
                    ctx.set(_table38, _key39, _values40[1]);
                    ctx.set(_table36, _key37, _values40[0]);
                }
                {
                    const Value _table41 = row_4547;
                    const Value _key42 = Value{"ja"};
                    const Value _table43 = row_4547;
                    const Value _key44 = Value{"jb"};
                    const auto _values45 = Row{ja_4545->value, jb_4546->value};
                    ctx.set(_table43, _key44, _values45[1]);
                    ctx.set(_table41, _key42, _values45[0]);
                }
            }
        }
    }
    return {};
}

// IAS reference, line 7484
Row edge_7484_284(Context& ctx, const Row& args, Cell* edges_4548, Cell* a_4543, Cell* b_4544, Cell* ja_4545, Cell* jb_4546) {
    Value i_4551 = args[0];
    Value j_4552 = args[1];
    Value band_4553 = args[2];
    put(ctx, { edges_4548->value, Value{(static_cast<double>(ctx.length(edges_4548->value)) + 1.0)}, ctx.table(Row{ctx.get(a_4543->value, i_4551), ctx.get(b_4544->value, j_4552), ctx.get(ctx.get(ctx.get(ja_4545->value, i_4551), Value{1.0}), Value{1.0}), ctx.get(ctx.get(ctx.get(jb_4546->value, j_4552), Value{1.0}), Value{1.0}), Value{(1.0 - (.8 * (band_4553).number()))}, Value{(1.0 + (.8 * (band_4553).number()))}, Value{(Value{1.0} < i_4551)}, Value{(Value{1.0} < j_4552)}}) });
    if (((ctx.get(ctx.get(a_4543->value, i_4551), Value{"mass"})).truth() || (ctx.get(ctx.get(b_4544->value, j_4552), Value{"mass"})).truth())) {
        Value ma_4554 = ([&] { const Value _operand1 = ctx.get(ctx.get(a_4543->value, i_4551), Value{"mass"}); return !_operand1.truth() ? ([&] { const Value _operand2 = ([&] { const Value _operand3 = Value{(Value{1.0} < i_4551)}; return _operand3.truth() ? Value{1.0} : _operand3; }()); return !_operand2.truth() ? Value{0.0} : _operand2; }()) : _operand1; }());
        Value mb_4555 = ([&] { const Value _operand4 = ctx.get(ctx.get(b_4544->value, j_4552), Value{"mass"}); return !_operand4.truth() ? ([&] { const Value _operand5 = ([&] { const Value _operand6 = Value{(Value{1.0} < j_4552)}; return _operand6.truth() ? Value{1.0} : _operand6; }()); return !_operand5.truth() ? Value{0.0} : _operand5; }()) : _operand4; }());
        put(ctx, { ctx.get(edges_4548->value, Value{static_cast<double>(ctx.length(edges_4548->value))}), Value{"inverseMass"}, Value{(1.0 / ((ma_4554).number() + (mb_4555).number()))} });
    }
    return {};
}

// IAS reference, line 7525
Row prepareLinks_7525_285(Context& ctx, const Row& args, Cell* sqrt_4307, Cell* max_4308) {
    Value p_4568 = args[0];
    Value poses_4569 = args[1];
    Value fixed_4570 = args[2];
    if (!((ctx.get(p_4568, Value{"links"})).truth())) {
        bindLinks_7468_283(ctx, Row{p_4568}, max_4308);
    }
    if ((ctx.get(p_4568, Value{"stripSamples"})).truth()) {
        {
            const Value _table2 = ctx.get(p_4568, Value{"stripSamples"});
            for (int _index3 = 1;; ++_index3) {
                const Value _entry1 = ctx.get(_table2, Value{_index3});
                if (_entry1.isNil()) break;
                Value __4571 = Value{_index3};
                Value k_4572 = _entry1;
                samplePosition_7428_280(ctx, Row{ctx.get(k_4572, Value{"samplePose"}), ctx.get(poses_4569, ctx.get(k_4572, Value{"idA"})), ctx.get(poses_4569, ctx.get(k_4572, Value{"idB"})), ctx.get(k_4572, Value{"t"})});
            }
        }
    }
    Value shared_4573 = ([&] { const Value _operand4 = fixed_4570; return _operand4.truth() ? ctx.get(fixed_4570, Value{"links"}) : _operand4; }());
    {
        double _index5 = 1.0;
        const double _limit6 = static_cast<double>(ctx.length(ctx.get(p_4568, Value{"links"})));
        for (; _index5 <= _limit6; ++_index5) {
            Value i_4574 = Value{_index5};
            Value link_4575 = ctx.get(ctx.get(p_4568, Value{"links"}), i_4574);
            Value edges_4576 = ctx.get(link_4575, Value{"edges"});
            if ((((edges_4576).truth() && (shared_4573).truth()) && (ctx.get(fixed_4570, Value{"targets"}) == poses_4569))) {
                Value previous_4577 = ctx.get(ctx.get(shared_4573, i_4574), Value{"edges"});
                {
                    double _index8 = 1.0;
                    const double _limit9 = static_cast<double>(ctx.length(edges_4576));
                    for (; _index8 <= _limit9; ++_index8) {
                        Value n_4578 = Value{_index8};
                        const auto _values11 = Row{ctx.get(edges_4576, n_4578), ctx.get(previous_4577, n_4578)};
                        Value edge_4579 = _values11[0];
                        Value src_4580 = _values11[1];
                        {
                            const Value _table12 = edge_4579;
                            const Value _key13 = Value{"rx"};
                            const Value _table14 = edge_4579;
                            const Value _key15 = Value{"ry"};
                            const Value _table16 = edge_4579;
                            const Value _key17 = Value{"rz"};
                            const auto _values18 = Row{ctx.get(src_4580, Value{"rx"}), ctx.get(src_4580, Value{"ry"}), ctx.get(src_4580, Value{"rz"})};
                            ctx.set(_table16, _key17, _values18[2]);
                            ctx.set(_table14, _key15, _values18[1]);
                            ctx.set(_table12, _key13, _values18[0]);
                        }
                        {
                            const Value _table19 = edge_4579;
                            const Value _key20 = Value{"length"};
                            const Value _table21 = edge_4579;
                            const Value _key22 = Value{9.0};
                            const Value _table23 = edge_4579;
                            const Value _key24 = Value{10.0};
                            const auto _values25 = Row{ctx.get(src_4580, Value{"length"}), ctx.get(src_4580, Value{9.0}), ctx.get(src_4580, Value{10.0})};
                            ctx.set(_table23, _key24, _values25[2]);
                            ctx.set(_table21, _key22, _values25[1]);
                            ctx.set(_table19, _key20, _values25[0]);
                        }
                    }
                }
            }
            else if ((edges_4576).truth()) {
                {
                    double _index26 = 1.0;
                    const double _limit27 = static_cast<double>(ctx.length(edges_4576));
                    for (; _index26 <= _limit27; ++_index26) {
                        Value n_4581 = Value{_index26};
                        Value edge_4582 = ctx.get(edges_4576, n_4581);
                        Value a_4583 = ([&] { const Value _operand29 = ctx.get(ctx.get(edge_4582, Value{1.0}), Value{"samplePose"}); return !_operand29.truth() ? ctx.get(poses_4569, ctx.get(edge_4582, Value{3.0})) : _operand29; }());
                        Value b_4584 = ([&] { const Value _operand30 = ctx.get(ctx.get(edge_4582, Value{2.0}), Value{"samplePose"}); return !_operand30.truth() ? ctx.get(poses_4569, ctx.get(edge_4582, Value{4.0})) : _operand30; }());
                        const auto _values31 = Row{Value{((ctx.get(b_4584, Value{1.0})).number() - (ctx.get(a_4583, Value{1.0})).number())}, Value{((ctx.get(b_4584, Value{2.0})).number() - (ctx.get(a_4583, Value{2.0})).number())}, Value{((ctx.get(b_4584, Value{3.0})).number() - (ctx.get(a_4583, Value{3.0})).number())}};
                        Value x_4585 = _values31[0];
                        Value y_4586 = _values31[1];
                        Value z_4587 = _values31[2];
                        Value r_4588 = Value{};
                        if ((((ctx.get(edge_4582, Value{"rx"}) == x_4585) && (ctx.get(edge_4582, Value{"ry"}) == y_4586)) && (ctx.get(edge_4582, Value{"rz"}) == z_4587))) {
                            r_4588 = ctx.get(edge_4582, Value{"length"});
                        }
                        else {
                            r_4588 = Value{std::sqrt(((((x_4585).number() * (x_4585).number()) + ((y_4586).number() * (y_4586).number())) + ((z_4587).number() * (z_4587).number())))};
                        }
                        {
                            const Value _table32 = edge_4582;
                            const Value _key33 = Value{"rx"};
                            const Value _table34 = edge_4582;
                            const Value _key35 = Value{"ry"};
                            const Value _table36 = edge_4582;
                            const Value _key37 = Value{"rz"};
                            const auto _values38 = Row{x_4585, y_4586, z_4587};
                            ctx.set(_table36, _key37, _values38[2]);
                            ctx.set(_table34, _key35, _values38[1]);
                            ctx.set(_table32, _key33, _values38[0]);
                        }
                        if ((ctx.get(edge_4582, Value{"length"}) != r_4588)) {
                            put(ctx, { edge_4582, Value{"length"}, r_4588 });
                            {
                                const Value _table39 = edge_4582;
                                const Value _key40 = Value{9.0};
                                const Value _table41 = edge_4582;
                                const Value _key42 = Value{10.0};
                                const auto _values43 = Row{Value{((r_4588).number() * (ctx.get(edge_4582, Value{5.0})).number())}, Value{((r_4588).number() * (ctx.get(edge_4582, Value{6.0})).number())}};
                                ctx.set(_table41, _key42, _values43[1]);
                                ctx.set(_table39, _key40, _values43[0]);
                            }
                        }
                    }
                }
            }
        }
    }
    return {};
}

// IAS reference, line 7567
Row averageDisplacement_7567_286(Context& ctx, const Row& args) {
    Value states_4590 = args[0];
    Value joints_4591 = args[1];
    Value poses_4592 = args[2];
    const auto _values1 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
    Value x_4593 = _values1[0];
    Value y_4594 = _values1[1];
    Value z_4595 = _values1[2];
    {
        double _index2 = 2.0;
        const double _limit3 = static_cast<double>(ctx.length(states_4590));
        for (; _index2 <= _limit3; ++_index2) {
            Value i_4596 = Value{_index2};
            const auto _values5 = Row{ctx.get(states_4590, i_4596), ctx.get(poses_4592, ctx.get(ctx.get(ctx.get(joints_4591, i_4596), Value{1.0}), Value{1.0}))};
            Value v_4597 = _values5[0];
            Value r_4598 = _values5[1];
            {
                const auto _values6 = Row{Value{((x_4593).number() + ((ctx.get(v_4597, Value{1.0})).number() - (ctx.get(r_4598, Value{1.0})).number()))}, Value{((y_4594).number() + ((ctx.get(v_4597, Value{2.0})).number() - (ctx.get(r_4598, Value{2.0})).number()))}, Value{((z_4595).number() + ((ctx.get(v_4597, Value{3.0})).number() - (ctx.get(r_4598, Value{3.0})).number()))}};
                z_4595 = _values6[2];
                y_4594 = _values6[1];
                x_4593 = _values6[0];
            }
        }
    }
    Value inv_4599 = Value{(1.0 / (static_cast<double>(ctx.length(states_4590)) - 1.0))};
    return Row{Value{((x_4593).number() * (inv_4599).number())}, Value{((y_4594).number() * (inv_4599).number())}, Value{((z_4595).number() * (inv_4599).number())}};
}

// IAS reference, line 7579
Row translateChain_7579_287(Context& ctx, const Row& args) {
    Value states_4601 = args[0];
    Value x_4602 = args[1];
    Value y_4603 = args[2];
    Value z_4604 = args[3];
    Value weight_4605 = args[4];
    {
        const auto _values1 = Row{Value{((x_4602).number() * (weight_4605).number())}, Value{((y_4603).number() * (weight_4605).number())}, Value{((z_4604).number() * (weight_4605).number())}};
        z_4604 = _values1[2];
        y_4603 = _values1[1];
        x_4602 = _values1[0];
    }
    {
        double _index2 = 2.0;
        const double _limit3 = static_cast<double>(ctx.length(states_4601));
        for (; _index2 <= _limit3; ++_index2) {
            Value n_4606 = Value{_index2};
            Value k_4607 = ctx.get(states_4601, n_4606);
            {
                const Value _table5 = k_4607;
                const Value _key6 = Value{1.0};
                const Value _table7 = k_4607;
                const Value _key8 = Value{2.0};
                const Value _table9 = k_4607;
                const Value _key10 = Value{3.0};
                const auto _values11 = Row{Value{((ctx.get(k_4607, Value{1.0})).number() + (x_4602).number())}, Value{((ctx.get(k_4607, Value{2.0})).number() + (y_4603).number())}, Value{((ctx.get(k_4607, Value{3.0})).number() + (z_4604).number())}};
                ctx.set(_table9, _key10, _values11[2]);
                ctx.set(_table7, _key8, _values11[1]);
                ctx.set(_table5, _key6, _values11[0]);
            }
            if ((ctx.get(k_4607, Value{"revision"})).truth()) {
                put(ctx, { k_4607, Value{"revision"}, Value{((ctx.get(k_4607, Value{"revision"})).number() + 1.0)} });
            }
        }
    }
    return {};
}

// IAS reference, line 7588
Row linkProjection_7588_288(Context& ctx, const Row& args, Cell* sqrt_4307, Cell* min_4309) {
    Value link_4609 = args[0];
    Value poses_4610 = args[1];
    Value gain_4611 = args[2];
    Value edges_4612 = ctx.get(link_4609, Value{"edges"});
    const auto _values1 = Row{([&] { const Value _operand2 = gain_4611; return !_operand2.truth() ? ctx.get(link_4609, Value{"strength"}) : _operand2; }()), ctx.get(link_4609, Value{"limit"})};
    Value strength_4613 = _values1[0];
    Value limit_4614 = _values1[1];
    if (!((edges_4612).truth())) {
        const auto _values3 = Row{ctx.get(link_4609, Value{"a"}), ctx.get(link_4609, Value{"b"})};
        Value a_4615 = _values3[0];
        Value b_4616 = _values3[1];
        const auto _values4 = averageDisplacement_7567_286(ctx, Row{b_4616, ctx.get(link_4609, Value{"jb"}), poses_4610});
        Value bx_4617 = _values4[0];
        Value by_4618 = _values4[1];
        Value bz_4619 = _values4[2];
        const auto _values5 = averageDisplacement_7567_286(ctx, Row{a_4615, ctx.get(link_4609, Value{"ja"}), poses_4610});
        Value ax_4620 = _values5[0];
        Value ay_4621 = _values5[1];
        Value az_4622 = _values5[2];
        const auto _values6 = Row{Value{((bx_4617).number() - (ax_4620).number())}, Value{((by_4618).number() - (ay_4621).number())}, Value{((bz_4619).number() - (az_4622).number())}};
        Value x_4623 = _values6[0];
        Value y_4624 = _values6[1];
        Value z_4625 = _values6[2];
        Value length_4626 = Value{std::sqrt(((((x_4623).number() * (x_4623).number()) + ((y_4624).number() * (y_4624).number())) + ((z_4625).number() * (z_4625).number())))};
        if ((length_4626 < Value{1e-8})) {
            return Row{Value{0.0}};
        }
        Value amount_4627 = Value{std::min((strength_4613).number(), ((limit_4614).number() / (length_4626).number()))};
        {
            const auto _values7 = Row{Value{((x_4623).number() * (amount_4627).number())}, Value{((y_4624).number() * (amount_4627).number())}, Value{((z_4625).number() * (amount_4627).number())}};
            z_4625 = _values7[2];
            y_4624 = _values7[1];
            x_4623 = _values7[0];
        }
        translateChain_7579_287(ctx, Row{a_4615, x_4623, y_4624, z_4625, ctx.get(link_4609, Value{"weightA"})});
        translateChain_7579_287(ctx, Row{b_4616, x_4623, y_4624, z_4625, ctx.get(link_4609, Value{"weightB"})});
        return Row{Value{std::sqrt(((((x_4623).number() * (x_4623).number()) + ((y_4624).number() * (y_4624).number())) + ((z_4625).number() * (z_4625).number())))}};
    }
    Value residual_4628 = Value{0.0};
    Value segmentVisits_4629 = ctx.get(link_4609, Value{"segmentVisits"});
    {
        double _index8 = 1.0;
        const double _limit9 = static_cast<double>(ctx.length(edges_4612));
        for (; _index8 <= _limit9; ++_index8) {
            Value i_4630 = Value{_index8};
            Value edge_4631 = ctx.get(edges_4612, i_4630);
            const auto _values11 = Row{ctx.get(edge_4631, Value{1.0}), ctx.get(edge_4631, Value{2.0})};
            Value left_4632 = _values11[0];
            Value right_4633 = _values11[1];
            if ((ctx.get(edge_4631, Value{"inverseMass"})).truth()) {
                if ((ctx.get(left_4632, Value{"mass"})).truth()) {
                    samplePosition_7428_280(ctx, Row{left_4632, ctx.get(left_4632, Value{"a"}), ctx.get(left_4632, Value{"b"}), ctx.get(left_4632, Value{"t"})});
                }
                if ((ctx.get(right_4633, Value{"mass"})).truth()) {
                    samplePosition_7428_280(ctx, Row{right_4633, ctx.get(right_4633, Value{"a"}), ctx.get(right_4633, Value{"b"}), ctx.get(right_4633, Value{"t"})});
                }
            }
            const auto _values12 = Row{Value{((ctx.get(right_4633, Value{1.0})).number() - (ctx.get(left_4632, Value{1.0})).number())}, Value{((ctx.get(right_4633, Value{2.0})).number() - (ctx.get(left_4632, Value{2.0})).number())}, Value{((ctx.get(right_4633, Value{3.0})).number() - (ctx.get(left_4632, Value{3.0})).number())}};
            Value dx_4634 = _values12[0];
            Value dy_4635 = _values12[1];
            Value dz_4636 = _values12[2];
            Value d_4637 = Value{std::sqrt(((((dx_4634).number() * (dx_4634).number()) + ((dy_4635).number() * (dy_4635).number())) + ((dz_4636).number() * (dz_4636).number())))};
            const auto _values13 = Row{ctx.get(edge_4631, Value{9.0}), ctx.get(edge_4631, Value{10.0})};
            Value lo_4638 = _values13[0];
            Value hi_4639 = _values13[1];
            if ((((d_4637 < lo_4638) || (hi_4639 < d_4637)) || (limit_4614 < Value{0.0}))) {
                Value correction_4640 = Value{(((d_4637).number() - (([&] { const Value _operand14 = ([&] { const Value _operand15 = Value{(d_4637 < lo_4638)}; return _operand15.truth() ? lo_4638 : _operand15; }()); return !_operand14.truth() ? hi_4639 : _operand14; }())).number()) * (strength_4613).number())};
                if ((limit_4614 < correction_4640)) {
                    correction_4640 = limit_4614;
                }
                if ((correction_4640 < Value{(-(limit_4614).number())})) {
                    correction_4640 = Value{(-(limit_4614).number())};
                }
                Value inv_4641 = Value{};
                if ((Value{1e-7} < d_4637)) {
                    inv_4641 = Value{(1.0 / (d_4637).number())};
                }
                else if ((Value{1e-7} < ctx.get(edge_4631, Value{"length"}))) {
                    {
                        const auto _values16 = Row{ctx.get(edge_4631, Value{"rx"}), ctx.get(edge_4631, Value{"ry"}), ctx.get(edge_4631, Value{"rz"})};
                        dz_4636 = _values16[2];
                        dy_4635 = _values16[1];
                        dx_4634 = _values16[0];
                    }
                    inv_4641 = Value{(1.0 / (ctx.get(edge_4631, Value{"length"})).number())};
                }
                else {
                    {
                        const auto _values17 = Row{Value{1.0}, Value{0.0}, Value{0.0}, Value{1.0}};
                        inv_4641 = _values17[3];
                        dz_4636 = _values17[2];
                        dy_4635 = _values17[1];
                        dx_4634 = _values17[0];
                    }
                }
                const auto _values18 = Row{ctx.get(edge_4631, Value{7.0}), ctx.get(edge_4631, Value{8.0})};
                Value moveA_4642 = _values18[0];
                Value moveB_4643 = _values18[1];
                Value amount_4644 = ([&] { const Value _operand19 = ([&] { const Value _operand20 = ([&] { const Value _operand21 = moveA_4642; return _operand21.truth() ? moveB_4643 : _operand21; }()); return _operand20.truth() ? Value{((correction_4640).number() / 2.0)} : _operand20; }()); return !_operand19.truth() ? correction_4640 : _operand19; }());
                if ((ctx.get(edge_4631, Value{"inverseMass"})).truth()) {
                    amount_4644 = Value{((correction_4640).number() * (ctx.get(edge_4631, Value{"inverseMass"})).number())};
                }
                {
                    const auto _values22 = Row{Value{(((dx_4634).number() * (inv_4641).number()) * (amount_4644).number())}, Value{(((dy_4635).number() * (inv_4641).number()) * (amount_4644).number())}, Value{(((dz_4636).number() * (inv_4641).number()) * (amount_4644).number())}};
                    dz_4636 = _values22[2];
                    dy_4635 = _values22[1];
                    dx_4634 = _values22[0];
                }
                if ((ctx.get(left_4632, Value{"mass"})).truth()) {
                    moveSample_7458_282(ctx, Row{left_4632, dx_4634, dy_4635, dz_4636});
                }
                else if ((moveA_4642).truth()) {
                    {
                        const Value _table23 = left_4632;
                        const Value _key24 = Value{1.0};
                        const Value _table25 = left_4632;
                        const Value _key26 = Value{2.0};
                        const Value _table27 = left_4632;
                        const Value _key28 = Value{3.0};
                        const auto _values29 = Row{Value{((ctx.get(left_4632, Value{1.0})).number() + (dx_4634).number())}, Value{((ctx.get(left_4632, Value{2.0})).number() + (dy_4635).number())}, Value{((ctx.get(left_4632, Value{3.0})).number() + (dz_4636).number())}};
                        ctx.set(_table27, _key28, _values29[2]);
                        ctx.set(_table25, _key26, _values29[1]);
                        ctx.set(_table23, _key24, _values29[0]);
                    }
                    if ((ctx.get(left_4632, Value{"revision"})).truth()) {
                        put(ctx, { left_4632, Value{"revision"}, Value{((ctx.get(left_4632, Value{"revision"})).number() + 1.0)} });
                    }
                }
                if ((ctx.get(right_4633, Value{"mass"})).truth()) {
                    moveSample_7458_282(ctx, Row{right_4633, Value{(-(dx_4634).number())}, Value{(-(dy_4635).number())}, Value{(-(dz_4636).number())}});
                }
                else if ((moveB_4643).truth()) {
                    {
                        const Value _table30 = right_4633;
                        const Value _key31 = Value{1.0};
                        const Value _table32 = right_4633;
                        const Value _key33 = Value{2.0};
                        const Value _table34 = right_4633;
                        const Value _key35 = Value{3.0};
                        const auto _values36 = Row{Value{((ctx.get(right_4633, Value{1.0})).number() - (dx_4634).number())}, Value{((ctx.get(right_4633, Value{2.0})).number() - (dy_4635).number())}, Value{((ctx.get(right_4633, Value{3.0})).number() - (dz_4636).number())}};
                        ctx.set(_table34, _key35, _values36[2]);
                        ctx.set(_table32, _key33, _values36[1]);
                        ctx.set(_table30, _key31, _values36[0]);
                    }
                    if ((ctx.get(right_4633, Value{"revision"})).truth()) {
                        put(ctx, { right_4633, Value{"revision"}, Value{((ctx.get(right_4633, Value{"revision"})).number() + 1.0)} });
                    }
                }
                if ((correction_4640 < Value{0.0})) {
                    correction_4640 = Value{(-(correction_4640).number())};
                }
                if ((residual_4628 < correction_4640)) {
                    residual_4628 = correction_4640;
                }
            }
            else if ((segmentVisits_4629).truth()) {
                if (((ctx.get(edge_4631, Value{7.0})).truth() && (ctx.get(left_4632, Value{"revision"})).truth())) {
                    put(ctx, { left_4632, Value{"revision"}, Value{((ctx.get(left_4632, Value{"revision"})).number() + 1.0)} });
                }
                if (((ctx.get(edge_4631, Value{8.0})).truth() && (ctx.get(right_4633, Value{"revision"})).truth())) {
                    put(ctx, { right_4633, Value{"revision"}, Value{((ctx.get(right_4633, Value{"revision"})).number() + 1.0)} });
                }
            }
        }
    }
    return Row{residual_4628};
}

// IAS reference, line 7656
Row axis_7656_289(Context& ctx, const Row& args, Cell* sqrt_4307) {
    Value x_4646 = args[0];
    Value y_4647 = args[1];
    Value z_4648 = args[2];
    Value fx_4649 = args[3];
    Value fy_4650 = args[4];
    Value fz_4651 = args[5];
    Value length_4652 = Value{std::sqrt(((((x_4646).number() * (x_4646).number()) + ((y_4647).number() * (y_4647).number())) + ((z_4648).number() * (z_4648).number())))};
    if ((Value{1e-7} < length_4652)) {
        Value inv_4653 = Value{(1.0 / (length_4652).number())};
        return Row{Value{((x_4646).number() * (inv_4653).number())}, Value{((y_4647).number() * (inv_4653).number())}, Value{((z_4648).number() * (inv_4653).number())}};
    }
    return Row{fx_4649, fy_4650, fz_4651};
}

// IAS reference, line 7665
Row stripAxes_7665_290(Context& ctx, const Row& args, Cell* sqrt_4307) {
    Value a_4655 = args[0];
    Value b_4656 = args[1];
    Value c_4657 = args[2];
    Value d_4658 = args[3];
    Value fx_4659 = args[4];
    Value fy_4660 = args[5];
    Value fz_4661 = args[6];
    const auto _values1 = axis_7656_289(ctx, Row{Value{((ctx.get(b_4656, Value{1.0})).number() - (ctx.get(a_4655, Value{1.0})).number())}, Value{((ctx.get(b_4656, Value{2.0})).number() - (ctx.get(a_4655, Value{2.0})).number())}, Value{((ctx.get(b_4656, Value{3.0})).number() - (ctx.get(a_4655, Value{3.0})).number())}, fx_4659, fy_4660, fz_4661}, sqrt_4307);
    Value x_4662 = _values1[0];
    Value y_4663 = _values1[1];
    Value z_4664 = _values1[2];
    Value u_4665 = Value{(((ctx.get(c_4657, Value{1.0})).number() - (ctx.get(a_4655, Value{1.0})).number()) + ((ctx.get(d_4658, Value{1.0})).number() - (ctx.get(b_4656, Value{1.0})).number()))};
    Value v_4666 = Value{(((ctx.get(c_4657, Value{2.0})).number() - (ctx.get(a_4655, Value{2.0})).number()) + ((ctx.get(d_4658, Value{2.0})).number() - (ctx.get(b_4656, Value{2.0})).number()))};
    Value w_4667 = Value{(((ctx.get(c_4657, Value{3.0})).number() - (ctx.get(a_4655, Value{3.0})).number()) + ((ctx.get(d_4658, Value{3.0})).number() - (ctx.get(b_4656, Value{3.0})).number()))};
    Value projection_4668 = Value{((((u_4665).number() * (x_4662).number()) + ((v_4666).number() * (y_4663).number())) + ((w_4667).number() * (z_4664).number()))};
    return join({ Row{x_4662, y_4663, z_4664}, axis_7656_289(ctx, Row{Value{((u_4665).number() - ((x_4662).number() * (projection_4668).number()))}, Value{((v_4666).number() - ((y_4663).number() * (projection_4668).number()))}, Value{((w_4667).number() - ((z_4664).number() * (projection_4668).number()))}}, sqrt_4307) });
}

// IAS reference, line 7674
Row hasSpan_7674_291(Context& ctx, const Row& args) {
    Value a_4670 = args[0];
    Value b_4671 = args[1];
    const auto _values1 = Row{Value{((ctx.get(a_4670, Value{1.0})).number() - (ctx.get(b_4671, Value{1.0})).number())}, Value{((ctx.get(a_4670, Value{2.0})).number() - (ctx.get(b_4671, Value{2.0})).number())}, Value{((ctx.get(a_4670, Value{3.0})).number() - (ctx.get(b_4671, Value{3.0})).number())}};
    Value x_4672 = _values1[0];
    Value y_4673 = _values1[1];
    Value z_4674 = _values1[2];
    return Row{Value{(Value{1e-14} < Value{((((x_4672).number() * (x_4672).number()) + ((y_4673).number() * (y_4673).number())) + ((z_4674).number() * (z_4674).number()))})}};
}

// IAS reference, line 7681
Row publishStripSwing_7681_292(Context& ctx, const Row& args, Cell* sqrt_4307) {
    Value p_4676 = args[0];
    Value row_4677 = args[1];
    Value poses_4678 = args[2];
    Value out_4679 = args[3];
    const auto _values1 = Row{ctx.get(row_4677, Value{1.0}), ctx.get(row_4677, Value{2.0})};
    Value a_4680 = _values1[0];
    Value b_4681 = _values1[1];
    Value states_4682 = ctx.get(row_4677, Value{"states"});
    Value contact_4683 = Value{!((ctx.get(p_4676, Value{"refits"})).truth())};
    Value frames_4684 = ([&] { const Value _operand2 = ([&] { const Value _operand3 = contact_4683; return _operand3.truth() ? ([&] { const Value _operand4 = ctx.get(states_4682, Value{"garmentFrames"}); return !_operand4.truth() ? ctx.get(states_4682, Value{"branch"}) : _operand4; }()) : _operand3; }()); return !_operand2.truth() ? poses_4678 : _operand2; }());
    Value src_4685 = ctx.get(frames_4684, ctx.get(row_4677, Value{5.0}));
    if ((((ctx.get(row_4677, Value{"tip"})).truth() && !((ctx.get(row_4677, Value{"swingRoot"})).truth())) && !(((contact_4683).truth() && (ctx.get(states_4682, Value{"garmentFrames"})).truth())))) {
        {
            const Value _table5 = out_4679;
            const Value _key6 = Value{4.0};
            const Value _table7 = out_4679;
            const Value _key8 = Value{5.0};
            const Value _table9 = out_4679;
            const Value _key10 = Value{6.0};
            const Value _table11 = out_4679;
            const Value _key12 = Value{7.0};
            const auto _values13 = Row{ctx.get(src_4685, Value{4.0}), ctx.get(src_4685, Value{5.0}), ctx.get(src_4685, Value{6.0}), ctx.get(src_4685, Value{7.0})};
            ctx.set(_table11, _key12, _values13[3]);
            ctx.set(_table9, _key10, _values13[2]);
            ctx.set(_table7, _key8, _values13[1]);
            ctx.set(_table5, _key6, _values13[0]);
        }
        return Row{};
    }
    Value ax_4686 = Value{};
    Value ay_4687 = Value{};
    Value az_4688 = Value{};
    if ((contact_4683).truth()) {
        if ((ctx.get(row_4677, Value{"tip"})).truth()) {
            {
                const auto _values14 = Row{b_4681, a_4680};
                b_4681 = _values14[1];
                a_4680 = _values14[0];
            }
        }
        Value f_4689 = ([&] { const Value _operand15 = ctx.get(b_4681, Value{"animation"}); return !_operand15.truth() ? b_4681 : _operand15; }());
        {
            const auto _values16 = Row{ctx.get(f_4689, Value{"ux"}), ctx.get(f_4689, Value{"uy"}), ctx.get(f_4689, Value{"uz"})};
            az_4688 = _values16[2];
            ay_4687 = _values16[1];
            ax_4686 = _values16[0];
        }
    }
    else {
        Value target_4690 = ctx.get(poses_4678, ctx.get(row_4677, Value{6.0}));
        {
            const auto _values17 = direction_7261_258(ctx, Row{Value{((ctx.get(target_4690, Value{1.0})).number() - (ctx.get(src_4685, Value{1.0})).number())}, Value{((ctx.get(target_4690, Value{2.0})).number() - (ctx.get(src_4685, Value{2.0})).number())}, Value{((ctx.get(target_4690, Value{3.0})).number() - (ctx.get(src_4685, Value{3.0})).number())}, Value{0.0}, Value{0.0}, Value{1.0}}, sqrt_4307);
            az_4688 = _values17[2];
            ay_4687 = _values17[1];
            ax_4686 = _values17[0];
        }
    }
    const auto _values18 = direction_7261_258(ctx, Row{Value{((ctx.get(b_4681, Value{1.0})).number() - (ctx.get(a_4680, Value{1.0})).number())}, Value{((ctx.get(b_4681, Value{2.0})).number() - (ctx.get(a_4680, Value{2.0})).number())}, Value{((ctx.get(b_4681, Value{3.0})).number() - (ctx.get(a_4680, Value{3.0})).number())}, ax_4686, ay_4687, az_4688}, sqrt_4307);
    Value x_4691 = _values18[0];
    Value y_4692 = _values18[1];
    Value z_4693 = _values18[2];
    const auto _values19 = swing_7267_259(ctx, Row{ax_4686, ay_4687, az_4688, x_4691, y_4692, z_4693}, sqrt_4307);
    Value i_4694 = _values19[0];
    Value j_4695 = _values19[1];
    Value k_4696 = _values19[2];
    Value w_4697 = _values19[3];
    multiply_7278_260(ctx, Row{out_4679, i_4694, j_4695, k_4696, w_4697, src_4685});
    return {};
}

// IAS reference, line 7710
Row sameStripRow_7710_293(Context& ctx, const Row& args) {
    Value row_4699 = args[0];
    Value prior_4700 = args[1];
    {
        double _index1 = 1.0;
        const double _limit2 = 4.0;
        for (; _index1 <= _limit2; ++_index1) {
            Value i_4701 = Value{_index1};
            Value k_4702 = ctx.get(row_4699, i_4701);
            Value j_4703 = Value{((i_4701).number() * 3.0)};
            if ((((ctx.get(prior_4700, Value{((j_4703).number() - 2.0)}) != ctx.get(k_4702, Value{1.0})) || (ctx.get(prior_4700, Value{((j_4703).number() - 1.0)}) != ctx.get(k_4702, Value{2.0}))) || (ctx.get(prior_4700, j_4703) != ctx.get(k_4702, Value{3.0})))) {
                return Row{Value{false}};
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 7719
Row stripFrames_7719_294(Context& ctx, const Row& args, Cell* atan2_2, Cell* sqrt_4307) {
    Value p_4705 = args[0];
    Value poses_4706 = args[1];
    Value over_4707 = args[2];
    Value publish_4708 = args[3];
    Value selection_4709 = args[4];
    Value rows_4710 = ([&] { const Value _operand1 = selection_4709; return !_operand1.truth() ? ctx.get(p_4705, Value{"stripRows"}) : _operand1; }());
    if (!((rows_4710).truth())) {
        return Row{};
    }
    if ((ctx.get(p_4705, Value{"stripSamples"})).truth()) {
        {
            const Value _table3 = ctx.get(p_4705, Value{"stripSamples"});
            for (int _index4 = 1;; ++_index4) {
                const Value _entry2 = ctx.get(_table3, Value{_index4});
                if (_entry2.isNil()) break;
                Value __4711 = Value{_index4};
                Value k_4712 = _entry2;
                samplePosition_7428_280(ctx, Row{k_4712, ctx.get(k_4712, Value{"a"}), ctx.get(k_4712, Value{"b"}), ctx.get(k_4712, Value{"t"})});
            }
        }
    }
    Value q_4713 = ctx.get(p_4705, Value{"stripRotation"});
    if (!((q_4713).truth())) {
        q_4713 = ctx.table(Row{Value{0.0}, Value{0.0}, Value{0.0}});
        put(ctx, { p_4705, Value{"stripRotation"}, q_4713 });
    }
    Value reusable_4714 = Value{false};
    Value capture_4715 = ([&] { const Value _operand5 = selection_4709; return _operand5.truth() ? Value{!((ctx.get(p_4705, Value{"compact"})).truth())} : _operand5; }());
    Value reuse_4716 = ([&] { const Value _operand6 = ctx.get(p_4705, Value{"provisional"}); return _operand6.truth() ? Value{!((selection_4709).truth())} : _operand6; }());
    {
        double _index7 = 1.0;
        const double _limit8 = static_cast<double>(ctx.length(rows_4710));
        for (; _index7 <= _limit8; ++_index7) {
            Value n_4717 = Value{_index7};
            Value row_4718 = ctx.get(rows_4710, n_4717);
            Value src_4719 = ctx.get(poses_4706, ctx.get(row_4718, Value{5.0}));
            Value prior_4720 = ctx.get(row_4718, Value{"provisional"});
            if (((capture_4715).truth() && (prior_4720).truth())) {
                put(ctx, { prior_4720, Value{"valid"}, Value{false} });
            }
            if (((((reuse_4716).truth() && (prior_4720).truth()) && (ctx.get(prior_4720, Value{"valid"})).truth()) && (sameStripRow_7710_293(ctx, Row{row_4718, prior_4720})[0]).truth())) {
                const auto _values10 = Row{ctx.get(over_4707, ctx.get(row_4718, Value{5.0})), ctx.get(row_4718, Value{1.0})};
                Value out_4721 = _values10[0];
                Value point_4722 = _values10[1];
                if ((publish_4708).truth()) {
                    {
                        const Value _table11 = out_4721;
                        const Value _key12 = Value{1.0};
                        const Value _table13 = out_4721;
                        const Value _key14 = Value{2.0};
                        const Value _table15 = out_4721;
                        const Value _key16 = Value{3.0};
                        const auto _values17 = Row{ctx.get(point_4722, Value{1.0}), ctx.get(point_4722, Value{2.0}), ctx.get(point_4722, Value{3.0})};
                        ctx.set(_table15, _key16, _values17[2]);
                        ctx.set(_table13, _key14, _values17[1]);
                        ctx.set(_table11, _key12, _values17[0]);
                    }
                }
                {
                    const Value _table18 = out_4721;
                    const Value _key19 = Value{4.0};
                    const Value _table20 = out_4721;
                    const Value _key21 = Value{5.0};
                    const Value _table22 = out_4721;
                    const Value _key23 = Value{6.0};
                    const Value _table24 = out_4721;
                    const Value _key25 = Value{7.0};
                    const auto _values26 = Row{ctx.get(prior_4720, Value{"i"}), ctx.get(prior_4720, Value{"j"}), ctx.get(prior_4720, Value{"k"}), ctx.get(prior_4720, Value{"w"})};
                    ctx.set(_table24, _key25, _values26[3]);
                    ctx.set(_table22, _key23, _values26[2]);
                    ctx.set(_table20, _key21, _values26[1]);
                    ctx.set(_table18, _key19, _values26[0]);
                }
                {
                    const Value _table27 = q_4713;
                    const Value _key28 = Value{4.0};
                    const Value _table29 = q_4713;
                    const Value _key30 = Value{5.0};
                    const Value _table31 = q_4713;
                    const Value _key32 = Value{6.0};
                    const Value _table33 = q_4713;
                    const Value _key34 = Value{7.0};
                    const auto _values35 = Row{ctx.get(prior_4720, Value{"x"}), ctx.get(prior_4720, Value{"y"}), ctx.get(prior_4720, Value{"z"}), ctx.get(prior_4720, Value{"r"})};
                    ctx.set(_table33, _key34, _values35[3]);
                    ctx.set(_table31, _key32, _values35[2]);
                    ctx.set(_table29, _key30, _values35[1]);
                    ctx.set(_table27, _key28, _values35[0]);
                }
                reusable_4714 = ctx.get(prior_4720, Value{"reversible"});
            }
            else if ((((((ctx.get(row_4718, Value{"reverse"})).truth() && (reusable_4714).truth()) && !((selection_4709).truth())) && (hasSpan_7674_291(ctx, Row{src_4719, ctx.get(poses_4706, ctx.get(row_4718, Value{6.0}))})[0]).truth()) && (hasSpan_7674_291(ctx, Row{ctx.get(row_4718, Value{1.0}), ctx.get(row_4718, Value{2.0})})[0]).truth())) {
                Value out_4723 = ctx.get(over_4707, ctx.get(row_4718, Value{5.0}));
                if ((publish_4708).truth()) {
                    Value point_4724 = ctx.get(row_4718, Value{1.0});
                    {
                        const Value _table36 = out_4723;
                        const Value _key37 = Value{1.0};
                        const Value _table38 = out_4723;
                        const Value _key39 = Value{2.0};
                        const Value _table40 = out_4723;
                        const Value _key41 = Value{3.0};
                        const auto _values42 = Row{ctx.get(point_4724, Value{1.0}), ctx.get(point_4724, Value{2.0}), ctx.get(point_4724, Value{3.0})};
                        ctx.set(_table40, _key41, _values42[2]);
                        ctx.set(_table38, _key39, _values42[1]);
                        ctx.set(_table36, _key37, _values42[0]);
                    }
                }
                multiply_7278_260(ctx, Row{out_4723, ctx.get(q_4713, Value{4.0}), ctx.get(q_4713, Value{5.0}), ctx.get(q_4713, Value{6.0}), ctx.get(q_4713, Value{7.0}), src_4719});
                reusable_4714 = Value{false};
            }
            else {
                Value rx_4725 = Value{};
                Value ry_4726 = Value{};
                Value rz_4727 = Value{};
                Value ux_4728 = Value{};
                Value uy_4729 = Value{};
                Value uz_4730 = Value{};
                if ((ctx.get(row_4718, Value{"tx"})).truth()) {
                    {
                        const auto _values43 = Row{ctx.get(row_4718, Value{"tx"}), ctx.get(row_4718, Value{"ty"}), ctx.get(row_4718, Value{"tz"}), ctx.get(row_4718, Value{"wx"}), ctx.get(row_4718, Value{"wy"}), ctx.get(row_4718, Value{"wz"})};
                        uz_4730 = _values43[5];
                        uy_4729 = _values43[4];
                        ux_4728 = _values43[3];
                        rz_4727 = _values43[2];
                        ry_4726 = _values43[1];
                        rx_4725 = _values43[0];
                    }
                }
                else {
                    Value a_4731 = ([&] { const Value _operand44 = ctx.get(ctx.get(row_4718, Value{3.0}), Value{"samplePose"}); return !_operand44.truth() ? ctx.get(poses_4706, ctx.get(row_4718, Value{7.0})) : _operand44; }());
                    Value b_4732 = ([&] { const Value _operand45 = ctx.get(ctx.get(row_4718, Value{4.0}), Value{"samplePose"}); return !_operand45.truth() ? ctx.get(poses_4706, ctx.get(row_4718, Value{8.0})) : _operand45; }());
                    {
                        const auto _values46 = stripAxes_7665_290(ctx, Row{src_4719, ctx.get(poses_4706, ctx.get(row_4718, Value{6.0})), a_4731, b_4732, Value{0.0}, Value{1.0}, Value{0.0}}, sqrt_4307);
                        uz_4730 = _values46[5];
                        uy_4729 = _values46[4];
                        ux_4728 = _values46[3];
                        rz_4727 = _values46[2];
                        ry_4726 = _values46[1];
                        rx_4725 = _values46[0];
                    }
                }
                const auto _values47 = stripAxes_7665_290(ctx, Row{ctx.get(row_4718, Value{1.0}), ctx.get(row_4718, Value{2.0}), ctx.get(row_4718, Value{3.0}), ctx.get(row_4718, Value{4.0}), rx_4725, ry_4726, rz_4727}, sqrt_4307);
                Value sx_4733 = _values47[0];
                Value sy_4734 = _values47[1];
                Value sz_4735 = _values47[2];
                Value vx_4736 = _values47[3];
                Value vy_4737 = _values47[4];
                Value vz_4738 = _values47[5];
                if ((publish_4708).truth()) {
                    const auto _values48 = Row{ctx.get(over_4707, ctx.get(row_4718, Value{5.0})), ctx.get(row_4718, Value{1.0})};
                    Value out_4739 = _values48[0];
                    Value point_4740 = _values48[1];
                    {
                        const Value _table49 = out_4739;
                        const Value _key50 = Value{1.0};
                        const Value _table51 = out_4739;
                        const Value _key52 = Value{2.0};
                        const Value _table53 = out_4739;
                        const Value _key54 = Value{3.0};
                        const auto _values55 = Row{ctx.get(point_4740, Value{1.0}), ctx.get(point_4740, Value{2.0}), ctx.get(point_4740, Value{3.0})};
                        ctx.set(_table53, _key54, _values55[2]);
                        ctx.set(_table51, _key52, _values55[1]);
                        ctx.set(_table49, _key50, _values55[0]);
                    }
                    if (!(((ux_4728).truth() && (vx_4736).truth()))) {
                        publishStripSwing_7681_292(ctx, Row{p_4705, row_4718, poses_4706, out_4739}, sqrt_4307);
                    }
                }
                reusable_4714 = Value{false};
                if (((ux_4728).truth() && (vx_4736).truth())) {
                    {
                        const Value _table56 = q_4713;
                        const Value _key57 = Value{4.0};
                        const Value _table58 = q_4713;
                        const Value _key59 = Value{5.0};
                        const Value _table60 = q_4713;
                        const Value _key61 = Value{6.0};
                        const Value _table62 = q_4713;
                        const Value _key63 = Value{7.0};
                        const auto _values64 = swing_7267_259(ctx, Row{rx_4725, ry_4726, rz_4727, sx_4733, sy_4734, sz_4735}, sqrt_4307);
                        ctx.set(_table62, _key63, _values64[3]);
                        ctx.set(_table60, _key61, _values64[2]);
                        ctx.set(_table58, _key59, _values64[1]);
                        ctx.set(_table56, _key57, _values64[0]);
                    }
                    const auto _values65 = rotate_7252_256(ctx, Row{q_4713, ux_4728, uy_4729, uz_4730});
                    Value x_4741 = _values65[0];
                    Value y_4742 = _values65[1];
                    Value z_4743 = _values65[2];
                    Value twist_4744 = Value{((((sx_4733).number() * (((y_4742).number() * (vz_4738).number()) - ((z_4743).number() * (vy_4737).number()))) + ((sy_4734).number() * (((z_4743).number() * (vx_4736).number()) - ((x_4741).number() * (vz_4738).number())))) + ((sz_4735).number() * (((x_4741).number() * (vy_4737).number()) - ((y_4742).number() * (vx_4736).number()))))};
                    Value cosine_4745 = Value{((((x_4741).number() * (vx_4736).number()) + ((y_4742).number() * (vy_4737).number())) + ((z_4743).number() * (vz_4738).number()))};
                    Value half_4746 = Value{(.5 * std::atan2((twist_4744).number(), (cosine_4745).number()))};
                    reusable_4714 = ([&] { const Value _operand66 = Value{(ctx.get(q_4713, Value{7.0}) != Value{0.0})}; return _operand66.truth() ? ([&] { const Value _operand67 = Value{(twist_4744 != Value{0.0})}; return !_operand67.truth() ? Value{(Value{0.0} < cosine_4745)} : _operand67; }()) : _operand66; }());
                    Value sine_4747 = Value{std::sin((half_4746).number())};
                    multiply_7278_260(ctx, Row{q_4713, Value{((sx_4733).number() * (sine_4747).number())}, Value{((sy_4734).number() * (sine_4747).number())}, Value{((sz_4735).number() * (sine_4747).number())}, Value{std::cos((half_4746).number())}, q_4713});
                    Value out_4748 = ctx.get(over_4707, ctx.get(row_4718, Value{5.0}));
                    multiply_7278_260(ctx, Row{out_4748, ctx.get(q_4713, Value{4.0}), ctx.get(q_4713, Value{5.0}), ctx.get(q_4713, Value{6.0}), ctx.get(q_4713, Value{7.0}), src_4719});
                    if ((capture_4715).truth()) {
                        prior_4720 = ([&] { const Value _operand68 = prior_4720; return !_operand68.truth() ? ctx.table() : _operand68; }());
                        put(ctx, { row_4718, Value{"provisional"}, prior_4720 });
                        {
                            double _index69 = 1.0;
                            const double _limit70 = 4.0;
                            for (; _index69 <= _limit70; ++_index69) {
                                Value i_4749 = Value{_index69};
                                Value k_4750 = ctx.get(row_4718, i_4749);
                                Value j_4751 = Value{((i_4749).number() * 3.0)};
                                {
                                    const Value _table72 = prior_4720;
                                    const Value _key73 = Value{((j_4751).number() - 2.0)};
                                    const Value _table74 = prior_4720;
                                    const Value _key75 = Value{((j_4751).number() - 1.0)};
                                    const Value _table76 = prior_4720;
                                    const Value _key77 = j_4751;
                                    const auto _values78 = Row{ctx.get(k_4750, Value{1.0}), ctx.get(k_4750, Value{2.0}), ctx.get(k_4750, Value{3.0})};
                                    ctx.set(_table76, _key77, _values78[2]);
                                    ctx.set(_table74, _key75, _values78[1]);
                                    ctx.set(_table72, _key73, _values78[0]);
                                }
                            }
                        }
                        {
                            const Value _table79 = prior_4720;
                            const Value _key80 = Value{"i"};
                            const Value _table81 = prior_4720;
                            const Value _key82 = Value{"j"};
                            const Value _table83 = prior_4720;
                            const Value _key84 = Value{"k"};
                            const Value _table85 = prior_4720;
                            const Value _key86 = Value{"w"};
                            const auto _values87 = Row{ctx.get(out_4748, Value{4.0}), ctx.get(out_4748, Value{5.0}), ctx.get(out_4748, Value{6.0}), ctx.get(out_4748, Value{7.0})};
                            ctx.set(_table85, _key86, _values87[3]);
                            ctx.set(_table83, _key84, _values87[2]);
                            ctx.set(_table81, _key82, _values87[1]);
                            ctx.set(_table79, _key80, _values87[0]);
                        }
                        {
                            const Value _table88 = prior_4720;
                            const Value _key89 = Value{"x"};
                            const Value _table90 = prior_4720;
                            const Value _key91 = Value{"y"};
                            const Value _table92 = prior_4720;
                            const Value _key93 = Value{"z"};
                            const Value _table94 = prior_4720;
                            const Value _key95 = Value{"r"};
                            const auto _values96 = Row{ctx.get(q_4713, Value{4.0}), ctx.get(q_4713, Value{5.0}), ctx.get(q_4713, Value{6.0}), ctx.get(q_4713, Value{7.0})};
                            ctx.set(_table94, _key95, _values96[3]);
                            ctx.set(_table92, _key93, _values96[2]);
                            ctx.set(_table90, _key91, _values96[1]);
                            ctx.set(_table88, _key89, _values96[0]);
                        }
                        {
                            const Value _table97 = prior_4720;
                            const Value _key98 = Value{"valid"};
                            const Value _table99 = prior_4720;
                            const Value _key100 = Value{"reversible"};
                            const auto _values101 = Row{Value{true}, reusable_4714};
                            ctx.set(_table99, _key100, _values101[1]);
                            ctx.set(_table97, _key98, _values101[0]);
                        }
                    }
                }
            }
        }
    }
    if ((capture_4715).truth()) {
        put(ctx, { p_4705, Value{"provisional"}, Value{true} });
    }
    return Row{Value{true}};
}

// IAS reference, line 7803
Row linkComponents_7803_295(Context& ctx, const Row& args) {
    Value p_4753 = args[0];
    Value chains_4754 = ctx.get(ctx.get(p_4753, Value{"def"}), Value{"chains"});
    const auto _values1 = Row{ctx.table(), ctx.table(), ctx.table()};
    auto* parent_4755 = ctx.cell(_values1[0]);
    Value owner_4756 = _values1[1];
    Value particle_4757 = _values1[2];
    {
        const Value _table3 = chains_4754;
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value i_4763 = Value{_index4};
            Value ch_4764 = _entry2;
            put(ctx, { parent_4755->value, i_4763, i_4763 });
            {
                const Value _table6 = ctx.get(ch_4764, Value{"j"});
                for (int _index7 = 1;; ++_index7) {
                    const Value _entry5 = ctx.get(_table6, Value{_index7});
                    if (_entry5.isNil()) break;
                    Value n_4765 = Value{_index7};
                    Value j_4766 = _entry5;
                    if ((ctx.get(p_4753, Value{"chains"})).truth()) {
                        put(ctx, { particle_4757, ctx.get(ctx.get(ctx.get(p_4753, Value{"chains"}), i_4763), n_4765), i_4763 });
                    }
                    if (((Value{1.0} < n_4765) || (ctx.get(ch_4764, Value{"root_swing"})).truth())) {
                        {
                            const Value _table9 = ctx.get(j_4766, Value{1.0});
                            for (int _index10 = 1;; ++_index10) {
                                const Value _entry8 = ctx.get(_table9, Value{_index10});
                                if (_entry8.isNil()) break;
                                Value __4767 = Value{_index10};
                                Value node_4768 = _entry8;
                                join_7813_297(ctx, Row{i_4763, ctx.get(owner_4756, node_4768)}, parent_4755);
                                put(ctx, { owner_4756, node_4768, i_4763 });
                            }
                        }
                    }
                }
            }
        }
    }
    {
        const Value _table12 = chains_4754;
        for (int _index13 = 1;; ++_index13) {
            const Value _entry11 = ctx.get(_table12, Value{_index13});
            if (_entry11.isNil()) break;
            Value i_4769 = Value{_index13};
            Value ch_4770 = _entry11;
            join_7813_297(ctx, Row{i_4769, ctx.get(owner_4756, ctx.get(ch_4770, Value{"attach"}))}, parent_4755);
            if (!((ctx.get(ch_4770, Value{"root_swing"})).truth())) {
                join_7813_297(ctx, Row{i_4769, ctx.get(owner_4756, ctx.get(ctx.get(ctx.get(ctx.get(ch_4770, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0}))}, parent_4755);
            }
        }
    }
    Value links_4771 = ([&] { const Value _operand14 = ctx.get(ctx.get(p_4753, Value{"def"}), Value{"links"}); return !_operand14.truth() ? ctx.table() : _operand14; }());
    {
        const Value _table16 = links_4771;
        for (int _index17 = 1;; ++_index17) {
            const Value _entry15 = ctx.get(_table16, Value{_index17});
            if (_entry15.isNil()) break;
            Value __4772 = Value{_index17};
            Value link_4773 = _entry15;
            join_7813_297(ctx, Row{ctx.get(link_4773, Value{1.0}), ctx.get(link_4773, Value{2.0})}, parent_4755);
            {
                const Value _table19 = ctx.get(link_4773, Value{6.0});
                for (int _index20 = 1;; ++_index20) {
                    const Value _entry18 = ctx.get(_table19, Value{_index20});
                    if (_entry18.isNil()) break;
                    Value __4774 = Value{_index20};
                    Value cap_4775 = _entry18;
                    {
                        const Value _table22 = ctx.get(cap_4775, Value{3.0});
                        for (int _index23 = 1;; ++_index23) {
                            const Value _entry21 = ctx.get(_table22, Value{_index23});
                            if (_entry21.isNil()) break;
                            Value __4776 = Value{_index23};
                            Value id_4777 = _entry21;
                            join_7813_297(ctx, Row{ctx.get(link_4773, Value{1.0}), ctx.get(owner_4756, id_4777)}, parent_4755);
                        }
                    }
                }
            }
        }
    }
    Value dynamic_4778 = ([&] { const Value _operand24 = ctx.get(ctx.get(p_4753, Value{"def"}), Value{"dynamic"}); return !_operand24.truth() ? ctx.table() : _operand24; }());
    {
        const Value _table26 = dynamic_4778;
        for (int _index27 = 1;; ++_index27) {
            const Value _entry25 = ctx.get(_table26, Value{_index27});
            if (_entry25.isNil()) break;
            Value __4779 = Value{_index27};
            Value entry_4780 = _entry25;
            Value shape_4781 = ctx.get(ctx.get(ctx.get(p_4753, Value{"def"}), Value{"cols"}), ctx.get(entry_4780, Value{1.0}));
            Value a_4782 = ctx.get(owner_4756, ctx.get(shape_4781, Value{1.0}));
            join_7813_297(ctx, Row{a_4782, ctx.get(owner_4756, ctx.get(shape_4781, Value{2.0}))}, parent_4755);
            {
                const Value _table29 = ctx.get(entry_4780, Value{2.0});
                for (int _index30 = 1;; ++_index30) {
                    const Value _entry28 = ctx.get(_table29, Value{_index30});
                    if (_entry28.isNil()) break;
                    Value __4783 = Value{_index30};
                    Value id_4784 = _entry28;
                    join_7813_297(ctx, Row{a_4782, ctx.get(owner_4756, id_4784)}, parent_4755);
                }
            }
        }
    }
    const auto _values31 = Row{ctx.table(), ctx.table(), ctx.table()};
    Value groups_4785 = _values31[0];
    Value byRoot_4786 = _values31[1];
    Value byChain_4787 = _values31[2];
    {
        const Value _table33 = chains_4754;
        for (int _index34 = 1;; ++_index34) {
            const Value _entry32 = ctx.get(_table33, Value{_index34});
            if (_entry32.isNil()) break;
            Value i_4788 = Value{_index34};
            Value ch_4789 = _entry32;
            Value r_4790 = root_7806_296(ctx, Row{i_4788}, parent_4755)[0];
            Value group_4791 = ctx.get(byRoot_4786, r_4790);
            if (!((group_4791).truth())) {
                group_4791 = ([&] { auto _table35 = ctx.table(); put(ctx, { _table35, Value{"indices"}, ctx.table() }); put(ctx, { _table35, Value{"order"}, ctx.table() }); put(ctx, { _table35, Value{"chains"}, ctx.table() }); put(ctx, { _table35, Value{"links"}, ctx.table() }); put(ctx, { _table35, Value{"stripRows"}, ctx.table() }); return _table35; }());
                put(ctx, { byRoot_4786, r_4790, group_4791 });
                put(ctx, { groups_4785, Value{(static_cast<double>(ctx.length(groups_4785)) + 1.0)}, group_4791 });
            }
            put(ctx, { byChain_4787, i_4788, group_4791 });
            put(ctx, { ctx.get(group_4791, Value{"indices"}), Value{(static_cast<double>(ctx.length(ctx.get(group_4791, Value{"indices"}))) + 1.0)}, i_4788 });
            put(ctx, { ctx.get(group_4791, Value{"order"}), Value{(static_cast<double>(ctx.length(ctx.get(group_4791, Value{"order"}))) + 1.0)}, ch_4789 });
            if ((ctx.get(p_4753, Value{"chains"})).truth()) {
                put(ctx, { ctx.get(group_4791, Value{"chains"}), Value{(static_cast<double>(ctx.length(ctx.get(group_4791, Value{"chains"}))) + 1.0)}, ctx.get(ctx.get(p_4753, Value{"chains"}), i_4788) });
            }
            if (((ctx.get(ch_4789, Value{"attach"})).truth() || (!((ctx.get(ch_4789, Value{"root_swing"})).truth()) && (ctx.get(owner_4756, ctx.get(ctx.get(ctx.get(ctx.get(ch_4789, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0}))).truth()))) {
                put(ctx, { group_4791, Value{"nested"}, Value{true} });
            }
        }
    }
    {
        const Value _table37 = ([&] { const Value _operand39 = ctx.get(p_4753, Value{"links"}); return !_operand39.truth() ? ctx.table() : _operand39; }());
        for (int _index38 = 1;; ++_index38) {
            const Value _entry36 = ctx.get(_table37, Value{_index38});
            if (_entry36.isNil()) break;
            Value __4792 = Value{_index38};
            Value row_4793 = _entry36;
            Value group_4794 = ctx.get(byChain_4787, ctx.get(ctx.get(row_4793, Value{"source"}), Value{1.0}));
            put(ctx, { ctx.get(group_4794, Value{"links"}), Value{(static_cast<double>(ctx.length(ctx.get(group_4794, Value{"links"}))) + 1.0)}, row_4793 });
            if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(ctx.get(row_4793, Value{"source"}), Value{6.0})))})) {
                put(ctx, { group_4794, Value{"capsules"}, Value{true} });
            }
        }
    }
    {
        const Value _table41 = ([&] { const Value _operand43 = ctx.get(p_4753, Value{"stripRows"}); return !_operand43.truth() ? ctx.table() : _operand43; }());
        for (int _index42 = 1;; ++_index42) {
            const Value _entry40 = ctx.get(_table41, Value{_index42});
            if (_entry40.isNil()) break;
            Value __4795 = Value{_index42};
            Value row_4796 = _entry40;
            Value group_4797 = ctx.get(byChain_4787, ctx.get(particle_4757, ctx.get(row_4796, Value{1.0})));
            put(ctx, { ctx.get(group_4797, Value{"stripRows"}), Value{(static_cast<double>(ctx.length(ctx.get(group_4797, Value{"stripRows"}))) + 1.0)}, row_4796 });
        }
    }
    {
        const Value _table45 = ([&] { const Value _operand47 = ctx.get(p_4753, Value{"stripSamples"}); return !_operand47.truth() ? ctx.table() : _operand47; }());
        for (int _index46 = 1;; ++_index46) {
            const Value _entry44 = ctx.get(_table45, Value{_index46});
            if (_entry44.isNil()) break;
            Value __4798 = Value{_index46};
            Value k_4799 = _entry44;
            Value group_4800 = ctx.get(byChain_4787, ctx.get(particle_4757, ctx.get(k_4799, Value{"a"})));
            put(ctx, { group_4800, Value{"stripSamples"}, ([&] { const Value _operand48 = ctx.get(group_4800, Value{"stripSamples"}); return !_operand48.truth() ? ctx.table() : _operand48; }()) });
            put(ctx, { ctx.get(group_4800, Value{"stripSamples"}), Value{(static_cast<double>(ctx.length(ctx.get(group_4800, Value{"stripSamples"}))) + 1.0)}, k_4799 });
        }
    }
    {
        const Value _table50 = dynamic_4778;
        for (int _index51 = 1;; ++_index51) {
            const Value _entry49 = ctx.get(_table50, Value{_index51});
            if (_entry49.isNil()) break;
            Value index_4801 = Value{_index51};
            Value entry_4802 = _entry49;
            Value group_4803 = ctx.get(byChain_4787, ctx.get(owner_4756, ctx.get(ctx.get(ctx.get(ctx.get(p_4753, Value{"def"}), Value{"cols"}), ctx.get(entry_4802, Value{1.0})), Value{1.0})));
            put(ctx, { group_4803, Value{"bars"}, ([&] { const Value _operand52 = ctx.get(group_4803, Value{"bars"}); return !_operand52.truth() ? ctx.table() : _operand52; }()) });
            put(ctx, { ctx.get(group_4803, Value{"bars"}), Value{(static_cast<double>(ctx.length(ctx.get(group_4803, Value{"bars"}))) + 1.0)}, index_4801 });
        }
    }
    return Row{groups_4785, byChain_4787, owner_4756};
}

// IAS reference, line 7806
Row root_7806_296(Context& ctx, const Row& args, Cell* parent_4755) {
    Value i_4759 = args[0];
    while ((ctx.get(parent_4755->value, i_4759) != i_4759)) {
        put(ctx, { parent_4755->value, i_4759, ctx.get(parent_4755->value, ctx.get(parent_4755->value, i_4759)) });
        i_4759 = ctx.get(parent_4755->value, i_4759);
    }
    return Row{i_4759};
}

// IAS reference, line 7813
Row join_7813_297(Context& ctx, const Row& args, Cell* parent_4755) {
    Value i_4761 = args[0];
    Value j_4762 = args[1];
    if (((i_4761).truth() && (j_4762).truth())) {
        put(ctx, { parent_4755->value, root_7806_296(ctx, Row{j_4762}, parent_4755)[0], root_7806_296(ctx, Row{i_4761}, parent_4755)[0] });
    }
    return {};
}

// IAS reference, line 7888
Row poseViews_7888_298(Context& ctx, const Row& args, Cell* U_3, Cell* M_4306) {
    auto* def_4805 = ctx.cell(args[0]);
    auto* split_4806 = ctx.cell(args[1]);
    auto* ordinary_4807 = ctx.cell(args[2]);
    Value unit_4808 = args[3];
    const auto _values1 = linkComponents_7803_295(ctx, Row{([&] { auto _table2 = ctx.table(); put(ctx, { _table2, Value{"def"}, def_4805->value }); return _table2; }())});
    Value __4809 = _values1[0];
    Value byChain_4810 = _values1[1];
    Value owner_4811 = _values1[2];
    const auto _values3 = Row{ctx.table(), ctx.table(), ctx.table()};
    auto* nodes_4817 = ctx.cell(_values3[0]);
    Value rules_4818 = _values3[1];
    auto* reads_4819 = ctx.cell(_values3[2]);
    {
        const Value _table5 = ctx.get(def_4805->value, Value{"localBones"});
        for (int _index6 = 1;; ++_index6) {
            const Value _entry4 = ctx.get(_table5, Value{_index6});
            if (_entry4.isNil()) break;
            Value __4824 = Value{_index6};
            Value b_4825 = _entry4;
            put(ctx, { nodes_4817->value, ctx.get(b_4825, Value{1.0}), ctx.table() });
        }
    }
    for (const auto& _entry7 : ctx.pairs(owner_4811)) {
        Value id_4826 = _entry7.first;
        Value index_4827 = _entry7.second;
        if (((split_4806->value).truth() && !((ctx.get(nodes_4817->value, id_4826)).truth()))) {
            return Row{};
        }
        join_7897_300(ctx, Row{ctx.get(byChain_4810, index_4827), ctx.get(nodes_4817->value, id_4826)});
        put(ctx, { nodes_4817->value, id_4826, ctx.get(byChain_4810, index_4827) });
    }
    {
        const Value _table9 = ctx.get(def_4805->value, Value{"rules"});
        for (int _index10 = 1;; ++_index10) {
            const Value _entry8 = ctx.get(_table9, Value{_index10});
            if (_entry8.isNil()) break;
            Value i_4828 = Value{_index10};
            Value rule_4829 = _entry8;
            Value target_4830 = ([&] { const Value _operand11 = ctx.get(nodes_4817->value, ctx.get(rule_4829, Value{"target"})); return !_operand11.truth() ? ctx.table() : _operand11; }());
            put(ctx, { rules_4818, i_4828, target_4830 });
            {
                const Value _table13 = ctx.get(rule_4829, Value{"inputs"});
                for (int _index14 = 1;; ++_index14) {
                    const Value _entry12 = ctx.get(_table13, Value{_index14});
                    if (_entry12.isNil()) break;
                    Value __4831 = Value{_index14};
                    Value pair_4832 = _entry12;
                    read_7902_301(ctx, Row{target_4830, ctx.get(pair_4832, Value{1.0})}, nodes_4817, reads_4819);
                    read_7902_301(ctx, Row{target_4830, ctx.get(pair_4832, Value{2.0})}, nodes_4817, reads_4819);
                }
            }
        }
    }
    {
        const Value _table16 = ctx.get(def_4805->value, Value{"localBones"});
        for (int _index17 = 1;; ++_index17) {
            const Value _entry15 = ctx.get(_table16, Value{_index17});
            if (_entry15.isNil()) break;
            Value __4833 = Value{_index17};
            Value b_4834 = _entry15;
            read_7902_301(ctx, Row{ctx.get(nodes_4817->value, ctx.get(b_4834, Value{1.0})), ctx.get(b_4834, Value{2.0})}, nodes_4817, reads_4819);
            join_7897_300(ctx, Row{ctx.get(nodes_4817->value, ctx.get(b_4834, Value{1.0})), ctx.get(rules_4818, ctx.get(b_4834, Value{5.0}))});
        }
    }
    {
        const Value _table19 = ctx.get(def_4805->value, Value{"chains"});
        for (int _index20 = 1;; ++_index20) {
            const Value _entry18 = ctx.get(_table19, Value{_index20});
            if (_entry18.isNil()) break;
            Value i_4839 = Value{_index20};
            Value ch_4840 = _entry18;
            Value group_4841 = ctx.get(byChain_4810, i_4839);
            {
                const Value _table22 = ctx.get(ch_4840, Value{"j"});
                for (int _index23 = 1;; ++_index23) {
                    const Value _entry21 = ctx.get(_table22, Value{_index23});
                    if (_entry21.isNil()) break;
                    Value __4842 = Value{_index23};
                    Value j_4843 = _entry21;
                    read_7902_301(ctx, Row{group_4841, ctx.get(ctx.get(j_4843, Value{1.0}), Value{1.0})}, nodes_4817, reads_4819);
                    {
                        const Value _table25 = ctx.get(j_4843, Value{7.0});
                        for (int _index26 = 1;; ++_index26) {
                            const Value _entry24 = ctx.get(_table25, Value{_index26});
                            if (_entry24.isNil()) break;
                            Value __4844 = Value{_index26};
                            Value index_4845 = _entry24;
                            mount_7929_302(ctx, Row{group_4841, index_4845}, def_4805, nodes_4817, reads_4819);
                        }
                    }
                }
            }
        }
    }
    {
        const Value _table28 = ([&] { const Value _operand30 = ctx.get(def_4805->value, Value{"dynamic"}); return !_operand30.truth() ? ctx.table() : _operand30; }());
        for (int _index29 = 1;; ++_index29) {
            const Value _entry27 = ctx.get(_table28, Value{_index29});
            if (_entry27.isNil()) break;
            Value __4846 = Value{_index29};
            Value entry_4847 = _entry27;
            Value group_4848 = ctx.get(nodes_4817->value, ctx.get(ctx.get(ctx.get(def_4805->value, Value{"cols"}), ctx.get(entry_4847, Value{1.0})), Value{1.0}));
            if ((ctx.get(entry_4847, Value{4.0})).truth()) {
                read_7902_301(ctx, Row{group_4848, ctx.get(ctx.get(entry_4847, Value{4.0}), Value{1.0})}, nodes_4817, reads_4819);
            }
            {
                const Value _table32 = ([&] { const Value _operand34 = ctx.get(entry_4847, Value{3.0}); return !_operand34.truth() ? ctx.table() : _operand34; }());
                for (int _index33 = 1;; ++_index33) {
                    const Value _entry31 = ctx.get(_table32, Value{_index33});
                    if (_entry31.isNil()) break;
                    Value __4849 = Value{_index33};
                    Value index_4850 = _entry31;
                    mount_7929_302(ctx, Row{group_4848, index_4850}, def_4805, nodes_4817, reads_4819);
                }
            }
        }
    }
    if ((((unit_4808).truth() && (Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(def_4805->value, Value{"rules"})))})) && (ctx.get(U_3->value, Value{"scene_graph_parent"})).truth())) {
        const auto _values35 = Row{ctx.table(), ctx.table()};
        Value parents_4851 = _values35[0];
        Value visited_4852 = _values35[1];
        for (const auto& _entry36 : ctx.pairs(reads_4819->value)) {
            Value group_4853 = _entry36.first;
            Value list_4854 = _entry36.second;
            for (const auto& _entry37 : ctx.pairs(list_4854)) {
                Value id_4855 = _entry37.first;
                Value n_4856 = id_4855;
                while ((((Value{0.0} < n_4856) && !((ctx.get(nodes_4817->value, n_4856)).truth())) && (ctx.get(visited_4852, n_4856) != group_4853))) {
                    put(ctx, { visited_4852, n_4856, group_4853 });
                    if ((ctx.get(parents_4851, n_4856) == Value{})) {
                        const auto _values38 = call(ctx, { ctx.global("pcall"), Row{ctx.get(U_3->value, Value{"scene_graph_parent"}), unit_4808, n_4856} });
                        Value ok_4857 = _values38[0];
                        Value parent_4858 = _values38[1];
                        if (((((!((ok_4857).truth()) || (call(ctx, { ctx.global("type"), Row{parent_4858} })[0] != Value{"number"})) || (parent_4858 < Value{1.0})) || (ctx.get(def_4805->value, Value{"count"}) < parent_4858)) || (parent_4858 != Value{std::floor((parent_4858).number())}))) {
                            parent_4858 = Value{0.0};
                        }
                        put(ctx, { parents_4851, n_4856, parent_4858 });
                    }
                    n_4856 = ctx.get(parents_4851, n_4856);
                }
                if ((ctx.get(nodes_4817->value, n_4856)).truth()) {
                    join_7897_300(ctx, Row{group_4853, ctx.get(nodes_4817->value, n_4856)});
                }
            }
        }
    }
    const auto _values39 = Row{ctx.table(), ctx.table(), ctx.table()};
    auto* free_4859 = ctx.cell(_values39[0]);
    auto* swept_4860 = ctx.cell(_values39[1]);
    auto* views_4861 = ctx.cell(_values39[2]);
    {
        const Value _table41 = ([&] { const Value _operand43 = ctx.get(def_4805->value, Value{"links"}); return !_operand43.truth() ? ctx.table() : _operand43; }());
        for (int _index42 = 1;; ++_index42) {
            const Value _entry40 = ctx.get(_table41, Value{_index42});
            if (_entry40.isNil()) break;
            Value __4862 = Value{_index42};
            Value link_4863 = _entry40;
            put(ctx, { root_7890_299(ctx, Row{ctx.get(byChain_4810, ctx.get(link_4863, Value{1.0}))})[0], Value{"linked"}, Value{true} });
        }
    }
    {
        const Value _table45 = ([&] { const Value _operand47 = ctx.get(def_4805->value, Value{"dynamic"}); return !_operand47.truth() ? ctx.table() : _operand47; }());
        for (int _index46 = 1;; ++_index46) {
            const Value _entry44 = ctx.get(_table45, Value{_index46});
            if (_entry44.isNil()) break;
            Value __4864 = Value{_index46};
            Value entry_4865 = _entry44;
            put(ctx, { root_7890_299(ctx, Row{ctx.get(nodes_4817->value, ctx.get(ctx.get(ctx.get(def_4805->value, Value{"cols"}), ctx.get(entry_4865, Value{1.0})), Value{1.0}))})[0], Value{"dynamic"}, Value{true} });
        }
    }
    if ((split_4806->value).truth()) {
        {
            const Value _table49 = ctx.get(def_4805->value, Value{"chains"});
            for (int _index50 = 1;; ++_index50) {
                const Value _entry48 = ctx.get(_table49, Value{_index50});
                if (_entry48.isNil()) break;
                Value i_4866 = Value{_index50};
                Value ch_4867 = _entry48;
                if ((Value{0.0} < ([&] { const Value _operand51 = ctx.get(ch_4867, Value{"segment_count"}); return !_operand51.truth() ? Value{0.0} : _operand51; }()))) {
                    put(ctx, { root_7890_299(ctx, Row{ctx.get(byChain_4810, i_4866)})[0], Value{"swept"}, Value{true} });
                }
            }
        }
        {
            const Value _table53 = ([&] { const Value _operand55 = ctx.get(def_4805->value, Value{"tailRecovery"}); return !_operand55.truth() ? ctx.table() : _operand55; }());
            for (int _index54 = 1;; ++_index54) {
                const Value _entry52 = ctx.get(_table53, Value{_index54});
                if (_entry52.isNil()) break;
                Value __4868 = Value{_index54};
                Value i_4869 = _entry52;
                Value group_4870 = root_7890_299(ctx, Row{ctx.get(byChain_4810, i_4869)})[0];
                if ((((group_4870).truth() && (ctx.get(group_4870, Value{"dynamic"})).truth()) && !((ctx.get(group_4870, Value{"linked"})).truth()))) {
                    put(ctx, { group_4870, Value{"swept"}, Value{true} });
                }
            }
        }
        {
            const Value _table57 = ([&] { const Value _operand59 = ctx.get(def_4805->value, Value{"dynamic"}); return !_operand59.truth() ? ctx.table() : _operand59; }());
            for (int _index58 = 1;; ++_index58) {
                const Value _entry56 = ctx.get(_table57, Value{_index58});
                if (_entry56.isNil()) break;
                Value __4871 = Value{_index58};
                Value entry_4872 = _entry56;
                Value shape_4873 = ctx.get(ctx.get(def_4805->value, Value{"cols"}), ctx.get(entry_4872, Value{1.0}));
                if ((call(ctx, { ctx.get(M_4306->value, Value{"sweptBar"}), Row{entry_4872, shape_4873} })[0]).truth()) {
                    put(ctx, { root_7890_299(ctx, Row{ctx.get(nodes_4817->value, ctx.get(shape_4873, Value{1.0}))})[0], Value{"swept"}, Value{true} });
                }
            }
        }
        Value count_4874 = Value{0.0};
        {
            const Value _table61 = byChain_4810;
            for (int _index62 = 1;; ++_index62) {
                const Value _entry60 = ctx.get(_table61, Value{_index62});
                if (_entry60.isNil()) break;
                Value __4875 = Value{_index62};
                Value group_4876 = _entry60;
                if ((ctx.get(root_7890_299(ctx, Row{group_4876})[0], Value{"swept"})).truth()) {
                    count_4874 = Value{((count_4874).number() + 1.0)};
                }
            }
        }
        if (((count_4874 == Value{0.0}) || (count_4874 == Value{static_cast<double>(ctx.length(byChain_4810))}))) {
            return Row{};
        }
    }
    else {
        Value parents_4877 = ctx.table();
        if ((ordinary_4807->value).truth()) {
            {
                const Value _table64 = ctx.get(def_4805->value, Value{"localBones"});
                for (int _index65 = 1;; ++_index65) {
                    const Value _entry63 = ctx.get(_table64, Value{_index65});
                    if (_entry63.isNil()) break;
                    Value __4878 = Value{_index65};
                    Value b_4879 = _entry63;
                    if ((!((ctx.get(b_4879, Value{5.0})).truth()) && !((ctx.get(b_4879, Value{7.0})).truth()))) {
                        put(ctx, { parents_4877, ctx.get(b_4879, Value{1.0}), ([&] { const Value _operand66 = ctx.get(parents_4877, ctx.get(b_4879, Value{2.0})); return !_operand66.truth() ? ctx.get(b_4879, Value{2.0}) : _operand66; }()) });
                    }
                }
            }
        }
        {
            const Value _table68 = ctx.get(def_4805->value, Value{"chains"});
            for (int _index69 = 1;; ++_index69) {
                const Value _entry67 = ctx.get(_table68, Value{_index69});
                if (_entry67.isNil()) break;
                Value i_4880 = Value{_index69};
                Value ch_4881 = _entry67;
                Value group_4882 = root_7890_299(ctx, Row{ctx.get(byChain_4810, i_4880)})[0];
                Value id_4883 = ctx.get(ctx.get(ctx.get(ctx.get(ch_4881, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0});
                if (!((ordinary_4807->value).truth())) {
                    {
                        const Value _table71 = ctx.get(ch_4881, Value{"j"});
                        for (int _index72 = 1;; ++_index72) {
                            const Value _entry70 = ctx.get(_table71, Value{_index72});
                            if (_entry70.isNil()) break;
                            Value __4884 = Value{_index72};
                            Value joint_4885 = _entry70;
                            if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(joint_4885, Value{7.0})))})) {
                                put(ctx, { group_4882, Value{"masked"}, Value{true} });
                                break;
                            }
                        }
                    }
                }
                if (((ordinary_4807->value).truth() && (ctx.get(ch_4881, Value{"root_swing"})).truth())) {
                    id_4883 = ([&] { const Value _operand73 = ctx.get(parents_4877, id_4883); return !_operand73.truth() ? id_4883 : _operand73; }());
                }
                if (((ctx.get(group_4882, Value{"anchor"})).truth() && (ctx.get(group_4882, Value{"anchor"}) != id_4883))) {
                    put(ctx, { group_4882, Value{"multiRoot"}, Value{true} });
                }
                put(ctx, { group_4882, Value{"anchor"}, id_4883 });
            }
        }
    }
    const auto _values74 = Row{ctx.table(), ctx.table()};
    Value index_4899 = _values74[0];
    Value ruleIndex_4900 = _values74[1];
    {
        const Value _table76 = ctx.get(def_4805->value, Value{"chains"});
        for (int _index77 = 1;; ++_index77) {
            const Value _entry75 = ctx.get(_table76, Value{_index77});
            if (_entry75.isNil()) break;
            Value i_4901 = Value{_index77};
            Value ch_4902 = _entry75;
            Value part_4903 = view_8013_303(ctx, Row{ctx.get(byChain_4810, i_4901)}, split_4806, swept_4860, free_4859, ordinary_4807, def_4805, views_4861)[0];
            put(ctx, { index_4899, i_4901, append_8040_305(ctx, Row{part_4903, Value{"chains"}, ch_4902})[0] });
            if ((Value{0.0} < ([&] { const Value _operand78 = ctx.get(ch_4902, Value{"segment_count"}); return !_operand78.truth() ? Value{0.0} : _operand78; }()))) {
                put(ctx, { part_4903, Value{"contactSolver"}, Value{true} });
            }
            if ((ctx.get(ctx.get(byChain_4810, i_4901), Value{"nested"})).truth()) {
                put(ctx, { part_4903, Value{"nested"}, Value{true} });
            }
        }
    }
    {
        const Value _table80 = ([&] { const Value _operand82 = ctx.get(def_4805->value, Value{"poseChainOrder"}); return !_operand82.truth() ? ctx.table() : _operand82; }());
        for (int _index81 = 1;; ++_index81) {
            const Value _entry79 = ctx.get(_table80, Value{_index81});
            if (_entry79.isNil()) break;
            Value __4904 = Value{_index81};
            Value i_4905 = _entry79;
            append_8040_305(ctx, Row{view_8013_303(ctx, Row{ctx.get(byChain_4810, i_4905)}, split_4806, swept_4860, free_4859, ordinary_4807, def_4805, views_4861)[0], Value{"poseChainOrder"}, ctx.get(index_4899, i_4905)});
        }
    }
    {
        const Value _table84 = ([&] { const Value _operand86 = ctx.get(def_4805->value, Value{"tailRecovery"}); return !_operand86.truth() ? ctx.table() : _operand86; }());
        for (int _index85 = 1;; ++_index85) {
            const Value _entry83 = ctx.get(_table84, Value{_index85});
            if (_entry83.isNil()) break;
            Value __4906 = Value{_index85};
            Value i_4907 = _entry83;
            Value group_4908 = root_7890_299(ctx, Row{ctx.get(byChain_4810, i_4907)})[0];
            if ((((group_4908).truth() && (ctx.get(group_4908, Value{"dynamic"})).truth()) && !((ctx.get(group_4908, Value{"linked"})).truth()))) {
                append_8040_305(ctx, Row{view_8013_303(ctx, Row{group_4908}, split_4806, swept_4860, free_4859, ordinary_4807, def_4805, views_4861)[0], Value{"tailRecovery"}, ctx.get(index_4899, i_4907)});
            }
        }
    }
    {
        const Value _table88 = ([&] { const Value _operand90 = ctx.get(def_4805->value, Value{"links"}); return !_operand90.truth() ? ctx.table() : _operand90; }());
        for (int _index89 = 1;; ++_index89) {
            const Value _entry87 = ctx.get(_table88, Value{_index89});
            if (_entry87.isNil()) break;
            Value __4909 = Value{_index89};
            Value link_4910 = _entry87;
            Value row_4911 = copy_8035_304(ctx, Row{link_4910})[0];
            {
                const Value _table91 = row_4911;
                const Value _key92 = Value{1.0};
                const Value _table93 = row_4911;
                const Value _key94 = Value{2.0};
                const auto _values95 = Row{ctx.get(index_4899, ctx.get(link_4910, Value{1.0})), ctx.get(index_4899, ctx.get(link_4910, Value{2.0}))};
                ctx.set(_table93, _key94, _values95[1]);
                ctx.set(_table91, _key92, _values95[0]);
            }
            append_8040_305(ctx, Row{view_8013_303(ctx, Row{ctx.get(byChain_4810, ctx.get(link_4910, Value{1.0}))}, split_4806, swept_4860, free_4859, ordinary_4807, def_4805, views_4861)[0], Value{"links"}, row_4911});
        }
    }
    {
        const Value _table97 = ([&] { const Value _operand99 = ctx.get(def_4805->value, Value{"dynamic"}); return !_operand99.truth() ? ctx.table() : _operand99; }());
        for (int _index98 = 1;; ++_index98) {
            const Value _entry96 = ctx.get(_table97, Value{_index98});
            if (_entry96.isNil()) break;
            Value __4912 = Value{_index98};
            Value entry_4913 = _entry96;
            append_8040_305(ctx, Row{view_8013_303(ctx, Row{ctx.get(nodes_4817->value, ctx.get(ctx.get(ctx.get(def_4805->value, Value{"cols"}), ctx.get(entry_4913, Value{1.0})), Value{1.0}))}, split_4806, swept_4860, free_4859, ordinary_4807, def_4805, views_4861)[0], Value{"dynamic"}, entry_4913});
        }
    }
    {
        const Value _table101 = ctx.get(def_4805->value, Value{"rules"});
        for (int _index102 = 1;; ++_index102) {
            const Value _entry100 = ctx.get(_table101, Value{_index102});
            if (_entry100.isNil()) break;
            Value i_4914 = Value{_index102};
            Value rule_4915 = _entry100;
            put(ctx, { ruleIndex_4900, i_4914, append_8040_305(ctx, Row{view_8013_303(ctx, Row{ctx.get(rules_4818, i_4914)}, split_4806, swept_4860, free_4859, ordinary_4807, def_4805, views_4861)[0], Value{"rules"}, rule_4915})[0] });
        }
    }
    {
        const Value _table104 = ctx.get(def_4805->value, Value{"localBones"});
        for (int _index105 = 1;; ++_index105) {
            const Value _entry103 = ctx.get(_table104, Value{_index105});
            if (_entry103.isNil()) break;
            Value __4916 = Value{_index105};
            Value bone_4917 = _entry103;
            Value row_4918 = bone_4917;
            if ((ctx.get(bone_4917, Value{5.0})).truth()) {
                row_4918 = copy_8035_304(ctx, Row{bone_4917})[0];
                put(ctx, { row_4918, Value{5.0}, ctx.get(ruleIndex_4900, ctx.get(bone_4917, Value{5.0})) });
            }
            append_8040_305(ctx, Row{view_8013_303(ctx, Row{ctx.get(nodes_4817->value, ctx.get(bone_4917, Value{1.0}))}, split_4806, swept_4860, free_4859, ordinary_4807, def_4805, views_4861)[0], Value{"localBones"}, row_4918});
        }
    }
    if ((Value{static_cast<double>(ctx.length(views_4861->value))} < Value{2.0})) {
        return Row{};
    }
    for (const auto& _entry106 : ctx.pairs(reads_4819->value)) {
        Value group_4919 = _entry106.first;
        Value list_4920 = _entry106.second;
        Value required_4921 = ctx.get(view_8013_303(ctx, Row{group_4919}, split_4806, swept_4860, free_4859, ordinary_4807, def_4805, views_4861)[0], Value{"sources"});
        for (const auto& _entry107 : ctx.pairs(list_4920)) {
            Value id_4922 = _entry107.first;
            put(ctx, { required_4921, id_4922, Value{true} });
        }
    }
    {
        const Value _table109 = views_4861->value;
        for (int _index110 = 1;; ++_index110) {
            const Value _entry108 = ctx.get(_table109, Value{_index110});
            if (_entry108.isNil()) break;
            Value __4923 = Value{_index110};
            Value part_4924 = _entry108;
            Value required_4925 = ctx.get(part_4924, Value{"sources"});
            put(ctx, { part_4924, Value{"sources"}, ctx.table() });
            {
                const Value _table112 = ctx.get(def_4805->value, Value{"sources"});
                for (int _index113 = 1;; ++_index113) {
                    const Value _entry111 = ctx.get(_table112, Value{_index113});
                    if (_entry111.isNil()) break;
                    Value __4926 = Value{_index113};
                    Value id_4927 = _entry111;
                    if (((ctx.get(required_4925, id_4927)).truth() || ((ctx.get(nodes_4817->value, id_4927)).truth() && (view_8013_303(ctx, Row{ctx.get(nodes_4817->value, id_4927)}, split_4806, swept_4860, free_4859, ordinary_4807, def_4805, views_4861)[0] == part_4924)))) {
                        put(ctx, { ctx.get(part_4924, Value{"sources"}), Value{(static_cast<double>(ctx.length(ctx.get(part_4924, Value{"sources"}))) + 1.0)}, id_4927 });
                    }
                }
            }
        }
    }
    if ((split_4806->value).truth()) {
        return Row{ctx.get(free_4859->value, Value{"view"}), ctx.get(swept_4860->value, Value{"view"})};
    }
    return Row{views_4861->value};
}

// IAS reference, line 7890
Row root_7890_299(Context& ctx, const Row& args) {
    Value a_4813 = args[0];
    while (((a_4813).truth() && (ctx.get(a_4813, Value{"parent"})).truth())) {
        put(ctx, { a_4813, Value{"parent"}, ([&] { const Value _operand1 = ctx.get(ctx.get(a_4813, Value{"parent"}), Value{"parent"}); return !_operand1.truth() ? ctx.get(a_4813, Value{"parent"}) : _operand1; }()) });
        a_4813 = ctx.get(a_4813, Value{"parent"});
    }
    return Row{a_4813};
}

// IAS reference, line 7897
Row join_7897_300(Context& ctx, const Row& args) {
    Value a_4815 = args[0];
    Value b_4816 = args[1];
    {
        const auto _values1 = join({ Row{root_7890_299(ctx, Row{a_4815})[0]}, root_7890_299(ctx, Row{b_4816}) });
        b_4816 = _values1[1];
        a_4815 = _values1[0];
    }
    if ((((a_4815).truth() && (b_4816).truth()) && (a_4815 != b_4816))) {
        put(ctx, { b_4816, Value{"parent"}, a_4815 });
    }
    return {};
}

// IAS reference, line 7902
Row read_7902_301(Context& ctx, const Row& args, Cell* nodes_4817, Cell* reads_4819) {
    Value group_4821 = args[0];
    Value id_4822 = args[1];
    if ((ctx.get(nodes_4817->value, id_4822)).truth()) {
        join_7897_300(ctx, Row{group_4821, ctx.get(nodes_4817->value, id_4822)});
    }
    else {
        Value list_4823 = ([&] { const Value _operand1 = ctx.get(reads_4819->value, group_4821); return !_operand1.truth() ? ctx.table() : _operand1; }());
        put(ctx, { list_4823, id_4822, Value{true} });
        put(ctx, { reads_4819->value, group_4821, list_4823 });
    }
    return {};
}

// IAS reference, line 7929
Row mount_7929_302(Context& ctx, const Row& args, Cell* def_4805, Cell* nodes_4817, Cell* reads_4819) {
    Value group_4836 = args[0];
    Value index_4837 = args[1];
    Value c_4838 = ctx.get(ctx.get(def_4805->value, Value{"cols"}), index_4837);
    read_7902_301(ctx, Row{group_4836, ctx.get(c_4838, Value{1.0})}, nodes_4817, reads_4819);
    read_7902_301(ctx, Row{group_4836, ctx.get(c_4838, Value{2.0})}, nodes_4817, reads_4819);
    return {};
}

// IAS reference, line 8013
Row view_8013_303(Context& ctx, const Row& args, Cell* split_4806, Cell* swept_4860, Cell* free_4859, Cell* ordinary_4807, Cell* def_4805, Cell* views_4861) {
    Value group_4887 = args[0];
    Value key_4888 = root_7890_299(ctx, Row{group_4887})[0];
    if ((split_4806->value).truth()) {
        key_4888 = ([&] { const Value _operand1 = ([&] { const Value _operand2 = ctx.get(key_4888, Value{"swept"}); return _operand2.truth() ? swept_4860->value : _operand2; }()); return !_operand1.truth() ? free_4859->value : _operand1; }());
    }
    else if ((!((ctx.get(key_4888, Value{"multiRoot"})).truth()) && ((ordinary_4807->value).truth() || !((((ctx.get(key_4888, Value{"linked"})).truth() || (ctx.get(key_4888, Value{"dynamic"})).truth()) || (ctx.get(key_4888, Value{"masked"})).truth()))))) {
        if ((ctx.get(key_4888, Value{"anchor"})).truth()) {
            put(ctx, { free_4859->value, ctx.get(key_4888, Value{"anchor"}), ([&] { const Value _operand3 = ctx.get(free_4859->value, ctx.get(key_4888, Value{"anchor"})); return !_operand3.truth() ? ctx.table() : _operand3; }()) });
            key_4888 = ctx.get(free_4859->value, ctx.get(key_4888, Value{"anchor"}));
        }
        else {
            key_4888 = free_4859->value;
        }
    }
    if (!((ctx.get(key_4888, Value{"view"})).truth())) {
        put(ctx, { key_4888, Value{"view"}, ([&] { auto _table4 = ctx.table(); put(ctx, { _table4, Value{"count"}, ctx.get(def_4805->value, Value{"count"}) }); put(ctx, { _table4, Value{"chains"}, ctx.table() }); put(ctx, { _table4, Value{"localBones"}, ctx.table() }); put(ctx, { _table4, Value{"rules"}, ctx.table() }); put(ctx, { _table4, Value{"sources"}, ctx.table() }); put(ctx, { _table4, Value{"cols"}, ctx.get(def_4805->value, Value{"cols"}) }); put(ctx, { _table4, Value{"guards"}, ctx.get(def_4805->value, Value{"guards"}) }); put(ctx, { _table4, Value{"fixed_dt"}, ctx.get(def_4805->value, Value{"fixed_dt"}) }); put(ctx, { _table4, Value{"poseVersion"}, ctx.get(def_4805->value, Value{"poseVersion"}) }); put(ctx, { _table4, Value{"contactSubset"}, Value{!((split_4806->value).truth())} }); put(ctx, { _table4, Value{"sharedCols"}, ctx.get(def_4805->value, Value{"sharedCols"}) }); return _table4; }()) });
        put(ctx, { views_4861->value, Value{(static_cast<double>(ctx.length(views_4861->value)) + 1.0)}, ctx.get(key_4888, Value{"view"}) });
    }
    return Row{ctx.get(key_4888, Value{"view"})};
}

// IAS reference, line 8035
Row copy_8035_304(Context& ctx, const Row& args) {
    Value row_4890 = args[0];
    Value out_4891 = ctx.table();
    for (const auto& _entry1 : ctx.pairs(row_4890)) {
        Value k_4892 = _entry1.first;
        Value v_4893 = _entry1.second;
        put(ctx, { out_4891, k_4892, v_4893 });
    }
    return Row{out_4891};
}

// IAS reference, line 8040
Row append_8040_305(Context& ctx, const Row& args) {
    Value part_4895 = args[0];
    Value name_4896 = args[1];
    Value value_4897 = args[2];
    Value list_4898 = ([&] { const Value _operand1 = ctx.get(part_4895, name_4896); return !_operand1.truth() ? ctx.table() : _operand1; }());
    put(ctx, { list_4898, Value{(static_cast<double>(ctx.length(list_4898)) + 1.0)}, value_4897 });
    put(ctx, { part_4895, name_4896, list_4898 });
    return Row{Value{static_cast<double>(ctx.length(list_4898))}};
}

// IAS reference, line 8097
Row capsuleContacts_8097_306(Context& ctx, const Row& args, Cell* sqrt_4307, Cell* max_4308, Cell* min_4309) {
    Value p_4929 = args[0];
    Value a_4930 = args[1];
    Value b_4931 = args[2];
    Value radius_4932 = args[3];
    Value ownerA_4933 = args[4];
    Value ownerB_4934 = args[5];
    Value hits_4935 = args[6];
    Value residual_4936 = Value{0.0};
    {
        const Value _table2 = hits_4935;
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __4937 = Value{_index3};
            Value node_4938 = _entry1;
            Value particle_4939 = ctx.get(ctx.get(p_4929, Value{"nodes"}), node_4938);
            const auto _values4 = Row{Value{((ctx.get(b_4931, Value{1.0})).number() - (ctx.get(a_4930, Value{1.0})).number())}, Value{((ctx.get(b_4931, Value{2.0})).number() - (ctx.get(a_4930, Value{2.0})).number())}, Value{((ctx.get(b_4931, Value{3.0})).number() - (ctx.get(a_4930, Value{3.0})).number())}};
            Value sx_4940 = _values4[0];
            Value sy_4941 = _values4[1];
            Value sz_4942 = _values4[2];
            Value k_4943 = ctx.get(particle_4939, Value{"state"});
            const auto _values5 = Row{Value{((ctx.get(k_4943, Value{1.0})).number() - (ctx.get(a_4930, Value{1.0})).number())}, Value{((ctx.get(k_4943, Value{2.0})).number() - (ctx.get(a_4930, Value{2.0})).number())}, Value{((ctx.get(k_4943, Value{3.0})).number() - (ctx.get(a_4930, Value{3.0})).number())}};
            Value dx_4944 = _values5[0];
            Value dy_4945 = _values5[1];
            Value dz_4946 = _values5[2];
            Value n2_4947 = Value{((((sx_4940).number() * (sx_4940).number()) + ((sy_4941).number() * (sy_4941).number())) + ((sz_4942).number() * (sz_4942).number()))};
            Value t_4948 = ([&] { const Value _operand6 = ([&] { const Value _operand7 = Value{(Value{1e-14} < n2_4947)}; return _operand7.truth() ? clamp_7398_277(ctx, Row{Value{(((((dx_4944).number() * (sx_4940).number()) + ((dy_4945).number() * (sy_4941).number())) + ((dz_4946).number() * (sz_4942).number())) / (n2_4947).number())}, Value{0.0}, Value{1.0}}, max_4308, min_4309)[0] : _operand7; }()); return !_operand6.truth() ? Value{0.0} : _operand6; }());
            {
                const auto _values8 = Row{Value{((dx_4944).number() - ((sx_4940).number() * (t_4948).number()))}, Value{((dy_4945).number() - ((sy_4941).number() * (t_4948).number()))}, Value{((dz_4946).number() - ((sz_4942).number() * (t_4948).number()))}};
                dz_4946 = _values8[2];
                dy_4945 = _values8[1];
                dx_4944 = _values8[0];
            }
            Value distance_4949 = Value{std::sqrt(((((dx_4944).number() * (dx_4944).number()) + ((dy_4945).number() * (dy_4945).number())) + ((dz_4946).number() * (dz_4946).number())))};
            Value penetration_4950 = Value{(((radius_4932).number() + (ctx.get(particle_4939, Value{"radius"})).number()) - (distance_4949).number())};
            if ((Value{0.0} < penetration_4950)) {
                const auto _values9 = Row{Value{(1.0 - (t_4948).number())}, t_4948};
                Value wa_4951 = _values9[0];
                Value wb_4952 = _values9[1];
                if ((ownerA_4933 == ownerB_4934)) {
                    {
                        const auto _values10 = Row{Value{1.0}, Value{0.0}};
                        wb_4952 = _values10[1];
                        wa_4951 = _values10[0];
                    }
                }
                Value gradient_4953 = ([&] { const Value _operand11 = ([&] { const Value _operand12 = Value{(Value{1e-7} < distance_4949)}; return _operand12.truth() ? scale_7384_270(ctx, Row{ctx.table(Row{dx_4944, dy_4945, dz_4946}), Value{(1.0 / (distance_4949).number())}})[0] : _operand12; }()); return !_operand11.truth() ? orthogonal_7394_275(ctx, unit_7390_274(ctx, Row{ctx.table(Row{sx_4940, sy_4941, sz_4942}), ctx.table(Row{Value{0.0}, Value{1.0}, Value{0.0}})}, sqrt_4307), sqrt_4307)[0] : _operand11; }());
                Value push_4954 = scale_7384_270(ctx, Row{gradient_4953, Value{((penetration_4950).number() / ((1.0 + ((wa_4951).number() * (wa_4951).number())) + ((wb_4952).number() * (wb_4952).number())))}})[0];
                shift_7423_279(ctx, Row{ctx.get(particle_4939, Value{"state"}), push_4954, Value{1.0}});
                shift_7423_279(ctx, Row{ownerA_4933, push_4954, Value{(-(wa_4951).number())}});
                shift_7423_279(ctx, Row{ownerB_4934, push_4954, Value{(-(wb_4952).number())}});
                residual_4936 = Value{std::max((residual_4936).number(), (penetration_4950).number())};
            }
        }
    }
    return Row{residual_4936};
}

// IAS reference, line 8123
Row projectBar_8123_307(Context& ctx, const Row& args, Cell* sqrt_4307, Cell* min_4309, Cell* max_4308) {
    Value bar_4956 = args[0];
    Value frame_4957 = args[1];
    Value second_4958 = args[2];
    Value twisted_4959 = args[3];
    Value c_4960 = ctx.get(bar_4956, Value{"shape"});
    const auto _values1 = point_7257_257(ctx, Row{frame_4957, ctx.get(c_4960, Value{3.0}), ctx.get(c_4960, Value{4.0}), ctx.get(c_4960, Value{5.0})});
    Value ax_4961 = _values1[0];
    Value ay_4962 = _values1[1];
    Value az_4963 = _values1[2];
    const auto _values2 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
    Value x_4964 = _values2[0];
    Value y_4965 = _values2[1];
    Value z_4966 = _values2[2];
    if ((ctx.get(c_4960, Value{10.0}) == Value{1.0})) {
        {
            const auto _values3 = point_7257_257(ctx, Row{frame_4957, ctx.get(c_4960, Value{6.0}), ctx.get(c_4960, Value{7.0}), ctx.get(c_4960, Value{8.0})});
            z_4966 = _values3[2];
            y_4965 = _values3[1];
            x_4964 = _values3[0];
        }
        {
            const auto _values4 = Row{Value{((x_4964).number() - (ax_4961).number())}, Value{((y_4965).number() - (ay_4962).number())}, Value{((z_4966).number() - (az_4963).number())}};
            z_4966 = _values4[2];
            y_4965 = _values4[1];
            x_4964 = _values4[0];
        }
    }
    Value length_4967 = Value{((((x_4964).number() * (x_4964).number()) + ((y_4965).number() * (y_4965).number())) + ((z_4966).number() * (z_4966).number()))};
    Value owner_4968 = ctx.get(bar_4956, Value{"state"});
    Value residual_4969 = Value{0.0};
    {
        double _index5 = 1.0;
        const double _limit6 = static_cast<double>(ctx.length(bar_4956));
        for (; _index5 <= _limit6; ++_index5) {
            Value i_4970 = Value{_index5};
            Value hit_4971 = ctx.get(bar_4956, i_4970);
            Value k_4972 = ctx.get(hit_4971, Value{"state"});
            const auto _values8 = Row{Value{((ctx.get(k_4972, Value{1.0})).number() - (ax_4961).number())}, Value{((ctx.get(k_4972, Value{2.0})).number() - (ay_4962).number())}, Value{((ctx.get(k_4972, Value{3.0})).number() - (az_4963).number())}};
            Value dx_4973 = _values8[0];
            Value dy_4974 = _values8[1];
            Value dz_4975 = _values8[2];
            Value t_4976 = ([&] { const Value _operand9 = ([&] { const Value _operand10 = Value{(Value{1e-14} < length_4967)}; return _operand10.truth() ? clamp_7398_277(ctx, Row{Value{(((((dx_4973).number() * (x_4964).number()) + ((dy_4974).number() * (y_4965).number())) + ((dz_4975).number() * (z_4966).number())) / (length_4967).number())}, Value{0.0}, Value{1.0}}, max_4308, min_4309)[0] : _operand10; }()); return !_operand9.truth() ? Value{0.0} : _operand9; }());
            {
                const auto _values11 = Row{Value{((dx_4973).number() - ((t_4976).number() * (x_4964).number()))}, Value{((dy_4974).number() - ((t_4976).number() * (y_4965).number()))}, Value{((dz_4975).number() - ((t_4976).number() * (z_4966).number()))}};
                dz_4975 = _values11[2];
                dy_4974 = _values11[1];
                dx_4973 = _values11[0];
            }
            Value d2_4977 = Value{((((dx_4973).number() * (dx_4973).number()) + ((dy_4974).number() * (dy_4974).number())) + ((dz_4975).number() * (dz_4975).number()))};
            Value radius_4978 = ctx.get(hit_4971, Value{"radius"});
            if (!((second_4958).truth())) {
                put(ctx, { hit_4971, Value{"depth"}, Value{} });
            }
            if (((d2_4977 < Value{((radius_4978).number() * (radius_4978).number())}) && (k_4972 != owner_4968))) {
                Value distance_4979 = Value{std::sqrt((d2_4977).number())};
                Value depth_4980 = Value{((radius_4978).number() - (distance_4979).number())};
                if ((Value{1e-6} <= depth_4980)) {
                    if ((Value{1e-7} < distance_4979)) {
                        Value inv_4981 = Value{(1.0 / (distance_4979).number())};
                        {
                            const auto _values12 = Row{Value{((dx_4973).number() * (inv_4981).number())}, Value{((dy_4974).number() * (inv_4981).number())}, Value{((dz_4975).number() * (inv_4981).number())}};
                            dz_4975 = _values12[2];
                            dy_4974 = _values12[1];
                            dx_4973 = _values12[0];
                        }
                    }
                    else {
                        Value normal_4982 = orthogonal_7394_275(ctx, unit_7390_274(ctx, Row{ctx.table(Row{x_4964, y_4965, z_4966}), ctx.table(Row{Value{0.0}, Value{1.0}, Value{0.0}})}, sqrt_4307), sqrt_4307)[0];
                        {
                            const auto _values13 = Row{ctx.get(normal_4982, Value{1.0}), ctx.get(normal_4982, Value{2.0}), ctx.get(normal_4982, Value{3.0})};
                            dz_4975 = _values13[2];
                            dy_4974 = _values13[1];
                            dx_4973 = _values13[0];
                        }
                    }
                    if (((second_4958).truth() && (ctx.get(hit_4971, Value{"depth"})).truth())) {
                        Value ratio_4983 = Value{(((depth_4980).number() * ((((dx_4973).number() * (ctx.get(hit_4971, Value{"x"})).number()) + ((dy_4974).number() * (ctx.get(hit_4971, Value{"y"})).number())) + ((dz_4975).number() * (ctx.get(hit_4971, Value{"z"})).number()))) / (ctx.get(hit_4971, Value{"depth"})).number())};
                        if (((Value{0.0} < ratio_4983) && (ratio_4983 < Value{1.0}))) {
                            depth_4980 = Value{(((depth_4980).number() * (([&] { const Value _operand14 = ([&] { const Value _operand15 = twisted_4959; return _operand15.truth() ? Value{.75} : _operand15; }()); return !_operand14.truth() ? Value{1.0} : _operand14; }())).number()) / (1.0 - std::min((ratio_4983).number(), .75)))};
                        }
                    }
                    else {
                        {
                            const Value _table16 = hit_4971;
                            const Value _key17 = Value{"depth"};
                            const Value _table18 = hit_4971;
                            const Value _key19 = Value{"x"};
                            const Value _table20 = hit_4971;
                            const Value _key21 = Value{"y"};
                            const Value _table22 = hit_4971;
                            const Value _key23 = Value{"z"};
                            const auto _values24 = Row{depth_4980, dx_4973, dy_4974, dz_4975};
                            ctx.set(_table22, _key23, _values24[3]);
                            ctx.set(_table20, _key21, _values24[2]);
                            ctx.set(_table18, _key19, _values24[1]);
                            ctx.set(_table16, _key17, _values24[0]);
                        }
                    }
                    if ((twisted_4959).truth()) {
                        if ((second_4958).truth()) {
                            depth_4980 = Value{((depth_4980).number() + std::min(.0005, (.05 * (depth_4980).number())))};
                        }
                        else {
                            depth_4980 = Value{((depth_4980).number() * .75)};
                        }
                    }
                    Value step_4984 = Value{((depth_4980).number() * .5)};
                    {
                        const auto _values25 = Row{Value{((dx_4973).number() * (step_4984).number())}, Value{((dy_4974).number() * (step_4984).number())}, Value{((dz_4975).number() * (step_4984).number())}};
                        dz_4975 = _values25[2];
                        dy_4974 = _values25[1];
                        dx_4973 = _values25[0];
                    }
                    {
                        const Value _table26 = k_4972;
                        const Value _key27 = Value{1.0};
                        const Value _table28 = k_4972;
                        const Value _key29 = Value{2.0};
                        const Value _table30 = k_4972;
                        const Value _key31 = Value{3.0};
                        const auto _values32 = Row{Value{((ctx.get(k_4972, Value{1.0})).number() + (dx_4973).number())}, Value{((ctx.get(k_4972, Value{2.0})).number() + (dy_4974).number())}, Value{((ctx.get(k_4972, Value{3.0})).number() + (dz_4975).number())}};
                        ctx.set(_table30, _key31, _values32[2]);
                        ctx.set(_table28, _key29, _values32[1]);
                        ctx.set(_table26, _key27, _values32[0]);
                    }
                    {
                        const Value _table33 = owner_4968;
                        const Value _key34 = Value{1.0};
                        const Value _table35 = owner_4968;
                        const Value _key36 = Value{2.0};
                        const Value _table37 = owner_4968;
                        const Value _key38 = Value{3.0};
                        const auto _values39 = Row{Value{((ctx.get(owner_4968, Value{1.0})).number() - (dx_4973).number())}, Value{((ctx.get(owner_4968, Value{2.0})).number() - (dy_4974).number())}, Value{((ctx.get(owner_4968, Value{3.0})).number() - (dz_4975).number())}};
                        ctx.set(_table37, _key38, _values39[2]);
                        ctx.set(_table35, _key36, _values39[1]);
                        ctx.set(_table33, _key34, _values39[0]);
                    }
                    {
                        const Value _table40 = ctx.get(bar_4956, Value{"owner"});
                        const Value _key41 = Value{"dirty"};
                        const Value _table42 = ctx.get(hit_4971, Value{"chain"});
                        const Value _key43 = Value{"dirty"};
                        const auto _values44 = Row{Value{true}, Value{true}};
                        ctx.set(_table42, _key43, _values44[1]);
                        ctx.set(_table40, _key41, _values44[0]);
                    }
                    residual_4969 = Value{std::max((residual_4969).number(), (depth_4980).number())};
                }
            }
        }
    }
    return Row{residual_4969};
}

// IAS reference, line 8181
Row projectGroups_8181_308(Context& ctx, const Row& args, Cell* max_4308, Cell* linkProjection_4608, Cell* sqrt_4307, Cell* min_4309) {
    Value p_4986 = args[0];
    Value poses_4987 = args[1];
    Value residual_4988 = Value{0.0};
    if ((ctx.get(p_4986, Value{"links"})).truth()) {
        {
            const Value _table2 = ctx.get(p_4986, Value{"links"});
            for (int _index3 = 1;; ++_index3) {
                const Value _entry1 = ctx.get(_table2, Value{_index3});
                if (_entry1.isNil()) break;
                Value __4989 = Value{_index3};
                Value row_4990 = _entry1;
                residual_4988 = call(ctx, { max_4308->value, join({ Row{residual_4988}, call(ctx, { linkProjection_4608->value, Row{row_4990, poses_4987} }) }) })[0];
                {
                    const Value _table5 = ctx.get(ctx.get(row_4990, Value{"source"}), Value{6.0});
                    for (int _index6 = 1;; ++_index6) {
                        const Value _entry4 = ctx.get(_table5, Value{_index6});
                        if (_entry4.isNil()) break;
                        Value __4991 = Value{_index6};
                        Value cap_4992 = _entry4;
                        const auto _values7 = Row{ctx.get(ctx.get(row_4990, Value{"a"}), ctx.get(cap_4992, Value{1.0})), ctx.get(ctx.get(row_4990, Value{"b"}), ctx.get(cap_4992, Value{1.0}))};
                        Value a_4993 = _values7[0];
                        Value b_4994 = _values7[1];
                        residual_4988 = call(ctx, { max_4308->value, join({ Row{residual_4988}, capsuleContacts_8097_306(ctx, Row{p_4986, a_4993, b_4994, ctx.get(cap_4992, Value{2.0}), a_4993, b_4994, ctx.get(cap_4992, Value{3.0})}, sqrt_4307, max_4308, min_4309) }) })[0];
                    }
                }
            }
        }
    }
    return Row{residual_4988};
}

// IAS reference, line 8194
Row constrain_8194_309(Context& ctx, const Row& args, Cell* max_4308, Cell* min_4309, Cell* sqrt_4307, Cell* atan2_2) {
    Value x_4996 = args[0];
    Value y_4997 = args[1];
    Value z_4998 = args[2];
    Value px_4999 = args[3];
    Value py_5000 = args[4];
    Value pz_5001 = args[5];
    Value dx_5002 = args[6];
    Value dy_5003 = args[7];
    Value dz_5004 = args[8];
    Value length_5005 = args[9];
    Value j_5006 = args[10];
    Value axis_5007 = args[11];
    const auto _values1 = direction_7261_258(ctx, Row{Value{((x_4996).number() - (px_4999).number())}, Value{((y_4997).number() - (py_5000).number())}, Value{((z_4998).number() - (pz_5001).number())}, dx_5002, dy_5003, dz_5004}, sqrt_4307);
    Value a_5008 = _values1[0];
    Value b_5009 = _values1[1];
    Value c_5010 = _values1[2];
    if ((axis_5007).truth()) {
        if ((ctx.get(axis_5007, Value{"hinge"})).truth()) {
            {
                const auto _values2 = fitHinge_7367_267(ctx, Row{axis_5007, a_5008, b_5009, c_5010, ctx.get(j_5006, Value{12.0})}, sqrt_4307, atan2_2, max_4308, min_4309);
                c_5010 = _values2[2];
                b_5009 = _values2[1];
                a_5008 = _values2[0];
            }
            return Row{Value{((px_4999).number() + ((a_5008).number() * (length_5005).number()))}, Value{((py_5000).number() + ((b_5009).number() * (length_5005).number()))}, Value{((pz_5001).number() + ((c_5010).number() * (length_5005).number()))}};
        }
        Value v_5011 = orientedLimit_7399_278(ctx, Row{ctx.table(Row{dx_5002, dy_5003, dz_5004}), ctx.table(Row{a_5008, b_5009, c_5010}), axis_5007, j_5006}, atan2_2, min_4309, sqrt_4307, max_4308)[0];
        return Row{Value{((px_4999).number() + ((ctx.get(v_5011, Value{1.0})).number() * (length_5005).number()))}, Value{((py_5000).number() + ((ctx.get(v_5011, Value{2.0})).number() * (length_5005).number()))}, Value{((pz_5001).number() + ((ctx.get(v_5011, Value{3.0})).number() * (length_5005).number()))}};
    }
    Value dot_5012 = Value{std::max((-1.0), std::min(1.0, ((((dx_5002).number() * (a_5008).number()) + ((dy_5003).number() * (b_5009).number())) + ((dz_5004).number() * (c_5010).number()))))};
    if ((dot_5012 < ctx.get(j_5006, Value{4.0}))) {
        const auto _values3 = direction_7261_258(ctx, Row{Value{((a_5008).number() - ((dx_5002).number() * (dot_5012).number()))}, Value{((b_5009).number() - ((dy_5003).number() * (dot_5012).number()))}, Value{((c_5010).number() - ((dz_5004).number() * (dot_5012).number()))}, Value{0.0}, Value{0.0}, Value{0.0}}, sqrt_4307);
        Value tx_5013 = _values3[0];
        Value ty_5014 = _values3[1];
        Value tz_5015 = _values3[2];
        if ((((tx_5013 == Value{0.0}) && (ty_5014 == Value{0.0})) && (tz_5015 == Value{0.0}))) {
            {
                const auto _values4 = Row{dx_5002, dy_5003, dz_5004};
                c_5010 = _values4[2];
                b_5009 = _values4[1];
                a_5008 = _values4[0];
            }
        }
        else {
            {
                const auto _values5 = Row{Value{(((dx_5002).number() * (ctx.get(j_5006, Value{4.0})).number()) + ((tx_5013).number() * (ctx.get(j_5006, Value{5.0})).number()))}, Value{(((dy_5003).number() * (ctx.get(j_5006, Value{4.0})).number()) + ((ty_5014).number() * (ctx.get(j_5006, Value{5.0})).number()))}, Value{(((dz_5004).number() * (ctx.get(j_5006, Value{4.0})).number()) + ((tz_5015).number() * (ctx.get(j_5006, Value{5.0})).number()))}};
                c_5010 = _values5[2];
                b_5009 = _values5[1];
                a_5008 = _values5[0];
            }
        }
    }
    return Row{Value{((px_4999).number() + ((a_5008).number() * (length_5005).number()))}, Value{((py_5000).number() + ((b_5009).number() * (length_5005).number()))}, Value{((pz_5001).number() + ((c_5010).number() * (length_5005).number()))}};
}

// IAS reference, line 8212
Row new_8212_310(Context& ctx, const Row& args) {
    Value definitions_5016 = args[0];
    Value obj_5017 = ([&] { auto _table1 = ctx.table(); put(ctx, { _table1, Value{"profiles"}, ctx.table() }); put(ctx, { _table1, Value{"overrides"}, ctx.table() }); return _table1; }());
    {
        const Value _table3 = definitions_5016;
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __5018 = Value{_index4};
            Value def_5019 = _entry2;
            Value p_5020 = ([&] { auto _table5 = ctx.table(); put(ctx, { _table5, Value{"def"}, def_5019 }); put(ctx, { _table5, Value{"cols"}, ctx.table() }); put(ctx, { _table5, Value{"chains"}, ctx.table() }); put(ctx, { _table5, Value{"nodes"}, ctx.table() }); return _table5; }());
            put(ctx, { ctx.get(obj_5017, Value{"profiles"}), Value{(static_cast<double>(ctx.length(ctx.get(obj_5017, Value{"profiles"}))) + 1.0)}, p_5020 });
            put(ctx, { p_5020, Value{"skipHistory"}, ([&] { const Value _operand6 = Value{(Value{static_cast<double>(ctx.length(definitions_5016))} == Value{1.0})}; return _operand6.truth() ? Value{!((((ctx.get(def_5019, Value{"links"})).truth() || (ctx.get(def_5019, Value{"dynamic"})).truth()) || (ctx.get(def_5019, Value{"nested"})).truth()))} : _operand6; }()) });
            put(ctx, { p_5020, Value{"stripFeedback"}, ctx.get(def_5019, Value{"dynamic"}) });
            {
                double _index7 = 1.0;
                const double _limit8 = static_cast<double>(ctx.length(ctx.get(def_5019, Value{"cols"})));
                for (; _index7 <= _limit8; ++_index7) {
                    Value i_5021 = Value{_index7};
                    put(ctx, { ctx.get(p_5020, Value{"cols"}), i_5021, ctx.table() });
                }
            }
            {
                const Value _table11 = ctx.get(def_5019, Value{"chains"});
                for (int _index12 = 1;; ++_index12) {
                    const Value _entry10 = ctx.get(_table11, Value{_index12});
                    if (_entry10.isNil()) break;
                    Value i_5022 = Value{_index12};
                    Value ch_5023 = _entry10;
                    if ((ctx.get(ch_5023, Value{"attach"})).truth()) {
                        put(ctx, { p_5020, Value{"stripFeedback"}, Value{true} });
                        put(ctx, { p_5020, Value{"skipHistory"}, Value{false} });
                    }
                    Value states_5024 = ([&] { auto _table13 = ctx.table(); put(ctx, { _table13, Value{"basis"}, ctx.table() }); return _table13; }());
                    put(ctx, { ctx.get(p_5020, Value{"chains"}), i_5022, states_5024 });
                    {
                        const Value _table15 = ctx.get(ch_5023, Value{"j"});
                        for (int _index16 = 1;; ++_index16) {
                            const Value _entry14 = ctx.get(_table15, Value{_index16});
                            if (_entry14.isNil()) break;
                            Value n_5025 = Value{_index16};
                            Value j_5026 = _entry14;
                            put(ctx, { states_5024, n_5025, ctx.table() });
                            if (((Value{1.0} < n_5025) || (ctx.get(ch_5023, Value{"root_swing"})).truth())) {
                                put(ctx, { ctx.get(p_5020, Value{"nodes"}), ctx.get(ctx.get(j_5026, Value{1.0}), Value{1.0}), ([&] { auto _table17 = ctx.table(); put(ctx, { _table17, Value{"state"}, ctx.get(states_5024, n_5025) }); put(ctx, { _table17, Value{"radius"}, ctx.get(j_5026, Value{6.0}) }); return _table17; }()) });
                            }
                            if (((Value{1.0} < n_5025) || (ctx.get(ch_5023, Value{"root_swing"})).truth())) {
                                {
                                    const Value _table19 = ctx.get(j_5026, Value{1.0});
                                    for (int _index20 = 1;; ++_index20) {
                                        const Value _entry18 = ctx.get(_table19, Value{_index20});
                                        if (_entry18.isNil()) break;
                                        Value __5027 = Value{_index20};
                                        Value id_5028 = _entry18;
                                        put(ctx, { ctx.get(obj_5017, Value{"overrides"}), id_5028, ctx.table() });
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if ((ctx.get(p_5020, Value{"skipHistory"})).truth()) {
                {
                    const Value _table22 = ctx.get(def_5019, Value{"chains"});
                    for (int _index23 = 1;; ++_index23) {
                        const Value _entry21 = ctx.get(_table22, Value{_index23});
                        if (_entry21.isNil()) break;
                        Value __5029 = Value{_index23};
                        Value ch_5030 = _entry21;
                        if ((ctx.get(ctx.get(obj_5017, Value{"overrides"}), ctx.get(ctx.get(ctx.get(ctx.get(ch_5030, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0}))).truth()) {
                            put(ctx, { p_5020, Value{"skipHistory"}, Value{false} });
                            break;
                        }
                    }
                }
            }
        }
    }
    return Row{obj_5017};
}

// IAS reference, line 8238
Row publishChain_8238_311(Context& ctx, const Row& args, Cell* sqrt_4307) {
    Value ch_5032 = args[0];
    Value states_5033 = args[1];
    Value poses_5034 = args[2];
    Value overrides_5035 = args[3];
    {
        double _index1 = (([&] { const Value _operand4 = ([&] { const Value _operand5 = ctx.get(ch_5032, Value{"root_swing"}); return _operand5.truth() ? Value{1.0} : _operand5; }()); return !_operand4.truth() ? Value{2.0} : _operand4; }())).number();
        const double _limit2 = static_cast<double>(ctx.length(states_5033));
        for (; _index1 <= _limit2; ++_index1) {
            Value n_5036 = Value{_index1};
            const auto _values6 = Row{ctx.get(ctx.get(ch_5032, Value{"j"}), n_5036), ctx.get(states_5033, n_5036)};
            Value j_5037 = _values6[0];
            Value k_5038 = _values6[1];
            Value target_5039 = ctx.get(poses_5034, ctx.get(ctx.get(j_5037, Value{1.0}), Value{1.0}));
            const auto _values7 = Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}};
            Value i_5040 = _values7[0];
            Value b_5041 = _values7[1];
            Value c_5042 = _values7[2];
            Value w_5043 = _values7[3];
            Value neighbor_5044 = ([&] { const Value _operand8 = ([&] { const Value _operand9 = Value{(n_5036 < Value{static_cast<double>(ctx.length(states_5033))})}; return _operand9.truth() ? Value{((n_5036).number() + 1.0)} : _operand9; }()); return !_operand8.truth() ? ([&] { const Value _operand10 = ctx.get(ch_5032, Value{"root_swing"}); return _operand10.truth() ? Value{((n_5036).number() - 1.0)} : _operand10; }()) : _operand8; }());
            if ((neighbor_5044).truth()) {
                Value child_5045 = ctx.get(poses_5034, ctx.get(ctx.get(ctx.get(ctx.get(ch_5032, Value{"j"}), neighbor_5044), Value{1.0}), Value{1.0}));
                Value next_state_5046 = ctx.get(states_5033, neighbor_5044);
                const auto _values11 = direction_7261_258(ctx, Row{Value{((ctx.get(child_5045, Value{1.0})).number() - (ctx.get(target_5039, Value{1.0})).number())}, Value{((ctx.get(child_5045, Value{2.0})).number() - (ctx.get(target_5039, Value{2.0})).number())}, Value{((ctx.get(child_5045, Value{3.0})).number() - (ctx.get(target_5039, Value{3.0})).number())}, Value{0.0}, Value{0.0}, Value{1.0}}, sqrt_4307);
                Value ax_5047 = _values11[0];
                Value ay_5048 = _values11[1];
                Value az_5049 = _values11[2];
                const auto _values12 = direction_7261_258(ctx, Row{Value{((ctx.get(next_state_5046, Value{1.0})).number() - (ctx.get(k_5038, Value{1.0})).number())}, Value{((ctx.get(next_state_5046, Value{2.0})).number() - (ctx.get(k_5038, Value{2.0})).number())}, Value{((ctx.get(next_state_5046, Value{3.0})).number() - (ctx.get(k_5038, Value{3.0})).number())}, ax_5047, ay_5048, az_5049}, sqrt_4307);
                Value bx_5050 = _values12[0];
                Value by_5051 = _values12[1];
                Value bz_5052 = _values12[2];
                {
                    const auto _values13 = swing_7267_259(ctx, Row{ax_5047, ay_5048, az_5049, bx_5050, by_5051, bz_5052}, sqrt_4307);
                    w_5043 = _values13[3];
                    c_5042 = _values13[2];
                    b_5041 = _values13[1];
                    i_5040 = _values13[0];
                }
            }
            {
                const Value _table15 = ctx.get(j_5037, Value{1.0});
                for (int _index16 = 1;; ++_index16) {
                    const Value _entry14 = ctx.get(_table15, Value{_index16});
                    if (_entry14.isNil()) break;
                    Value __5053 = Value{_index16};
                    Value id_5054 = _entry14;
                    Value out_5055 = ctx.get(overrides_5035, id_5054);
                    Value src_5056 = ctx.get(poses_5034, id_5054);
                    {
                        const Value _table17 = out_5055;
                        const Value _key18 = Value{1.0};
                        const Value _table19 = out_5055;
                        const Value _key20 = Value{2.0};
                        const Value _table21 = out_5055;
                        const Value _key22 = Value{3.0};
                        const auto _values23 = Row{Value{(((ctx.get(src_5056, Value{1.0})).number() + (ctx.get(k_5038, Value{1.0})).number()) - (ctx.get(target_5039, Value{1.0})).number())}, Value{(((ctx.get(src_5056, Value{2.0})).number() + (ctx.get(k_5038, Value{2.0})).number()) - (ctx.get(target_5039, Value{2.0})).number())}, Value{(((ctx.get(src_5056, Value{3.0})).number() + (ctx.get(k_5038, Value{3.0})).number()) - (ctx.get(target_5039, Value{3.0})).number())}};
                        ctx.set(_table21, _key22, _values23[2]);
                        ctx.set(_table19, _key20, _values23[1]);
                        ctx.set(_table17, _key18, _values23[0]);
                    }
                    multiply_7278_260(ctx, Row{out_5055, i_5040, b_5041, c_5042, w_5043, src_5056});
                }
            }
        }
    }
    return {};
}

// IAS reference, line 8259
Row integrate_8259_312(Context& ctx, const Row& args, Cell* sqrt_4307, Cell* max_4308, Cell* min_4309, Cell* atan2_2) {
    Value ch_5058 = args[0];
    Value states_5059 = args[1];
    Value cols_5060 = args[2];
    Value poses_5061 = args[3];
    Value overrides_5062 = args[4];
    Value reset_5063 = args[5];
    Value project_5064 = args[6];
    Value defer_5065 = args[7];
    if ((ctx.get(ch_5058, Value{"attach"})).truth()) {
        const auto _values1 = Row{ctx.get(poses_5061, ctx.get(ch_5058, Value{"attach"})), ctx.get(overrides_5062, ctx.get(ch_5058, Value{"attach"}))};
        Value src_5066 = _values1[0];
        Value dst_5067 = _values1[1];
        Value delta_5068 = frameDelta_7308_262(ctx, Row{src_5066, dst_5067})[0];
        Value branch_5069 = ctx.table();
        {
            const Value _table3 = ctx.get(ch_5058, Value{"j"});
            for (int _index4 = 1;; ++_index4) {
                const Value _entry2 = ctx.get(_table3, Value{_index4});
                if (_entry2.isNil()) break;
                Value __5070 = Value{_index4};
                Value j_5071 = _entry2;
                {
                    const Value _table6 = ctx.get(j_5071, Value{1.0});
                    for (int _index7 = 1;; ++_index7) {
                        const Value _entry5 = ctx.get(_table6, Value{_index7});
                        if (_entry5.isNil()) break;
                        Value __5072 = Value{_index7};
                        Value id_5073 = _entry5;
                        put(ctx, { branch_5069, id_5073, movePose_7315_263(ctx, Row{ctx.get(poses_5061, id_5073), src_5066, dst_5067, delta_5068})[0] });
                    }
                }
            }
        }
        poses_5061 = branch_5069;
    }
    if (!((project_5064).truth())) {
        {
            const Value _table9 = states_5059;
            for (int _index10 = 1;; ++_index10) {
                const Value _entry8 = ctx.get(_table9, Value{_index10});
                if (_entry8.isNil()) break;
                Value __5074 = Value{_index10};
                Value state_5075 = _entry8;
                {
                    const Value _table11 = state_5075;
                    const Value _key12 = Value{11.0};
                    const Value _table13 = state_5075;
                    const Value _key14 = Value{12.0};
                    const Value _table15 = state_5075;
                    const Value _key16 = Value{13.0};
                    const auto _values17 = Row{ctx.get(state_5075, Value{1.0}), ctx.get(state_5075, Value{2.0}), ctx.get(state_5075, Value{3.0})};
                    ctx.set(_table15, _key16, _values17[2]);
                    ctx.set(_table13, _key14, _values17[1]);
                    ctx.set(_table11, _key12, _values17[0]);
                }
            }
        }
    }
    Value prev_target_5076 = Value{};
    Value previous_5077 = Value{};
    Value basis_5078 = ctx.get(states_5059, Value{"basis"});
    {
        const Value _table18 = basis_5078;
        const Value _key19 = Value{4.0};
        const Value _table20 = basis_5078;
        const Value _key21 = Value{5.0};
        const Value _table22 = basis_5078;
        const Value _key23 = Value{6.0};
        const Value _table24 = basis_5078;
        const Value _key25 = Value{7.0};
        const auto _values26 = Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}};
        ctx.set(_table24, _key25, _values26[3]);
        ctx.set(_table22, _key23, _values26[2]);
        ctx.set(_table20, _key21, _values26[1]);
        ctx.set(_table18, _key19, _values26[0]);
    }
    {
        const Value _table28 = ctx.get(ch_5058, Value{"j"});
        for (int _index29 = 1;; ++_index29) {
            const Value _entry27 = ctx.get(_table28, Value{_index29});
            if (_entry27.isNil()) break;
            Value n_5079 = Value{_index29};
            Value j_5080 = _entry27;
            Value k_5081 = ctx.get(states_5059, n_5079);
            Value target_5082 = ctx.get(poses_5061, ctx.get(ctx.get(j_5080, Value{1.0}), Value{1.0}));
            const auto _values30 = Row{ctx.get(target_5082, Value{1.0}), ctx.get(target_5082, Value{2.0}), ctx.get(target_5082, Value{3.0})};
            Value x_5083 = _values30[0];
            Value y_5084 = _values30[1];
            Value z_5085 = _values30[2];
            if (((n_5079 == Value{1.0}) || (reset_5063).truth())) {
                Value root_5086 = ([&] { const Value _operand31 = ([&] { const Value _operand32 = Value{(n_5079 == Value{1.0})}; return _operand32.truth() ? Value{!((ctx.get(ch_5058, Value{"root_swing"})).truth())} : _operand32; }()); return _operand31.truth() ? ctx.get(overrides_5062, ctx.get(ctx.get(j_5080, Value{1.0}), Value{1.0})) : _operand31; }());
                if ((((root_5086).truth() && (ctx.get(root_5086, Value{1.0})).truth()) && !((reset_5063).truth()))) {
                    {
                        const auto _values33 = Row{ctx.get(root_5086, Value{1.0}), ctx.get(root_5086, Value{2.0}), ctx.get(root_5086, Value{3.0})};
                        z_5085 = _values33[2];
                        y_5084 = _values33[1];
                        x_5083 = _values33[0];
                    }
                }
                {
                    const Value _table34 = k_5081;
                    const Value _key35 = Value{1.0};
                    const Value _table36 = k_5081;
                    const Value _key37 = Value{2.0};
                    const Value _table38 = k_5081;
                    const Value _key39 = Value{3.0};
                    const Value _table40 = k_5081;
                    const Value _key41 = Value{4.0};
                    const Value _table42 = k_5081;
                    const Value _key43 = Value{5.0};
                    const Value _table44 = k_5081;
                    const Value _key45 = Value{6.0};
                    const auto _values46 = Row{x_5083, y_5084, z_5085, x_5083, y_5084, z_5085};
                    ctx.set(_table44, _key45, _values46[5]);
                    ctx.set(_table42, _key43, _values46[4]);
                    ctx.set(_table40, _key41, _values46[3]);
                    ctx.set(_table38, _key39, _values46[2]);
                    ctx.set(_table36, _key37, _values46[1]);
                    ctx.set(_table34, _key35, _values46[0]);
                }
            }
            else {
                const auto _values47 = Row{Value{((x_5083).number() - (ctx.get(prev_target_5076, Value{1.0})).number())}, Value{((y_5084).number() - (ctx.get(prev_target_5076, Value{2.0})).number())}, Value{((z_5085).number() - (ctx.get(prev_target_5076, Value{3.0})).number())}};
                Value ax_5087 = _values47[0];
                Value ay_5088 = _values47[1];
                Value az_5089 = _values47[2];
                Value length_5090 = Value{std::sqrt(((((ax_5087).number() * (ax_5087).number()) + ((ay_5088).number() * (ay_5088).number())) + ((az_5089).number() * (az_5089).number())))};
                const auto _values48 = direction_7261_258(ctx, Row{ax_5087, ay_5088, az_5089, Value{0.0}, Value{0.0}, Value{1.0}}, sqrt_4307);
                Value ux_5091 = _values48[0];
                Value uy_5092 = _values48[1];
                Value uz_5093 = _values48[2];
                const auto _values49 = rotate_7252_256(ctx, Row{basis_5078, ux_5091, uy_5092, uz_5093});
                Value dx_5094 = _values49[0];
                Value dy_5095 = _values49[1];
                Value dz_5096 = _values49[2];
                const auto _values50 = Row{ctx.get(previous_5077, Value{1.0}), ctx.get(previous_5077, Value{2.0}), ctx.get(previous_5077, Value{3.0})};
                Value px_5097 = _values50[0];
                Value py_5098 = _values50[1];
                Value pz_5099 = _values50[2];
                Value cx_5100 = Value{};
                Value cy_5101 = Value{};
                Value cz_5102 = Value{};
                if ((project_5064).truth()) {
                    {
                        const auto _values51 = Row{ctx.get(k_5081, Value{1.0}), ctx.get(k_5081, Value{2.0}), ctx.get(k_5081, Value{3.0})};
                        cz_5102 = _values51[2];
                        cy_5101 = _values51[1];
                        cx_5100 = _values51[0];
                    }
                }
                else {
                    const auto _values52 = Row{ctx.get(j_5080, Value{3.0}), ctx.get(ch_5058, Value{"force"})};
                    Value damping_5103 = _values52[0];
                    Value force_5104 = _values52[1];
                    cx_5100 = Value{((((ctx.get(k_5081, Value{1.0})).number() + (((ctx.get(k_5081, Value{1.0})).number() - (ctx.get(k_5081, Value{4.0})).number()) * (1.0 - (damping_5103).number()))) + (((x_5083).number() - (ctx.get(k_5081, Value{7.0})).number()) * (damping_5103).number())) + (ctx.get(force_5104, Value{1.0})).number())};
                    cy_5101 = Value{((((ctx.get(k_5081, Value{2.0})).number() + (((ctx.get(k_5081, Value{2.0})).number() - (ctx.get(k_5081, Value{5.0})).number()) * (1.0 - (damping_5103).number()))) + (((y_5084).number() - (ctx.get(k_5081, Value{8.0})).number()) * (damping_5103).number())) + (ctx.get(force_5104, Value{2.0})).number())};
                    cz_5102 = Value{((((ctx.get(k_5081, Value{3.0})).number() + (((ctx.get(k_5081, Value{3.0})).number() - (ctx.get(k_5081, Value{6.0})).number()) * (1.0 - (damping_5103).number()))) + (((z_5085).number() - (ctx.get(k_5081, Value{9.0})).number()) * (damping_5103).number())) + (ctx.get(force_5104, Value{3.0})).number())};
                    const auto _values53 = Row{x_5083, y_5084, z_5085};
                    Value gx_5105 = _values53[0];
                    Value gy_5106 = _values53[1];
                    Value gz_5107 = _values53[2];
                    if ((ctx.get(ch_5058, Value{"bend"})).truth()) {
                        gx_5105 = Value{((((ctx.get(previous_5077, Value{11.0})).number() + (ctx.get(ctx.get(states_5059, Value{1.0}), Value{1.0})).number()) - (ctx.get(ctx.get(states_5059, Value{1.0}), Value{11.0})).number()) + ((dx_5094).number() * (length_5090).number()))};
                        gy_5106 = Value{((((ctx.get(previous_5077, Value{12.0})).number() + (ctx.get(ctx.get(states_5059, Value{1.0}), Value{2.0})).number()) - (ctx.get(ctx.get(states_5059, Value{1.0}), Value{12.0})).number()) + ((dy_5095).number() * (length_5090).number()))};
                        gz_5107 = Value{((((ctx.get(previous_5077, Value{13.0})).number() + (ctx.get(ctx.get(states_5059, Value{1.0}), Value{3.0})).number()) - (ctx.get(ctx.get(states_5059, Value{1.0}), Value{13.0})).number()) + ((dz_5096).number() * (length_5090).number()))};
                    }
                    {
                        const auto _values54 = Row{Value{((cx_5100).number() + (((gx_5105).number() - (cx_5100).number()) * (ctx.get(j_5080, Value{2.0})).number()))}, Value{((cy_5101).number() + (((gy_5106).number() - (cy_5101).number()) * (ctx.get(j_5080, Value{2.0})).number()))}, Value{((cz_5102).number() + (((gz_5107).number() - (cz_5102).number()) * (ctx.get(j_5080, Value{2.0})).number()))}};
                        cz_5102 = _values54[2];
                        cy_5101 = _values54[1];
                        cx_5100 = _values54[0];
                    }
                }
                if ((ctx.get(j_5080, Value{8.0})).truth()) {
                    const auto _values55 = rotate_7252_256(ctx, Row{prev_target_5076, ctx.get(j_5080, Value{8.0}), ctx.get(j_5080, Value{9.0}), ctx.get(j_5080, Value{10.0})});
                    Value rx_5108 = _values55[0];
                    Value ry_5109 = _values55[1];
                    Value rz_5110 = _values55[2];
                    {
                        const auto _values56 = rotate_7252_256(ctx, Row{basis_5078, rx_5108, ry_5109, rz_5110});
                        dz_5096 = _values56[2];
                        dy_5095 = _values56[1];
                        dx_5094 = _values56[0];
                    }
                    {
                        const auto _values57 = direction_7261_258(ctx, Row{dx_5094, dy_5095, dz_5096, ux_5091, uy_5092, uz_5093}, sqrt_4307);
                        dz_5096 = _values57[2];
                        dy_5095 = _values57[1];
                        dx_5094 = _values57[0];
                    }
                }
                Value axis_5111 = Value{};
                if ((ctx.get(j_5080, Value{11.0})).truth()) {
                    const auto _values58 = rotate_7252_256(ctx, Row{prev_target_5076, ctx.get(j_5080, Value{14.0}), ctx.get(j_5080, Value{15.0}), ctx.get(j_5080, Value{16.0})});
                    Value ax_5112 = _values58[0];
                    Value ay_5113 = _values58[1];
                    Value az_5114 = _values58[2];
                    axis_5111 = ctx.table(rotate_7252_256(ctx, Row{basis_5078, ax_5112, ay_5113, az_5114}));
                }
                {
                    const auto _values59 = constrain_8194_309(ctx, Row{cx_5100, cy_5101, cz_5102, px_5097, py_5098, pz_5099, dx_5094, dy_5095, dz_5096, length_5090, j_5080, axis_5111}, max_4308, min_4309, sqrt_4307, atan2_2);
                    cz_5102 = _values59[2];
                    cy_5101 = _values59[1];
                    cx_5100 = _values59[0];
                }
                if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(j_5080, Value{7.0})))})) {
                    {
                        double _index60 = 1.0;
                        const double _limit61 = 8.0;
                        for (; _index60 <= _limit61; ++_index60) {
                            Value iteration_5115 = Value{_index60};
                            const auto _values63 = project_contacts_7325_265(ctx, Row{cx_5100, cy_5101, cz_5102, j_5080, cols_5060, dx_5094, dy_5095, dz_5096}, max_4308, min_4309, sqrt_4307);
                            Value xx_5116 = _values63[0];
                            Value yy_5117 = _values63[1];
                            Value zz_5118 = _values63[2];
                            if ((Value{((std::abs(((xx_5116).number() - (cx_5100).number())) + std::abs(((yy_5117).number() - (cy_5101).number()))) + std::abs(((zz_5118).number() - (cz_5102).number())))} < Value{1e-6})) {
                                break;
                            }
                            const auto _values64 = constrain_8194_309(ctx, Row{xx_5116, yy_5117, zz_5118, px_5097, py_5098, pz_5099, dx_5094, dy_5095, dz_5096, length_5090, j_5080, axis_5111}, max_4308, min_4309, sqrt_4307, atan2_2);
                            Value ax_5119 = _values64[0];
                            Value ay_5120 = _values64[1];
                            Value az_5121 = _values64[2];
                            if ((((ax_5119 == cx_5100) && (ay_5120 == cy_5101)) && (az_5121 == cz_5102))) {
                                break;
                            }
                            {
                                const auto _values65 = Row{ax_5119, ay_5120, az_5121};
                                cz_5102 = _values65[2];
                                cy_5101 = _values65[1];
                                cx_5100 = _values65[0];
                            }
                        }
                    }
                }
                if (!((project_5064).truth())) {
                    {
                        const Value _table66 = k_5081;
                        const Value _key67 = Value{4.0};
                        const Value _table68 = k_5081;
                        const Value _key69 = Value{5.0};
                        const Value _table70 = k_5081;
                        const Value _key71 = Value{6.0};
                        const auto _values72 = Row{ctx.get(k_5081, Value{1.0}), ctx.get(k_5081, Value{2.0}), ctx.get(k_5081, Value{3.0})};
                        ctx.set(_table70, _key71, _values72[2]);
                        ctx.set(_table68, _key69, _values72[1]);
                        ctx.set(_table66, _key67, _values72[0]);
                    }
                }
                {
                    const Value _table73 = k_5081;
                    const Value _key74 = Value{1.0};
                    const Value _table75 = k_5081;
                    const Value _key76 = Value{2.0};
                    const Value _table77 = k_5081;
                    const Value _key78 = Value{3.0};
                    const auto _values79 = Row{cx_5100, cy_5101, cz_5102};
                    ctx.set(_table77, _key78, _values79[2]);
                    ctx.set(_table75, _key76, _values79[1]);
                    ctx.set(_table73, _key74, _values79[0]);
                }
                if (((ctx.get(ch_5058, Value{"bend"})).truth() && (n_5079 < Value{static_cast<double>(ctx.length(states_5059))}))) {
                    const auto _values80 = direction_7261_258(ctx, Row{Value{((cx_5100).number() - (px_5097).number())}, Value{((cy_5101).number() - (py_5098).number())}, Value{((cz_5102).number() - (pz_5099).number())}, ux_5091, uy_5092, uz_5093}, sqrt_4307);
                    Value sx_5122 = _values80[0];
                    Value sy_5123 = _values80[1];
                    Value sz_5124 = _values80[2];
                    {
                        const Value _table81 = basis_5078;
                        const Value _key82 = Value{4.0};
                        const Value _table83 = basis_5078;
                        const Value _key84 = Value{5.0};
                        const Value _table85 = basis_5078;
                        const Value _key86 = Value{6.0};
                        const Value _table87 = basis_5078;
                        const Value _key88 = Value{7.0};
                        const auto _values89 = swing_7267_259(ctx, Row{ux_5091, uy_5092, uz_5093, sx_5122, sy_5123, sz_5124}, sqrt_4307);
                        ctx.set(_table87, _key88, _values89[3]);
                        ctx.set(_table85, _key86, _values89[2]);
                        ctx.set(_table83, _key84, _values89[1]);
                        ctx.set(_table81, _key82, _values89[0]);
                    }
                }
            }
            {
                const Value _table90 = k_5081;
                const Value _key91 = Value{7.0};
                const Value _table92 = k_5081;
                const Value _key93 = Value{8.0};
                const Value _table94 = k_5081;
                const Value _key95 = Value{9.0};
                const auto _values96 = Row{ctx.get(target_5082, Value{1.0}), ctx.get(target_5082, Value{2.0}), ctx.get(target_5082, Value{3.0})};
                ctx.set(_table94, _key95, _values96[2]);
                ctx.set(_table92, _key93, _values96[1]);
                ctx.set(_table90, _key91, _values96[0]);
            }
            {
                const auto _values97 = Row{target_5082, k_5081};
                previous_5077 = _values97[1];
                prev_target_5076 = _values97[0];
            }
        }
    }
    if (!((defer_5065).truth())) {
        publishChain_8238_311(ctx, Row{ch_5058, states_5059, poses_5061, overrides_5062}, sqrt_4307);
    }
    return {};
}

// IAS reference, line 8339
Row sameInputs_8339_313(Context& ctx, const Row& args, Cell* max_4308) {
    Value ch_5126 = args[0];
    Value poses_5127 = args[1];
    Value cols_5128 = args[2];
    Value entry_5129 = args[3];
    if ((Value{static_cast<double>(ctx.length(ctx.get(ch_5126, Value{"shareInputs"})))} != Value{static_cast<double>(ctx.length(ctx.get(entry_5129, Value{"inputs"})))})) {
        return Row{Value{false}};
    }
    {
        const Value _table2 = ctx.get(ch_5126, Value{"shareInputs"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value i_5130 = Value{_index3};
            Value node_5131 = _entry1;
            const auto _values4 = Row{ctx.get(poses_5127, node_5131), ctx.get(ctx.get(entry_5129, Value{"poses"}), ctx.get(ctx.get(entry_5129, Value{"inputs"}), i_5130))};
            Value a_5132 = _values4[0];
            Value b_5133 = _values4[1];
            {
                double _index5 = 1.0;
                const double _limit6 = 7.0;
                for (; _index5 <= _limit6; ++_index5) {
                    Value k_5134 = Value{_index5};
                    if ((ctx.get(a_5132, k_5134) != ctx.get(b_5133, k_5134))) {
                        return Row{Value{false}};
                    }
                }
            }
        }
    }
    Value contacts_5135 = ctx.get(ch_5126, Value{"shareColliders"});
    if ((Value{static_cast<double>(ctx.length(contacts_5135))} != Value{static_cast<double>(ctx.length(ctx.get(entry_5129, Value{"colIds"})))})) {
        return Row{Value{false}};
    }
    {
        const Value _table9 = contacts_5135;
        for (int _index10 = 1;; ++_index10) {
            const Value _entry8 = ctx.get(_table9, Value{_index10});
            if (_entry8.isNil()) break;
            Value i_5136 = Value{_index10};
            Value id_5137 = _entry8;
            const auto _values11 = Row{ctx.get(cols_5128, id_5137), ctx.get(ctx.get(entry_5129, Value{"cols"}), ctx.get(ctx.get(entry_5129, Value{"colIds"}), i_5136))};
            Value a_5138 = _values11[0];
            Value b_5139 = _values11[1];
            {
                double _index12 = 1.0;
                const double _limit13 = 6.0;
                for (; _index12 <= _limit13; ++_index12) {
                    Value k_5140 = Value{_index12};
                    if (((ctx.get(a_5138, k_5140) != ctx.get(b_5139, k_5140)) && !((Value{std::abs(((ctx.get(a_5138, k_5140)).number() - (ctx.get(b_5139, k_5140)).number()))} <= Value{1e-8})))) {
                        return Row{Value{false}};
                    }
                }
            }
            if (((Value{(ctx.get(a_5138, Value{7.0}) == Value{0.0})} != Value{(ctx.get(b_5139, Value{7.0}) == Value{0.0})}) || !((Value{std::abs(((ctx.get(a_5138, Value{7.0})).number() - (ctx.get(b_5139, Value{7.0})).number()))} <= Value{(1e-8 * std::max((ctx.get(a_5138, Value{7.0})).number(), (ctx.get(b_5139, Value{7.0})).number()))})))) {
                return Row{Value{false}};
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 8358
Row copyValues_8358_314(Context& ctx, const Row& args) {
    Value dst_5142 = args[0];
    Value src_5143 = args[1];
    Value count_5144 = args[2];
    {
        double _index1 = 1.0;
        const double _limit2 = (count_5144).number();
        for (; _index1 <= _limit2; ++_index1) {
            Value k_5145 = Value{_index1};
            put(ctx, { dst_5142, k_5145, ctx.get(src_5143, k_5145) });
        }
    }
    return Row{dst_5142};
}

// IAS reference, line 8364
Row sharedIntegrate_8364_315(Context& ctx, const Row& args, Cell* integrate_5057, Cell* max_4308) {
    Value p_5147 = args[0];
    Value n_5148 = args[1];
    Value poses_5149 = args[2];
    Value over_5150 = args[3];
    Value reset_5151 = args[4];
    Value bucket_5152 = args[5];
    Value intermediate_5153 = args[6];
    Value ch_5154 = ctx.get(ctx.get(ctx.get(p_5147, Value{"def"}), Value{"chains"}), n_5148);
    Value before_5155 = ([&] { const Value _operand1 = ctx.get(p_5147, Value{"history"}); return _operand1.truth() ? ctx.get(ctx.get(p_5147, Value{"history"}), n_5148) : _operand1; }());
    Value entry_5156 = ctx.get(bucket_5152, ctx.get(ch_5154, Value{"shareKey"}));
    while ((entry_5156).truth()) {
        if ((((reset_5151).truth() || ((before_5155).truth() && (ctx.get(entry_5156, Value{"before"}) == before_5155))) && (sameInputs_8339_313(ctx, Row{ch_5154, poses_5149, ctx.get(p_5147, Value{"cols"}), entry_5156}, max_4308)[0]).truth())) {
            {
                const Value _table3 = ctx.get(ch_5154, Value{"j"});
                for (int _index4 = 1;; ++_index4) {
                    const Value _entry2 = ctx.get(_table3, Value{_index4});
                    if (_entry2.isNil()) break;
                    Value i_5157 = Value{_index4};
                    Value j_5158 = _entry2;
                    copyValues_8358_314(ctx, Row{ctx.get(ctx.get(ctx.get(p_5147, Value{"chains"}), n_5148), i_5157), ctx.get(ctx.get(entry_5156, Value{"states"}), i_5157), Value{9.0}});
                    if (((Value{1.0} < i_5157) || (ctx.get(ch_5154, Value{"root_swing"})).truth())) {
                        copyValues_8358_314(ctx, Row{ctx.get(over_5150, ctx.get(ctx.get(j_5158, Value{1.0}), Value{1.0})), ctx.get(ctx.get(entry_5156, Value{"outputs"}), i_5157), Value{7.0}});
                    }
                }
            }
            put(ctx, { p_5147, Value{"history"}, ([&] { const Value _operand5 = ctx.get(p_5147, Value{"history"}); return !_operand5.truth() ? ctx.table() : _operand5; }()) });
            put(ctx, { ctx.get(p_5147, Value{"history"}), n_5148, ctx.get(entry_5156, Value{"token"}) });
            return Row{};
        }
        entry_5156 = ctx.get(entry_5156, Value{"next"});
    }
    call(ctx, { integrate_5057->value, Row{ch_5154, ctx.get(ctx.get(p_5147, Value{"chains"}), n_5148), ctx.get(p_5147, Value{"cols"}), poses_5149, over_5150, reset_5151} });
    Value token_5159 = ctx.table();
    put(ctx, { p_5147, Value{"history"}, ([&] { const Value _operand6 = ctx.get(p_5147, Value{"history"}); return !_operand6.truth() ? ctx.table() : _operand6; }()) });
    put(ctx, { ctx.get(p_5147, Value{"history"}), n_5148, token_5159 });
    Value states_5160 = ([&] { const Value _operand7 = ([&] { const Value _operand8 = intermediate_5153; return _operand8.truth() ? ctx.table() : _operand8; }()); return !_operand7.truth() ? ctx.get(ctx.get(p_5147, Value{"chains"}), n_5148) : _operand7; }());
    Value outputs_5161 = ctx.table();
    {
        const Value _table10 = ctx.get(ch_5154, Value{"j"});
        for (int _index11 = 1;; ++_index11) {
            const Value _entry9 = ctx.get(_table10, Value{_index11});
            if (_entry9.isNil()) break;
            Value i_5162 = Value{_index11};
            Value j_5163 = _entry9;
            if ((intermediate_5153).truth()) {
                put(ctx, { states_5160, i_5162, copyValues_8358_314(ctx, Row{ctx.table(), ctx.get(ctx.get(ctx.get(p_5147, Value{"chains"}), n_5148), i_5162), Value{9.0}})[0] });
            }
            if (((Value{1.0} < i_5162) || (ctx.get(ch_5154, Value{"root_swing"})).truth())) {
                Value q_5164 = ctx.get(over_5150, ctx.get(ctx.get(j_5163, Value{1.0}), Value{1.0}));
                put(ctx, { outputs_5161, i_5162, ([&] { const Value _operand12 = ([&] { const Value _operand13 = intermediate_5153; return _operand13.truth() ? copyValues_8358_314(ctx, Row{ctx.table(), q_5164, Value{7.0}})[0] : _operand13; }()); return !_operand12.truth() ? q_5164 : _operand12; }()) });
            }
        }
    }
    Value cols_5165 = ctx.get(p_5147, Value{"cols"});
    if ((intermediate_5153).truth()) {
        cols_5165 = ctx.table();
        {
            const Value _table15 = ctx.get(ch_5154, Value{"shareColliders"});
            for (int _index16 = 1;; ++_index16) {
                const Value _entry14 = ctx.get(_table15, Value{_index16});
                if (_entry14.isNil()) break;
                Value __5166 = Value{_index16};
                Value id_5167 = _entry14;
                put(ctx, { cols_5165, id_5167, copyValues_8358_314(ctx, Row{ctx.table(), ctx.get(ctx.get(p_5147, Value{"cols"}), id_5167), Value{7.0}})[0] });
            }
        }
        Value saved_5168 = ctx.table();
        {
            const Value _table18 = ctx.get(ch_5154, Value{"shareInputs"});
            for (int _index19 = 1;; ++_index19) {
                const Value _entry17 = ctx.get(_table18, Value{_index19});
                if (_entry17.isNil()) break;
                Value __5169 = Value{_index19};
                Value id_5170 = _entry17;
                put(ctx, { saved_5168, id_5170, copyValues_8358_314(ctx, Row{ctx.table(), ctx.get(poses_5149, id_5170), Value{7.0}})[0] });
            }
        }
        poses_5149 = saved_5168;
    }
    put(ctx, { bucket_5152, ctx.get(ch_5154, Value{"shareKey"}), ([&] { auto _table20 = ctx.table(); put(ctx, { _table20, Value{"before"}, before_5155 }); put(ctx, { _table20, Value{"token"}, token_5159 }); put(ctx, { _table20, Value{"poses"}, poses_5149 }); put(ctx, { _table20, Value{"inputs"}, ctx.get(ch_5154, Value{"shareInputs"}) }); put(ctx, { _table20, Value{"cols"}, cols_5165 }); put(ctx, { _table20, Value{"colIds"}, ctx.get(ch_5154, Value{"shareColliders"}) }); put(ctx, { _table20, Value{"states"}, states_5160 }); put(ctx, { _table20, Value{"outputs"}, outputs_5161 }); put(ctx, { _table20, Value{"next"}, ctx.get(bucket_5152, ctx.get(ch_5154, Value{"shareKey"})) }); return _table20; }()) });
    return {};
}

// IAS reference, line 8408
Row bindRefits_8408_316(Context& ctx, const Row& args, Cell* REFIT_RADIUS_5171) {
    Value p_5173 = args[0];
    Value over_5174 = args[1];
    Value def_5175 = ctx.get(p_5173, Value{"def"});
    Value groups_5176 = ([&] { auto _table1 = ctx.table(); put(ctx, { _table1, Value{"localSpace"}, Value{!(((ctx.get(def_5175, Value{"nested"})).truth() || (ctx.get(p_5173, Value{"stripFeedback"})).truth()))} }); put(ctx, { _table1, Value{"active"}, ctx.table() }); return _table1; }());
    put(ctx, { groups_5176, Value{"passes"}, Value{2.0} });
    Value owners_5177 = ctx.table();
    {
        const Value _table3 = ctx.get(def_5175, Value{"chains"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value i_5178 = Value{_index4};
            Value ch_5179 = _entry2;
            Value states_5180 = ctx.get(ctx.get(p_5173, Value{"chains"}), i_5178);
            Value rows_5181 = ([&] { auto _table5 = ctx.table(); put(ctx, { _table5, Value{1}, ctx.table(Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}}) }); put(ctx, { _table5, Value{"chain"}, ch_5179 }); put(ctx, { _table5, Value{"states"}, states_5180 }); put(ctx, { _table5, Value{"rotation"}, ctx.table() }); return _table5; }());
            put(ctx, { groups_5176, i_5178, rows_5181 });
            {
                double _index6 = (([&] { const Value _operand9 = ([&] { const Value _operand10 = ctx.get(ch_5179, Value{"root_swing"}); return _operand10.truth() ? Value{1.0} : _operand10; }()); return !_operand9.truth() ? Value{2.0} : _operand9; }())).number();
                const double _limit7 = static_cast<double>(ctx.length(states_5180));
                for (; _index6 <= _limit7; ++_index6) {
                    Value n_5182 = Value{_index6};
                    {
                        const Value _table12 = ctx.get(ctx.get(ctx.get(ch_5179, Value{"j"}), n_5182), Value{1.0});
                        for (int _index13 = 1;; ++_index13) {
                            const Value _entry11 = ctx.get(_table12, Value{_index13});
                            if (_entry11.isNil()) break;
                            Value __5183 = Value{_index13};
                            Value id_5184 = _entry11;
                            if ((ctx.get(owners_5177, id_5184)).truth()) {
                                {
                                    const Value _table14 = ctx.get(owners_5177, id_5184);
                                    const Value _key15 = Value{"publish"};
                                    const Value _table16 = rows_5181;
                                    const Value _key17 = Value{"publish"};
                                    const auto _values18 = Row{Value{true}, Value{true}};
                                    ctx.set(_table16, _key17, _values18[1]);
                                    ctx.set(_table14, _key15, _values18[0]);
                                }
                                put(ctx, { groups_5176, Value{"localSpace"}, Value{false} });
                            }
                            put(ctx, { owners_5177, id_5184, rows_5181 });
                        }
                    }
                }
            }
            if ((ctx.get(ch_5179, Value{"root_swing"})).truth()) {
                put(ctx, { groups_5176, Value{"localSpace"}, Value{false} });
            }
            {
                double _index19 = 2.0;
                const double _limit20 = static_cast<double>(ctx.length(states_5180));
                for (; _index19 <= _limit20; ++_index19) {
                    Value n_5185 = Value{_index19};
                    Value j_5186 = ctx.get(ctx.get(ch_5179, Value{"j"}), n_5185);
                    Value edge_5187 = ([&] { auto _table22 = ctx.table(); put(ctx, { _table22, Value{1}, Value{0.0} }); put(ctx, { _table22, Value{2}, Value{0.0} }); put(ctx, { _table22, Value{3}, Value{0.0} }); put(ctx, { _table22, Value{"joint"}, j_5186 }); put(ctx, { _table22, Value{"k"}, ctx.get(states_5180, n_5185) }); put(ctx, { _table22, Value{"contacts"}, ctx.table() }); put(ctx, { _table22, Value{"near"}, ctx.table() }); put(ctx, { _table22, Value{"free"}, ([&] { const Value _operand23 = Value{(ctx.get(j_5186, Value{4.0}) <= Value{(-1.0)})}; return _operand23.truth() ? Value{!((ctx.get(j_5186, Value{11.0})).truth())} : _operand23; }()) }); return _table22; }());
                    if ((Value{static_cast<double>(ctx.length(ctx.get(j_5186, Value{7.0})))} == Value{0.0})) {
                        put(ctx, { edge_5187, Value{"noContacts"}, Value{true} });
                    }
                    put(ctx, { rows_5181, n_5185, edge_5187 });
                    if ((ctx.get(j_5186, Value{11.0})).truth()) {
                        put(ctx, { edge_5187, Value{"axis"}, ([&] { auto _table24 = ctx.table(); put(ctx, { _table24, Value{"hinge"}, Value{(ctx.get(j_5186, Value{11.0}) == Value{"HINGE"})} }); return _table24; }()) });
                        put(ctx, { groups_5176, Value{"localSpace"}, Value{false} });
                    }
                    {
                        const Value _table26 = ctx.get(j_5186, Value{7.0});
                        for (int _index27 = 1;; ++_index27) {
                            const Value _entry25 = ctx.get(_table26, Value{_index27});
                            if (_entry25.isNil()) break;
                            Value slot_5188 = Value{_index27};
                            Value index_5189 = _entry25;
                            Value c_5190 = ctx.get(ctx.get(p_5173, Value{"cols"}), index_5189);
                            Value r_5191 = Value{((ctx.get(j_5186, Value{6.0})).number() + (ctx.get(c_5190, Value{8.0})).number())};
                            if (((ctx.get(c_5190, Value{"inside"})).truth() || (r_5191 < Value{0.0}))) {
                                put(ctx, { edge_5187, Value{"fullContacts"}, Value{true} });
                                put(ctx, { groups_5176, Value{"localSpace"}, Value{false} });
                            }
                            put(ctx, { ctx.get(edge_5187, Value{"contacts"}), slot_5188, ctx.table(Row{c_5190, r_5191, Value{((r_5191).number() * (r_5191).number())}, Value{square((((r_5191).number() + (REFIT_RADIUS_5171->value).number()) + 1e-6))}}) });
                        }
                    }
                }
            }
        }
    }
    {
        const Value _table29 = groups_5176;
        for (int _index30 = 1;; ++_index30) {
            const Value _entry28 = ctx.get(_table29, Value{_index30});
            if (_entry28.isNil()) break;
            Value __5192 = Value{_index30};
            Value rows_5193 = _entry28;
            Value ch_5194 = ctx.get(rows_5193, Value{"chain"});
            Value root_5195 = ctx.get(ctx.get(ctx.get(ctx.get(ch_5194, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0});
            Value parent_5196 = ([&] { const Value _operand31 = Value{!((ctx.get(ch_5194, Value{"root_swing"})).truth())}; return _operand31.truth() ? ctx.get(over_5174, root_5195) : _operand31; }());
            if (((parent_5196).truth() || (ctx.get(ch_5194, Value{"attach"})).truth())) {
                put(ctx, { groups_5176, Value{"localSpace"}, Value{false} });
                if (((parent_5196).truth() && (ctx.get(owners_5177, root_5195)).truth())) {
                    put(ctx, { ctx.get(owners_5177, root_5195), Value{"publish"}, Value{true} });
                }
                if (((ctx.get(ch_5194, Value{"attach"})).truth() && (ctx.get(owners_5177, ctx.get(ch_5194, Value{"attach"}))).truth())) {
                    put(ctx, { ctx.get(owners_5177, ctx.get(ch_5194, Value{"attach"})), Value{"publish"}, Value{true} });
                }
                put(ctx, { rows_5193, Value{"parent"}, parent_5196 });
                put(ctx, { rows_5193, Value{"source"}, ([&] { const Value _operand32 = ctx.get(owners_5177, ctx.get(ch_5194, Value{"attach"})); return !_operand32.truth() ? ([&] { const Value _operand33 = parent_5196; return _operand33.truth() ? ctx.get(owners_5177, root_5195) : _operand33; }()) : _operand32; }()) });
                put(ctx, { rows_5193, Value{"linked"}, Value{true} });
                if ((ctx.get(ch_5194, Value{"attach"})).truth()) {
                    put(ctx, { rows_5193, Value{"publish"}, Value{true} });
                }
            }
        }
    }
    {
        const Value _table35 = ([&] { const Value _operand37 = ctx.get(def_5175, Value{"links"}); return !_operand37.truth() ? ctx.table() : _operand37; }());
        for (int _index36 = 1;; ++_index36) {
            const Value _entry34 = ctx.get(_table35, Value{_index36});
            if (_entry34.isNil()) break;
            Value __5197 = Value{_index36};
            Value link_5198 = _entry34;
            const auto _values38 = Row{ctx.get(groups_5176, ctx.get(link_5198, Value{1.0})), ctx.get(groups_5176, ctx.get(link_5198, Value{2.0}))};
            Value a_5199 = _values38[0];
            Value b_5200 = _values38[1];
            {
                const Value _table39 = a_5199;
                const Value _key40 = Value{"linked"};
                const Value _table41 = b_5200;
                const Value _key42 = Value{"linked"};
                const auto _values43 = Row{Value{true}, Value{true}};
                ctx.set(_table41, _key42, _values43[1]);
                ctx.set(_table39, _key40, _values43[0]);
            }
            if (((ctx.get(link_5198, Value{5.0})).truth() && (Value{static_cast<double>(ctx.length(a_5199))} != Value{static_cast<double>(ctx.length(b_5200))}))) {
                put(ctx, { groups_5176, Value{"localSpace"}, Value{false} });
            }
            {
                const Value _table45 = ctx.get(link_5198, Value{6.0});
                for (int _index46 = 1;; ++_index46) {
                    const Value _entry44 = ctx.get(_table45, Value{_index46});
                    if (_entry44.isNil()) break;
                    Value __5201 = Value{_index46};
                    Value cap_5202 = _entry44;
                    put(ctx, { groups_5176, Value{"capsules"}, Value{true} });
                    put(ctx, { groups_5176, Value{"localSpace"}, Value{false} });
                    if ((ctx.get(cap_5202, Value{1.0}) == Value{1.0})) {
                        {
                            const Value _table47 = a_5199;
                            const Value _key48 = Value{"restoreRoot"};
                            const Value _table49 = b_5200;
                            const Value _key50 = Value{"restoreRoot"};
                            const auto _values51 = Row{Value{true}, Value{true}};
                            ctx.set(_table49, _key50, _values51[1]);
                            ctx.set(_table47, _key48, _values51[0]);
                        }
                    }
                    {
                        const Value _table53 = ctx.get(cap_5202, Value{3.0});
                        for (int _index54 = 1;; ++_index54) {
                            const Value _entry52 = ctx.get(_table53, Value{_index54});
                            if (_entry52.isNil()) break;
                            Value __5203 = Value{_index54};
                            Value id_5204 = _entry52;
                            put(ctx, { ctx.get(owners_5177, id_5204), Value{"linked"}, Value{true} });
                        }
                    }
                }
            }
        }
    }
    {
        const Value _table56 = ([&] { const Value _operand58 = ctx.get(def_5175, Value{"dynamic"}); return !_operand58.truth() ? ctx.table() : _operand58; }());
        for (int _index57 = 1;; ++_index57) {
            const Value _entry55 = ctx.get(_table56, Value{_index57});
            if (_entry55.isNil()) break;
            Value index_5205 = Value{_index57};
            Value entry_5206 = _entry55;
            Value shape_5207 = ctx.get(ctx.get(def_5175, Value{"cols"}), ctx.get(entry_5206, Value{1.0}));
            Value owner_5208 = ctx.get(owners_5177, ctx.get(shape_5207, Value{1.0}));
            {
                const Value _table59 = owner_5208;
                const Value _key60 = Value{"linked"};
                const Value _table61 = owner_5208;
                const Value _key62 = Value{"publish"};
                const auto _values63 = Row{Value{true}, Value{true}};
                ctx.set(_table61, _key62, _values63[1]);
                ctx.set(_table59, _key60, _values63[0]);
            }
            Value bar_5209 = ([&] { auto _table64 = ctx.table(); put(ctx, { _table64, Value{"shape"}, shape_5207 }); put(ctx, { _table64, Value{"owner"}, owner_5208 }); put(ctx, { _table64, Value{"state"}, ctx.get(ctx.get(ctx.get(p_5173, Value{"nodes"}), ctx.get(shape_5207, Value{1.0})), Value{"state"}) }); return _table64; }());
            {
                const Value _table66 = ctx.get(entry_5206, Value{2.0});
                for (int _index67 = 1;; ++_index67) {
                    const Value _entry65 = ctx.get(_table66, Value{_index67});
                    if (_entry65.isNil()) break;
                    Value __5210 = Value{_index67};
                    Value id_5211 = _entry65;
                    Value node_5212 = ctx.get(ctx.get(p_5173, Value{"nodes"}), id_5211);
                    put(ctx, { ctx.get(owners_5177, id_5211), Value{"linked"}, Value{true} });
                    Value radius_5213 = Value{((ctx.get(shape_5207, Value{9.0})).number() + (ctx.get(node_5212, Value{"radius"})).number())};
                    put(ctx, { bar_5209, Value{(static_cast<double>(ctx.length(bar_5209)) + 1.0)}, ([&] { auto _table68 = ctx.table(); put(ctx, { _table68, Value{"state"}, ctx.get(node_5212, Value{"state"}) }); put(ctx, { _table68, Value{"chain"}, ctx.get(owners_5177, id_5211) }); put(ctx, { _table68, Value{"radius"}, radius_5213 }); return _table68; }()) });
                }
            }
            put(ctx, { groups_5176, Value{"bars"}, ([&] { const Value _operand69 = ctx.get(groups_5176, Value{"bars"}); return !_operand69.truth() ? ctx.table() : _operand69; }()) });
            put(ctx, { ctx.get(groups_5176, Value{"bars"}), index_5205, bar_5209 });
        }
    }
    return Row{groups_5176};
}

// IAS reference, line 8493
Row beginRefits_8493_317(Context& ctx, const Row& args, Cell* sqrt_4307) {
    Value groups_5215 = args[0];
    Value poses_5216 = args[1];
    Value active_5217 = ctx.get(groups_5215, Value{"active"});
    {
        double _index1 = 1.0;
        const double _limit2 = static_cast<double>(ctx.length(groups_5215));
        for (; _index1 <= _limit2; ++_index1) {
            Value i_5218 = Value{_index1};
            Value rows_5219 = ctx.get(groups_5215, i_5218);
            put(ctx, { active_5217, i_5218, rows_5219 });
            Value prev_5220 = ctx.get(poses_5216, ctx.get(ctx.get(ctx.get(ctx.get(ctx.get(rows_5219, Value{"chain"}), Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0}));
            Value root_5221 = ctx.get(rows_5219, Value{1.0});
            {
                const Value _table4 = root_5221;
                const Value _key5 = Value{1.0};
                const Value _table6 = root_5221;
                const Value _key7 = Value{2.0};
                const Value _table8 = root_5221;
                const Value _key9 = Value{3.0};
                const auto _values10 = Row{ctx.get(prev_5220, Value{1.0}), ctx.get(prev_5220, Value{2.0}), ctx.get(prev_5220, Value{3.0})};
                ctx.set(_table8, _key9, _values10[2]);
                ctx.set(_table6, _key7, _values10[1]);
                ctx.set(_table4, _key5, _values10[0]);
            }
            put(ctx, { rows_5219, Value{"first"}, Value{2.0} });
            {
                double _index11 = 2.0;
                const double _limit12 = static_cast<double>(ctx.length(rows_5219));
                for (; _index11 <= _limit12; ++_index11) {
                    Value n_5222 = Value{_index11};
                    Value edge_5223 = ctx.get(rows_5219, n_5222);
                    Value j_5224 = ctx.get(edge_5223, Value{"joint"});
                    Value target_5225 = ctx.get(poses_5216, ctx.get(ctx.get(j_5224, Value{1.0}), Value{1.0}));
                    const auto _values14 = Row{Value{((ctx.get(target_5225, Value{1.0})).number() - (ctx.get(prev_5220, Value{1.0})).number())}, Value{((ctx.get(target_5225, Value{2.0})).number() - (ctx.get(prev_5220, Value{2.0})).number())}, Value{((ctx.get(target_5225, Value{3.0})).number() - (ctx.get(prev_5220, Value{3.0})).number())}};
                    Value x_5226 = _values14[0];
                    Value y_5227 = _values14[1];
                    Value z_5228 = _values14[2];
                    put(ctx, { edge_5223, Value{"length"}, Value{std::sqrt(((((x_5226).number() * (x_5226).number()) + ((y_5227).number() * (y_5227).number())) + ((z_5228).number() * (z_5228).number())))} });
                    {
                        const Value _table15 = edge_5223;
                        const Value _key16 = Value{"ux"};
                        const Value _table17 = edge_5223;
                        const Value _key18 = Value{"uy"};
                        const Value _table19 = edge_5223;
                        const Value _key20 = Value{"uz"};
                        const auto _values21 = direction_7261_258(ctx, Row{x_5226, y_5227, z_5228, Value{0.0}, Value{0.0}, Value{1.0}}, sqrt_4307);
                        ctx.set(_table19, _key20, _values21[2]);
                        ctx.set(_table17, _key18, _values21[1]);
                        ctx.set(_table15, _key16, _values21[0]);
                    }
                    if ((ctx.get(j_5224, Value{8.0})).truth()) {
                        {
                            const Value _table22 = edge_5223;
                            const Value _key23 = Value{"rx"};
                            const Value _table24 = edge_5223;
                            const Value _key25 = Value{"ry"};
                            const Value _table26 = edge_5223;
                            const Value _key27 = Value{"rz"};
                            const auto _values28 = rotate_7252_256(ctx, Row{prev_5220, ctx.get(j_5224, Value{8.0}), ctx.get(j_5224, Value{9.0}), ctx.get(j_5224, Value{10.0})});
                            ctx.set(_table26, _key27, _values28[2]);
                            ctx.set(_table24, _key25, _values28[1]);
                            ctx.set(_table22, _key23, _values28[0]);
                        }
                    }
                    if ((ctx.get(edge_5223, Value{"axis"})).truth()) {
                        {
                            const Value _table29 = edge_5223;
                            const Value _key30 = Value{"ax"};
                            const Value _table31 = edge_5223;
                            const Value _key32 = Value{"ay"};
                            const Value _table33 = edge_5223;
                            const Value _key34 = Value{"az"};
                            const auto _values35 = rotate_7252_256(ctx, Row{prev_5220, ctx.get(j_5224, Value{14.0}), ctx.get(j_5224, Value{15.0}), ctx.get(j_5224, Value{16.0})});
                            ctx.set(_table33, _key34, _values35[2]);
                            ctx.set(_table31, _key32, _values35[1]);
                            ctx.set(_table29, _key30, _values35[0]);
                        }
                    }
                    Value k_5229 = ctx.get(edge_5223, Value{"k"});
                    {
                        const Value _table36 = edge_5223;
                        const Value _key37 = Value{1.0};
                        const Value _table38 = edge_5223;
                        const Value _key39 = Value{2.0};
                        const Value _table40 = edge_5223;
                        const Value _key41 = Value{3.0};
                        const auto _values42 = Row{ctx.get(k_5229, Value{1.0}), ctx.get(k_5229, Value{2.0}), ctx.get(k_5229, Value{3.0})};
                        ctx.set(_table40, _key41, _values42[2]);
                        ctx.set(_table38, _key39, _values42[1]);
                        ctx.set(_table36, _key37, _values42[0]);
                    }
                    put(ctx, { edge_5223, Value{"inputX"}, Value{} });
                    put(ctx, { edge_5223, Value{"dx"}, Value{} });
                    put(ctx, { edge_5223, Value{"count"}, Value{} });
                    prev_5220 = target_5225;
                }
            }
        }
    }
    return {};
}

// IAS reference, line 8524
Row nearPoint_8524_318(Context& ctx, const Row& args, Cell* REFIT_RADIUS_5171) {
    Value edge_5231 = args[0];
    Value x_5232 = args[1];
    Value y_5233 = args[2];
    Value z_5234 = args[3];
    const auto _values1 = Row{Value{((x_5232).number() - (ctx.get(edge_5231, Value{"clearX"})).number())}, Value{((y_5233).number() - (ctx.get(edge_5231, Value{"clearY"})).number())}, Value{((z_5234).number() - (ctx.get(edge_5231, Value{"clearZ"})).number())}};
    Value dx_5235 = _values1[0];
    Value dy_5236 = _values1[1];
    Value dz_5237 = _values1[2];
    return Row{Value{(Value{((((dx_5235).number() * (dx_5235).number()) + ((dy_5236).number() * (dy_5236).number())) + ((dz_5237).number() * (dz_5237).number()))} < Value{((REFIT_RADIUS_5171->value).number() * (REFIT_RADIUS_5171->value).number())})}};
}

// IAS reference, line 8529
Row selectContacts_8529_319(Context& ctx, const Row& args, Cell* REFIT_RADIUS_5171) {
    Value edge_5239 = args[0];
    Value x_5240 = args[1];
    Value y_5241 = args[2];
    Value z_5242 = args[3];
    Value batched_5243 = ctx.get(edge_5239, Value{"contacts"});
    Value count_5244 = Value{0.0};
    Value near_5245 = ctx.get(edge_5239, Value{"near"});
    {
        double _index1 = 1.0;
        const double _limit2 = static_cast<double>(ctx.length(batched_5243));
        for (; _index1 <= _limit2; ++_index1) {
            Value i_5246 = Value{_index1};
            Value row_5247 = ctx.get(batched_5243, i_5246);
            Value c_5248 = ctx.get(row_5247, Value{1.0});
            const auto _values4 = Row{Value{((x_5240).number() - (ctx.get(c_5248, Value{1.0})).number())}, Value{((y_5241).number() - (ctx.get(c_5248, Value{2.0})).number())}, Value{((z_5242).number() - (ctx.get(c_5248, Value{3.0})).number())}};
            Value dx_5249 = _values4[0];
            Value dy_5250 = _values4[1];
            Value dz_5251 = _values4[2];
            Value dot_5252 = Value{((((dx_5249).number() * (ctx.get(c_5248, Value{4.0})).number()) + ((dy_5250).number() * (ctx.get(c_5248, Value{5.0})).number())) + ((dz_5251).number() * (ctx.get(c_5248, Value{6.0})).number()))};
            Value candidate_5253 = Value{};
            if ((ctx.get(c_5248, Value{9.0}) == Value{2.0})) {
                candidate_5253 = Value{(dot_5252 < Value{(((ctx.get(row_5247, Value{2.0})).number() + (REFIT_RADIUS_5171->value).number()) + 1e-6)})};
            }
            else {
                Value t_5254 = Value{((dot_5252).number() * (ctx.get(c_5248, Value{7.0})).number())};
                if ((t_5254 < Value{0.0})) {
                    t_5254 = Value{0.0};
                }
                else if ((Value{1.0} < t_5254)) {
                    t_5254 = Value{1.0};
                }
                {
                    const auto _values5 = Row{Value{((dx_5249).number() - ((t_5254).number() * (ctx.get(c_5248, Value{4.0})).number()))}, Value{((dy_5250).number() - ((t_5254).number() * (ctx.get(c_5248, Value{5.0})).number()))}, Value{((dz_5251).number() - ((t_5254).number() * (ctx.get(c_5248, Value{6.0})).number()))}};
                    dz_5251 = _values5[2];
                    dy_5250 = _values5[1];
                    dx_5249 = _values5[0];
                }
                candidate_5253 = Value{(Value{((((dx_5249).number() * (dx_5249).number()) + ((dy_5250).number() * (dy_5250).number())) + ((dz_5251).number() * (dz_5251).number()))} < ctx.get(row_5247, Value{4.0}))};
            }
            if ((candidate_5253).truth()) {
                count_5244 = Value{((count_5244).number() + 1.0)};
                put(ctx, { near_5245, count_5244, row_5247 });
            }
        }
    }
    {
        const Value _table6 = edge_5239;
        const Value _key7 = Value{"clearX"};
        const Value _table8 = edge_5239;
        const Value _key9 = Value{"clearY"};
        const Value _table10 = edge_5239;
        const Value _key11 = Value{"clearZ"};
        const auto _values12 = Row{x_5240, y_5241, z_5242};
        ctx.set(_table10, _key11, _values12[2]);
        ctx.set(_table8, _key9, _values12[1]);
        ctx.set(_table6, _key7, _values12[0]);
    }
    put(ctx, { edge_5239, Value{"count"}, count_5244 });
    return {};
}

// IAS reference, line 8557
Row pointContacts_8557_320(Context& ctx, const Row& args, Cell* REFIT_RADIUS_5171, Cell* sqrt_4307) {
    Value edge_5256 = args[0];
    Value x_5257 = args[1];
    Value y_5258 = args[2];
    Value z_5259 = args[3];
    Value fx_5260 = args[4];
    Value fy_5261 = args[5];
    Value fz_5262 = args[6];
    if (((!((ctx.get(edge_5256, Value{"count"})).truth()) || (ctx.get(edge_5256, Value{"count"}) == Value{0.0})) || !((nearPoint_8524_318(ctx, Row{edge_5256, x_5257, y_5258, z_5259}, REFIT_RADIUS_5171)[0]).truth()))) {
        selectContacts_8529_319(ctx, Row{edge_5256, x_5257, y_5258, z_5259}, REFIT_RADIUS_5171);
    }
    Value near_5263 = ctx.get(edge_5256, Value{"near"});
    {
        double _index1 = 1.0;
        const double _limit2 = (ctx.get(edge_5256, Value{"count"})).number();
        for (; _index1 <= _limit2; ++_index1) {
            Value i_5264 = Value{_index1};
            Value row_5265 = ctx.get(near_5263, i_5264);
            Value c_5266 = ctx.get(row_5265, Value{1.0});
            const auto _values4 = Row{Value{((x_5257).number() - (ctx.get(c_5266, Value{1.0})).number())}, Value{((y_5258).number() - (ctx.get(c_5266, Value{2.0})).number())}, Value{((z_5259).number() - (ctx.get(c_5266, Value{3.0})).number())}};
            Value dx_5267 = _values4[0];
            Value dy_5268 = _values4[1];
            Value dz_5269 = _values4[2];
            Value dot_5270 = Value{((((dx_5267).number() * (ctx.get(c_5266, Value{4.0})).number()) + ((dy_5268).number() * (ctx.get(c_5266, Value{5.0})).number())) + ((dz_5269).number() * (ctx.get(c_5266, Value{6.0})).number()))};
            if ((ctx.get(c_5266, Value{9.0}) == Value{2.0})) {
                Value push_5271 = Value{((ctx.get(row_5265, Value{2.0})).number() - (dot_5270).number())};
                if ((Value{0.0} < push_5271)) {
                    {
                        const auto _values5 = Row{Value{((x_5257).number() + ((push_5271).number() * (ctx.get(c_5266, Value{4.0})).number()))}, Value{((y_5258).number() + ((push_5271).number() * (ctx.get(c_5266, Value{5.0})).number()))}, Value{((z_5259).number() + ((push_5271).number() * (ctx.get(c_5266, Value{6.0})).number()))}};
                        z_5259 = _values5[2];
                        y_5258 = _values5[1];
                        x_5257 = _values5[0];
                    }
                    if (!((nearPoint_8524_318(ctx, Row{edge_5256, x_5257, y_5258, z_5259}, REFIT_RADIUS_5171)[0]).truth())) {
                        return Row{Value{}};
                    }
                }
            }
            else {
                Value t_5272 = Value{((dot_5270).number() * (ctx.get(c_5266, Value{7.0})).number())};
                if ((t_5272 < Value{0.0})) {
                    t_5272 = Value{0.0};
                }
                else if ((Value{1.0} < t_5272)) {
                    t_5272 = Value{1.0};
                }
                {
                    const auto _values6 = Row{Value{((dx_5267).number() - ((t_5272).number() * (ctx.get(c_5266, Value{4.0})).number()))}, Value{((dy_5268).number() - ((t_5272).number() * (ctx.get(c_5266, Value{5.0})).number()))}, Value{((dz_5269).number() - ((t_5272).number() * (ctx.get(c_5266, Value{6.0})).number()))}};
                    dz_5269 = _values6[2];
                    dy_5268 = _values6[1];
                    dx_5267 = _values6[0];
                }
                Value d2_5273 = Value{((((dx_5267).number() * (dx_5267).number()) + ((dy_5268).number() * (dy_5268).number())) + ((dz_5269).number() * (dz_5269).number()))};
                if ((d2_5273 < ctx.get(row_5265, Value{3.0}))) {
                    if ((!((fx_5260).truth()) && (d2_5273 < Value{1e-14}))) {
                        return Row{Value{}};
                    }
                    const auto _values7 = direction_7261_258(ctx, Row{dx_5267, dy_5268, dz_5269, fx_5260, fy_5261, fz_5262}, sqrt_4307);
                    Value nx_5274 = _values7[0];
                    Value ny_5275 = _values7[1];
                    Value nz_5276 = _values7[2];
                    Value r_5277 = ctx.get(row_5265, Value{2.0});
                    {
                        const auto _values8 = Row{Value{(((x_5257).number() - (dx_5267).number()) + ((nx_5274).number() * (r_5277).number()))}, Value{(((y_5258).number() - (dy_5268).number()) + ((ny_5275).number() * (r_5277).number()))}, Value{(((z_5259).number() - (dz_5269).number()) + ((nz_5276).number() * (r_5277).number()))}};
                        z_5259 = _values8[2];
                        y_5258 = _values8[1];
                        x_5257 = _values8[0];
                    }
                    if (!((nearPoint_8524_318(ctx, Row{edge_5256, x_5257, y_5258, z_5259}, REFIT_RADIUS_5171)[0]).truth())) {
                        return Row{Value{}};
                    }
                }
            }
        }
    }
    return Row{x_5257, y_5258, z_5259};
}

// IAS reference, line 8589
Row refitAxis_8589_321(Context& ctx, const Row& args, Cell* sqrt_4307) {
    Value rows_5279 = args[0];
    Value n_5280 = args[1];
    const auto _values1 = Row{ctx.get(rows_5279, Value{((n_5280).number() - 1.0)}), ctx.get(rows_5279, n_5280)};
    Value previous_5281 = _values1[0];
    Value edge_5282 = _values1[1];
    Value j_5283 = ctx.get(edge_5282, Value{"joint"});
    const auto _values2 = Row{ctx.get(previous_5281, Value{1.0}), ctx.get(previous_5281, Value{2.0}), ctx.get(previous_5281, Value{3.0})};
    Value px_5284 = _values2[0];
    Value py_5285 = _values2[1];
    Value pz_5286 = _values2[2];
    Value dx_5287 = Value{};
    Value dy_5288 = Value{};
    Value dz_5289 = Value{};
    const auto _values3 = Row{ctx.get(edge_5282, Value{"ux"}), ctx.get(edge_5282, Value{"uy"}), ctx.get(edge_5282, Value{"uz"})};
    Value ux_5290 = _values3[0];
    Value uy_5291 = _values3[1];
    Value uz_5292 = _values3[2];
    const auto _values4 = Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}};
    Value i_5293 = _values4[0];
    Value b_5294 = _values4[1];
    Value c_5295 = _values4[2];
    Value w_5296 = _values4[3];
    if (((Value{2.0} < n_5280) && (ctx.get(ctx.get(rows_5279, Value{"chain"}), Value{"bend"})).truth())) {
        Value a_5297 = ctx.get(rows_5279, Value{((n_5280).number() - 2.0)});
        const auto _values5 = Row{ctx.get(previous_5281, Value{"ux"}), ctx.get(previous_5281, Value{"uy"}), ctx.get(previous_5281, Value{"uz"})};
        Value ax_5298 = _values5[0];
        Value ay_5299 = _values5[1];
        Value az_5300 = _values5[2];
        const auto _values6 = direction_7261_258(ctx, Row{Value{((px_5284).number() - (ctx.get(a_5297, Value{1.0})).number())}, Value{((py_5285).number() - (ctx.get(a_5297, Value{2.0})).number())}, Value{((pz_5286).number() - (ctx.get(a_5297, Value{3.0})).number())}, ax_5298, ay_5299, az_5300}, sqrt_4307);
        Value sx_5301 = _values6[0];
        Value sy_5302 = _values6[1];
        Value sz_5303 = _values6[2];
        {
            const auto _values7 = swing_7267_259(ctx, Row{ax_5298, ay_5299, az_5300, sx_5301, sy_5302, sz_5303}, sqrt_4307);
            w_5296 = _values7[3];
            c_5295 = _values7[2];
            b_5294 = _values7[1];
            i_5293 = _values7[0];
        }
    }
    const auto _values8 = Row{([&] { const Value _operand9 = ctx.get(edge_5282, Value{"rx"}); return !_operand9.truth() ? ux_5290 : _operand9; }()), ([&] { const Value _operand10 = ctx.get(edge_5282, Value{"ry"}); return !_operand10.truth() ? uy_5291 : _operand10; }()), ([&] { const Value _operand11 = ctx.get(edge_5282, Value{"rz"}); return !_operand11.truth() ? uz_5292 : _operand11; }())};
    Value x_5304 = _values8[0];
    Value y_5305 = _values8[1];
    Value z_5306 = _values8[2];
    const auto _values12 = Row{Value{(2.0 * (((b_5294).number() * (z_5306).number()) - ((c_5295).number() * (y_5305).number())))}, Value{(2.0 * (((c_5295).number() * (x_5304).number()) - ((i_5293).number() * (z_5306).number())))}, Value{(2.0 * (((i_5293).number() * (y_5305).number()) - ((b_5294).number() * (x_5304).number())))}};
    Value tx_5307 = _values12[0];
    Value ty_5308 = _values12[1];
    Value tz_5309 = _values12[2];
    {
        const auto _values13 = Row{Value{((((x_5304).number() + ((w_5296).number() * (tx_5307).number())) + ((b_5294).number() * (tz_5309).number())) - ((c_5295).number() * (ty_5308).number()))}, Value{((((y_5305).number() + ((w_5296).number() * (ty_5308).number())) + ((c_5295).number() * (tx_5307).number())) - ((i_5293).number() * (tz_5309).number()))}, Value{((((z_5306).number() + ((w_5296).number() * (tz_5309).number())) + ((i_5293).number() * (ty_5308).number())) - ((b_5294).number() * (tx_5307).number()))}};
        dz_5289 = _values13[2];
        dy_5288 = _values13[1];
        dx_5287 = _values13[0];
    }
    if ((ctx.get(j_5283, Value{8.0})).truth()) {
        {
            const auto _values14 = direction_7261_258(ctx, Row{dx_5287, dy_5288, dz_5289, ux_5290, uy_5291, uz_5292}, sqrt_4307);
            dz_5289 = _values14[2];
            dy_5288 = _values14[1];
            dx_5287 = _values14[0];
        }
    }
    if ((ctx.get(edge_5282, Value{"axis"})).truth()) {
        Value q_5310 = ctx.get(rows_5279, Value{"rotation"});
        {
            const Value _table15 = q_5310;
            const Value _key16 = Value{4.0};
            const Value _table17 = q_5310;
            const Value _key18 = Value{5.0};
            const Value _table19 = q_5310;
            const Value _key20 = Value{6.0};
            const Value _table21 = q_5310;
            const Value _key22 = Value{7.0};
            const auto _values23 = Row{i_5293, b_5294, c_5295, w_5296};
            ctx.set(_table21, _key22, _values23[3]);
            ctx.set(_table19, _key20, _values23[2]);
            ctx.set(_table17, _key18, _values23[1]);
            ctx.set(_table15, _key16, _values23[0]);
        }
        {
            const Value _table24 = ctx.get(edge_5282, Value{"axis"});
            const Value _key25 = Value{1.0};
            const Value _table26 = ctx.get(edge_5282, Value{"axis"});
            const Value _key27 = Value{2.0};
            const Value _table28 = ctx.get(edge_5282, Value{"axis"});
            const Value _key29 = Value{3.0};
            const auto _values30 = rotate_7252_256(ctx, Row{q_5310, ctx.get(edge_5282, Value{"ax"}), ctx.get(edge_5282, Value{"ay"}), ctx.get(edge_5282, Value{"az"})});
            ctx.set(_table28, _key29, _values30[2]);
            ctx.set(_table26, _key27, _values30[1]);
            ctx.set(_table24, _key25, _values30[0]);
        }
        if ((ctx.get(ctx.get(edge_5282, Value{"axis"}), Value{"hinge"})).truth()) {
            hingeBasis_7345_266(ctx, Row{ctx.get(edge_5282, Value{"axis"}), dx_5287, dy_5288, dz_5289}, sqrt_4307);
        }
    }
    if ((((n_5280 == Value{2.0}) || !((ctx.get(ctx.get(rows_5279, Value{"chain"}), Value{"bend"})).truth())) || (!((ctx.get(rows_5279, Value{"linked"})).truth()) && (n_5280 == ctx.get(rows_5279, Value{"first"}))))) {
        {
            const Value _table31 = edge_5282;
            const Value _key32 = Value{"dx"};
            const Value _table33 = edge_5282;
            const Value _key34 = Value{"dy"};
            const Value _table35 = edge_5282;
            const Value _key36 = Value{"dz"};
            const auto _values37 = Row{dx_5287, dy_5288, dz_5289};
            ctx.set(_table35, _key36, _values37[2]);
            ctx.set(_table33, _key34, _values37[1]);
            ctx.set(_table31, _key32, _values37[0]);
        }
    }
    return Row{dx_5287, dy_5288, dz_5289};
}

// IAS reference, line 8618
Row refitChain_8618_322(Context& ctx, const Row& args, Cell* sqrt_4307, Cell* REFIT_RADIUS_5171, Cell* atan2_2, Cell* max_4308, Cell* min_4309) {
    Value rows_5312 = args[0];
    Value cols_5313 = args[1];
    Value first_5314 = ctx.get(rows_5312, Value{"first"});
    Value previous_5315 = ctx.get(rows_5312, Value{((first_5314).number() - 1.0)});
    Value prefix_5316 = Value{true};
    {
        double _index1 = (first_5314).number();
        const double _limit2 = static_cast<double>(ctx.length(rows_5312));
        for (; _index1 <= _limit2; ++_index1) {
            Value n_5317 = Value{_index1};
            Value edge_5318 = ctx.get(rows_5312, n_5317);
            Value k_5319 = ctx.get(edge_5318, Value{"k"});
            const auto _values4 = Row{ctx.get(k_5319, Value{1.0}), ctx.get(k_5319, Value{2.0}), ctx.get(k_5319, Value{3.0})};
            Value x_5320 = _values4[0];
            Value y_5321 = _values4[1];
            Value z_5322 = _values4[2];
            if (((((prefix_5316).truth() && (x_5320 == ctx.get(edge_5318, Value{"inputX"}))) && (y_5321 == ctx.get(edge_5318, Value{"inputY"}))) && (z_5322 == ctx.get(edge_5318, Value{"inputZ"})))) {
                {
                    const Value _table5 = k_5319;
                    const Value _key6 = Value{1.0};
                    const Value _table7 = k_5319;
                    const Value _key8 = Value{2.0};
                    const Value _table9 = k_5319;
                    const Value _key10 = Value{3.0};
                    const auto _values11 = Row{ctx.get(edge_5318, Value{1.0}), ctx.get(edge_5318, Value{2.0}), ctx.get(edge_5318, Value{3.0})};
                    ctx.set(_table9, _key10, _values11[2]);
                    ctx.set(_table7, _key8, _values11[1]);
                    ctx.set(_table5, _key6, _values11[0]);
                }
            }
            else {
                prefix_5316 = Value{false};
                {
                    const Value _table12 = edge_5318;
                    const Value _key13 = Value{"inputX"};
                    const Value _table14 = edge_5318;
                    const Value _key15 = Value{"inputY"};
                    const Value _table16 = edge_5318;
                    const Value _key17 = Value{"inputZ"};
                    const auto _values18 = Row{x_5320, y_5321, z_5322};
                    ctx.set(_table16, _key17, _values18[2]);
                    ctx.set(_table14, _key15, _values18[1]);
                    ctx.set(_table12, _key13, _values18[0]);
                }
                const auto _values19 = Row{ctx.get(previous_5315, Value{1.0}), ctx.get(previous_5315, Value{2.0}), ctx.get(previous_5315, Value{3.0})};
                Value px_5323 = _values19[0];
                Value py_5324 = _values19[1];
                Value pz_5325 = _values19[2];
                Value length_5326 = ctx.get(edge_5318, Value{"length"});
                Value dx_5327 = Value{};
                Value dy_5328 = Value{};
                Value dz_5329 = Value{};
                if ((ctx.get(edge_5318, Value{"dx"})).truth()) {
                    {
                        const auto _values20 = Row{ctx.get(edge_5318, Value{"dx"}), ctx.get(edge_5318, Value{"dy"}), ctx.get(edge_5318, Value{"dz"})};
                        dz_5329 = _values20[2];
                        dy_5328 = _values20[1];
                        dx_5327 = _values20[0];
                    }
                }
                else if (!((ctx.get(edge_5318, Value{"free"})).truth())) {
                    {
                        const auto _values21 = refitAxis_8589_321(ctx, Row{rows_5312, n_5317}, sqrt_4307);
                        dz_5329 = _values21[2];
                        dy_5328 = _values21[1];
                        dx_5327 = _values21[0];
                    }
                }
                Value cx_5330 = Value{};
                Value cy_5331 = Value{};
                Value cz_5332 = Value{};
                const auto _values22 = Row{Value{((x_5320).number() - (px_5323).number())}, Value{((y_5321).number() - (py_5324).number())}, Value{((z_5322).number() - (pz_5325).number())}};
                Value ax_5333 = _values22[0];
                Value ay_5334 = _values22[1];
                Value az_5335 = _values22[2];
                {
                    double _index23 = 0.0;
                    const double _limit24 = 8.0;
                    for (; _index23 <= _limit24; ++_index23) {
                        Value iteration_5336 = Value{_index23};
                        Value d_5337 = Value{((((ax_5333).number() * (ax_5333).number()) + ((ay_5334).number() * (ay_5334).number())) + ((az_5335).number() * (az_5335).number()))};
                        if ((d_5337 < Value{1e-14})) {
                            if (!((dx_5327).truth())) {
                                {
                                    const auto _values26 = refitAxis_8589_321(ctx, Row{rows_5312, n_5317}, sqrt_4307);
                                    dz_5329 = _values26[2];
                                    dy_5328 = _values26[1];
                                    dx_5327 = _values26[0];
                                }
                            }
                            {
                                const auto _values27 = Row{dx_5327, dy_5328, dz_5329};
                                az_5335 = _values27[2];
                                ay_5334 = _values27[1];
                                ax_5333 = _values27[0];
                            }
                        }
                        else {
                            Value inv_5338 = Value{(1.0 / std::sqrt((d_5337).number()))};
                            {
                                const auto _values28 = Row{Value{((ax_5333).number() * (inv_5338).number())}, Value{((ay_5334).number() * (inv_5338).number())}, Value{((az_5335).number() * (inv_5338).number())}};
                                az_5335 = _values28[2];
                                ay_5334 = _values28[1];
                                ax_5333 = _values28[0];
                            }
                        }
                        if (((ctx.get(edge_5318, Value{"axis"})).truth() && (ctx.get(ctx.get(edge_5318, Value{"axis"}), Value{"hinge"})).truth())) {
                            {
                                const auto _values29 = fitHinge_7367_267(ctx, Row{ctx.get(edge_5318, Value{"axis"}), ax_5333, ay_5334, az_5335, ctx.get(ctx.get(edge_5318, Value{"joint"}), Value{12.0})}, sqrt_4307, atan2_2, max_4308, min_4309);
                                az_5335 = _values29[2];
                                ay_5334 = _values29[1];
                                ax_5333 = _values29[0];
                            }
                        }
                        else if ((ctx.get(edge_5318, Value{"axis"})).truth()) {
                            Value v_5339 = orientedLimit_7399_278(ctx, Row{ctx.table(Row{dx_5327, dy_5328, dz_5329}), ctx.table(Row{ax_5333, ay_5334, az_5335}), ctx.get(edge_5318, Value{"axis"}), ctx.get(edge_5318, Value{"joint"})}, atan2_2, min_4309, sqrt_4307, max_4308)[0];
                            {
                                const auto _values30 = Row{ctx.get(v_5339, Value{1.0}), ctx.get(v_5339, Value{2.0}), ctx.get(v_5339, Value{3.0})};
                                az_5335 = _values30[2];
                                ay_5334 = _values30[1];
                                ax_5333 = _values30[0];
                            }
                        }
                        else if (!((ctx.get(edge_5318, Value{"free"})).truth())) {
                            Value cosine_5340 = ctx.get(ctx.get(edge_5318, Value{"joint"}), Value{4.0});
                            Value dot_5341 = Value{((((dx_5327).number() * (ax_5333).number()) + ((dy_5328).number() * (ay_5334).number())) + ((dz_5329).number() * (az_5335).number()))};
                            if ((dot_5341 < Value{(-1.0)})) {
                                dot_5341 = Value{(-1.0)};
                            }
                            else if ((Value{1.0} < dot_5341)) {
                                dot_5341 = Value{1.0};
                            }
                            if ((dot_5341 < cosine_5340)) {
                                const auto _values31 = Row{Value{((ax_5333).number() - ((dx_5327).number() * (dot_5341).number()))}, Value{((ay_5334).number() - ((dy_5328).number() * (dot_5341).number()))}, Value{((az_5335).number() - ((dz_5329).number() * (dot_5341).number()))}};
                                Value tx_5342 = _values31[0];
                                Value ty_5343 = _values31[1];
                                Value tz_5344 = _values31[2];
                                Value t_5345 = Value{((((tx_5342).number() * (tx_5342).number()) + ((ty_5343).number() * (ty_5343).number())) + ((tz_5344).number() * (tz_5344).number()))};
                                if ((t_5345 < Value{1e-14})) {
                                    {
                                        const auto _values32 = Row{dx_5327, dy_5328, dz_5329};
                                        az_5335 = _values32[2];
                                        ay_5334 = _values32[1];
                                        ax_5333 = _values32[0];
                                    }
                                }
                                else {
                                    Value inv_5346 = Value{(1.0 / std::sqrt((t_5345).number()))};
                                    Value sine_5347 = ctx.get(ctx.get(edge_5318, Value{"joint"}), Value{5.0});
                                    {
                                        const auto _values33 = Row{Value{(((dx_5327).number() * (cosine_5340).number()) + (((tx_5342).number() * (inv_5346).number()) * (sine_5347).number()))}, Value{(((dy_5328).number() * (cosine_5340).number()) + (((ty_5343).number() * (inv_5346).number()) * (sine_5347).number()))}, Value{(((dz_5329).number() * (cosine_5340).number()) + (((tz_5344).number() * (inv_5346).number()) * (sine_5347).number()))}};
                                        az_5335 = _values33[2];
                                        ay_5334 = _values33[1];
                                        ax_5333 = _values33[0];
                                    }
                                }
                            }
                        }
                        const auto _values34 = Row{Value{((px_5323).number() + ((ax_5333).number() * (length_5326).number()))}, Value{((py_5324).number() + ((ay_5334).number() * (length_5326).number()))}, Value{((pz_5325).number() + ((az_5335).number() * (length_5326).number()))}};
                        Value xx_5348 = _values34[0];
                        Value yy_5349 = _values34[1];
                        Value zz_5350 = _values34[2];
                        if ((((xx_5348 == cx_5330) && (yy_5349 == cy_5331)) && (zz_5350 == cz_5332))) {
                            break;
                        }
                        {
                            const auto _values35 = Row{xx_5348, yy_5349, zz_5350};
                            cz_5332 = _values35[2];
                            cy_5331 = _values35[1];
                            cx_5330 = _values35[0];
                        }
                        if (((iteration_5336 == Value{8.0}) || (ctx.get(edge_5318, Value{"noContacts"})).truth())) {
                            break;
                        }
                        if ((ctx.get(edge_5318, Value{"count"}) == Value{0.0})) {
                            const auto _values36 = Row{Value{((cx_5330).number() - (ctx.get(edge_5318, Value{"clearX"})).number())}, Value{((cy_5331).number() - (ctx.get(edge_5318, Value{"clearY"})).number())}, Value{((cz_5332).number() - (ctx.get(edge_5318, Value{"clearZ"})).number())}};
                            Value rx_5351 = _values36[0];
                            Value ry_5352 = _values36[1];
                            Value rz_5353 = _values36[2];
                            if ((Value{((((rx_5351).number() * (rx_5351).number()) + ((ry_5352).number() * (ry_5352).number())) + ((rz_5353).number() * (rz_5353).number()))} < Value{((REFIT_RADIUS_5171->value).number() * (REFIT_RADIUS_5171->value).number())})) {
                                break;
                            }
                        }
                        if ((ctx.get(edge_5318, Value{"fullContacts"})).truth()) {
                            xx_5348 = Value{};
                        }
                        else {
                            {
                                const auto _values37 = pointContacts_8557_320(ctx, Row{edge_5318, cx_5330, cy_5331, cz_5332, dx_5327, dy_5328, dz_5329}, REFIT_RADIUS_5171, sqrt_4307);
                                zz_5350 = _values37[2];
                                yy_5349 = _values37[1];
                                xx_5348 = _values37[0];
                            }
                        }
                        if (!((xx_5348).truth())) {
                            if (!((dx_5327).truth())) {
                                {
                                    const auto _values38 = refitAxis_8589_321(ctx, Row{rows_5312, n_5317}, sqrt_4307);
                                    dz_5329 = _values38[2];
                                    dy_5328 = _values38[1];
                                    dx_5327 = _values38[0];
                                }
                            }
                            {
                                const auto _values39 = project_contacts_7325_265(ctx, Row{cx_5330, cy_5331, cz_5332, ctx.get(edge_5318, Value{"joint"}), cols_5313, dx_5327, dy_5328, dz_5329}, max_4308, min_4309, sqrt_4307);
                                zz_5350 = _values39[2];
                                yy_5349 = _values39[1];
                                xx_5348 = _values39[0];
                            }
                        }
                        if ((Value{((std::abs(((xx_5348).number() - (cx_5330).number())) + std::abs(((yy_5349).number() - (cy_5331).number()))) + std::abs(((zz_5350).number() - (cz_5332).number())))} < Value{1e-6})) {
                            break;
                        }
                        {
                            const auto _values40 = Row{Value{((xx_5348).number() - (px_5323).number())}, Value{((yy_5349).number() - (py_5324).number())}, Value{((zz_5350).number() - (pz_5325).number())}};
                            az_5335 = _values40[2];
                            ay_5334 = _values40[1];
                            ax_5333 = _values40[0];
                        }
                    }
                }
                {
                    const Value _table41 = edge_5318;
                    const Value _key42 = Value{1.0};
                    const Value _table43 = edge_5318;
                    const Value _key44 = Value{2.0};
                    const Value _table45 = edge_5318;
                    const Value _key46 = Value{3.0};
                    const auto _values47 = Row{cx_5330, cy_5331, cz_5332};
                    ctx.set(_table45, _key46, _values47[2]);
                    ctx.set(_table43, _key44, _values47[1]);
                    ctx.set(_table41, _key42, _values47[0]);
                }
                {
                    const Value _table48 = k_5319;
                    const Value _key49 = Value{1.0};
                    const Value _table50 = k_5319;
                    const Value _key51 = Value{2.0};
                    const Value _table52 = k_5319;
                    const Value _key53 = Value{3.0};
                    const auto _values54 = Row{cx_5330, cy_5331, cz_5332};
                    ctx.set(_table52, _key53, _values54[2]);
                    ctx.set(_table50, _key51, _values54[1]);
                    ctx.set(_table48, _key49, _values54[0]);
                }
                if ((((((n_5317 == ctx.get(rows_5312, Value{"first"})) && !((ctx.get(rows_5312, Value{"linked"})).truth())) && (x_5320 == cx_5330)) && (y_5321 == cy_5331)) && (z_5322 == cz_5332))) {
                    put(ctx, { rows_5312, Value{"first"}, Value{((n_5317).number() + 1.0)} });
                }
            }
            previous_5315 = edge_5318;
        }
    }
    return {};
}

} // namespace ias::game::secondary::compiled
