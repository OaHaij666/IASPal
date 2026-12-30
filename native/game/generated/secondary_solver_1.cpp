// IAS secondary motion compiled by tools/native-port/emit.py.
#include "secondary_solver.hpp"

namespace ias::game::secondary::compiled {
// IAS reference, line 1172
Row root_1172_66(Context& ctx, const Row& args) {
    Value a_874 = args[0];
    while (((a_874).truth() && (ctx.get(a_874, Value{"parent"})).truth())) {
        put(ctx, { a_874, Value{"parent"}, ([&] { const Value _operand1 = ctx.get(ctx.get(a_874, Value{"parent"}), Value{"parent"}); return !_operand1.truth() ? ctx.get(a_874, Value{"parent"}) : _operand1; }()) });
        a_874 = ctx.get(a_874, Value{"parent"});
    }
    return Row{a_874};
}

// IAS reference, line 1179
Row join_1179_67(Context& ctx, const Row& args) {
    Value a_876 = args[0];
    Value b_877 = args[1];
    {
        const auto _values1 = join({ Row{root_1172_66(ctx, Row{a_876})[0]}, root_1172_66(ctx, Row{b_877}) });
        b_877 = _values1[1];
        a_876 = _values1[0];
    }
    if ((((a_876).truth() && (b_877).truth()) && (a_876 != b_877))) {
        put(ctx, { b_877, Value{"parent"}, a_876 });
    }
    return {};
}

// IAS reference, line 1184
Row read_1184_68(Context& ctx, const Row& args, Cell* nodes_878, Cell* reads_880) {
    Value group_882 = args[0];
    Value id_883 = args[1];
    if ((ctx.get(nodes_878->value, id_883)).truth()) {
        join_1179_67(ctx, Row{group_882, ctx.get(nodes_878->value, id_883)});
    }
    else {
        Value list_884 = ([&] { const Value _operand1 = ctx.get(reads_880->value, group_882); return !_operand1.truth() ? ctx.table() : _operand1; }());
        put(ctx, { list_884, id_883, Value{true} });
        put(ctx, { reads_880->value, group_882, list_884 });
    }
    return {};
}

// IAS reference, line 1211
Row mount_1211_69(Context& ctx, const Row& args, Cell* def_866, Cell* nodes_878, Cell* reads_880) {
    Value group_897 = args[0];
    Value index_898 = args[1];
    Value c_899 = ctx.get(ctx.get(def_866->value, Value{"cols"}), index_898);
    read_1184_68(ctx, Row{group_897, ctx.get(c_899, Value{1.0})}, nodes_878, reads_880);
    read_1184_68(ctx, Row{group_897, ctx.get(c_899, Value{2.0})}, nodes_878, reads_880);
    return {};
}

// IAS reference, line 1295
Row view_1295_70(Context& ctx, const Row& args, Cell* split_867, Cell* swept_921, Cell* free_920, Cell* ordinary_868, Cell* def_866, Cell* views_922) {
    Value group_948 = args[0];
    Value key_949 = root_1172_66(ctx, Row{group_948})[0];
    if ((split_867->value).truth()) {
        key_949 = ([&] { const Value _operand1 = ([&] { const Value _operand2 = ctx.get(key_949, Value{"swept"}); return _operand2.truth() ? swept_921->value : _operand2; }()); return !_operand1.truth() ? free_920->value : _operand1; }());
    }
    else if ((!((ctx.get(key_949, Value{"multiRoot"})).truth()) && ((ordinary_868->value).truth() || !((((ctx.get(key_949, Value{"linked"})).truth() || (ctx.get(key_949, Value{"dynamic"})).truth()) || (ctx.get(key_949, Value{"masked"})).truth()))))) {
        if ((ctx.get(key_949, Value{"anchor"})).truth()) {
            put(ctx, { free_920->value, ctx.get(key_949, Value{"anchor"}), ([&] { const Value _operand3 = ctx.get(free_920->value, ctx.get(key_949, Value{"anchor"})); return !_operand3.truth() ? ctx.table() : _operand3; }()) });
            key_949 = ctx.get(free_920->value, ctx.get(key_949, Value{"anchor"}));
        }
        else {
            key_949 = free_920->value;
        }
    }
    if (!((ctx.get(key_949, Value{"view"})).truth())) {
        put(ctx, { key_949, Value{"view"}, ([&] { auto _table4 = ctx.table(); put(ctx, { _table4, Value{"count"}, ctx.get(def_866->value, Value{"count"}) }); put(ctx, { _table4, Value{"chains"}, ctx.table() }); put(ctx, { _table4, Value{"localBones"}, ctx.table() }); put(ctx, { _table4, Value{"rules"}, ctx.table() }); put(ctx, { _table4, Value{"sources"}, ctx.table() }); put(ctx, { _table4, Value{"cols"}, ctx.get(def_866->value, Value{"cols"}) }); put(ctx, { _table4, Value{"guards"}, ctx.get(def_866->value, Value{"guards"}) }); put(ctx, { _table4, Value{"fixed_dt"}, ctx.get(def_866->value, Value{"fixed_dt"}) }); put(ctx, { _table4, Value{"poseVersion"}, ctx.get(def_866->value, Value{"poseVersion"}) }); put(ctx, { _table4, Value{"contactSubset"}, Value{!((split_867->value).truth())} }); put(ctx, { _table4, Value{"sharedCols"}, ctx.get(def_866->value, Value{"sharedCols"}) }); return _table4; }()) });
        put(ctx, { views_922->value, Value{(static_cast<double>(ctx.length(views_922->value)) + 1.0)}, ctx.get(key_949, Value{"view"}) });
    }
    return Row{ctx.get(key_949, Value{"view"})};
}

// IAS reference, line 1317
Row copy_1317_71(Context& ctx, const Row& args) {
    Value row_951 = args[0];
    Value out_952 = ctx.table();
    for (const auto& _entry1 : ctx.pairs(row_951)) {
        Value k_953 = _entry1.first;
        Value v_954 = _entry1.second;
        put(ctx, { out_952, k_953, v_954 });
    }
    return Row{out_952};
}

// IAS reference, line 1322
Row append_1322_72(Context& ctx, const Row& args) {
    Value part_956 = args[0];
    Value name_957 = args[1];
    Value value_958 = args[2];
    Value list_959 = ([&] { const Value _operand1 = ctx.get(part_956, name_957); return !_operand1.truth() ? ctx.table() : _operand1; }());
    put(ctx, { list_959, Value{(static_cast<double>(ctx.length(list_959)) + 1.0)}, value_958 });
    put(ctx, { part_956, name_957, list_959 });
    return Row{Value{static_cast<double>(ctx.length(list_959))}};
}

// IAS reference, line 1379
Row capsuleContacts_1379_73(Context& ctx, const Row& args, Cell* sqrt_22, Cell* max_23, Cell* min_24) {
    Value p_990 = args[0];
    Value a_991 = args[1];
    Value b_992 = args[2];
    Value radius_993 = args[3];
    Value ownerA_994 = args[4];
    Value ownerB_995 = args[5];
    Value hits_996 = args[6];
    Value residual_997 = Value{0.0};
    {
        const Value _table2 = hits_996;
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __998 = Value{_index3};
            Value node_999 = _entry1;
            Value particle_1000 = ctx.get(ctx.get(p_990, Value{"nodes"}), node_999);
            const auto _values4 = Row{Value{((ctx.get(b_992, Value{1.0})).number() - (ctx.get(a_991, Value{1.0})).number())}, Value{((ctx.get(b_992, Value{2.0})).number() - (ctx.get(a_991, Value{2.0})).number())}, Value{((ctx.get(b_992, Value{3.0})).number() - (ctx.get(a_991, Value{3.0})).number())}};
            Value sx_1001 = _values4[0];
            Value sy_1002 = _values4[1];
            Value sz_1003 = _values4[2];
            Value k_1004 = ctx.get(particle_1000, Value{"state"});
            const auto _values5 = Row{Value{((ctx.get(k_1004, Value{1.0})).number() - (ctx.get(a_991, Value{1.0})).number())}, Value{((ctx.get(k_1004, Value{2.0})).number() - (ctx.get(a_991, Value{2.0})).number())}, Value{((ctx.get(k_1004, Value{3.0})).number() - (ctx.get(a_991, Value{3.0})).number())}};
            Value dx_1005 = _values5[0];
            Value dy_1006 = _values5[1];
            Value dz_1007 = _values5[2];
            Value n2_1008 = Value{((((sx_1001).number() * (sx_1001).number()) + ((sy_1002).number() * (sy_1002).number())) + ((sz_1003).number() * (sz_1003).number()))};
            Value t_1009 = ([&] { const Value _operand6 = ([&] { const Value _operand7 = Value{(Value{1e-14} < n2_1008)}; return _operand7.truth() ? clamp_679_44(ctx, Row{Value{(((((dx_1005).number() * (sx_1001).number()) + ((dy_1006).number() * (sy_1002).number())) + ((dz_1007).number() * (sz_1003).number())) / (n2_1008).number())}, Value{0.0}, Value{1.0}}, max_23, min_24)[0] : _operand7; }()); return !_operand6.truth() ? Value{0.0} : _operand6; }());
            {
                const auto _values8 = Row{Value{((dx_1005).number() - ((sx_1001).number() * (t_1009).number()))}, Value{((dy_1006).number() - ((sy_1002).number() * (t_1009).number()))}, Value{((dz_1007).number() - ((sz_1003).number() * (t_1009).number()))}};
                dz_1007 = _values8[2];
                dy_1006 = _values8[1];
                dx_1005 = _values8[0];
            }
            Value distance_1010 = Value{std::sqrt(((((dx_1005).number() * (dx_1005).number()) + ((dy_1006).number() * (dy_1006).number())) + ((dz_1007).number() * (dz_1007).number())))};
            Value penetration_1011 = Value{(((radius_993).number() + (ctx.get(particle_1000, Value{"radius"})).number()) - (distance_1010).number())};
            if ((Value{0.0} < penetration_1011)) {
                const auto _values9 = Row{Value{(1.0 - (t_1009).number())}, t_1009};
                Value wa_1012 = _values9[0];
                Value wb_1013 = _values9[1];
                if ((ownerA_994 == ownerB_995)) {
                    {
                        const auto _values10 = Row{Value{1.0}, Value{0.0}};
                        wb_1013 = _values10[1];
                        wa_1012 = _values10[0];
                    }
                }
                if ((ctx.get(ownerA_994, Value{"pinned"})).truth()) {
                    wa_1012 = Value{0.0};
                }
                if ((ctx.get(ownerB_995, Value{"pinned"})).truth()) {
                    wb_1013 = Value{0.0};
                }
                Value gradient_1014 = ([&] { const Value _operand11 = ([&] { const Value _operand12 = Value{(Value{1e-7} < distance_1010)}; return _operand12.truth() ? scale_665_37(ctx, Row{ctx.table(Row{dx_1005, dy_1006, dz_1007}), Value{(1.0 / (distance_1010).number())}})[0] : _operand12; }()); return !_operand11.truth() ? orthogonal_675_42(ctx, unit_671_41(ctx, Row{ctx.table(Row{sx_1001, sy_1002, sz_1003}), ctx.table(Row{Value{0.0}, Value{1.0}, Value{0.0}})}, sqrt_22), sqrt_22)[0] : _operand11; }());
                Value push_1015 = scale_665_37(ctx, Row{gradient_1014, Value{((penetration_1011).number() / ((1.0 + ((wa_1012).number() * (wa_1012).number())) + ((wb_1013).number() * (wb_1013).number())))}})[0];
                shift_704_46(ctx, Row{ctx.get(particle_1000, Value{"state"}), push_1015, Value{1.0}});
                shift_704_46(ctx, Row{ownerA_994, push_1015, Value{(-(wa_1012).number())}});
                shift_704_46(ctx, Row{ownerB_995, push_1015, Value{(-(wb_1013).number())}});
                residual_997 = Value{std::max((residual_997).number(), (penetration_1011).number())};
            }
        }
    }
    return Row{residual_997};
}

// IAS reference, line 1404
Row bindDynamic_1404_74(Context& ctx, const Row& args, Cell* max_23) {
    Value p_1017 = args[0];
    put(ctx, { p_1017, Value{"dynamic"}, ctx.table() });
    Value bodyMasks_1018 = ctx.table();
    put(ctx, { p_1017, Value{"activeDynamic"}, ctx.table() });
    put(ctx, { p_1017, Value{"dynamicWatch"}, ctx.table() });
    put(ctx, { p_1017, Value{"dynamicOnly"}, ([&] { const Value _operand1 = Value{!((ctx.get(ctx.get(p_1017, Value{"def"}), Value{"links"})).truth())}; return _operand1.truth() ? Value{!((ctx.get(ctx.get(p_1017, Value{"def"}), Value{"nested"})).truth())} : _operand1; }()) });
    {
        const Value _table3 = ctx.get(p_1017, Value{"order"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __1019 = Value{_index4};
            Value ch_1020 = _entry2;
            if ((ctx.get(ch_1020, Value{"attach"})).truth()) {
                put(ctx, { p_1017, Value{"dynamicOnly"}, Value{false} });
            }
        }
    }
    put(ctx, { p_1017, Value{"fastBody"}, ctx.get(p_1017, Value{"dynamicOnly"}) });
    put(ctx, { p_1017, Value{"dynamicPoints"}, ctx.table() });
    {
        const Value _table6 = ctx.get(p_1017, Value{"chains"});
        for (int _index7 = 1;; ++_index7) {
            const Value _entry5 = ctx.get(_table6, Value{_index7});
            if (_entry5.isNil()) break;
            Value __1021 = Value{_index7};
            Value states_1022 = _entry5;
            {
                const Value _table9 = states_1022;
                for (int _index10 = 1;; ++_index10) {
                    const Value _entry8 = ctx.get(_table9, Value{_index10});
                    if (_entry8.isNil()) break;
                    Value index_1023 = Value{_index10};
                    Value k_1024 = _entry8;
                    if ((ctx.get(ctx.get(p_1017, Value{"nodes"}), ctx.get(k_1024, Value{"node"}))).truth()) {
                        {
                            const Value _table11 = k_1024;
                            const Value _key12 = Value{"dynamicIndex"};
                            const Value _table13 = k_1024;
                            const Value _key14 = Value{"dynamicChain"};
                            const auto _values15 = Row{index_1023, states_1022};
                            ctx.set(_table13, _key14, _values15[1]);
                            ctx.set(_table11, _key12, _values15[0]);
                        }
                        put(ctx, { ctx.get(p_1017, Value{"dynamicPoints"}), Value{(static_cast<double>(ctx.length(ctx.get(p_1017, Value{"dynamicPoints"}))) + 1.0)}, k_1024 });
                    }
                }
            }
        }
    }
    {
        const Value _table17 = ctx.get(ctx.get(p_1017, Value{"def"}), Value{"dynamic"});
        for (int _index18 = 1;; ++_index18) {
            const Value _entry16 = ctx.get(_table17, Value{_index18});
            if (_entry16.isNil()) break;
            Value __1025 = Value{_index18};
            Value entry_1026 = _entry16;
            Value c_1027 = ctx.get(ctx.get(ctx.get(p_1017, Value{"def"}), Value{"cols"}), ctx.get(entry_1026, Value{1.0}));
            Value bar_1028 = ([&] { auto _table19 = ctx.table(); put(ctx, { _table19, Value{"shape"}, c_1027 }); put(ctx, { _table19, Value{"ownerA"}, ctx.get(ctx.get(ctx.get(p_1017, Value{"nodes"}), ctx.get(c_1027, Value{1.0})), Value{"state"}) }); put(ctx, { _table19, Value{"ownerB"}, ctx.get(ctx.get(ctx.get(p_1017, Value{"nodes"}), ctx.get(c_1027, Value{2.0})), Value{"state"}) }); put(ctx, { _table19, Value{"hits"}, ctx.table() }); put(ctx, { _table19, Value{"radii"}, ctx.table() }); put(ctx, { _table19, Value{"bodies"}, ([&] { const Value _operand20 = ctx.get(entry_1026, Value{3.0}); return !_operand20.truth() ? ctx.table() : _operand20; }()) }); put(ctx, { _table19, Value{"a"}, ctx.table() }); put(ctx, { _table19, Value{"b"}, ctx.table() }); put(ctx, { _table19, Value{"lastA"}, ctx.table() }); put(ctx, { _table19, Value{"lastB"}, ctx.table() }); put(ctx, { _table19, Value{"p"}, p_1017 }); put(ctx, { _table19, Value{"nearby"}, ctx.table() }); put(ctx, { _table19, Value{"nearBodies"}, ctx.table() }); put(ctx, { _table19, Value{"bounds"}, ctx.table() }); put(ctx, { _table19, Value{"observed"}, ctx.table() }); put(ctx, { _table19, Value{"included"}, ctx.table() }); put(ctx, { _table19, Value{"setVersion"}, Value{0.0} }); return _table19; }());
            put(ctx, { bar_1028, Value{"facing"}, ctx.get(entry_1026, Value{4.0}) });
            put(ctx, { bar_1028, Value{"scanHits"}, ([&] { const Value _operand21 = ([&] { const Value _operand22 = Value{(Value{static_cast<double>(ctx.length(ctx.get(entry_1026, Value{2.0})))} <= Value{16.0})}; return !_operand22.truth() ? Value{(ctx.get(c_1027, Value{10.0}) == Value{2.0})} : _operand22; }()); return !_operand21.truth() ? ctx.get(c_1027, Value{11.0}) : _operand21; }()) });
            put(ctx, { bar_1028, Value{"scanBodies"}, Value{(Value{static_cast<double>(ctx.length(ctx.get(bar_1028, Value{"bodies"})))} <= Value{3.0})} });
            put(ctx, { bar_1028, Value{"scan"}, ([&] { const Value _operand23 = ctx.get(bar_1028, Value{"scanHits"}); return _operand23.truth() ? ctx.get(bar_1028, Value{"scanBodies"}) : _operand23; }()) });
            put(ctx, { bar_1028, Value{"outerMask"}, ([&] { const Value _operand24 = ([&] { const Value _operand25 = ctx.get(bar_1028, Value{"scanHits"}); return _operand25.truth() ? Value{(ctx.get(c_1027, Value{10.0}) != Value{2.0})} : _operand25; }()); return _operand24.truth() ? Value{!((ctx.get(c_1027, Value{11.0})).truth())} : _operand24; }()) });
            put(ctx, { bar_1028, Value{"offsetA"}, ([&] { const Value _operand26 = ([&] { const Value _operand27 = Value{(ctx.get(c_1027, Value{3.0}) != Value{0.0})}; return !_operand27.truth() ? Value{(ctx.get(c_1027, Value{4.0}) != Value{0.0})} : _operand27; }()); return !_operand26.truth() ? Value{(ctx.get(c_1027, Value{5.0}) != Value{0.0})} : _operand26; }()) });
            put(ctx, { bar_1028, Value{"rotateA"}, ([&] { const Value _operand28 = ctx.get(bar_1028, Value{"offsetA"}); return !_operand28.truth() ? Value{(ctx.get(c_1027, Value{10.0}) == Value{2.0})} : _operand28; }()) });
            put(ctx, { bar_1028, Value{"rotateB"}, ([&] { const Value _operand29 = Value{(ctx.get(c_1027, Value{10.0}) == Value{1.0})}; return _operand29.truth() ? ([&] { const Value _operand30 = ([&] { const Value _operand31 = Value{(ctx.get(c_1027, Value{6.0}) != Value{0.0})}; return !_operand31.truth() ? Value{(ctx.get(c_1027, Value{7.0}) != Value{0.0})} : _operand31; }()); return !_operand30.truth() ? Value{(ctx.get(c_1027, Value{8.0}) != Value{0.0})} : _operand30; }()) : _operand29; }()) });
            put(ctx, { bar_1028, Value{"atJoints"}, Value{!(((ctx.get(bar_1028, Value{"rotateA"})).truth() || (ctx.get(bar_1028, Value{"rotateB"})).truth()))} });
            if (!((ctx.get(bar_1028, Value{"atJoints"})).truth())) {
                put(ctx, { p_1017, Value{"dynamicRotation"}, Value{true} });
                if ((ctx.get(bar_1028, Value{"rotateA"})).truth()) {
                    requireFrame_1444_75(ctx, Row{ctx.get(bar_1028, Value{"ownerA"})});
                }
                if ((ctx.get(bar_1028, Value{"rotateB"})).truth()) {
                    requireFrame_1444_75(ctx, Row{ctx.get(bar_1028, Value{"ownerB"})});
                }
            }
            if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(entry_1026, Value{2.0})))})) {
                put(ctx, { p_1017, Value{"fastBody"}, Value{false} });
            }
            Value key_1032 = call(ctx, { ctx.get(ctx.global("table"), Value{"concat"}), Row{ctx.get(bar_1028, Value{"bodies"}), Value{","}} })[0];
            Value mask_1033 = ctx.get(bodyMasks_1018, key_1032);
            if (!((mask_1033).truth())) {
                mask_1033 = ([&] { auto _table32 = ctx.table(); put(ctx, { _table32, Value{"terminal"}, ctx.table() }); put(ctx, { _table32, Value{"swept"}, ctx.table() }); return _table32; }());
                put(ctx, { bodyMasks_1018, key_1032, mask_1033 });
            }
            put(ctx, { bar_1028, Value{"bodyMask"}, mask_1033 });
            {
                const Value _table33 = bar_1028;
                const Value _key34 = Value{"bodyBox"};
                const Value _table35 = bar_1028;
                const Value _key36 = Value{"localBodies"};
                const auto _values37 = Row{ctx.table(), ctx.table()};
                ctx.set(_table35, _key36, _values37[1]);
                ctx.set(_table33, _key34, _values37[0]);
            }
            if ((((((ctx.get(c_1027, Value{11.0})).truth() && (ctx.get(c_1027, Value{10.0}) == Value{0.0})) && (ctx.get(bar_1028, Value{"ownerA"}) == ctx.get(bar_1028, Value{"ownerB"}))) && !((ctx.get(ctx.get(bar_1028, Value{"ownerA"}), Value{"pinned"})).truth())) && ((ctx.get(p_1017, Value{"dynamicOnly"})).truth() || ((((ctx.get(ctx.get(p_1017, Value{"def"}), Value{"links"})).truth() && (Value{static_cast<double>(ctx.length(ctx.get(entry_1026, Value{2.0})))} == Value{1.0})) && (Value{static_cast<double>(ctx.length(ctx.get(bar_1028, Value{"bodies"})))} == Value{0.0})) && (Value{1.0} < ctx.get(ctx.get(bar_1028, Value{"ownerA"}), Value{"dynamicIndex"})))))) {
                put(ctx, { bar_1028, Value{"containment"}, ctx.table() });
            }
            {
                const Value _table39 = ctx.get(entry_1026, Value{2.0});
                for (int _index40 = 1;; ++_index40) {
                    const Value _entry38 = ctx.get(_table39, Value{_index40});
                    if (_entry38.isNil()) break;
                    Value __1034 = Value{_index40};
                    Value node_1035 = _entry38;
                    Value point_1036 = ctx.get(ctx.get(p_1017, Value{"nodes"}), node_1035);
                    put(ctx, { ctx.get(bar_1028, Value{"hits"}), Value{(static_cast<double>(ctx.length(ctx.get(bar_1028, Value{"hits"}))) + 1.0)}, point_1036 });
                    put(ctx, { ctx.get(bar_1028, Value{"radii"}), Value{static_cast<double>(ctx.length(ctx.get(bar_1028, Value{"hits"})))}, ([&] { const Value _operand41 = ([&] { const Value _operand42 = ctx.get(c_1027, Value{11.0}); return _operand42.truth() ? Value{std::max(0.0, ((ctx.get(c_1027, Value{9.0})).number() - (ctx.get(point_1036, Value{"radius"})).number()))} : _operand42; }()); return !_operand41.truth() ? Value{((ctx.get(c_1027, Value{9.0})).number() + (ctx.get(point_1036, Value{"radius"})).number())} : _operand41; }()) });
                    if ((((ctx.get(bar_1028, Value{"containment"})).truth() && !((ctx.get(ctx.get(point_1036, Value{"state"}), Value{"pinned"})).truth())) && (ctx.get(ctx.get(point_1036, Value{"state"}), Value{"dynamicChain"}) != ctx.get(ctx.get(bar_1028, Value{"ownerA"}), Value{"dynamicChain"})))) {
                        put(ctx, { ctx.get(bar_1028, Value{"containment"}), Value{static_cast<double>(ctx.length(ctx.get(bar_1028, Value{"hits"})))}, ctx.table() });
                    }
                    if ((ctx.get(bar_1028, Value{"scanHits"})).truth()) {
                        put(ctx, { ctx.get(bar_1028, Value{"nearby"}), Value{static_cast<double>(ctx.length(ctx.get(bar_1028, Value{"hits"})))}, Value{static_cast<double>(ctx.length(ctx.get(bar_1028, Value{"hits"})))} });
                    }
                    else {
                        Value k_1037 = ctx.get(point_1036, Value{"state"});
                        if (!((ctx.get(k_1037, Value{"watch"})).truth())) {
                            put(ctx, { k_1037, Value{"watch"}, ctx.table() });
                            put(ctx, { ctx.get(p_1017, Value{"dynamicWatch"}), Value{(static_cast<double>(ctx.length(ctx.get(p_1017, Value{"dynamicWatch"}))) + 1.0)}, k_1037 });
                        }
                        put(ctx, { ctx.get(k_1037, Value{"watch"}), Value{(static_cast<double>(ctx.length(ctx.get(k_1037, Value{"watch"}))) + 1.0)}, bar_1028 });
                    }
                }
            }
            put(ctx, { bar_1028, Value{"isolatedSphere"}, ([&] { const Value _operand43 = ([&] { const Value _operand44 = ([&] { const Value _operand45 = ([&] { const Value _operand46 = ctx.get(bar_1028, Value{"containment"}); return _operand46.truth() ? ctx.get(ctx.get(bar_1028, Value{"containment"}), Value{1.0}) : _operand46; }()); return _operand45.truth() ? Value{(Value{static_cast<double>(ctx.length(ctx.get(bar_1028, Value{"hits"})))} == Value{1.0})} : _operand45; }()); return _operand44.truth() ? Value{(Value{static_cast<double>(ctx.length(ctx.get(bar_1028, Value{"bodies"})))} == Value{0.0})} : _operand44; }()); return _operand43.truth() ? Value{!((ctx.get(bar_1028, Value{"atJoints"})).truth())} : _operand43; }()) });
            put(ctx, { bar_1028, Value{"paired"}, ([&] { const Value _operand47 = ([&] { const Value _operand48 = ([&] { const Value _operand49 = ([&] { const Value _operand50 = ([&] { const Value _operand51 = ([&] { const Value _operand52 = ([&] { const Value _operand53 = Value{(Value{static_cast<double>(ctx.length(ctx.get(bar_1028, Value{"hits"})))} == Value{0.0})}; return _operand53.truth() ? Value{(Value{1.0} < Value{static_cast<double>(ctx.length(ctx.get(bar_1028, Value{"bodies"})))})} : _operand53; }()); return _operand52.truth() ? Value{(ctx.get(c_1027, Value{10.0}) == Value{1.0})} : _operand52; }()); return _operand51.truth() ? ctx.get(bar_1028, Value{"atJoints"}) : _operand51; }()); return _operand50.truth() ? Value{!((ctx.get(bar_1028, Value{"facing"})).truth())} : _operand50; }()); return _operand49.truth() ? Value{!((ctx.get(ctx.get(bar_1028, Value{"ownerA"}), Value{"pinned"})).truth())} : _operand49; }()); return _operand48.truth() ? Value{!((ctx.get(ctx.get(bar_1028, Value{"ownerB"}), Value{"pinned"})).truth())} : _operand48; }()); return _operand47.truth() ? Value{(ctx.get(ctx.get(bar_1028, Value{"ownerA"}), Value{"dynamicChain"}) != ctx.get(ctx.get(bar_1028, Value{"ownerB"}), Value{"dynamicChain"}))} : _operand47; }()) });
            put(ctx, { bar_1028, Value{"witnesses"}, ctx.table() });
            {
                const Value _table55 = ctx.get(bar_1028, Value{"bodies"});
                for (int _index56 = 1;; ++_index56) {
                    const Value _entry54 = ctx.get(_table55, Value{_index56});
                    if (_entry54.isNil()) break;
                    Value __1038 = Value{_index56};
                    Value index_1039 = _entry54;
                    put(ctx, { ctx.get(bar_1028, Value{"witnesses"}), index_1039, ctx.table() });
                    if (!((ctx.get(ctx.get(p_1017, Value{"cols"}), index_1039)).truth())) {
                        put(ctx, { ctx.get(p_1017, Value{"colliders"}), Value{(static_cast<double>(ctx.length(ctx.get(p_1017, Value{"colliders"}))) + 1.0)}, index_1039 });
                        {
                            const Value _table57 = ctx.get(p_1017, Value{"cols"});
                            const Value _key58 = index_1039;
                            const Value _table59 = ctx.get(p_1017, Value{"oldCols"});
                            const Value _key60 = index_1039;
                            const Value _table61 = ctx.get(p_1017, Value{"fat"});
                            const Value _key62 = index_1039;
                            const auto _values63 = Row{ctx.table(), ctx.table(), ctx.table()};
                            ctx.set(_table61, _key62, _values63[2]);
                            ctx.set(_table59, _key60, _values63[1]);
                            ctx.set(_table57, _key58, _values63[0]);
                        }
                    }
                }
            }
            if (((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(bar_1028, Value{"hits"})))}) || ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(bar_1028, Value{"bodies"})))}) && !(((ctx.get(ctx.get(bar_1028, Value{"ownerA"}), Value{"pinned"})).truth() && (ctx.get(ctx.get(bar_1028, Value{"ownerB"}), Value{"pinned"})).truth()))))) {
                put(ctx, { ctx.get(p_1017, Value{"activeDynamic"}), Value{(static_cast<double>(ctx.length(ctx.get(p_1017, Value{"activeDynamic"}))) + 1.0)}, bar_1028 });
            }
            put(ctx, { ctx.get(p_1017, Value{"dynamic"}), Value{(static_cast<double>(ctx.length(ctx.get(p_1017, Value{"dynamic"}))) + 1.0)}, bar_1028 });
        }
    }
    return {};
}

// IAS reference, line 1444
Row requireFrame_1444_75(Context& ctx, const Row& args) {
    Value owner_1030 = args[0];
    Value chain_1031 = ctx.get(owner_1030, Value{"dynamicChain"});
    put(ctx, { owner_1030, Value{"rotationReaders"}, Value{((([&] { const Value _operand1 = ctx.get(owner_1030, Value{"rotationReaders"}); return !_operand1.truth() ? Value{0.0} : _operand1; }())).number() + 1.0)} });
    put(ctx, { chain_1031, Value{"groupFrames"}, ([&] { const Value _operand2 = ctx.get(chain_1031, Value{"groupFrames"}); return !_operand2.truth() ? ctx.table() : _operand2; }()) });
    put(ctx, { ctx.get(chain_1031, Value{"groupFrames"}), ctx.get(owner_1030, Value{"dynamicIndex"}), Value{true} });
    return {};
}

// IAS reference, line 1505
Row dynamicEndpoints_1505_76(Context& ctx, const Row& args) {
    Value bar_1041 = args[0];
    Value over_1042 = args[1];
    Value a_1043 = args[2];
    Value b_1044 = args[3];
    Value c_1045 = ctx.get(bar_1041, Value{"shape"});
    const auto _values1 = Row{ctx.get(bar_1041, Value{"ownerA"}), ctx.get(bar_1041, Value{"ownerB"})};
    Value ownerA_1046 = _values1[0];
    Value ownerB_1047 = _values1[1];
    if ((ctx.get(bar_1041, Value{"atJoints"})).truth()) {
        if ((ctx.get(c_1045, Value{10.0}) == Value{0.0})) {
            ownerB_1047 = ownerA_1046;
        }
        {
            const Value _table2 = a_1043;
            const Value _key3 = Value{1.0};
            const Value _table4 = a_1043;
            const Value _key5 = Value{2.0};
            const Value _table6 = a_1043;
            const Value _key7 = Value{3.0};
            const auto _values8 = Row{ctx.get(ownerA_1046, Value{1.0}), ctx.get(ownerA_1046, Value{2.0}), ctx.get(ownerA_1046, Value{3.0})};
            ctx.set(_table6, _key7, _values8[2]);
            ctx.set(_table4, _key5, _values8[1]);
            ctx.set(_table2, _key3, _values8[0]);
        }
        {
            const Value _table9 = b_1044;
            const Value _key10 = Value{1.0};
            const Value _table11 = b_1044;
            const Value _key12 = Value{2.0};
            const Value _table13 = b_1044;
            const Value _key14 = Value{3.0};
            const auto _values15 = Row{ctx.get(ownerB_1047, Value{1.0}), ctx.get(ownerB_1047, Value{2.0}), ctx.get(ownerB_1047, Value{3.0})};
            ctx.set(_table13, _key14, _values15[2]);
            ctx.set(_table11, _key12, _values15[1]);
            ctx.set(_table9, _key10, _values15[0]);
        }
        return Row{};
    }
    if ((ctx.get(bar_1041, Value{"offsetA"})).truth()) {
        const auto _values16 = rotate_544_28(ctx, Row{ctx.get(over_1042, ctx.get(c_1045, Value{1.0})), ctx.get(c_1045, Value{3.0}), ctx.get(c_1045, Value{4.0}), ctx.get(c_1045, Value{5.0})});
        Value x_1048 = _values16[0];
        Value y_1049 = _values16[1];
        Value z_1050 = _values16[2];
        {
            const Value _table17 = a_1043;
            const Value _key18 = Value{1.0};
            const Value _table19 = a_1043;
            const Value _key20 = Value{2.0};
            const Value _table21 = a_1043;
            const Value _key22 = Value{3.0};
            const auto _values23 = Row{Value{((ctx.get(ownerA_1046, Value{1.0})).number() + (x_1048).number())}, Value{((ctx.get(ownerA_1046, Value{2.0})).number() + (y_1049).number())}, Value{((ctx.get(ownerA_1046, Value{3.0})).number() + (z_1050).number())}};
            ctx.set(_table21, _key22, _values23[2]);
            ctx.set(_table19, _key20, _values23[1]);
            ctx.set(_table17, _key18, _values23[0]);
        }
    }
    else {
        {
            const Value _table24 = a_1043;
            const Value _key25 = Value{1.0};
            const Value _table26 = a_1043;
            const Value _key27 = Value{2.0};
            const Value _table28 = a_1043;
            const Value _key29 = Value{3.0};
            const auto _values30 = Row{ctx.get(ownerA_1046, Value{1.0}), ctx.get(ownerA_1046, Value{2.0}), ctx.get(ownerA_1046, Value{3.0})};
            ctx.set(_table28, _key29, _values30[2]);
            ctx.set(_table26, _key27, _values30[1]);
            ctx.set(_table24, _key25, _values30[0]);
        }
    }
    if ((ctx.get(c_1045, Value{10.0}) == Value{0.0})) {
        {
            const Value _table31 = b_1044;
            const Value _key32 = Value{1.0};
            const Value _table33 = b_1044;
            const Value _key34 = Value{2.0};
            const Value _table35 = b_1044;
            const Value _key36 = Value{3.0};
            const auto _values37 = Row{ctx.get(a_1043, Value{1.0}), ctx.get(a_1043, Value{2.0}), ctx.get(a_1043, Value{3.0})};
            ctx.set(_table35, _key36, _values37[2]);
            ctx.set(_table33, _key34, _values37[1]);
            ctx.set(_table31, _key32, _values37[0]);
        }
    }
    else if ((ctx.get(c_1045, Value{10.0}) == Value{1.0})) {
        if ((ctx.get(bar_1041, Value{"rotateB"})).truth()) {
            const auto _values38 = rotate_544_28(ctx, Row{ctx.get(over_1042, ctx.get(c_1045, Value{2.0})), ctx.get(c_1045, Value{6.0}), ctx.get(c_1045, Value{7.0}), ctx.get(c_1045, Value{8.0})});
            Value x_1051 = _values38[0];
            Value y_1052 = _values38[1];
            Value z_1053 = _values38[2];
            {
                const Value _table39 = b_1044;
                const Value _key40 = Value{1.0};
                const Value _table41 = b_1044;
                const Value _key42 = Value{2.0};
                const Value _table43 = b_1044;
                const Value _key44 = Value{3.0};
                const auto _values45 = Row{Value{((ctx.get(ownerB_1047, Value{1.0})).number() + (x_1051).number())}, Value{((ctx.get(ownerB_1047, Value{2.0})).number() + (y_1052).number())}, Value{((ctx.get(ownerB_1047, Value{3.0})).number() + (z_1053).number())}};
                ctx.set(_table43, _key44, _values45[2]);
                ctx.set(_table41, _key42, _values45[1]);
                ctx.set(_table39, _key40, _values45[0]);
            }
        }
        else {
            {
                const Value _table46 = b_1044;
                const Value _key47 = Value{1.0};
                const Value _table48 = b_1044;
                const Value _key49 = Value{2.0};
                const Value _table50 = b_1044;
                const Value _key51 = Value{3.0};
                const auto _values52 = Row{ctx.get(ownerB_1047, Value{1.0}), ctx.get(ownerB_1047, Value{2.0}), ctx.get(ownerB_1047, Value{3.0})};
                ctx.set(_table50, _key51, _values52[2]);
                ctx.set(_table48, _key49, _values52[1]);
                ctx.set(_table46, _key47, _values52[0]);
            }
        }
    }
    else {
        {
            const Value _table53 = b_1044;
            const Value _key54 = Value{1.0};
            const Value _table55 = b_1044;
            const Value _key56 = Value{2.0};
            const Value _table57 = b_1044;
            const Value _key58 = Value{3.0};
            const auto _values59 = rotate_544_28(ctx, Row{ctx.get(over_1042, ctx.get(c_1045, Value{1.0})), ctx.get(c_1045, Value{6.0}), ctx.get(c_1045, Value{7.0}), ctx.get(c_1045, Value{8.0})});
            ctx.set(_table57, _key58, _values59[2]);
            ctx.set(_table55, _key56, _values59[1]);
            ctx.set(_table53, _key54, _values59[0]);
        }
    }
    return {};
}

// IAS reference, line 1539
Row updateDynamicPoint_1539_77(Context& ctx, const Row& args, Cell* abs_25) {
    Value p_1055 = args[0];
    Value s_1056 = args[1];
    if (!((ctx.get(s_1056, Value{"watch"})).truth())) {
        return Row{};
    }
    const auto _values1 = Row{ctx.get(s_1056, Value{1.0}), ctx.get(s_1056, Value{2.0}), ctx.get(s_1056, Value{3.0})};
    Value x_1057 = _values1[0];
    Value y_1058 = _values1[1];
    Value z_1059 = _values1[2];
    if (((((ctx.get(s_1056, Value{"bx"})).truth() && (Value{std::abs(((x_1057).number() - (ctx.get(s_1056, Value{"bx"})).number()))} <= Value{.015})) && (Value{std::abs(((y_1058).number() - (ctx.get(s_1056, Value{"by"})).number()))} <= Value{.015})) && (Value{std::abs(((z_1059).number() - (ctx.get(s_1056, Value{"bz"})).number()))} <= Value{.015}))) {
        return Row{};
    }
    {
        const Value _table2 = s_1056;
        const Value _key3 = Value{"bx"};
        const Value _table4 = s_1056;
        const Value _key5 = Value{"by"};
        const Value _table6 = s_1056;
        const Value _key7 = Value{"bz"};
        const auto _values8 = Row{x_1057, y_1058, z_1059};
        ctx.set(_table6, _key7, _values8[2]);
        ctx.set(_table4, _key5, _values8[1]);
        ctx.set(_table2, _key3, _values8[0]);
    }
    {
        const Value _table10 = ctx.get(s_1056, Value{"watch"});
        for (int _index11 = 1;; ++_index11) {
            const Value _entry9 = ctx.get(_table10, Value{_index11});
            if (_entry9.isNil()) break;
            Value __1060 = Value{_index11};
            Value bar_1061 = _entry9;
            Value box_1062 = ctx.get(bar_1061, Value{"bounds"});
            if ((((ctx.get(box_1062, Value{1.0})).truth() && !((ctx.get(bar_1061, Value{"stale"})).truth())) && (ctx.get(ctx.get(bar_1061, Value{"included"}), s_1056) != ctx.get(bar_1061, Value{"setVersion"})))) {
                Value margin_1063 = Value{((.015 + (ctx.get(s_1056, Value{"r"})).number()) + (ctx.get(ctx.get(bar_1061, Value{"shape"}), Value{9.0})).number())};
                if (((((((Value{((ctx.get(box_1062, Value{3.0})).number() - (margin_1063).number())} <= z_1059) && (z_1059 <= Value{((ctx.get(box_1062, Value{6.0})).number() + (margin_1063).number())})) && (Value{((ctx.get(box_1062, Value{1.0})).number() - (margin_1063).number())} <= x_1057)) && (x_1057 <= Value{((ctx.get(box_1062, Value{4.0})).number() + (margin_1063).number())})) && (Value{((ctx.get(box_1062, Value{2.0})).number() - (margin_1063).number())} <= y_1058)) && (y_1058 <= Value{((ctx.get(box_1062, Value{5.0})).number() + (margin_1063).number())}))) {
                    put(ctx, { bar_1061, Value{"stale"}, Value{true} });
                }
            }
        }
    }
    return {};
}

// IAS reference, line 1553
Row dynamicNear_1553_78(Context& ctx, const Row& args, Cell* min_24, Cell* max_23) {
    Value bar_1065 = args[0];
    Value sweep_1066 = args[1];
    const auto _values1 = Row{ctx.get(bar_1065, Value{"a"}), ctx.get(bar_1065, Value{"b"}), ctx.get(bar_1065, Value{"bounds"}), ctx.get(bar_1065, Value{"p"})};
    Value a_1067 = _values1[0];
    Value b_1068 = _values1[1];
    Value box_1069 = _values1[2];
    Value p_1070 = _values1[3];
    if ((((((((((((((((!((sweep_1066).truth()) && !((ctx.get(bar_1065, Value{"stale"})).truth())) && (ctx.get(bar_1065, Value{"bodyGeneration"}) == ctx.get(p_1070, Value{"generation"}))) && (ctx.get(box_1069, Value{1.0})).truth()) && (ctx.get(box_1069, Value{1.0}) <= ctx.get(a_1067, Value{1.0}))) && (ctx.get(a_1067, Value{1.0}) <= ctx.get(box_1069, Value{4.0}))) && (ctx.get(box_1069, Value{2.0}) <= ctx.get(a_1067, Value{2.0}))) && (ctx.get(a_1067, Value{2.0}) <= ctx.get(box_1069, Value{5.0}))) && (ctx.get(box_1069, Value{3.0}) <= ctx.get(a_1067, Value{3.0}))) && (ctx.get(a_1067, Value{3.0}) <= ctx.get(box_1069, Value{6.0}))) && (ctx.get(box_1069, Value{1.0}) <= ctx.get(b_1068, Value{1.0}))) && (ctx.get(b_1068, Value{1.0}) <= ctx.get(box_1069, Value{4.0}))) && (ctx.get(box_1069, Value{2.0}) <= ctx.get(b_1068, Value{2.0}))) && (ctx.get(b_1068, Value{2.0}) <= ctx.get(box_1069, Value{5.0}))) && (ctx.get(box_1069, Value{3.0}) <= ctx.get(b_1068, Value{3.0}))) && (ctx.get(b_1068, Value{3.0}) <= ctx.get(box_1069, Value{6.0})))) {
        return Row{};
    }
    const auto _values2 = join({ Row{Value{std::min((ctx.get(a_1067, Value{1.0})).number(), (ctx.get(b_1068, Value{1.0})).number())}, Value{std::min((ctx.get(a_1067, Value{2.0})).number(), (ctx.get(b_1068, Value{2.0})).number())}}, Row{Value{std::min((ctx.get(a_1067, Value{3.0})).number(), (ctx.get(b_1068, Value{3.0})).number())}} });
    Value lx_1071 = _values2[0];
    Value ly_1072 = _values2[1];
    Value lz_1073 = _values2[2];
    const auto _values3 = join({ Row{Value{std::max((ctx.get(a_1067, Value{1.0})).number(), (ctx.get(b_1068, Value{1.0})).number())}, Value{std::max((ctx.get(a_1067, Value{2.0})).number(), (ctx.get(b_1068, Value{2.0})).number())}}, Row{Value{std::max((ctx.get(a_1067, Value{3.0})).number(), (ctx.get(b_1068, Value{3.0})).number())}} });
    Value hx_1074 = _values3[0];
    Value hy_1075 = _values3[1];
    Value hz_1076 = _values3[2];
    if (((sweep_1066).truth() && (ctx.get(ctx.get(bar_1065, Value{"lastA"}), Value{1.0})).truth())) {
        {
            const auto _values4 = Row{ctx.get(bar_1065, Value{"lastA"}), ctx.get(bar_1065, Value{"lastB"})};
            b_1068 = _values4[1];
            a_1067 = _values4[0];
        }
        {
            const auto _values5 = join({ Row{call(ctx, { min_24->value, Row{lx_1071, ctx.get(a_1067, Value{1.0}), ctx.get(b_1068, Value{1.0})} })[0], call(ctx, { min_24->value, Row{ly_1072, ctx.get(a_1067, Value{2.0}), ctx.get(b_1068, Value{2.0})} })[0]}, call(ctx, { min_24->value, Row{lz_1073, ctx.get(a_1067, Value{3.0}), ctx.get(b_1068, Value{3.0})} }) });
            lz_1073 = _values5[2];
            ly_1072 = _values5[1];
            lx_1071 = _values5[0];
        }
        {
            const auto _values6 = join({ Row{call(ctx, { max_23->value, Row{hx_1074, ctx.get(a_1067, Value{1.0}), ctx.get(b_1068, Value{1.0})} })[0], call(ctx, { max_23->value, Row{hy_1075, ctx.get(a_1067, Value{2.0}), ctx.get(b_1068, Value{2.0})} })[0]}, call(ctx, { max_23->value, Row{hz_1076, ctx.get(a_1067, Value{3.0}), ctx.get(b_1068, Value{3.0})} }) });
            hz_1076 = _values6[2];
            hy_1075 = _values6[1];
            hx_1074 = _values6[0];
        }
    }
    Value rebuild_1077 = ([&] { const Value _operand7 = ([&] { const Value _operand8 = ([&] { const Value _operand9 = ([&] { const Value _operand10 = ([&] { const Value _operand11 = ([&] { const Value _operand12 = Value{!((ctx.get(box_1069, Value{1.0})).truth())}; return !_operand12.truth() ? Value{(lx_1071 < ctx.get(box_1069, Value{1.0}))} : _operand12; }()); return !_operand11.truth() ? Value{(ly_1072 < ctx.get(box_1069, Value{2.0}))} : _operand11; }()); return !_operand10.truth() ? Value{(lz_1073 < ctx.get(box_1069, Value{3.0}))} : _operand10; }()); return !_operand9.truth() ? Value{(ctx.get(box_1069, Value{4.0}) < hx_1074)} : _operand9; }()); return !_operand8.truth() ? Value{(ctx.get(box_1069, Value{5.0}) < hy_1075)} : _operand8; }()); return !_operand7.truth() ? Value{(ctx.get(box_1069, Value{6.0}) < hz_1076)} : _operand7; }());
    if (((!((rebuild_1077).truth()) && !((ctx.get(bar_1065, Value{"stale"})).truth())) && (ctx.get(bar_1065, Value{"bodyGeneration"}) == ctx.get(p_1070, Value{"generation"})))) {
        return Row{};
    }
    if ((rebuild_1077).truth()) {
        {
            const Value _table13 = box_1069;
            const Value _key14 = Value{1.0};
            const Value _table15 = box_1069;
            const Value _key16 = Value{2.0};
            const Value _table17 = box_1069;
            const Value _key18 = Value{3.0};
            const Value _table19 = box_1069;
            const Value _key20 = Value{4.0};
            const Value _table21 = box_1069;
            const Value _key22 = Value{5.0};
            const Value _table23 = box_1069;
            const Value _key24 = Value{6.0};
            const auto _values25 = Row{Value{((lx_1071).number() - .012)}, Value{((ly_1072).number() - .012)}, Value{((lz_1073).number() - .012)}, Value{((hx_1074).number() + .012)}, Value{((hy_1075).number() + .012)}, Value{((hz_1076).number() + .012)}};
            ctx.set(_table23, _key24, _values25[5]);
            ctx.set(_table21, _key22, _values25[4]);
            ctx.set(_table19, _key20, _values25[3]);
            ctx.set(_table17, _key18, _values25[2]);
            ctx.set(_table15, _key16, _values25[1]);
            ctx.set(_table13, _key14, _values25[0]);
        }
    }
    Value r_1078 = ctx.get(ctx.get(bar_1065, Value{"shape"}), Value{9.0});
    {
        const auto _values26 = Row{Value{((ctx.get(box_1069, Value{1.0})).number() - (r_1078).number())}, Value{((ctx.get(box_1069, Value{2.0})).number() - (r_1078).number())}, Value{((ctx.get(box_1069, Value{3.0})).number() - (r_1078).number())}};
        lz_1073 = _values26[2];
        ly_1072 = _values26[1];
        lx_1071 = _values26[0];
    }
    {
        const auto _values27 = Row{Value{((ctx.get(box_1069, Value{4.0})).number() + (r_1078).number())}, Value{((ctx.get(box_1069, Value{5.0})).number() + (r_1078).number())}, Value{((ctx.get(box_1069, Value{6.0})).number() + (r_1078).number())}};
        hz_1076 = _values27[2];
        hy_1075 = _values27[1];
        hx_1074 = _values27[0];
    }
    if ((!((ctx.get(bar_1065, Value{"scanHits"})).truth()) && ((rebuild_1077).truth() || (ctx.get(bar_1065, Value{"stale"})).truth()))) {
        put(ctx, { bar_1065, Value{"stale"}, Value{} });
        put(ctx, { bar_1065, Value{"setVersion"}, Value{((ctx.get(bar_1065, Value{"setVersion"})).number() + 1.0)} });
        Value near_1079 = ctx.get(bar_1065, Value{"nearby"});
        Value count_1080 = Value{0.0};
        {
            const Value _table29 = ctx.get(bar_1065, Value{"hits"});
            for (int _index30 = 1;; ++_index30) {
                const Value _entry28 = ctx.get(_table29, Value{_index30});
                if (_entry28.isNil()) break;
                Value i_1081 = Value{_index30};
                Value point_1082 = _entry28;
                const auto _values31 = Row{ctx.get(point_1082, Value{"state"}), Value{((ctx.get(point_1082, Value{"radius"})).number() + .015)}};
                Value k_1083 = _values31[0];
                Value margin_1084 = _values31[1];
                if (((((((Value{((lz_1073).number() - (margin_1084).number())} <= ctx.get(k_1083, Value{"bz"})) && (ctx.get(k_1083, Value{"bz"}) <= Value{((hz_1076).number() + (margin_1084).number())})) && (Value{((lx_1071).number() - (margin_1084).number())} <= ctx.get(k_1083, Value{"bx"}))) && (ctx.get(k_1083, Value{"bx"}) <= Value{((hx_1074).number() + (margin_1084).number())})) && (Value{((ly_1072).number() - (margin_1084).number())} <= ctx.get(k_1083, Value{"by"}))) && (ctx.get(k_1083, Value{"by"}) <= Value{((hy_1075).number() + (margin_1084).number())}))) {
                    count_1080 = Value{((count_1080).number() + 1.0)};
                    put(ctx, { near_1079, count_1080, i_1081 });
                    put(ctx, { ctx.get(bar_1065, Value{"included"}), k_1083, ctx.get(bar_1065, Value{"setVersion"}) });
                }
            }
        }
        {
            double _index32 = ((count_1080).number() + 1.0);
            const double _limit33 = static_cast<double>(ctx.length(near_1079));
            for (; _index32 <= _limit33; ++_index32) {
                Value i_1085 = Value{_index32};
                put(ctx, { near_1079, i_1085, Value{} });
            }
        }
    }
    if ((ctx.get(bar_1065, Value{"scanBodies"})).truth()) {
        put(ctx, { bar_1065, Value{"bodyGeneration"}, ctx.get(p_1070, Value{"generation"}) });
    }
    else if (((rebuild_1077).truth() || (ctx.get(bar_1065, Value{"bodyGeneration"}) != ctx.get(p_1070, Value{"generation"})))) {
        put(ctx, { bar_1065, Value{"bodyGeneration"}, ctx.get(p_1070, Value{"generation"}) });
        Value near_1086 = ctx.get(bar_1065, Value{"nearBodies"});
        Value count_1087 = Value{0.0};
        {
            const Value _table36 = ctx.get(bar_1065, Value{"bodies"});
            for (int _index37 = 1;; ++_index37) {
                const Value _entry35 = ctx.get(_table36, Value{_index37});
                if (_entry35.isNil()) break;
                Value i_1088 = Value{_index37};
                Value id_1089 = _entry35;
                Value fat_1090 = ctx.get(ctx.get(p_1070, Value{"fat"}), id_1089);
                if ((!((ctx.get(fat_1090, Value{1.0})).truth()) || ((((((ctx.get(fat_1090, Value{3.0}) <= hz_1076) && (lz_1073 <= ctx.get(fat_1090, Value{6.0}))) && (ctx.get(fat_1090, Value{1.0}) <= hx_1074)) && (lx_1071 <= ctx.get(fat_1090, Value{4.0}))) && (ctx.get(fat_1090, Value{2.0}) <= hy_1075)) && (ly_1072 <= ctx.get(fat_1090, Value{5.0}))))) {
                    count_1087 = Value{((count_1087).number() + 1.0)};
                    put(ctx, { near_1086, count_1087, i_1088 });
                }
            }
        }
        {
            double _index38 = ((count_1087).number() + 1.0);
            const double _limit39 = static_cast<double>(ctx.length(near_1086));
            for (; _index38 <= _limit39; ++_index38) {
                Value i_1091 = Value{_index38};
                put(ctx, { near_1086, i_1091, Value{} });
            }
        }
    }
    return {};
}

// IAS reference, line 1606
Row translateNode_1606_79(Context& ctx, const Row& args, Cell* min_24, Cell* abs_25) {
    Value s_1093 = args[0];
    Value x_1094 = args[1];
    Value y_1095 = args[2];
    Value z_1096 = args[3];
    Value p_1097 = args[4];
    {
        const Value _table1 = s_1093;
        const Value _key2 = Value{1.0};
        const Value _table3 = s_1093;
        const Value _key4 = Value{2.0};
        const Value _table5 = s_1093;
        const Value _key6 = Value{3.0};
        const auto _values7 = Row{Value{((ctx.get(s_1093, Value{1.0})).number() + (x_1094).number())}, Value{((ctx.get(s_1093, Value{2.0})).number() + (y_1095).number())}, Value{((ctx.get(s_1093, Value{3.0})).number() + (z_1096).number())}};
        ctx.set(_table5, _key6, _values7[2]);
        ctx.set(_table3, _key4, _values7[1]);
        ctx.set(_table1, _key2, _values7[0]);
    }
    put(ctx, { s_1093, Value{"revision"}, Value{((ctx.get(s_1093, Value{"revision"})).number() + 1.0)} });
    Value chain_1098 = ctx.get(s_1093, Value{"dynamicChain"});
    if (((((ctx.get(chain_1098, Value{"tailSite"})).truth() && (Value{(static_cast<double>(ctx.length(chain_1098)) - 2.0)} <= ctx.get(s_1093, Value{"dynamicIndex"}))) && (ctx.get(p_1097, Value{"tailClock"})).truth()) && (Value{1e-14} < Value{((((x_1094).number() * (x_1094).number()) + ((y_1095).number() * (y_1095).number())) + ((z_1096).number() * (z_1096).number()))}))) {
        put(ctx, { chain_1098, Value{"lastTailContact"}, ctx.get(p_1097, Value{"tailClock"}) });
        put(ctx, { ctx.get(chain_1098, Value{"tailSite"}), Value{"fade"}, Value{1.0} });
    }
    put(ctx, { chain_1098, Value{"dynamicDirty"}, Value{std::min((([&] { const Value _operand8 = ctx.get(chain_1098, Value{"dynamicDirty"}); return !_operand8.truth() ? ctx.get(s_1093, Value{"dynamicIndex"}) : _operand8; }())).number(), (ctx.get(s_1093, Value{"dynamicIndex"})).number())} });
    if (((ctx.get(s_1093, Value{"watch"})).truth() && !((ctx.get(p_1097, Value{"projectingStrips"})).truth()))) {
        updateDynamicPoint_1539_77(ctx, Row{p_1097, s_1093}, abs_25);
    }
    return {};
}

// IAS reference, line 1623
Row extendReach_1623_80(Context& ctx, const Row& args, Cell* pushEdge_518, Cell* min_24, Cell* abs_25) {
    Value bar_1100 = args[0];
    Value chain_1101 = args[1];
    Value index_1102 = args[2];
    Value nx_1103 = args[3];
    Value ny_1104 = args[4];
    Value nz_1105 = args[5];
    Value depth_1106 = args[6];
    if (((depth_1106 <= Value{1e-7}) || (index_1102 < Value{2.0}))) {
        return Row{};
    }
    const auto _values1 = Row{ctx.get(chain_1101, index_1102), ctx.get(chain_1101, Value{((index_1102).number() - 1.0)})};
    Value s_1107 = _values1[0];
    Value parent_1108 = _values1[1];
    Value length_1109 = ctx.get(([&] { const Value _operand2 = ctx.get(s_1107, Value{"animation"}); return !_operand2.truth() ? s_1107 : _operand2; }()), Value{"length"});
    Value height_1110 = Value{(((((ctx.get(s_1107, Value{1.0})).number() - (ctx.get(parent_1108, Value{1.0})).number()) * (nx_1103).number()) + (((ctx.get(s_1107, Value{2.0})).number() - (ctx.get(parent_1108, Value{2.0})).number()) * (ny_1104).number())) + (((ctx.get(s_1107, Value{3.0})).number() - (ctx.get(parent_1108, Value{3.0})).number()) * (nz_1105).number()))};
    Value missing_1111 = Value{(((height_1110).number() + (depth_1106).number()) - (length_1109).number())};
    if ((Value{1e-7} < missing_1111)) {
        extendReach_1623_80(ctx, Row{bar_1100, chain_1101, Value{((index_1102).number() - 1.0)}, nx_1103, ny_1104, nz_1105, missing_1111}, pushEdge_518, min_24, abs_25);
    }
    const auto _values3 = Row{ctx.get(s_1107, Value{1.0}), ctx.get(s_1107, Value{2.0}), ctx.get(s_1107, Value{3.0})};
    Value x_1112 = _values3[0];
    Value y_1113 = _values3[1];
    Value z_1114 = _values3[2];
    call(ctx, { pushEdge_518->value, Row{parent_1108, s_1107, Value{1.0}, nx_1103, ny_1104, nz_1105, Value{std::min((depth_1106).number(), (length_1109).number())}, Value{false}} });
    const auto _values4 = Row{Value{((ctx.get(s_1107, Value{1.0})).number() - (x_1112).number())}, Value{((ctx.get(s_1107, Value{2.0})).number() - (y_1113).number())}, Value{((ctx.get(s_1107, Value{3.0})).number() - (z_1114).number())}};
    Value dx_1115 = _values4[0];
    Value dy_1116 = _values4[1];
    Value dz_1117 = _values4[2];
    {
        const Value _table5 = s_1107;
        const Value _key6 = Value{1.0};
        const Value _table7 = s_1107;
        const Value _key8 = Value{2.0};
        const Value _table9 = s_1107;
        const Value _key10 = Value{3.0};
        const auto _values11 = Row{x_1112, y_1113, z_1114};
        ctx.set(_table9, _key10, _values11[2]);
        ctx.set(_table7, _key8, _values11[1]);
        ctx.set(_table5, _key6, _values11[0]);
    }
    {
        double _index12 = (index_1102).number();
        const double _limit13 = static_cast<double>(ctx.length(chain_1101));
        for (; _index12 <= _limit13; ++_index12) {
            Value i_1118 = Value{_index12};
            translateNode_1606_79(ctx, Row{ctx.get(chain_1101, i_1118), dx_1115, dy_1116, dz_1117, ctx.get(bar_1100, Value{"p"})}, min_24, abs_25);
        }
    }
    return {};
}

// IAS reference, line 1637
Row moveOwner_1637_81(Context& ctx, const Row& args, Cell* max_23, Cell* pushEdge_518, Cell* min_24, Cell* abs_25) {
    Value bar_1120 = args[0];
    Value s_1121 = args[1];
    Value endPoint_1122 = args[2];
    Value weight_1123 = args[3];
    Value nx_1124 = args[4];
    Value ny_1125 = args[5];
    Value nz_1126 = args[6];
    Value amount_1127 = args[7];
    Value arc_1128 = args[8];
    if ((weight_1123 <= Value{0.0})) {
        return Row{Value{0.0}};
    }
    const auto _values1 = Row{ctx.get(s_1121, Value{1.0}), ctx.get(s_1121, Value{2.0}), ctx.get(s_1121, Value{3.0})};
    Value x_1129 = _values1[0];
    Value y_1130 = _values1[1];
    Value z_1131 = _values1[2];
    if (((arc_1128).truth() && (Value{1.0} < ctx.get(s_1121, Value{"dynamicIndex"})))) {
        Value parent_1132 = ctx.get(ctx.get(s_1121, Value{"dynamicChain"}), Value{((ctx.get(s_1121, Value{"dynamicIndex"})).number() - 1.0)});
        if ((((ctx.get(ctx.get(bar_1120, Value{"p"}), Value{"dynamicOnly"})).truth() && (ctx.get(bar_1120, Value{"atJoints"})).truth()) && (ctx.get(ctx.get(bar_1120, Value{"ownerA"}), Value{"dynamicChain"}) != ctx.get(ctx.get(bar_1120, Value{"ownerB"}), Value{"dynamicChain"})))) {
            Value height_1133 = Value{(((((ctx.get(s_1121, Value{1.0})).number() - (ctx.get(parent_1132, Value{1.0})).number()) * (nx_1124).number()) + (((ctx.get(s_1121, Value{2.0})).number() - (ctx.get(parent_1132, Value{2.0})).number()) * (ny_1125).number())) + (((ctx.get(s_1121, Value{3.0})).number() - (ctx.get(parent_1132, Value{3.0})).number()) * (nz_1126).number()))};
            Value missing_1134 = Value{(((height_1133).number() + ((weight_1123).number() * (amount_1127).number())) - (ctx.get(([&] { const Value _operand2 = ctx.get(s_1121, Value{"animation"}); return !_operand2.truth() ? s_1121 : _operand2; }()), Value{"length"})).number())};
            if (((Value{1e-7} < missing_1134) && (Value{2.0} < ctx.get(s_1121, Value{"dynamicIndex"})))) {
                extendReach_1623_80(ctx, Row{bar_1120, ctx.get(s_1121, Value{"dynamicChain"}), Value{((ctx.get(s_1121, Value{"dynamicIndex"})).number() - 1.0)}, nx_1124, ny_1125, nz_1126, missing_1134}, pushEdge_518, min_24, abs_25);
                Value gain_1135 = Value{(((((ctx.get(s_1121, Value{1.0})).number() - (x_1129).number()) * (nx_1124).number()) + (((ctx.get(s_1121, Value{2.0})).number() - (y_1130).number()) * (ny_1125).number())) + (((ctx.get(s_1121, Value{3.0})).number() - (z_1131).number()) * (nz_1126).number()))};
                amount_1127 = Value{std::max(0.0, ((amount_1127).number() - ((gain_1135).number() / (weight_1123).number())))};
            }
        }
        Value chain_1136 = ctx.get(s_1121, Value{"dynamicChain"});
        Value follow_1137 = ctx.get(chain_1136, Value{"dynamicFollow"});
        if (((((follow_1137).truth() && (Value{0.0} < follow_1137)) && (ctx.get(s_1121, Value{"dynamicIndex"}) < Value{static_cast<double>(ctx.length(chain_1136))})) && (ctx.get(ctx.get(bar_1120, Value{"ownerA"}), Value{"dynamicChain"}) != ctx.get(ctx.get(bar_1120, Value{"ownerB"}), Value{"dynamicChain"})))) {
            const auto _values3 = Row{ctx.get(s_1121, Value{1.0}), ctx.get(s_1121, Value{2.0}), ctx.get(s_1121, Value{3.0})};
            Value px_1138 = _values3[0];
            Value py_1139 = _values3[1];
            Value pz_1140 = _values3[2];
            call(ctx, { pushEdge_518->value, Row{parent_1132, s_1121, Value{1.0}, nx_1124, ny_1125, nz_1126, Value{((weight_1123).number() * (amount_1127).number())}, Value{false}} });
            const auto _values4 = Row{Value{(((ctx.get(s_1121, Value{1.0})).number() - (px_1138).number()) * (follow_1137).number())}, Value{(((ctx.get(s_1121, Value{2.0})).number() - (py_1139).number()) * (follow_1137).number())}, Value{(((ctx.get(s_1121, Value{3.0})).number() - (pz_1140).number()) * (follow_1137).number())}};
            Value dx_1141 = _values4[0];
            Value dy_1142 = _values4[1];
            Value dz_1143 = _values4[2];
            if ((((dx_1141 != Value{0.0}) || (dy_1142 != Value{0.0})) || (dz_1143 != Value{0.0}))) {
                {
                    double _index5 = ((ctx.get(s_1121, Value{"dynamicIndex"})).number() + 1.0);
                    const double _limit6 = static_cast<double>(ctx.length(chain_1136));
                    for (; _index5 <= _limit6; ++_index5) {
                        Value child_1144 = Value{_index5};
                        translateNode_1606_79(ctx, Row{ctx.get(chain_1136, child_1144), dx_1141, dy_1142, dz_1143, ctx.get(bar_1120, Value{"p"})}, min_24, abs_25);
                    }
                }
            }
        }
        else {
            call(ctx, { pushEdge_518->value, Row{parent_1132, s_1121, Value{1.0}, nx_1124, ny_1125, nz_1126, Value{((weight_1123).number() * (amount_1127).number())}, Value{false}} });
        }
        const auto _values8 = Row{Value{((ctx.get(s_1121, Value{1.0})).number() - (x_1129).number())}, Value{((ctx.get(s_1121, Value{2.0})).number() - (y_1130).number())}, Value{((ctx.get(s_1121, Value{3.0})).number() - (z_1131).number())}};
        Value dx_1145 = _values8[0];
        Value dy_1146 = _values8[1];
        Value dz_1147 = _values8[2];
        {
            const Value _table9 = s_1121;
            const Value _key10 = Value{1.0};
            const Value _table11 = s_1121;
            const Value _key12 = Value{2.0};
            const Value _table13 = s_1121;
            const Value _key14 = Value{3.0};
            const auto _values15 = Row{x_1129, y_1130, z_1131};
            ctx.set(_table13, _key14, _values15[2]);
            ctx.set(_table11, _key12, _values15[1]);
            ctx.set(_table9, _key10, _values15[0]);
        }
        translateNode_1606_79(ctx, Row{s_1121, dx_1145, dy_1146, dz_1147, ctx.get(bar_1120, Value{"p"})}, min_24, abs_25);
        {
            const Value _table16 = endPoint_1122;
            const Value _key17 = Value{1.0};
            const Value _table18 = endPoint_1122;
            const Value _key19 = Value{2.0};
            const Value _table20 = endPoint_1122;
            const Value _key21 = Value{3.0};
            const auto _values22 = Row{Value{((ctx.get(endPoint_1122, Value{1.0})).number() + (dx_1145).number())}, Value{((ctx.get(endPoint_1122, Value{2.0})).number() + (dy_1146).number())}, Value{((ctx.get(endPoint_1122, Value{3.0})).number() + (dz_1147).number())}};
            ctx.set(_table20, _key21, _values22[2]);
            ctx.set(_table18, _key19, _values22[1]);
            ctx.set(_table16, _key17, _values22[0]);
        }
        return Row{Value{(std::max(0.0, ((((dx_1145).number() * (nx_1124).number()) + ((dy_1146).number() * (ny_1125).number())) + ((dz_1147).number() * (nz_1126).number()))) * (weight_1123).number())}};
    }
    Value delta_1148 = Value{((weight_1123).number() * (amount_1127).number())};
    const auto _values23 = Row{Value{((delta_1148).number() * (nx_1124).number())}, Value{((delta_1148).number() * (ny_1125).number())}, Value{((delta_1148).number() * (nz_1126).number())}};
    Value dx_1149 = _values23[0];
    Value dy_1150 = _values23[1];
    Value dz_1151 = _values23[2];
    translateNode_1606_79(ctx, Row{s_1121, dx_1149, dy_1150, dz_1151, ctx.get(bar_1120, Value{"p"})}, min_24, abs_25);
    {
        const Value _table24 = endPoint_1122;
        const Value _key25 = Value{1.0};
        const Value _table26 = endPoint_1122;
        const Value _key27 = Value{2.0};
        const Value _table28 = endPoint_1122;
        const Value _key29 = Value{3.0};
        const auto _values30 = Row{Value{((ctx.get(endPoint_1122, Value{1.0})).number() + (dx_1149).number())}, Value{((ctx.get(endPoint_1122, Value{2.0})).number() + (dy_1150).number())}, Value{((ctx.get(endPoint_1122, Value{3.0})).number() + (dz_1151).number())}};
        ctx.set(_table28, _key29, _values30[2]);
        ctx.set(_table26, _key27, _values30[1]);
        ctx.set(_table24, _key25, _values30[0]);
    }
    return Row{Value{((delta_1148).number() * (weight_1123).number())}};
}

// IAS reference, line 1683
Row pushReceiver_1683_82(Context& ctx, const Row& args, Cell* pushEdge_518, Cell* min_24, Cell* abs_25) {
    Value bar_1153 = args[0];
    Value s_1154 = args[1];
    Value nx_1155 = args[2];
    Value ny_1156 = args[3];
    Value nz_1157 = args[4];
    Value amount_1158 = args[5];
    Value fitPair_1159 = args[6];
    if (((((ctx.get(bar_1153, Value{"relaxBridge"})).truth() || (fitPair_1159).truth()) && (Value{1.0} < ctx.get(s_1154, Value{"dynamicIndex"}))) && (ctx.get(([&] { const Value _operand1 = ctx.get(s_1154, Value{"animation"}); return !_operand1.truth() ? s_1154 : _operand1; }()), Value{"length"})).truth())) {
        const auto _values2 = Row{ctx.get(s_1154, Value{1.0}), ctx.get(s_1154, Value{2.0}), ctx.get(s_1154, Value{3.0})};
        Value x_1160 = _values2[0];
        Value y_1161 = _values2[1];
        Value z_1162 = _values2[2];
        call(ctx, { pushEdge_518->value, Row{ctx.get(ctx.get(s_1154, Value{"dynamicChain"}), Value{((ctx.get(s_1154, Value{"dynamicIndex"})).number() - 1.0)}), s_1154, Value{1.0}, nx_1155, ny_1156, nz_1157, amount_1158, Value{false}} });
        const auto _values3 = Row{Value{((ctx.get(s_1154, Value{1.0})).number() - (x_1160).number())}, Value{((ctx.get(s_1154, Value{2.0})).number() - (y_1161).number())}, Value{((ctx.get(s_1154, Value{3.0})).number() - (z_1162).number())}};
        Value dx_1163 = _values3[0];
        Value dy_1164 = _values3[1];
        Value dz_1165 = _values3[2];
        {
            const Value _table4 = s_1154;
            const Value _key5 = Value{1.0};
            const Value _table6 = s_1154;
            const Value _key7 = Value{2.0};
            const Value _table8 = s_1154;
            const Value _key9 = Value{3.0};
            const auto _values10 = Row{x_1160, y_1161, z_1162};
            ctx.set(_table8, _key9, _values10[2]);
            ctx.set(_table6, _key7, _values10[1]);
            ctx.set(_table4, _key5, _values10[0]);
        }
        translateNode_1606_79(ctx, Row{s_1154, dx_1163, dy_1164, dz_1165, ctx.get(bar_1153, Value{"p"})}, min_24, abs_25);
    }
    else {
        translateNode_1606_79(ctx, Row{s_1154, Value{((nx_1155).number() * (amount_1158).number())}, Value{((ny_1156).number() * (amount_1158).number())}, Value{((nz_1157).number() * (amount_1158).number())}, ctx.get(bar_1153, Value{"p"})}, min_24, abs_25);
    }
    return {};
}

// IAS reference, line 1697
Row pushDynamic_1697_83(Context& ctx, const Row& args, Cell* min_24, Cell* pushEdge_518, Cell* abs_25, Cell* max_23) {
    Value bar_1167 = args[0];
    Value t_1168 = args[1];
    Value nx_1169 = args[2];
    Value ny_1170 = args[3];
    Value nz_1171 = args[4];
    Value depth_1172 = args[5];
    Value target_1173 = args[6];
    Value fitPair_1174 = args[7];
    if ((depth_1172 <= Value{1e-7})) {
        return Row{Value{0.0}};
    }
    const auto _values1 = Row{ctx.get(bar_1167, Value{"a"}), ctx.get(bar_1167, Value{"b"})};
    Value a_1175 = _values1[0];
    Value b_1176 = _values1[1];
    const auto _values2 = Row{ctx.get(bar_1167, Value{"ownerA"}), ctx.get(bar_1167, Value{"ownerB"})};
    Value first_1177 = _values2[0];
    Value second_1178 = _values2[1];
    const auto _values3 = Row{Value{(1.0 - (t_1168).number())}, t_1168};
    Value wa_1179 = _values3[0];
    Value wb_1180 = _values3[1];
    if ((first_1177 == second_1178)) {
        {
            const auto _values4 = Row{Value{1.0}, Value{0.0}};
            wb_1180 = _values4[1];
            wa_1179 = _values4[0];
        }
    }
    if ((ctx.get(first_1177, Value{"pinned"})).truth()) {
        wa_1179 = Value{0.0};
    }
    if ((ctx.get(second_1178, Value{"pinned"})).truth()) {
        wb_1180 = Value{0.0};
    }
    Value mass_1181 = Value{((((wa_1179).number() * (wa_1179).number()) + ((wb_1180).number() * (wb_1180).number())) + (([&] { const Value _operand5 = ([&] { const Value _operand6 = target_1173; return _operand6.truth() ? Value{1.0} : _operand6; }()); return !_operand5.truth() ? Value{0.0} : _operand5; }())).number())};
    if ((mass_1181 < Value{1e-10})) {
        return Row{Value{0.0}};
    }
    Value amount_1182 = Value{((depth_1172).number() / (mass_1181).number())};
    if (!((target_1173).truth())) {
        if (((ctx.get(ctx.get(bar_1167, Value{"p"}), Value{"projectingStrips"})).truth() && !((ctx.get(ctx.get(bar_1167, Value{"p"}), Value{"dynamicOnly"})).truth()))) {
            amount_1182 = Value{((amount_1182).number() + std::min(.002, (.25 * (amount_1182).number())))};
        }
        if ((Value{0.0} < wa_1179)) {
            amount_1182 = Value{std::min((amount_1182).number(), ((ctx.get(([&] { const Value _operand7 = ctx.get(first_1177, Value{"animation"}); return !_operand7.truth() ? first_1177 : _operand7; }()), Value{"length"})).number() / (wa_1179).number()))};
        }
        if ((Value{0.0} < wb_1180)) {
            amount_1182 = Value{std::min((amount_1182).number(), ((ctx.get(([&] { const Value _operand8 = ctx.get(second_1178, Value{"animation"}); return !_operand8.truth() ? second_1178 : _operand8; }()), Value{"length"})).number() / (wb_1180).number()))};
        }
    }
    if ((target_1173).truth()) {
        pushReceiver_1683_82(ctx, Row{bar_1167, target_1173, Value{(-(nx_1169).number())}, Value{(-(ny_1170).number())}, Value{(-(nz_1171).number())}, amount_1182, fitPair_1174}, pushEdge_518, min_24, abs_25);
    }
    Value arc_1183 = ([&] { const Value _operand9 = fitPair_1174; return !_operand9.truth() ? ([&] { const Value _operand10 = Value{!((target_1173).truth())}; return _operand10.truth() ? ([&] { const Value _operand11 = ([&] { const Value _operand12 = ctx.get(ctx.get(bar_1167, Value{"p"}), Value{"dynamicOnly"}); return !_operand12.truth() ? ctx.get(bar_1167, Value{"relaxBridge"}) : _operand12; }()); return !_operand11.truth() ? ctx.get(bar_1167, Value{"paired"}) : _operand11; }()) : _operand10; }()) : _operand9; }());
    const auto _values13 = Row{ctx.get(a_1175, Value{1.0}), ctx.get(a_1175, Value{2.0}), ctx.get(a_1175, Value{3.0})};
    Value beforeX_1184 = _values13[0];
    Value beforeY_1185 = _values13[1];
    Value beforeZ_1186 = _values13[2];
    Value applied_1187 = moveOwner_1637_81(ctx, Row{bar_1167, first_1177, a_1175, wa_1179, nx_1169, ny_1170, nz_1171, amount_1182, arc_1183}, max_23, pushEdge_518, min_24, abs_25)[0];
    if ((first_1177 == second_1178)) {
        if ((ctx.get(ctx.get(bar_1167, Value{"shape"}), Value{10.0}) != Value{2.0})) {
            {
                const Value _table14 = b_1176;
                const Value _key15 = Value{1.0};
                const Value _table16 = b_1176;
                const Value _key17 = Value{2.0};
                const Value _table18 = b_1176;
                const Value _key19 = Value{3.0};
                const auto _values20 = Row{Value{(((ctx.get(b_1176, Value{1.0})).number() + (ctx.get(a_1175, Value{1.0})).number()) - (beforeX_1184).number())}, Value{(((ctx.get(b_1176, Value{2.0})).number() + (ctx.get(a_1175, Value{2.0})).number()) - (beforeY_1185).number())}, Value{(((ctx.get(b_1176, Value{3.0})).number() + (ctx.get(a_1175, Value{3.0})).number()) - (beforeZ_1186).number())}};
                ctx.set(_table18, _key19, _values20[2]);
                ctx.set(_table16, _key17, _values20[1]);
                ctx.set(_table14, _key15, _values20[0]);
            }
        }
    }
    else {
        applied_1187 = Value{((applied_1187).number() + (moveOwner_1637_81(ctx, Row{bar_1167, second_1178, b_1176, wb_1180, nx_1169, ny_1170, nz_1171, amount_1182, arc_1183}, max_23, pushEdge_518, min_24, abs_25)[0]).number())};
    }
    return Row{Value{((applied_1187).number() + (([&] { const Value _operand21 = ([&] { const Value _operand22 = target_1173; return _operand22.truth() ? amount_1182 : _operand22; }()); return !_operand21.truth() ? Value{0.0} : _operand21; }())).number())}};
}

// IAS reference, line 1733
Row planeParticles_1733_84(Context& ctx, const Row& args, Cell* min_24, Cell* pushEdge_518, Cell* abs_25, Cell* max_23) {
    Value bar_1189 = args[0];
    const auto _values1 = Row{ctx.get(bar_1189, Value{"a"}), ctx.get(bar_1189, Value{"b"})};
    Value a_1190 = _values1[0];
    Value b_1191 = _values1[1];
    const auto _values2 = Row{ctx.get(a_1190, Value{1.0}), ctx.get(a_1190, Value{2.0}), ctx.get(a_1190, Value{3.0})};
    Value ax_1192 = _values2[0];
    Value ay_1193 = _values2[1];
    Value az_1194 = _values2[2];
    const auto _values3 = Row{ctx.get(b_1191, Value{1.0}), ctx.get(b_1191, Value{2.0}), ctx.get(b_1191, Value{3.0})};
    Value nx_1195 = _values3[0];
    Value ny_1196 = _values3[1];
    Value nz_1197 = _values3[2];
    Value owner_1198 = ctx.get(bar_1189, Value{"ownerA"});
    Value movable_1199 = Value{!((ctx.get(owner_1198, Value{"pinned"})).truth())};
    Value share_1200 = ([&] { const Value _operand4 = ([&] { const Value _operand5 = movable_1199; return _operand5.truth() ? Value{.5} : _operand5; }()); return !_operand4.truth() ? Value{1.0} : _operand4; }());
    Value peak_1201 = Value{0.0};
    Value hits_1202 = ctx.get(bar_1189, Value{"hits"});
    Value previous_1203 = ctx.get(bar_1189, Value{"activePlane"});
    put(ctx, { bar_1189, Value{"activePlane"}, Value{} });
    {
        double _index6 = 1.0;
        const double _limit7 = static_cast<double>(ctx.length(hits_1202));
        for (; _index6 <= _limit7; ++_index6) {
            Value i_1204 = Value{_index6};
            Value point_1205 = ctx.get(hits_1202, i_1204);
            Value s_1206 = ctx.get(point_1205, Value{"state"});
            Value gap_1207 = Value{((((((ctx.get(s_1206, Value{1.0})).number() - (ax_1192).number()) * (nx_1195).number()) + (((ctx.get(s_1206, Value{2.0})).number() - (ay_1193).number()) * (ny_1196).number())) + (((ctx.get(s_1206, Value{3.0})).number() - (az_1194).number()) * (nz_1197).number())) - (ctx.get(point_1205, Value{"radius"})).number())};
            if ((gap_1207 < Value{(-1e-7)})) {
                Value amount_1208 = Value{((-(gap_1207).number()) * (share_1200).number())};
                if (((ctx.get(bar_1189, Value{"relaxBridge"})).truth() && (movable_1199).truth())) {
                    amount_1208 = Value{((amount_1208).number() + std::min(.004, (.56 * (amount_1208).number())))};
                }
                else if (((((((movable_1199).truth() && (ctx.get(ctx.get(bar_1189, Value{"p"}), Value{"live"})).truth()) && (ctx.get(ctx.get(ctx.get(bar_1189, Value{"p"}), Value{"def"}), Value{"links"})).truth()) && (Value{static_cast<double>(ctx.length(hits_1202))} == Value{1.0})) && (ctx.get(owner_1198, Value{"rotationReaders"}) == Value{1.0})) && (Value{static_cast<double>(ctx.length(ctx.get(bar_1189, Value{"bodies"})))} == Value{0.0}))) {
                    if ((previous_1203).truth()) {
                        amount_1208 = Value{((amount_1208).number() + (call(ctx, { min_24->value, Row{Value{.012}, Value{(2.0 * (ctx.get(point_1205, Value{"radius"})).number())}, Value{(.25 * (amount_1208).number())}} })[0]).number())};
                    }
                    put(ctx, { bar_1189, Value{"activePlane"}, point_1205 });
                }
                else if ((((movable_1199).truth() && (ctx.get(ctx.get(bar_1189, Value{"p"}), Value{"dynamicOnly"})).truth()) && (ctx.get(ctx.get(bar_1189, Value{"p"}), Value{"terminalProjection"})).truth())) {
                    amount_1208 = Value{((amount_1208).number() + std::min(.004, (.5 * (amount_1208).number())))};
                }
                pushReceiver_1683_82(ctx, Row{bar_1189, s_1206, nx_1195, ny_1196, nz_1197, amount_1208}, pushEdge_518, min_24, abs_25);
                if ((movable_1199).truth()) {
                    moveOwner_1637_81(ctx, Row{bar_1189, owner_1198, a_1190, Value{1.0}, Value{(-(nx_1195).number())}, Value{(-(ny_1196).number())}, Value{(-(nz_1197).number())}, amount_1208, ctx.get(bar_1189, Value{"relaxBridge"})}, max_23, pushEdge_518, min_24, abs_25);
                    {
                        const auto _values9 = Row{ctx.get(a_1190, Value{1.0}), ctx.get(a_1190, Value{2.0}), ctx.get(a_1190, Value{3.0})};
                        az_1194 = _values9[2];
                        ay_1193 = _values9[1];
                        ax_1192 = _values9[0];
                    }
                }
                if ((peak_1201 < Value{(-(gap_1207).number())})) {
                    peak_1201 = Value{(-(gap_1207).number())};
                }
            }
        }
    }
    return Row{peak_1201};
}

// IAS reference, line 1773
Row predictShift_1773_85(Context& ctx, const Row& args, Cell* sqrt_22) {
    Value s_1210 = args[0];
    Value x_1211 = args[1];
    Value y_1212 = args[2];
    Value z_1213 = args[3];
    Value amount_1214 = args[4];
    Value root_1215 = ctx.get(ctx.get(s_1210, Value{"dynamicChain"}), Value{((ctx.get(s_1210, Value{"dynamicIndex"})).number() - 1.0)});
    Value f_1216 = ([&] { const Value _operand1 = ctx.get(s_1210, Value{"animation"}); return !_operand1.truth() ? s_1210 : _operand1; }());
    const auto _values2 = direction_551_30(ctx, Row{Value{(((ctx.get(s_1210, Value{1.0})).number() + ((amount_1214).number() * (x_1211).number())) - (ctx.get(root_1215, Value{1.0})).number())}, Value{(((ctx.get(s_1210, Value{2.0})).number() + ((amount_1214).number() * (y_1212).number())) - (ctx.get(root_1215, Value{2.0})).number())}, Value{(((ctx.get(s_1210, Value{3.0})).number() + ((amount_1214).number() * (z_1213).number())) - (ctx.get(root_1215, Value{3.0})).number())}, ctx.get(f_1216, Value{"ux"}), ctx.get(f_1216, Value{"uy"}), ctx.get(f_1216, Value{"uz"})}, sqrt_22);
    Value dx_1217 = _values2[0];
    Value dy_1218 = _values2[1];
    Value dz_1219 = _values2[2];
    return Row{Value{((ctx.get(root_1215, Value{1.0})).number() + ((ctx.get(f_1216, Value{"length"})).number() * (dx_1217).number()))}, Value{((ctx.get(root_1215, Value{2.0})).number() + ((ctx.get(f_1216, Value{"length"})).number() * (dy_1218).number()))}, Value{((ctx.get(root_1215, Value{3.0})).number() + ((ctx.get(f_1216, Value{"length"})).number() * (dz_1219).number()))}};
}

// IAS reference, line 1783
Row reachOffset_1783_86(Context& ctx, const Row& args, Cell* sqrt_22, Cell* abs_25, Cell* max_23, Cell* min_24) {
    Value bar_1221 = args[0];
    Value s_1222 = args[1];
    Value ox_1223 = args[2];
    Value oy_1224 = args[3];
    Value oz_1225 = args[4];
    Value tx_1226 = args[5];
    Value ty_1227 = args[6];
    Value tz_1228 = args[7];
    Value radius_1229 = args[8];
    Value maxShift_1230 = args[9];
    Value c_1231 = ctx.get(bar_1221, Value{"shape"});
    Value arm_1232 = Value{std::sqrt(((((ctx.get(c_1231, Value{3.0})).number() * (ctx.get(c_1231, Value{3.0})).number()) + ((ctx.get(c_1231, Value{4.0})).number() * (ctx.get(c_1231, Value{4.0})).number())) + ((ctx.get(c_1231, Value{5.0})).number() * (ctx.get(c_1231, Value{5.0})).number())))};
    const auto _values1 = Row{Value{((tx_1226).number() - (ox_1223).number())}, Value{((ty_1227).number() - (oy_1224).number())}, Value{((tz_1228).number() - (oz_1225).number())}};
    Value dx_1233 = _values1[0];
    Value dy_1234 = _values1[1];
    Value dz_1235 = _values1[2];
    Value gap_1236 = Value{(std::sqrt(((((dx_1233).number() * (dx_1233).number()) + ((dy_1234).number() * (dy_1234).number())) + ((dz_1235).number() * (dz_1235).number()))) - (arm_1232).number())};
    if (((Value{std::abs((gap_1236).number())} <= radius_1229) || (arm_1232 < Value{1e-4}))) {
        return Row{tx_1226, ty_1227, tz_1228};
    }
    Value base_1237 = ctx.get(ctx.get(s_1222, Value{"dynamicChain"}), Value{((ctx.get(s_1222, Value{"dynamicIndex"})).number() - 1.0)});
    const auto _values2 = Row{Value{((ox_1223).number() - (ctx.get(base_1237, Value{1.0})).number())}, Value{((oy_1224).number() - (ctx.get(base_1237, Value{2.0})).number())}, Value{((oz_1225).number() - (ctx.get(base_1237, Value{3.0})).number())}};
    Value ax_1238 = _values2[0];
    Value ay_1239 = _values2[1];
    Value az_1240 = _values2[2];
    Value d_1241 = Value{std::sqrt(((((ax_1238).number() * (ax_1238).number()) + ((ay_1239).number() * (ay_1239).number())) + ((az_1240).number() * (az_1240).number())))};
    if ((d_1241 < Value{1e-7})) {
        return Row{tx_1226, ty_1227, tz_1228};
    }
    {
        const auto _values3 = Row{Value{((ax_1238).number() / (d_1241).number())}, Value{((ay_1239).number() / (d_1241).number())}, Value{((az_1240).number() / (d_1241).number())}};
        az_1240 = _values3[2];
        ay_1239 = _values3[1];
        ax_1238 = _values3[0];
    }
    const auto _values4 = Row{Value{((tx_1226).number() - (ctx.get(base_1237, Value{1.0})).number())}, Value{((ty_1227).number() - (ctx.get(base_1237, Value{2.0})).number())}, Value{((tz_1228).number() - (ctx.get(base_1237, Value{3.0})).number())}};
    Value x_1242 = _values4[0];
    Value y_1243 = _values4[1];
    Value z_1244 = _values4[2];
    Value dot_1245 = Value{((((x_1242).number() * (ax_1238).number()) + ((y_1243).number() * (ay_1239).number())) + ((z_1244).number() * (az_1240).number()))};
    const auto _values5 = direction_551_30(ctx, Row{Value{((x_1242).number() - ((dot_1245).number() * (ax_1238).number()))}, Value{((y_1243).number() - ((dot_1245).number() * (ay_1239).number()))}, Value{((z_1244).number() - ((dot_1245).number() * (az_1240).number()))}}, sqrt_22);
    Value ux_1246 = _values5[0];
    Value uy_1247 = _values5[1];
    Value uz_1248 = _values5[2];
    if (!((ux_1246).truth())) {
        return Row{tx_1226, ty_1227, tz_1228};
    }
    Value length_1249 = ctx.get(([&] { const Value _operand6 = ctx.get(s_1222, Value{"animation"}); return !_operand6.truth() ? s_1222 : _operand6; }()), Value{"length"});
    Value reach_1250 = clamp_679_44(ctx, Row{Value{(((((length_1249).number() * (length_1249).number()) + ((d_1241).number() * (d_1241).number())) - ((arm_1232).number() * (arm_1232).number())) / (2.0 * (d_1241).number()))}, Value{(-(length_1249).number())}, length_1249}, max_23, min_24)[0];
    Value side_1251 = Value{std::sqrt(std::max(0.0, (((length_1249).number() * (length_1249).number()) - ((reach_1250).number() * (reach_1250).number()))))};
    {
        const auto _values7 = Row{Value{((((reach_1250).number() * (ax_1238).number()) + ((side_1251).number() * (ux_1246).number())) - (x_1242).number())}, Value{((((reach_1250).number() * (ay_1239).number()) + ((side_1251).number() * (uy_1247).number())) - (y_1243).number())}, Value{((((reach_1250).number() * (az_1240).number()) + ((side_1251).number() * (uz_1248).number())) - (z_1244).number())}};
        dz_1235 = _values7[2];
        dy_1234 = _values7[1];
        dx_1233 = _values7[0];
    }
    if ((Value{((maxShift_1230).number() * (maxShift_1230).number())} < Value{((((dx_1233).number() * (dx_1233).number()) + ((dy_1234).number() * (dy_1234).number())) + ((dz_1235).number() * (dz_1235).number()))})) {
        return Row{tx_1226, ty_1227, tz_1228};
    }
    translateNode_1606_79(ctx, Row{s_1222, dx_1233, dy_1234, dz_1235, ctx.get(bar_1221, Value{"p"})}, min_24, abs_25);
    return Row{Value{((tx_1226).number() + (dx_1233).number())}, Value{((ty_1227).number() + (dy_1234).number())}, Value{((tz_1228).number() + (dz_1235).number())}};
}

// IAS reference, line 1809
Row aimOffset_1809_87(Context& ctx, const Row& args, Cell* sqrt_22, Cell* abs_25, Cell* max_23, Cell* min_24) {
    Value bar_1253 = args[0];
    Value target_1254 = args[1];
    Value x_1255 = args[2];
    Value y_1256 = args[3];
    Value z_1257 = args[4];
    Value da_1258 = args[5];
    Value db_1259 = args[6];
    Value radius_1260 = args[7];
    Value owner_1261 = ctx.get(bar_1253, Value{"ownerA"});
    Value child_1262 = ctx.get(ctx.get(owner_1261, Value{"dynamicChain"}), Value{((ctx.get(owner_1261, Value{"dynamicIndex"})).number() + 1.0)});
    if (!((child_1262).truth())) {
        return Row{};
    }
    const auto _values1 = predictShift_1773_85(ctx, Row{owner_1261, x_1255, y_1256, z_1257, da_1258}, sqrt_22);
    Value ox_1263 = _values1[0];
    Value oy_1264 = _values1[1];
    Value oz_1265 = _values1[2];
    const auto _values2 = predictShift_1773_85(ctx, Row{target_1254, x_1255, y_1256, z_1257, Value{(-(db_1259).number())}}, sqrt_22);
    Value tx_1266 = _values2[0];
    Value ty_1267 = _values2[1];
    Value tz_1268 = _values2[2];
    if ((((ctx.get(bar_1253, Value{"isolatedSphere"})).truth() && (ctx.get(owner_1261, Value{"rotationReaders"}) == Value{1.0})) && (da_1258 < db_1259))) {
        {
            const auto _values3 = reachOffset_1783_86(ctx, Row{bar_1253, target_1254, ox_1263, oy_1264, oz_1265, tx_1266, ty_1267, tz_1268, radius_1260, db_1259}, sqrt_22, abs_25, max_23, min_24);
            tz_1268 = _values3[2];
            ty_1267 = _values3[1];
            tx_1266 = _values3[0];
        }
    }
    const auto _values4 = direction_551_30(ctx, Row{Value{((ctx.get(child_1262, Value{1.0})).number() - (ctx.get(owner_1261, Value{1.0})).number())}, Value{((ctx.get(child_1262, Value{2.0})).number() - (ctx.get(owner_1261, Value{2.0})).number())}, Value{((ctx.get(child_1262, Value{3.0})).number() - (ctx.get(owner_1261, Value{3.0})).number())}}, sqrt_22);
    Value p_1269 = _values4[0];
    Value q_1270 = _values4[1];
    Value r_1271 = _values4[2];
    const auto _values5 = Row{Value{((ctx.get(child_1262, Value{1.0})).number() - (ox_1263).number())}, Value{((ctx.get(child_1262, Value{2.0})).number() - (oy_1264).number())}, Value{((ctx.get(child_1262, Value{3.0})).number() - (oz_1265).number())}};
    Value wx_1272 = _values5[0];
    Value wy_1273 = _values5[1];
    Value wz_1274 = _values5[2];
    const auto _values6 = direction_551_30(ctx, Row{wx_1272, wy_1273, wz_1274}, sqrt_22);
    Value i_1275 = _values6[0];
    Value j_1276 = _values6[1];
    Value k_1277 = _values6[2];
    if (((!((p_1269).truth()) || !((i_1275).truth())) || (Value{((((p_1269).number() * (i_1275).number()) + ((q_1270).number() * (j_1276).number())) + ((r_1271).number() * (k_1277).number()))} <= Value{0.0}))) {
        return Row{};
    }
    const auto _values7 = swing_557_31(ctx, Row{p_1269, q_1270, r_1271, i_1275, j_1276, k_1277}, sqrt_22);
    Value qx_1278 = _values7[0];
    Value qy_1279 = _values7[1];
    Value qz_1280 = _values7[2];
    Value qw_1281 = _values7[3];
    Value a_1282 = ctx.get(bar_1253, Value{"a"});
    const auto _values8 = rotateBy_540_27(ctx, Row{qx_1278, qy_1279, qz_1280, qw_1281, Value{((ctx.get(a_1282, Value{1.0})).number() - (ctx.get(owner_1261, Value{1.0})).number())}, Value{((ctx.get(a_1282, Value{2.0})).number() - (ctx.get(owner_1261, Value{2.0})).number())}, Value{((ctx.get(a_1282, Value{3.0})).number() - (ctx.get(owner_1261, Value{3.0})).number())}});
    Value ux_1283 = _values8[0];
    Value uy_1284 = _values8[1];
    Value uz_1285 = _values8[2];
    const auto _values9 = Row{Value{(((tx_1266).number() - (ox_1263).number()) - (ux_1283).number())}, Value{(((ty_1267).number() - (oy_1264).number()) - (uy_1284).number())}, Value{(((tz_1268).number() - (oz_1265).number()) - (uz_1285).number())}};
    Value ex_1286 = _values9[0];
    Value ey_1287 = _values9[1];
    Value ez_1288 = _values9[2];
    Value error_1289 = Value{std::sqrt(((((ex_1286).number() * (ex_1286).number()) + ((ey_1287).number() * (ey_1287).number())) + ((ez_1288).number() * (ez_1288).number())))};
    Value lever_1290 = Value{((((ux_1283).number() * (ux_1283).number()) + ((uy_1284).number() * (uy_1284).number())) + ((uz_1285).number() * (uz_1285).number()))};
    if (((error_1289 <= radius_1260) || (lever_1290 <= Value{1e-8}))) {
        return Row{};
    }
    Value scale_1291 = Value{((1.0 - ((radius_1260).number() / (error_1289).number())) / (lever_1290).number())};
    Value dw_1292 = Value{((scale_1291).number() * ((((wx_1272).number() * (ux_1283).number()) + ((wy_1273).number() * (uy_1284).number())) + ((wz_1274).number() * (uz_1285).number())))};
    Value du_1293 = Value{((scale_1291).number() * ((((wx_1272).number() * (ex_1286).number()) + ((wy_1273).number() * (ey_1287).number())) + ((wz_1274).number() * (ez_1288).number())))};
    const auto _values10 = Row{Value{(((dw_1292).number() * (ex_1286).number()) - ((du_1293).number() * (ux_1283).number()))}, Value{(((dw_1292).number() * (ey_1287).number()) - ((du_1293).number() * (uy_1284).number()))}, Value{(((dw_1292).number() * (ez_1288).number()) - ((du_1293).number() * (uz_1285).number()))}};
    Value dx_1294 = _values10[0];
    Value dy_1295 = _values10[1];
    Value dz_1296 = _values10[2];
    Value limit_1297 = Value{(.25 * (ctx.get(([&] { const Value _operand11 = ctx.get(child_1262, Value{"animation"}); return !_operand11.truth() ? child_1262 : _operand11; }()), Value{"length"})).number())};
    Value delta_1298 = Value{std::sqrt(((((dx_1294).number() * (dx_1294).number()) + ((dy_1295).number() * (dy_1295).number())) + ((dz_1296).number() * (dz_1296).number())))};
    if ((limit_1297 < delta_1298)) {
        Value f_1299 = Value{((limit_1297).number() / (delta_1298).number())};
        {
            const auto _values12 = Row{Value{((dx_1294).number() * (f_1299).number())}, Value{((dy_1295).number() * (f_1299).number())}, Value{((dz_1296).number() * (f_1299).number())}};
            dz_1296 = _values12[2];
            dy_1295 = _values12[1];
            dx_1294 = _values12[0];
        }
    }
    if ((Value{1e-7} < delta_1298)) {
        translateNode_1606_79(ctx, Row{child_1262, dx_1294, dy_1295, dz_1296, ctx.get(bar_1253, Value{"p"})}, min_24, abs_25);
    }
    return {};
}

// IAS reference, line 1846
Row containedPoint_1846_88(Context& ctx, const Row& args, Cell* min_24, Cell* max_23, Cell* sqrt_22, Cell* abs_25, Cell* pushEdge_518) {
    Value bar_1301 = args[0];
    Value index_1302 = args[1];
    Value target_1303 = args[2];
    Value t_1304 = args[3];
    Value x_1305 = args[4];
    Value y_1306 = args[5];
    Value z_1307 = args[6];
    Value depth_1308 = args[7];
    Value radius_1309 = args[8];
    Value h_1310 = ctx.get(ctx.get(bar_1301, Value{"containment"}), index_1302);
    const auto _values1 = Row{ctx.get(bar_1301, Value{"a"}), ctx.get(bar_1301, Value{"b"})};
    Value a_1311 = _values1[0];
    Value b_1312 = _values1[1];
    if ((depth_1308 <= Value{1e-7})) {
        return Row{Value{0.0}};
    }
    const auto _values2 = Row{ctx.get(a_1311, Value{1.0}), ctx.get(a_1311, Value{2.0}), ctx.get(a_1311, Value{3.0})};
    Value px_1313 = _values2[0];
    Value py_1314 = _values2[1];
    Value pz_1315 = _values2[2];
    if (!((ctx.get(ctx.get(bar_1301, Value{"p"}), Value{"dynamicOnly"})).truth())) {
        if (((((ctx.get(bar_1301, Value{"isolatedSphere"})).truth() && (ctx.get(ctx.get(bar_1301, Value{"p"}), Value{"live"})).truth()) && (Value{1.0} < ctx.get(target_1303, Value{"dynamicIndex"}))) && (ctx.get(ctx.get(bar_1301, Value{"ownerA"}), Value{"rotationReaders"}) == Value{1.0}))) {
            if ((ctx.get(bar_1301, Value{"activeInside"})).truth()) {
                depth_1308 = Value{((depth_1308).number() + std::min((radius_1309).number(), (.5 * (depth_1308).number())))};
                if ((Value{1e-4} < depth_1308)) {
                    aimOffset_1809_87(ctx, Row{bar_1301, target_1303, x_1305, y_1306, z_1307, Value{(.5 * (depth_1308).number())}, Value{(.5 * (depth_1308).number())}, radius_1309}, sqrt_22, abs_25, max_23, min_24);
                }
                return pushDynamic_1697_83(ctx, Row{bar_1301, t_1304, x_1305, y_1306, z_1307, depth_1308, target_1303, Value{true}}, min_24, pushEdge_518, abs_25, max_23);
            }
            put(ctx, { bar_1301, Value{"activeInside"}, Value{true} });
        }
        return pushDynamic_1697_83(ctx, Row{bar_1301, t_1304, x_1305, y_1306, z_1307, depth_1308, target_1303}, min_24, pushEdge_518, abs_25, max_23);
    }
    else if ((ctx.get(ctx.get(bar_1301, Value{"p"}), Value{"groupPass"}) == Value{1.0})) {
        put(ctx, { h_1310, Value{"cycle"}, ctx.get(ctx.get(bar_1301, Value{"p"}), Value{"dynamicCycle"}) });
        {
            const Value _table3 = h_1310;
            const Value _key4 = Value{"px"};
            const Value _table5 = h_1310;
            const Value _key6 = Value{"py"};
            const Value _table7 = h_1310;
            const Value _key8 = Value{"pz"};
            const auto _values9 = Row{px_1313, py_1314, pz_1315};
            ctx.set(_table7, _key8, _values9[2]);
            ctx.set(_table5, _key6, _values9[1]);
            ctx.set(_table3, _key4, _values9[0]);
        }
        {
            const Value _table10 = h_1310;
            const Value _key11 = Value{"tx"};
            const Value _table12 = h_1310;
            const Value _key13 = Value{"ty"};
            const Value _table14 = h_1310;
            const Value _key15 = Value{"tz"};
            const auto _values16 = Row{ctx.get(target_1303, Value{1.0}), ctx.get(target_1303, Value{2.0}), ctx.get(target_1303, Value{3.0})};
            ctx.set(_table14, _key15, _values16[2]);
            ctx.set(_table12, _key13, _values16[1]);
            ctx.set(_table10, _key11, _values16[0]);
        }
        {
            const Value _table17 = h_1310;
            const Value _key18 = Value{"x"};
            const Value _table19 = h_1310;
            const Value _key20 = Value{"y"};
            const Value _table21 = h_1310;
            const Value _key22 = Value{"z"};
            const auto _values23 = Row{x_1305, y_1306, z_1307};
            ctx.set(_table21, _key22, _values23[2]);
            ctx.set(_table19, _key20, _values23[1]);
            ctx.set(_table17, _key18, _values23[0]);
        }
        put(ctx, { h_1310, Value{"amount"}, Value{((depth_1308).number() * .5)} });
    }
    else if (((((ctx.get(ctx.get(bar_1301, Value{"p"}), Value{"groupPass"}) == Value{2.0}) && (ctx.get(h_1310, Value{"cycle"}) == ctx.get(ctx.get(bar_1301, Value{"p"}), Value{"dynamicCycle"}))) && (Value{1e-7} < ctx.get(h_1310, Value{"amount"}))) && (Value{.5} < Value{((((x_1305).number() * (ctx.get(h_1310, Value{"x"})).number()) + ((y_1306).number() * (ctx.get(h_1310, Value{"y"})).number())) + ((z_1307).number() * (ctx.get(h_1310, Value{"z"})).number()))}))) {
        Value u_1316 = clamp_679_44(ctx, Row{Value{((((((px_1313).number() - (ctx.get(h_1310, Value{"px"})).number()) * (ctx.get(h_1310, Value{"x"})).number()) + (((py_1314).number() - (ctx.get(h_1310, Value{"py"})).number()) * (ctx.get(h_1310, Value{"y"})).number())) + (((pz_1315).number() - (ctx.get(h_1310, Value{"pz"})).number()) * (ctx.get(h_1310, Value{"z"})).number())) / (ctx.get(h_1310, Value{"amount"})).number())}, Value{0.0}, Value{1.0}}, max_23, min_24)[0];
        Value v_1317 = clamp_679_44(ctx, Row{Value{((((((ctx.get(h_1310, Value{"tx"})).number() - (ctx.get(target_1303, Value{1.0})).number()) * (ctx.get(h_1310, Value{"x"})).number()) + (((ctx.get(h_1310, Value{"ty"})).number() - (ctx.get(target_1303, Value{2.0})).number()) * (ctx.get(h_1310, Value{"y"})).number())) + (((ctx.get(h_1310, Value{"tz"})).number() - (ctx.get(target_1303, Value{3.0})).number()) * (ctx.get(h_1310, Value{"z"})).number())) / (ctx.get(h_1310, Value{"amount"})).number())}, Value{0.0}, Value{1.0}}, max_23, min_24)[0];
        Value mass_1318 = Value{(((u_1316).number() * (u_1316).number()) + ((v_1317).number() * (v_1317).number()))};
        if ((Value{.01} < mass_1318)) {
            Value owner_1319 = ctx.get(bar_1301, Value{"ownerA"});
            Value reach_1320 = Value{std::min((ctx.get(([&] { const Value _operand24 = ctx.get(owner_1319, Value{"animation"}); return !_operand24.truth() ? owner_1319 : _operand24; }()), Value{"length"})).number(), (ctx.get(([&] { const Value _operand25 = ctx.get(target_1303, Value{"animation"}); return !_operand25.truth() ? target_1303 : _operand25; }()), Value{"length"})).number())};
            Value allowance_1321 = ([&] { const Value _operand26 = ([&] { const Value _operand27 = Value{(Value{0.0} < radius_1309)}; return _operand27.truth() ? Value{std::max((radius_1309).number(), std::min((.4 * (depth_1308).number()), (.25 * (reach_1320).number())))} : _operand27; }()); return !_operand26.truth() ? Value{0.0} : _operand26; }());
            Value da_1322 = Value{std::min(((depth_1308).number() + (allowance_1321).number()), (((depth_1308).number() * (u_1316).number()) / (mass_1318).number()))};
            Value db_1323 = Value{std::min(((depth_1308).number() + (allowance_1321).number()), (((depth_1308).number() * (v_1317).number()) / (mass_1318).number()))};
            if ((!((ctx.get(bar_1301, Value{"atJoints"})).truth()) && (Value{1e-4} < depth_1308))) {
                aimOffset_1809_87(ctx, Row{bar_1301, target_1303, x_1305, y_1306, z_1307, da_1322, db_1323, radius_1309}, sqrt_22, abs_25, max_23, min_24);
            }
            translateNode_1606_79(ctx, Row{target_1303, Value{((-(x_1305).number()) * (db_1323).number())}, Value{((-(y_1306).number()) * (db_1323).number())}, Value{((-(z_1307).number()) * (db_1323).number())}, ctx.get(bar_1301, Value{"p"})}, min_24, abs_25);
            translateNode_1606_79(ctx, Row{ctx.get(bar_1301, Value{"ownerA"}), Value{((x_1305).number() * (da_1322).number())}, Value{((y_1306).number() * (da_1322).number())}, Value{((z_1307).number() * (da_1322).number())}, ctx.get(bar_1301, Value{"p"})}, min_24, abs_25);
            {
                const Value _table28 = a_1311;
                const Value _key29 = Value{1.0};
                const Value _table30 = a_1311;
                const Value _key31 = Value{2.0};
                const Value _table32 = a_1311;
                const Value _key33 = Value{3.0};
                const auto _values34 = Row{Value{((px_1313).number() + ((x_1305).number() * (da_1322).number()))}, Value{((py_1314).number() + ((y_1306).number() * (da_1322).number()))}, Value{((pz_1315).number() + ((z_1307).number() * (da_1322).number()))}};
                ctx.set(_table32, _key33, _values34[2]);
                ctx.set(_table30, _key31, _values34[1]);
                ctx.set(_table28, _key29, _values34[0]);
            }
            {
                const Value _table35 = b_1312;
                const Value _key36 = Value{1.0};
                const Value _table37 = b_1312;
                const Value _key38 = Value{2.0};
                const Value _table39 = b_1312;
                const Value _key40 = Value{3.0};
                const auto _values41 = Row{ctx.get(a_1311, Value{1.0}), ctx.get(a_1311, Value{2.0}), ctx.get(a_1311, Value{3.0})};
                ctx.set(_table39, _key40, _values41[2]);
                ctx.set(_table37, _key38, _values41[1]);
                ctx.set(_table35, _key36, _values41[0]);
            }
            return Row{Value{((da_1322).number() + (db_1323).number())}};
        }
    }
    if (((((ctx.get(bar_1301, Value{"isolatedSphere"})).truth() && (ctx.get(ctx.get(bar_1301, Value{"ownerA"}), Value{"rotationReaders"}) == Value{1.0})) && (ctx.get(ctx.get(bar_1301, Value{"p"}), Value{"terminalProjection"})).truth()) && (Value{1e-4} < depth_1308))) {
        aimOffset_1809_87(ctx, Row{bar_1301, target_1303, x_1305, y_1306, z_1307, Value{(.5 * (depth_1308).number())}, Value{(.5 * (depth_1308).number())}, radius_1309}, sqrt_22, abs_25, max_23, min_24);
    }
    return pushDynamic_1697_83(ctx, Row{bar_1301, t_1304, x_1305, y_1306, z_1307, depth_1308, target_1303}, min_24, pushEdge_518, abs_25, max_23);
}

// IAS reference, line 1901
Row projectOuterParticles_1901_89(Context& ctx, const Row& args, Cell* sqrt_22, Cell* min_24, Cell* pushEdge_518, Cell* abs_25, Cell* max_23) {
    Value bar_1325 = args[0];
    Value p_1326 = args[1];
    Value strip_1327 = args[2];
    Value sweep_1328 = args[3];
    const auto _values1 = Row{ctx.get(bar_1325, Value{"a"}), ctx.get(bar_1325, Value{"b"})};
    Value a_1329 = _values1[0];
    Value b_1330 = _values1[1];
    Value peak_1331 = Value{0.0};
    const auto _values2 = Row{Value{((ctx.get(b_1330, Value{1.0})).number() - (ctx.get(a_1329, Value{1.0})).number())}, Value{((ctx.get(b_1330, Value{2.0})).number() - (ctx.get(a_1329, Value{2.0})).number())}, Value{((ctx.get(b_1330, Value{3.0})).number() - (ctx.get(a_1329, Value{3.0})).number())}};
    Value dx_1332 = _values2[0];
    Value dy_1333 = _values2[1];
    Value dz_1334 = _values2[2];
    Value l2_1335 = Value{((((dx_1332).number() * (dx_1332).number()) + ((dy_1333).number() * (dy_1333).number())) + ((dz_1334).number() * (dz_1334).number()))};
    const auto _values3 = Row{ctx.get(bar_1325, Value{"hits"}), ctx.get(bar_1325, Value{"radii"})};
    Value hits_1336 = _values3[0];
    Value radii_1337 = _values3[1];
    {
        double _index4 = 1.0;
        const double _limit5 = static_cast<double>(ctx.length(hits_1336));
        for (; _index4 <= _limit5; ++_index4) {
            Value i_1338 = Value{_index4};
            Value s_1339 = ctx.get(ctx.get(hits_1336, i_1338), Value{"state"});
            Value radius_1340 = ctx.get(radii_1337, i_1338);
            const auto _values7 = Row{Value{((ctx.get(s_1339, Value{1.0})).number() - (ctx.get(a_1329, Value{1.0})).number())}, Value{((ctx.get(s_1339, Value{2.0})).number() - (ctx.get(a_1329, Value{2.0})).number())}, Value{((ctx.get(s_1339, Value{3.0})).number() - (ctx.get(a_1329, Value{3.0})).number())}};
            Value x_1341 = _values7[0];
            Value y_1342 = _values7[1];
            Value z_1343 = _values7[2];
            if ((((((((z_1343 < radius_1340) || (Value{((z_1343).number() - (dz_1334).number())} < radius_1340)) && ((Value{(-(radius_1340).number())} < z_1343) || (Value{(-(radius_1340).number())} < Value{((z_1343).number() - (dz_1334).number())}))) && ((x_1341 < radius_1340) || (Value{((x_1341).number() - (dx_1332).number())} < radius_1340))) && ((Value{(-(radius_1340).number())} < x_1341) || (Value{(-(radius_1340).number())} < Value{((x_1341).number() - (dx_1332).number())}))) && ((y_1342 < radius_1340) || (Value{((y_1342).number() - (dy_1333).number())} < radius_1340))) && ((Value{(-(radius_1340).number())} < y_1342) || (Value{(-(radius_1340).number())} < Value{((y_1342).number() - (dy_1333).number())})))) {
                Value t_1344 = ([&] { const Value _operand8 = ([&] { const Value _operand9 = Value{(Value{1e-14} < l2_1335)}; return _operand9.truth() ? Value{(((((x_1341).number() * (dx_1332).number()) + ((y_1342).number() * (dy_1333).number())) + ((z_1343).number() * (dz_1334).number())) / (l2_1335).number())} : _operand9; }()); return !_operand8.truth() ? Value{0.0} : _operand8; }());
                if ((Value{1.0} < t_1344)) {
                    t_1344 = Value{1.0};
                }
                else if ((t_1344 < Value{0.0})) {
                    t_1344 = Value{0.0};
                }
                {
                    const auto _values10 = Row{Value{((x_1341).number() - ((t_1344).number() * (dx_1332).number()))}, Value{((y_1342).number() - ((t_1344).number() * (dy_1333).number()))}, Value{((z_1343).number() - ((t_1344).number() * (dz_1334).number()))}};
                    z_1343 = _values10[2];
                    y_1342 = _values10[1];
                    x_1341 = _values10[0];
                }
                Value d2_1345 = Value{((((x_1341).number() * (x_1341).number()) + ((y_1342).number() * (y_1342).number())) + ((z_1343).number() * (z_1343).number()))};
                if ((d2_1345 < Value{((radius_1340).number() * (radius_1340).number())})) {
                    Value distance_1346 = Value{std::sqrt((d2_1345).number())};
                    if ((Value{1e-9} < distance_1346)) {
                        {
                            const auto _values11 = Row{Value{((x_1341).number() / (distance_1346).number())}, Value{((y_1342).number() / (distance_1346).number())}, Value{((z_1343).number() / (distance_1346).number())}};
                            z_1343 = _values11[2];
                            y_1342 = _values11[1];
                            x_1341 = _values11[0];
                        }
                    }
                    else {
                        Value normal_1347 = orthogonal_675_42(ctx, unit_671_41(ctx, Row{ctx.table(Row{dx_1332, dy_1333, dz_1334}), ctx.table(Row{Value{0.0}, Value{1.0}, Value{0.0}})}, sqrt_22), sqrt_22)[0];
                        {
                            const auto _values12 = Row{ctx.get(normal_1347, Value{1.0}), ctx.get(normal_1347, Value{2.0}), ctx.get(normal_1347, Value{3.0})};
                            z_1343 = _values12[2];
                            y_1342 = _values12[1];
                            x_1341 = _values12[0];
                        }
                    }
                    Value depth_1348 = Value{((radius_1340).number() - (distance_1346).number())};
                    if ((ctx.get(bar_1325, Value{"relaxBridge"})).truth()) {
                        depth_1348 = Value{((depth_1348).number() + std::min((ctx.get(ctx.get(bar_1325, Value{"shape"}), Value{9.0})).number(), (.95 * (depth_1348).number())))};
                    }
                    else if (((strip_1327).truth() && !((ctx.get(p_1326, Value{"dynamicOnly"})).truth()))) {
                        depth_1348 = Value{((depth_1348).number() + std::min(.005, (.4 * (depth_1348).number())))};
                    }
                    else if (((strip_1327).truth() && !((sweep_1328).truth()))) {
                        if ((ctx.get(p_1326, Value{"display"})).truth()) {
                            depth_1348 = Value{((depth_1348).number() + std::min(.0015, (.65 * (depth_1348).number())))};
                        }
                        else {
                            depth_1348 = Value{((depth_1348).number() + std::min(.0008, (.2 * (depth_1348).number())))};
                        }
                    }
                    Value delta_1349 = pushDynamic_1697_83(ctx, Row{bar_1325, t_1344, Value{(-(x_1341).number())}, Value{(-(y_1342).number())}, Value{(-(z_1343).number())}, depth_1348, s_1339}, min_24, pushEdge_518, abs_25, max_23)[0];
                    if ((peak_1331 < delta_1349)) {
                        peak_1331 = delta_1349;
                    }
                    {
                        const auto _values13 = Row{Value{((ctx.get(b_1330, Value{1.0})).number() - (ctx.get(a_1329, Value{1.0})).number())}, Value{((ctx.get(b_1330, Value{2.0})).number() - (ctx.get(a_1329, Value{2.0})).number())}, Value{((ctx.get(b_1330, Value{3.0})).number() - (ctx.get(a_1329, Value{3.0})).number())}};
                        dz_1334 = _values13[2];
                        dy_1333 = _values13[1];
                        dx_1332 = _values13[0];
                    }
                    l2_1335 = Value{((((dx_1332).number() * (dx_1332).number()) + ((dy_1333).number() * (dy_1333).number())) + ((dz_1334).number() * (dz_1334).number()))};
                }
            }
        }
    }
    return Row{peak_1331};
}

// IAS reference, line 1952
Row dynamicParticles_1952_90(Context& ctx, const Row& args, Cell* sqrt_22, Cell* max_23, Cell* min_24, Cell* pushEdge_518, Cell* abs_25) {
    Value bar_1351 = args[0];
    if ((ctx.get(bar_1351, Value{"outerMask"})).truth()) {
        return projectOuterParticles_1901_89(ctx, Row{bar_1351, ctx.get(bar_1351, Value{"p"})}, sqrt_22, min_24, pushEdge_518, abs_25, max_23);
    }
    if ((ctx.get(ctx.get(bar_1351, Value{"shape"}), Value{10.0}) == Value{2.0})) {
        return planeParticles_1733_84(ctx, Row{bar_1351}, min_24, pushEdge_518, abs_25, max_23);
    }
    const auto _values1 = Row{ctx.get(bar_1351, Value{"shape"}), ctx.get(bar_1351, Value{"a"}), ctx.get(bar_1351, Value{"b"})};
    Value c_1352 = _values1[0];
    Value a_1353 = _values1[1];
    Value b_1354 = _values1[2];
    Value worst_1355 = Value{0.0};
    const auto _values2 = Row{ctx.get(bar_1351, Value{"hits"}), ctx.get(bar_1351, Value{"radii"})};
    Value hits_1356 = _values2[0];
    Value radii_1357 = _values2[1];
    Value near_1358 = ctx.get(bar_1351, Value{"nearby"});
    const auto _values3 = Row{Value{1.0}, Value{1.0}};
    Value cursor_1359 = _values3[0];
    Value index_1360 = _values3[1];
    if ((ctx.get(bar_1351, Value{"scanHits"})).truth()) {
        near_1358 = Value{};
    }
    const auto _values4 = Row{Value{((ctx.get(b_1354, Value{1.0})).number() - (ctx.get(a_1353, Value{1.0})).number())}, Value{((ctx.get(b_1354, Value{2.0})).number() - (ctx.get(a_1353, Value{2.0})).number())}, Value{((ctx.get(b_1354, Value{3.0})).number() - (ctx.get(a_1353, Value{3.0})).number())}};
    Value dx_1361 = _values4[0];
    Value dy_1362 = _values4[1];
    Value dz_1363 = _values4[2];
    Value l2_1364 = Value{((((dx_1361).number() * (dx_1361).number()) + ((dy_1362).number() * (dy_1362).number())) + ((dz_1363).number() * (dz_1363).number()))};
    Value inside_1365 = ctx.get(c_1352, Value{11.0});
    while ((index_1360 <= Value{static_cast<double>(ctx.length(hits_1356))})) {
        if ((near_1358).truth()) {
            index_1360 = ctx.get(near_1358, cursor_1359);
            if (!((index_1360).truth())) {
                break;
            }
            cursor_1359 = Value{((cursor_1359).number() + 1.0)};
        }
        Value particle_1366 = ctx.get(hits_1356, index_1360);
        Value s_1367 = ctx.get(particle_1366, Value{"state"});
        const auto _values5 = Row{Value{((ctx.get(s_1367, Value{1.0})).number() - (ctx.get(a_1353, Value{1.0})).number())}, Value{((ctx.get(s_1367, Value{2.0})).number() - (ctx.get(a_1353, Value{2.0})).number())}, Value{((ctx.get(s_1367, Value{3.0})).number() - (ctx.get(a_1353, Value{3.0})).number())}};
        Value x_1368 = _values5[0];
        Value y_1369 = _values5[1];
        Value z_1370 = _values5[2];
        Value radius_1371 = ctx.get(radii_1357, index_1360);
        if (((inside_1365).truth() || (((((((z_1370 < radius_1371) || (Value{((z_1370).number() - (dz_1363).number())} < radius_1371)) && ((Value{(-(radius_1371).number())} < z_1370) || (Value{(-(radius_1371).number())} < Value{((z_1370).number() - (dz_1363).number())}))) && ((x_1368 < radius_1371) || (Value{((x_1368).number() - (dx_1361).number())} < radius_1371))) && ((Value{(-(radius_1371).number())} < x_1368) || (Value{(-(radius_1371).number())} < Value{((x_1368).number() - (dx_1361).number())}))) && ((y_1369 < radius_1371) || (Value{((y_1369).number() - (dy_1362).number())} < radius_1371))) && ((Value{(-(radius_1371).number())} < y_1369) || (Value{(-(radius_1371).number())} < Value{((y_1369).number() - (dy_1362).number())}))))) {
            Value t_1372 = ([&] { const Value _operand6 = ([&] { const Value _operand7 = Value{(Value{1e-14} < l2_1364)}; return _operand7.truth() ? Value{(((((x_1368).number() * (dx_1361).number()) + ((y_1369).number() * (dy_1362).number())) + ((z_1370).number() * (dz_1363).number())) / (l2_1364).number())} : _operand7; }()); return !_operand6.truth() ? Value{0.0} : _operand6; }());
            if ((Value{1.0} < t_1372)) {
                t_1372 = Value{1.0};
            }
            else if ((t_1372 < Value{0.0})) {
                t_1372 = Value{0.0};
            }
            {
                const auto _values8 = Row{Value{((x_1368).number() - ((t_1372).number() * (dx_1361).number()))}, Value{((y_1369).number() - ((t_1372).number() * (dy_1362).number()))}, Value{((z_1370).number() - ((t_1372).number() * (dz_1363).number()))}};
                z_1370 = _values8[2];
                y_1369 = _values8[1];
                x_1368 = _values8[0];
            }
            Value d2_1373 = Value{((((x_1368).number() * (x_1368).number()) + ((y_1369).number() * (y_1369).number())) + ((z_1370).number() * (z_1370).number()))};
            if ((((inside_1365).truth() && (Value{((radius_1371).number() * (radius_1371).number())} < d2_1373)) || (!((inside_1365).truth()) && (d2_1373 < Value{((radius_1371).number() * (radius_1371).number())})))) {
                Value distance_1374 = Value{std::sqrt((d2_1373).number())};
                if ((Value{1e-9} < distance_1374)) {
                    {
                        const auto _values9 = Row{Value{((x_1368).number() / (distance_1374).number())}, Value{((y_1369).number() / (distance_1374).number())}, Value{((z_1370).number() / (distance_1374).number())}};
                        z_1370 = _values9[2];
                        y_1369 = _values9[1];
                        x_1368 = _values9[0];
                    }
                }
                else {
                    Value normal_1375 = orthogonal_675_42(ctx, unit_671_41(ctx, Row{ctx.table(Row{dx_1361, dy_1362, dz_1363}), ctx.table(Row{Value{0.0}, Value{1.0}, Value{0.0}})}, sqrt_22), sqrt_22)[0];
                    {
                        const auto _values10 = Row{ctx.get(normal_1375, Value{1.0}), ctx.get(normal_1375, Value{2.0}), ctx.get(normal_1375, Value{3.0})};
                        z_1370 = _values10[2];
                        y_1369 = _values10[1];
                        x_1368 = _values10[0];
                    }
                }
                Value sign_1376 = ([&] { const Value _operand11 = ([&] { const Value _operand12 = inside_1365; return _operand12.truth() ? Value{1.0} : _operand12; }()); return !_operand11.truth() ? Value{(-1.0)} : _operand11; }());
                Value depth_1377 = Value{((sign_1376).number() * ((distance_1374).number() - (radius_1371).number()))};
                if ((((ctx.get(bar_1351, Value{"containment"})).truth() && (ctx.get(ctx.get(bar_1351, Value{"containment"}), index_1360)).truth()) && !((ctx.get(bar_1351, Value{"relaxBridge"})).truth()))) {
                    worst_1355 = call(ctx, { max_23->value, join({ Row{worst_1355}, containedPoint_1846_88(ctx, Row{bar_1351, index_1360, s_1367, t_1372, x_1368, y_1369, z_1370, depth_1377, radius_1371}, min_24, max_23, sqrt_22, abs_25, pushEdge_518) }) })[0];
                }
                else {
                    if (((ctx.get(bar_1351, Value{"relaxBridge"})).truth() && !((inside_1365).truth()))) {
                        depth_1377 = Value{((depth_1377).number() + std::min((ctx.get(c_1352, Value{9.0})).number(), (.95 * (depth_1377).number())))};
                    }
                    worst_1355 = call(ctx, { max_23->value, join({ Row{worst_1355}, pushDynamic_1697_83(ctx, Row{bar_1351, t_1372, Value{((sign_1376).number() * (x_1368).number())}, Value{((sign_1376).number() * (y_1369).number())}, Value{((sign_1376).number() * (z_1370).number())}, depth_1377, s_1367}, min_24, pushEdge_518, abs_25, max_23) }) })[0];
                }
                {
                    const auto _values13 = Row{Value{((ctx.get(b_1354, Value{1.0})).number() - (ctx.get(a_1353, Value{1.0})).number())}, Value{((ctx.get(b_1354, Value{2.0})).number() - (ctx.get(a_1353, Value{2.0})).number())}, Value{((ctx.get(b_1354, Value{3.0})).number() - (ctx.get(a_1353, Value{3.0})).number())}};
                    dz_1363 = _values13[2];
                    dy_1362 = _values13[1];
                    dx_1361 = _values13[0];
                }
                l2_1364 = Value{((((dx_1361).number() * (dx_1361).number()) + ((dy_1362).number() * (dy_1362).number())) + ((dz_1363).number() * (dz_1363).number()))};
            }
        }
        if ((Value{0.0} < worst_1355)) {
            near_1358 = Value{};
        }
        index_1360 = Value{((index_1360).number() + 1.0)};
    }
    return Row{worst_1355};
}

// IAS reference, line 2010
Row pushDynamicBody_2010_91(Context& ctx, const Row& args, Cell* min_24, Cell* abs_25, Cell* max_23, Cell* pushEdge_518) {
    Value bar_1379 = args[0];
    Value col_1380 = args[1];
    Value t_1381 = args[2];
    Value x_1382 = args[3];
    Value y_1383 = args[4];
    Value z_1384 = args[5];
    Value depth_1385 = args[6];
    Value f_1386 = ctx.get(bar_1379, Value{"facing"});
    if (((f_1386).truth() && (Value{1e-7} < depth_1385))) {
        Value profile_1387 = ctx.get(bar_1379, Value{"p"});
        Value frame_1388 = ctx.get(ctx.get(profile_1387, Value{"previousPose"}), ctx.get(f_1386, Value{1.0}));
        const auto _values1 = rotate_544_28(ctx, Row{frame_1388, ctx.get(f_1386, Value{2.0}), ctx.get(f_1386, Value{3.0}), ctx.get(f_1386, Value{4.0})});
        Value ax_1389 = _values1[0];
        Value ay_1390 = _values1[1];
        Value az_1391 = _values1[2];
        Value dp_1392 = Value{((((x_1382).number() * (ax_1389).number()) + ((y_1383).number() * (ay_1390).number())) + ((z_1384).number() * (az_1391).number()))};
        if ((dp_1392 < ctx.get(f_1386, Value{5.0}))) {
            Value radius_1393 = Value{((ctx.get(ctx.get(bar_1379, Value{"shape"}), Value{9.0})).number() + (ctx.get(col_1380, Value{8.0})).number())};
            Value dist_1394 = Value{std::max(0.0, ((radius_1393).number() - (depth_1385).number()))};
            Value span_1395 = Value{((dist_1394).number() * (dp_1392).number())};
            depth_1385 = Value{(std::sqrt(std::max(0.0, ((((radius_1393).number() * (radius_1393).number()) - ((dist_1394).number() * (dist_1394).number())) + ((span_1395).number() * (span_1395).number())))) - (span_1395).number())};
            {
                const auto _values2 = Row{ax_1389, ay_1390, az_1391};
                z_1384 = _values2[2];
                y_1383 = _values2[1];
                x_1382 = _values2[0];
            }
        }
    }
    if ((((ctx.get(bar_1379, Value{"paired"})).truth() && (!((ctx.get(ctx.get(bar_1379, Value{"p"}), Value{"dynamicOnly"})).truth()) || (ctx.get(ctx.get(bar_1379, Value{"p"}), Value{"terminalProjection"})).truth())) && (Value{1e-7} < depth_1385))) {
        if (((ctx.get(ctx.get(bar_1379, Value{"p"}), Value{"fastBody"})).truth() && (ctx.get(ctx.get(bar_1379, Value{"p"}), Value{"groupPass"}) == Value{2.0}))) {
            depth_1385 = Value{((depth_1385).number() + (call(ctx, { min_24->value, Row{Value{.002}, Value{(.05 * (ctx.get(ctx.get(bar_1379, Value{"shape"}), Value{9.0})).number())}, depth_1385} })[0]).number())};
        }
        Value previous_1396 = ctx.get(bar_1379, Value{"lastT"});
        Value opposing_1397 = ([&] { const Value _operand3 = previous_1396; return _operand3.truth() ? Value{(Value{((((x_1382).number() * (ctx.get(bar_1379, Value{"lastX"})).number()) + ((y_1383).number() * (ctx.get(bar_1379, Value{"lastY"})).number())) + ((z_1384).number() * (ctx.get(bar_1379, Value{"lastZ"})).number()))} < Value{(-.5)})} : _operand3; }());
        {
            const Value _table4 = bar_1379;
            const Value _key5 = Value{"lastT"};
            const Value _table6 = bar_1379;
            const Value _key7 = Value{"lastX"};
            const Value _table8 = bar_1379;
            const Value _key9 = Value{"lastY"};
            const Value _table10 = bar_1379;
            const Value _key11 = Value{"lastZ"};
            const auto _values12 = Row{t_1381, x_1382, y_1383, z_1384};
            ctx.set(_table10, _key11, _values12[3]);
            ctx.set(_table8, _key9, _values12[2]);
            ctx.set(_table6, _key7, _values12[1]);
            ctx.set(_table4, _key5, _values12[0]);
        }
        if (((opposing_1397).truth() && (Value{.25} < Value{std::abs(((t_1381).number() - (previous_1396).number()))}))) {
            const auto _values13 = Row{ctx.get(bar_1379, Value{"ownerA"}), ctx.get(bar_1379, Value{"ownerB"})};
            Value a_1398 = _values13[0];
            Value b_1399 = _values13[1];
            Value delta_1400 = Value{((depth_1385).number() / ((t_1381).number() - (previous_1396).number()))};
            Value sign_1401 = ([&] { const Value _operand14 = ([&] { const Value _operand15 = Value{(Value{0.0} < delta_1400)}; return _operand15.truth() ? Value{1.0} : _operand15; }()); return !_operand14.truth() ? Value{(-1.0)} : _operand14; }());
            const auto _values16 = Row{Value{(std::abs((delta_1400).number()) * (previous_1396).number())}, Value{(std::abs((delta_1400).number()) * (1.0 - (previous_1396).number()))}};
            Value da_1402 = _values16[0];
            Value db_1403 = _values16[1];
            if (((da_1402 <= ctx.get(([&] { const Value _operand17 = ctx.get(a_1398, Value{"animation"}); return !_operand17.truth() ? a_1398 : _operand17; }()), Value{"length"})) && (db_1403 <= ctx.get(([&] { const Value _operand18 = ctx.get(b_1399, Value{"animation"}); return !_operand18.truth() ? b_1399 : _operand18; }()), Value{"length"})))) {
                {
                    const auto _values19 = Row{Value{((x_1382).number() * (sign_1401).number())}, Value{((y_1383).number() * (sign_1401).number())}, Value{((z_1384).number() * (sign_1401).number())}};
                    z_1384 = _values19[2];
                    y_1383 = _values19[1];
                    x_1382 = _values19[0];
                }
                Value first_1404 = moveOwner_1637_81(ctx, Row{bar_1379, a_1398, ctx.get(bar_1379, Value{"a"}), Value{1.0}, Value{(-(x_1382).number())}, Value{(-(y_1383).number())}, Value{(-(z_1384).number())}, da_1402, Value{true}}, max_23, pushEdge_518, min_24, abs_25)[0];
                Value last_1405 = moveOwner_1637_81(ctx, Row{bar_1379, b_1399, ctx.get(bar_1379, Value{"b"}), Value{1.0}, x_1382, y_1383, z_1384, db_1403, Value{true}}, max_23, pushEdge_518, min_24, abs_25)[0];
                return Row{Value{std::max((first_1404).number(), (last_1405).number())}};
            }
        }
    }
    return pushDynamic_1697_83(ctx, Row{bar_1379, t_1381, x_1382, y_1383, z_1384, depth_1385}, min_24, pushEdge_518, abs_25, max_23);
}

// IAS reference, line 2058
Row dynamicBody_2058_92(Context& ctx, const Row& args, Cell* Contacts_431, Cell* max_23, Cell* abs_25, Cell* min_24, Cell* pushEdge_518) {
    Value bar_1407 = args[0];
    Value col_1408 = args[1];
    Value old_1409 = args[2];
    Value sweep_1410 = args[3];
    Value witness_1411 = args[4];
    const auto _values1 = Row{ctx.get(bar_1407, Value{"a"}), ctx.get(bar_1407, Value{"b"}), ctx.get(ctx.get(bar_1407, Value{"shape"}), Value{9.0})};
    Value a_1412 = _values1[0];
    Value b_1413 = _values1[1];
    Value r_1414 = _values1[2];
    if (((ctx.get(col_1408, Value{9.0}) == Value{2.0}) || (ctx.get(col_1408, Value{"inside"})).truth())) {
        Value worst_1415 = Value{0.0};
        {
            double _index2 = 0.0;
            const double _limit3 = (([&] { const Value _operand5 = ([&] { const Value _operand6 = Value{(ctx.get(ctx.get(bar_1407, Value{"shape"}), Value{10.0}) == Value{0.0})}; return _operand6.truth() ? Value{0.0} : _operand6; }()); return !_operand5.truth() ? Value{1.0} : _operand5; }())).number();
            for (; _index2 <= _limit3; ++_index2) {
                Value i_1416 = Value{_index2};
                Value v_1417 = ([&] { const Value _operand7 = ([&] { const Value _operand8 = Value{(i_1416 == Value{0.0})}; return _operand8.truth() ? a_1412 : _operand8; }()); return !_operand7.truth() ? b_1413 : _operand7; }());
                Value nx_1418 = Value{};
                Value ny_1419 = Value{};
                Value nz_1420 = Value{};
                Value depth_1421 = Value{};
                if ((ctx.get(col_1408, Value{9.0}) == Value{2.0})) {
                    {
                        const auto _values9 = Row{ctx.get(col_1408, Value{4.0}), ctx.get(col_1408, Value{5.0}), ctx.get(col_1408, Value{6.0})};
                        nz_1420 = _values9[2];
                        ny_1419 = _values9[1];
                        nx_1418 = _values9[0];
                    }
                    depth_1421 = Value{((((r_1414).number() - (((ctx.get(v_1417, Value{1.0})).number() - (ctx.get(col_1408, Value{1.0})).number()) * (nx_1418).number())) - (((ctx.get(v_1417, Value{2.0})).number() - (ctx.get(col_1408, Value{2.0})).number()) * (ny_1419).number())) - (((ctx.get(v_1417, Value{3.0})).number() - (ctx.get(col_1408, Value{3.0})).number()) * (nz_1420).number()))};
                }
                else {
                    const auto _values10 = call(ctx, { ctx.get(Contacts_431->value, Value{"closest"}), Row{v_1417, v_1417, col_1408, r_1414, r_1414} });
                    Value __1422 = _values10[0];
                    Value __1423 = _values10[1];
                    Value x_1424 = _values10[2];
                    Value y_1425 = _values10[3];
                    Value z_1426 = _values10[4];
                    Value gap_1427 = _values10[5];
                    {
                        const auto _values11 = Row{Value{(-(x_1424).number())}, Value{(-(y_1425).number())}, Value{(-(z_1426).number())}, Value{((gap_1427).number() + (2.0 * (r_1414).number()))}};
                        depth_1421 = _values11[3];
                        nz_1420 = _values11[2];
                        ny_1419 = _values11[1];
                        nx_1418 = _values11[0];
                    }
                }
                if ((Value{0.0} < depth_1421)) {
                    worst_1415 = call(ctx, { max_23->value, join({ Row{worst_1415}, pushDynamic_1697_83(ctx, Row{bar_1407, i_1416, nx_1418, ny_1419, nz_1420, depth_1421}, min_24, pushEdge_518, abs_25, max_23) }) })[0];
                }
            }
        }
        return Row{worst_1415};
    }
    if ((((sweep_1410).truth() && (ctx.get(ctx.get(bar_1407, Value{"lastA"}), Value{1.0})).truth()) && (ctx.get(old_1409, Value{1.0})).truth())) {
        put(ctx, { witness_1411, Value{"gap"}, Value{} });
        if ((ctx.get(bar_1407, Value{"relax"})).truth()) {
            put(ctx, { witness_1411, Value{"contactCycle"}, ctx.get(ctx.get(bar_1407, Value{"p"}), Value{"dynamicCycle"}) });
        }
        const auto _values12 = call(ctx, { sweep_1410, Row{ctx.get(bar_1407, Value{"lastA"}), ctx.get(bar_1407, Value{"lastB"}), a_1412, b_1413, old_1409, col_1408, r_1414, r_1414, witness_1411} });
        Value t_1428 = _values12[0];
        Value v_1429 = _values12[1];
        Value x_1430 = _values12[2];
        Value y_1431 = _values12[3];
        Value z_1432 = _values12[4];
        Value clear_1433 = _values12[5];
        if ((clear_1433).truth()) {
            return Row{Value{0.0}};
        }
        if ((t_1428).truth()) {
            Value dx_1434 = Value{((((ctx.get(a_1412, Value{1.0})).number() + ((t_1428).number() * ((ctx.get(b_1413, Value{1.0})).number() - (ctx.get(a_1412, Value{1.0})).number()))) - (ctx.get(col_1408, Value{1.0})).number()) - ((v_1429).number() * (ctx.get(col_1408, Value{4.0})).number()))};
            Value dy_1435 = Value{((((ctx.get(a_1412, Value{2.0})).number() + ((t_1428).number() * ((ctx.get(b_1413, Value{2.0})).number() - (ctx.get(a_1412, Value{2.0})).number()))) - (ctx.get(col_1408, Value{2.0})).number()) - ((v_1429).number() * (ctx.get(col_1408, Value{5.0})).number()))};
            Value dz_1436 = Value{((((ctx.get(a_1412, Value{3.0})).number() + ((t_1428).number() * ((ctx.get(b_1413, Value{3.0})).number() - (ctx.get(a_1412, Value{3.0})).number()))) - (ctx.get(col_1408, Value{3.0})).number()) - ((v_1429).number() * (ctx.get(col_1408, Value{6.0})).number()))};
            Value applied_1437 = pushDynamicBody_2010_91(ctx, Row{bar_1407, col_1408, t_1428, x_1430, y_1431, z_1432, Value{(((((r_1414).number() + (ctx.get(col_1408, Value{8.0})).number()) - ((dx_1434).number() * (x_1430).number())) - ((dy_1435).number() * (y_1431).number())) - ((dz_1436).number() * (z_1432).number()))}}, min_24, abs_25, max_23, pushEdge_518)[0];
            if ((Value{0.0} < applied_1437)) {
                return Row{applied_1437};
            }
        }
        else if ((ctx.get(witness_1411, Value{"gap"})).truth()) {
            Value gap_1438 = ctx.get(witness_1411, Value{"gap"});
            if ((gap_1438 < Value{0.0})) {
                return pushDynamicBody_2010_91(ctx, Row{bar_1407, col_1408, ctx.get(witness_1411, Value{"s"}), ctx.get(witness_1411, Value{"x"}), ctx.get(witness_1411, Value{"y"}), ctx.get(witness_1411, Value{"z"}), Value{(-(gap_1438).number())}}, min_24, abs_25, max_23, pushEdge_518);
            }
            return Row{Value{0.0}};
        }
    }
    else if (((ctx.get(witness_1411, Value{"sepX"})).truth() && (Value{((ctx.get(col_1408, Value{"worldRoundoff"})).number() + 1e-7)} < call(ctx, { ctx.get(Contacts_431->value, Value{"support"}), Row{a_1412, b_1413, col_1408, r_1414, r_1414, ctx.get(witness_1411, Value{"sepX"}), ctx.get(witness_1411, Value{"sepY"}), ctx.get(witness_1411, Value{"sepZ"})} })[0]))) {
        return Row{Value{0.0}};
    }
    if (!((call(ctx, { ctx.get(Contacts_431->value, Value{"near"}), Row{a_1412, b_1413, col_1408, r_1414, r_1414} })[0]).truth())) {
        return Row{Value{0.0}};
    }
    const auto _values13 = call(ctx, { ctx.get(Contacts_431->value, Value{"closest"}), Row{a_1412, b_1413, col_1408, r_1414, r_1414} });
    Value t_1439 = _values13[0];
    Value __1440 = _values13[1];
    Value x_1441 = _values13[2];
    Value y_1442 = _values13[3];
    Value z_1443 = _values13[4];
    Value gap_1444 = _values13[5];
    if ((ctx.get(col_1408, Value{"contactPad"}) < gap_1444)) {
        {
            const Value _table14 = witness_1411;
            const Value _key15 = Value{"sepX"};
            const Value _table16 = witness_1411;
            const Value _key17 = Value{"sepY"};
            const Value _table18 = witness_1411;
            const Value _key19 = Value{"sepZ"};
            const auto _values20 = Row{x_1441, y_1442, z_1443};
            ctx.set(_table18, _key19, _values20[2]);
            ctx.set(_table16, _key17, _values20[1]);
            ctx.set(_table14, _key15, _values20[0]);
        }
    }
    if ((Value{0.0} <= gap_1444)) {
        return Row{Value{0.0}};
    }
    Value depth_1445 = Value{(-(gap_1444).number())};
    if ((((((ctx.get(bar_1407, Value{"relax"})).truth() && (ctx.get(ctx.get(bar_1407, Value{"p"}), Value{"fastBody"})).truth()) && (ctx.get(ctx.get(bar_1407, Value{"p"}), Value{"groupPass"}) == Value{2.0})) && (Value{1e-6} < depth_1445)) && (depth_1445 < Value{.001}))) {
        Value previous_1446 = ([&] { const Value _operand21 = ctx.get(witness_1411, Value{"gap"}); return _operand21.truth() ? Value{(-(ctx.get(witness_1411, Value{"gap"})).number())} : _operand21; }());
        if ((((((ctx.get(witness_1411, Value{"contactCycle"}) == ctx.get(ctx.get(bar_1407, Value{"p"}), Value{"dynamicCycle"})) && (previous_1446).truth()) && (depth_1445 < Value{((previous_1446).number() * .75)})) && (Value{.9999} < Value{((((x_1441).number() * (ctx.get(witness_1411, Value{"x"})).number()) + ((y_1442).number() * (ctx.get(witness_1411, Value{"y"})).number())) + ((z_1443).number() * (ctx.get(witness_1411, Value{"z"})).number()))})) && (Value{std::abs(((t_1439).number() - (ctx.get(witness_1411, Value{"s"})).number()))} < Value{.01}))) {
            depth_1445 = Value{((depth_1445).number() + (call(ctx, { min_24->value, Row{Value{.00025}, depth_1445, Value{(((depth_1445).number() * (depth_1445).number()) / ((previous_1446).number() - (depth_1445).number()))}} })[0]).number())};
        }
    }
    return pushDynamicBody_2010_91(ctx, Row{bar_1407, col_1408, t_1439, x_1441, y_1442, z_1443, depth_1445}, min_24, abs_25, max_23, pushEdge_518);
}

// IAS reference, line 2118
Row twistContact_2118_93(Context& ctx, const Row& args, Cell* sqrt_22, Cell* atan2_2, Cell* min_24, Cell* max_23, Cell* abs_25, Cell* dynamicEndpoints_1040) {
    Value bar_1448 = args[0];
    Value over_1449 = args[1];
    const auto _values1 = Row{ctx.get(bar_1448, Value{"ownerA"}), ctx.get(bar_1448, Value{"lastA"})};
    Value owner_1450 = _values1[0];
    Value a_1451 = _values1[1];
    Value s_1452 = ctx.get(ctx.get(ctx.get(bar_1448, Value{"hits"}), Value{1.0}), Value{"state"});
    const auto _values2 = Row{Value{((ctx.get(a_1451, Value{1.0})).number() - (ctx.get(owner_1450, Value{1.0})).number())}, Value{((ctx.get(a_1451, Value{2.0})).number() - (ctx.get(owner_1450, Value{2.0})).number())}, Value{((ctx.get(a_1451, Value{3.0})).number() - (ctx.get(owner_1450, Value{3.0})).number())}};
    Value ux_1453 = _values2[0];
    Value uy_1454 = _values2[1];
    Value uz_1455 = _values2[2];
    const auto _values3 = Row{Value{((ctx.get(s_1452, Value{1.0})).number() - (ctx.get(owner_1450, Value{1.0})).number())}, Value{((ctx.get(s_1452, Value{2.0})).number() - (ctx.get(owner_1450, Value{2.0})).number())}, Value{((ctx.get(s_1452, Value{3.0})).number() - (ctx.get(owner_1450, Value{3.0})).number())}};
    Value vx_1456 = _values3[0];
    Value vy_1457 = _values3[1];
    Value vz_1458 = _values3[2];
    Value plane_1459 = ctx.get(bar_1448, Value{"activePlane"});
    Value limit_1460 = Value{};
    if ((plane_1459).truth()) {
        Value n_1461 = ctx.get(bar_1448, Value{"lastB"});
        limit_1460 = Value{((((ctx.get(plane_1459, Value{"radius"})).number() + ((ux_1453).number() * (ctx.get(n_1461, Value{1.0})).number())) + ((uy_1454).number() * (ctx.get(n_1461, Value{2.0})).number())) + ((uz_1455).number() * (ctx.get(n_1461, Value{3.0})).number()))};
        {
            const auto _values4 = Row{ctx.get(n_1461, Value{1.0}), ctx.get(n_1461, Value{2.0}), ctx.get(n_1461, Value{3.0})};
            uz_1455 = _values4[2];
            uy_1454 = _values4[1];
            ux_1453 = _values4[0];
        }
    }
    else {
        Value radius_1462 = ctx.get(ctx.get(bar_1448, Value{"radii"}), Value{1.0});
        const auto _values5 = Row{Value{((ctx.get(s_1452, Value{1.0})).number() - (ctx.get(a_1451, Value{1.0})).number())}, Value{((ctx.get(s_1452, Value{2.0})).number() - (ctx.get(a_1451, Value{2.0})).number())}, Value{((ctx.get(s_1452, Value{3.0})).number() - (ctx.get(a_1451, Value{3.0})).number())}};
        Value ex_1463 = _values5[0];
        Value ey_1464 = _values5[1];
        Value ez_1465 = _values5[2];
        Value error2_1466 = Value{((((ex_1463).number() * (ex_1463).number()) + ((ey_1464).number() * (ey_1464).number())) + ((ez_1465).number() * (ez_1465).number()))};
        if ((error2_1466 <= Value{square(((radius_1462).number() + 1e-4))})) {
            return Row{};
        }
        limit_1460 = Value{(.5 * ((error2_1466).number() - ((radius_1462).number() * (radius_1462).number())))};
    }
    Value chain_1467 = ctx.get(owner_1450, Value{"dynamicChain"});
    Value child_1468 = ([&] { const Value _operand6 = ctx.get(chain_1467, Value{((ctx.get(owner_1450, Value{"dynamicIndex"})).number() + 1.0)}); return !_operand6.truth() ? ctx.get(chain_1467, Value{((ctx.get(owner_1450, Value{"dynamicIndex"})).number() - 1.0)}) : _operand6; }());
    const auto _values7 = direction_551_30(ctx, Row{Value{((ctx.get(child_1468, Value{1.0})).number() - (ctx.get(owner_1450, Value{1.0})).number())}, Value{((ctx.get(child_1468, Value{2.0})).number() - (ctx.get(owner_1450, Value{2.0})).number())}, Value{((ctx.get(child_1468, Value{3.0})).number() - (ctx.get(owner_1450, Value{3.0})).number())}}, sqrt_22);
    Value x_1469 = _values7[0];
    Value y_1470 = _values7[1];
    Value z_1471 = _values7[2];
    if (!((x_1469).truth())) {
        return Row{};
    }
    const auto _values8 = Row{Value{((((ux_1453).number() * (x_1469).number()) + ((uy_1454).number() * (y_1470).number())) + ((uz_1455).number() * (z_1471).number()))}, Value{((((vx_1456).number() * (x_1469).number()) + ((vy_1457).number() * (y_1470).number())) + ((vz_1458).number() * (z_1471).number()))}};
    Value axialU_1472 = _values8[0];
    Value axialV_1473 = _values8[1];
    Value along_1474 = Value{(((((ux_1453).number() * (vx_1456).number()) + ((uy_1454).number() * (vy_1457).number())) + ((uz_1455).number() * (vz_1458).number())) - ((axialU_1472).number() * (axialV_1473).number()))};
    Value across_1475 = Value{((((x_1469).number() * (((uy_1454).number() * (vz_1458).number()) - ((uz_1455).number() * (vy_1457).number()))) + ((y_1470).number() * (((uz_1455).number() * (vx_1456).number()) - ((ux_1453).number() * (vz_1458).number())))) + ((z_1471).number() * (((ux_1453).number() * (vy_1457).number()) - ((uy_1454).number() * (vx_1456).number()))))};
    Value span_1476 = Value{std::sqrt((((along_1474).number() * (along_1474).number()) + ((across_1475).number() * (across_1475).number())))};
    if ((span_1476 < Value{1e-12})) {
        return Row{};
    }
    limit_1460 = ([&] { const Value _operand9 = ([&] { const Value _operand10 = plane_1459; return _operand10.truth() ? Value{((limit_1460).number() - ((axialU_1472).number() * (axialV_1473).number()))} : _operand10; }()); return !_operand9.truth() ? Value{((along_1474).number() + (limit_1460).number())} : _operand9; }());
    if ((limit_1460 <= along_1474)) {
        return Row{};
    }
    Value slack_1477 = Value{std::acos((clamp_679_44(ctx, Row{Value{((limit_1460).number() / (span_1476).number())}, Value{(-1.0)}, Value{1.0}}, max_23, min_24)[0]).number())};
    Value angle_1478 = Value{std::atan2((across_1475).number(), (along_1474).number())};
    Value half_1479 = Value{(.5 * std::min((([&] { const Value _operand11 = ([&] { const Value _operand12 = plane_1459; return _operand12.truth() ? Value{(pi / 3.0)} : _operand12; }()); return !_operand11.truth() ? Value{(pi / 18.0)} : _operand11; }())).number(), std::max(0.0, (std::abs((angle_1478).number()) - (slack_1477).number()))))};
    if ((half_1479 <= Value{1e-7})) {
        return Row{};
    }
    Value sine_1480 = ([&] { const Value _operand13 = ([&] { const Value _operand14 = Value{(Value{0.0} < angle_1478)}; return _operand14.truth() ? Value{std::sin((half_1479).number())} : _operand14; }()); return !_operand13.truth() ? Value{(-std::sin((half_1479).number()))} : _operand13; }());
    Value frame_1481 = ctx.get(over_1449, ctx.get(owner_1450, Value{"node"}));
    multiply_568_32(ctx, Row{frame_1481, Value{((x_1469).number() * (sine_1480).number())}, Value{((y_1470).number() * (sine_1480).number())}, Value{((z_1471).number() * (sine_1480).number())}, Value{std::cos((half_1479).number())}, frame_1481});
    call(ctx, { dynamicEndpoints_1040->value, Row{bar_1448, over_1449, a_1451, ctx.get(bar_1448, Value{"lastB"})} });
    return {};
}

// IAS reference, line 2163
Row rememberDynamic_2163_94(Context& ctx, const Row& args, Cell* dynamicEndpoints_1040, Cell* sqrt_22, Cell* atan2_2, Cell* min_24, Cell* max_23, Cell* abs_25) {
    Value p_1483 = args[0];
    Value over_1484 = args[1];
    if ((ctx.get(p_1483, Value{"dynamic"})).truth()) {
        {
            const Value _table2 = ctx.get(p_1483, Value{"dynamic"});
            for (int _index3 = 1;; ++_index3) {
                const Value _entry1 = ctx.get(_table2, Value{_index3});
                if (_entry1.isNil()) break;
                Value __1485 = Value{_index3};
                Value bar_1486 = _entry1;
                call(ctx, { dynamicEndpoints_1040->value, Row{bar_1486, over_1484, ctx.get(bar_1486, Value{"lastA"}), ctx.get(bar_1486, Value{"lastB"})} });
                if ((((ctx.get(bar_1486, Value{"activePlane"})).truth() || (ctx.get(bar_1486, Value{"activeInside"})).truth()) || ((((ctx.get(ctx.get(bar_1486, Value{"p"}), Value{"dynamicOnly"})).truth() && (ctx.get(bar_1486, Value{"isolatedSphere"})).truth()) && (ctx.get(ctx.get(bar_1486, Value{"ownerA"}), Value{"rotationReaders"}) == Value{1.0})) && ((ctx.get(p_1483, Value{"display"})).truth() || (ctx.get(p_1483, Value{"live"})).truth())))) {
                    twistContact_2118_93(ctx, Row{bar_1486, over_1484}, sqrt_22, atan2_2, min_24, max_23, abs_25, dynamicEndpoints_1040);
                    {
                        const Value _table4 = bar_1486;
                        const Value _key5 = Value{"activePlane"};
                        const Value _table6 = bar_1486;
                        const Value _key7 = Value{"activeInside"};
                        const auto _values8 = Row{Value{}, Value{}};
                        ctx.set(_table6, _key7, _values8[1]);
                        ctx.set(_table4, _key5, _values8[0]);
                    }
                }
            }
        }
    }
    return {};
}

// IAS reference, line 2180
Row unchangedBar_2180_95(Context& ctx, const Row& args) {
    Value bar_1488 = args[0];
    Value cycle_1489 = args[1];
    if (((ctx.get(bar_1488, Value{"cycle"}) != cycle_1489) || (ctx.get(bar_1488, Value{"stale"})).truth())) {
        return Row{Value{false}};
    }
    if (((ctx.get(bar_1488, Value{"rotateA"})).truth() && (ctx.get(bar_1488, Value{"frameA"}) != ctx.get(ctx.get(ctx.get(bar_1488, Value{"ownerA"}), Value{"dynamicChain"}), Value{"dynamicVersion"})))) {
        return Row{Value{false}};
    }
    if (((ctx.get(bar_1488, Value{"rotateB"})).truth() && (ctx.get(bar_1488, Value{"frameB"}) != ctx.get(ctx.get(ctx.get(bar_1488, Value{"ownerB"}), Value{"dynamicChain"}), Value{"dynamicVersion"})))) {
        return Row{Value{false}};
    }
    if (((ctx.get(bar_1488, Value{"seenA"}) != ctx.get(ctx.get(bar_1488, Value{"ownerA"}), Value{"revision"})) || (ctx.get(bar_1488, Value{"seenB"}) != ctx.get(ctx.get(bar_1488, Value{"ownerB"}), Value{"revision"})))) {
        return Row{Value{false}};
    }
    Value observed_1490 = ctx.get(bar_1488, Value{"observed"});
    if ((Value{static_cast<double>(ctx.length(ctx.get(bar_1488, Value{"nearby"})))} == Value{0.0})) {
        return Row{Value{true}};
    }
    {
        const Value _table2 = ctx.get(bar_1488, Value{"nearby"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __1491 = Value{_index3};
            Value i_1492 = _entry1;
            if ((ctx.get(observed_1490, i_1492) != ctx.get(ctx.get(ctx.get(ctx.get(bar_1488, Value{"hits"}), i_1492), Value{"state"}), Value{"revision"}))) {
                return Row{Value{false}};
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 2192
Row observeBar_2192_96(Context& ctx, const Row& args) {
    Value bar_1494 = args[0];
    Value cycle_1495 = args[1];
    {
        const Value _table1 = bar_1494;
        const Value _key2 = Value{"cycle"};
        const Value _table3 = bar_1494;
        const Value _key4 = Value{"seenA"};
        const Value _table5 = bar_1494;
        const Value _key6 = Value{"seenB"};
        const auto _values7 = Row{cycle_1495, ctx.get(ctx.get(bar_1494, Value{"ownerA"}), Value{"revision"}), ctx.get(ctx.get(bar_1494, Value{"ownerB"}), Value{"revision"})};
        ctx.set(_table5, _key6, _values7[2]);
        ctx.set(_table3, _key4, _values7[1]);
        ctx.set(_table1, _key2, _values7[0]);
    }
    {
        const Value _table8 = bar_1494;
        const Value _key9 = Value{"frameA"};
        const Value _table10 = bar_1494;
        const Value _key11 = Value{"frameB"};
        const auto _values12 = Row{ctx.get(ctx.get(ctx.get(bar_1494, Value{"ownerA"}), Value{"dynamicChain"}), Value{"dynamicVersion"}), ctx.get(ctx.get(ctx.get(bar_1494, Value{"ownerB"}), Value{"dynamicChain"}), Value{"dynamicVersion"})};
        ctx.set(_table10, _key11, _values12[1]);
        ctx.set(_table8, _key9, _values12[0]);
    }
    if ((Value{static_cast<double>(ctx.length(ctx.get(bar_1494, Value{"nearby"})))} == Value{0.0})) {
        return Row{};
    }
    {
        const Value _table14 = ctx.get(bar_1494, Value{"nearby"});
        for (int _index15 = 1;; ++_index15) {
            const Value _entry13 = ctx.get(_table14, Value{_index15});
            if (_entry13.isNil()) break;
            Value __1496 = Value{_index15};
            Value i_1497 = _entry13;
            put(ctx, { ctx.get(bar_1494, Value{"observed"}), i_1497, ctx.get(ctx.get(ctx.get(ctx.get(bar_1494, Value{"hits"}), i_1497), Value{"state"}), Value{"revision"}) });
        }
    }
    return {};
}

// IAS reference, line 2202
Row insideBodyBox_2202_97(Context& ctx, const Row& args) {
    Value v_1499 = args[0];
    Value q_1500 = args[1];
    return Row{([&] { const Value _operand1 = ([&] { const Value _operand2 = ([&] { const Value _operand3 = ([&] { const Value _operand4 = ([&] { const Value _operand5 = Value{(ctx.get(q_1500, Value{1.0}) <= ctx.get(v_1499, Value{1.0}))}; return _operand5.truth() ? Value{(ctx.get(v_1499, Value{1.0}) <= ctx.get(q_1500, Value{4.0}))} : _operand5; }()); return _operand4.truth() ? Value{(ctx.get(q_1500, Value{2.0}) <= ctx.get(v_1499, Value{2.0}))} : _operand4; }()); return _operand3.truth() ? Value{(ctx.get(v_1499, Value{2.0}) <= ctx.get(q_1500, Value{5.0}))} : _operand3; }()); return _operand2.truth() ? Value{(ctx.get(q_1500, Value{3.0}) <= ctx.get(v_1499, Value{3.0}))} : _operand2; }()); return _operand1.truth() ? Value{(ctx.get(v_1499, Value{3.0}) <= ctx.get(q_1500, Value{6.0}))} : _operand1; }())};
}

// IAS reference, line 2205
Row bodyNeighbours_2205_98(Context& ctx, const Row& args, Cell* min_24, Cell* max_23) {
    Value bar_1502 = args[0];
    Value p_1503 = args[1];
    Value sweep_1504 = args[2];
    const auto _values1 = Row{ctx.get(bar_1502, Value{"a"}), ctx.get(bar_1502, Value{"b"}), ctx.get(bar_1502, Value{"bodyBox"})};
    Value a_1505 = _values1[0];
    Value b_1506 = _values1[1];
    Value q_1507 = _values1[2];
    Value prev_1508 = ([&] { const Value _operand2 = sweep_1504; return _operand2.truth() ? ctx.get(ctx.get(bar_1502, Value{"lastA"}), Value{1.0}) : _operand2; }());
    Value cycle_1509 = ctx.get(p_1503, Value{"dynamicCycle"});
    if (((((ctx.get(bar_1502, Value{"boxCycle"}) == cycle_1509) && (!((prev_1508).truth()) || (ctx.get(bar_1502, Value{"forSweep"}) == prev_1508))) && (insideBodyBox_2202_97(ctx, Row{a_1505, q_1507})[0]).truth()) && (insideBodyBox_2202_97(ctx, Row{b_1506, q_1507})[0]).truth())) {
        return Row{};
    }
    const auto _values3 = join({ Row{Value{std::min((ctx.get(a_1505, Value{1.0})).number(), (ctx.get(b_1506, Value{1.0})).number())}, Value{std::min((ctx.get(a_1505, Value{2.0})).number(), (ctx.get(b_1506, Value{2.0})).number())}}, Row{Value{std::min((ctx.get(a_1505, Value{3.0})).number(), (ctx.get(b_1506, Value{3.0})).number())}} });
    Value x_1510 = _values3[0];
    Value y_1511 = _values3[1];
    Value z_1512 = _values3[2];
    const auto _values4 = join({ Row{Value{std::max((ctx.get(a_1505, Value{1.0})).number(), (ctx.get(b_1506, Value{1.0})).number())}, Value{std::max((ctx.get(a_1505, Value{2.0})).number(), (ctx.get(b_1506, Value{2.0})).number())}}, Row{Value{std::max((ctx.get(a_1505, Value{3.0})).number(), (ctx.get(b_1506, Value{3.0})).number())}} });
    Value X_1513 = _values4[0];
    Value Y_1514 = _values4[1];
    Value Z_1515 = _values4[2];
    if ((prev_1508).truth()) {
        const auto _values5 = Row{ctx.get(bar_1502, Value{"lastA"}), ctx.get(bar_1502, Value{"lastB"})};
        Value u_1516 = _values5[0];
        Value v_1517 = _values5[1];
        {
            const auto _values6 = join({ Row{call(ctx, { min_24->value, Row{x_1510, ctx.get(u_1516, Value{1.0}), ctx.get(v_1517, Value{1.0})} })[0], call(ctx, { min_24->value, Row{y_1511, ctx.get(u_1516, Value{2.0}), ctx.get(v_1517, Value{2.0})} })[0]}, call(ctx, { min_24->value, Row{z_1512, ctx.get(u_1516, Value{3.0}), ctx.get(v_1517, Value{3.0})} }) });
            z_1512 = _values6[2];
            y_1511 = _values6[1];
            x_1510 = _values6[0];
        }
        {
            const auto _values7 = join({ Row{call(ctx, { max_23->value, Row{X_1513, ctx.get(u_1516, Value{1.0}), ctx.get(v_1517, Value{1.0})} })[0], call(ctx, { max_23->value, Row{Y_1514, ctx.get(u_1516, Value{2.0}), ctx.get(v_1517, Value{2.0})} })[0]}, call(ctx, { max_23->value, Row{Z_1515, ctx.get(u_1516, Value{3.0}), ctx.get(v_1517, Value{3.0})} }) });
            Z_1515 = _values7[2];
            Y_1514 = _values7[1];
            X_1513 = _values7[0];
        }
    }
    {
        const auto _values8 = Row{Value{((x_1510).number() - .004)}, Value{((y_1511).number() - .004)}, Value{((z_1512).number() - .004)}};
        z_1512 = _values8[2];
        y_1511 = _values8[1];
        x_1510 = _values8[0];
    }
    {
        const auto _values9 = Row{Value{((X_1513).number() + .004)}, Value{((Y_1514).number() + .004)}, Value{((Z_1515).number() + .004)}};
        Z_1515 = _values9[2];
        Y_1514 = _values9[1];
        X_1513 = _values9[0];
    }
    {
        const Value _table10 = q_1507;
        const Value _key11 = Value{1.0};
        const Value _table12 = q_1507;
        const Value _key13 = Value{2.0};
        const Value _table14 = q_1507;
        const Value _key15 = Value{3.0};
        const Value _table16 = q_1507;
        const Value _key17 = Value{4.0};
        const Value _table18 = q_1507;
        const Value _key19 = Value{5.0};
        const Value _table20 = q_1507;
        const Value _key21 = Value{6.0};
        const auto _values22 = Row{x_1510, y_1511, z_1512, X_1513, Y_1514, Z_1515};
        ctx.set(_table20, _key21, _values22[5]);
        ctx.set(_table18, _key19, _values22[4]);
        ctx.set(_table16, _key17, _values22[3]);
        ctx.set(_table14, _key15, _values22[2]);
        ctx.set(_table12, _key13, _values22[1]);
        ctx.set(_table10, _key11, _values22[0]);
    }
    {
        const Value _table23 = bar_1502;
        const Value _key24 = Value{"boxCycle"};
        const Value _table25 = bar_1502;
        const Value _key26 = Value{"forSweep"};
        const auto _values27 = Row{cycle_1509, prev_1508};
        ctx.set(_table25, _key26, _values27[1]);
        ctx.set(_table23, _key24, _values27[0]);
    }
    Value r_1518 = Value{((ctx.get(ctx.get(bar_1502, Value{"shape"}), Value{9.0})).number() + 1e-7)};
    {
        const auto _values28 = Row{Value{((x_1510).number() - (r_1518).number())}, Value{((y_1511).number() - (r_1518).number())}, Value{((z_1512).number() - (r_1518).number())}};
        z_1512 = _values28[2];
        y_1511 = _values28[1];
        x_1510 = _values28[0];
    }
    {
        const auto _values29 = Row{Value{((X_1513).number() + (r_1518).number())}, Value{((Y_1514).number() + (r_1518).number())}, Value{((Z_1515).number() + (r_1518).number())}};
        Z_1515 = _values29[2];
        Y_1514 = _values29[1];
        X_1513 = _values29[0];
    }
    Value count_1519 = Value{0.0};
    Value mask_1520 = ctx.get(bar_1502, Value{"bodyMask"});
    if ((ctx.get(mask_1520, Value{"cycle"}) != cycle_1509)) {
        {
            double _index30 = 1.0;
            const double _limit31 = static_cast<double>(ctx.length(ctx.get(bar_1502, Value{"bodies"})));
            for (; _index30 <= _limit31; ++_index30) {
                Value i_1521 = Value{_index30};
                Value c_1522 = ctx.get(ctx.get(p_1503, Value{"cols"}), ctx.get(ctx.get(bar_1502, Value{"bodies"}), i_1521));
                {
                    const Value _table33 = ctx.get(mask_1520, Value{"terminal"});
                    const Value _key34 = i_1521;
                    const Value _table35 = ctx.get(mask_1520, Value{"swept"});
                    const Value _key36 = i_1521;
                    const auto _values37 = Row{ctx.get(c_1522, Value{"box"}), ctx.get(c_1522, Value{"bounds"})};
                    ctx.set(_table35, _key36, _values37[1]);
                    ctx.set(_table33, _key34, _values37[0]);
                }
            }
        }
        put(ctx, { mask_1520, Value{"cycle"}, cycle_1509 });
    }
    Value boxes_1523 = ([&] { const Value _operand38 = ([&] { const Value _operand39 = prev_1508; return _operand39.truth() ? ctx.get(mask_1520, Value{"swept"}) : _operand39; }()); return !_operand38.truth() ? ctx.get(mask_1520, Value{"terminal"}) : _operand38; }());
    {
        double _index40 = 1.0;
        const double _limit41 = static_cast<double>(ctx.length(ctx.get(bar_1502, Value{"bodies"})));
        for (; _index40 <= _limit41; ++_index40) {
            Value i_1524 = Value{_index40};
            Value box_1525 = ctx.get(boxes_1523, i_1524);
            if ((!((box_1525).truth()) || ((((((ctx.get(box_1525, Value{3.0}) <= Z_1515) && (z_1512 <= ctx.get(box_1525, Value{6.0}))) && (ctx.get(box_1525, Value{1.0}) <= X_1513)) && (x_1510 <= ctx.get(box_1525, Value{4.0}))) && (ctx.get(box_1525, Value{2.0}) <= Y_1514)) && (y_1511 <= ctx.get(box_1525, Value{5.0}))))) {
                count_1519 = Value{((count_1519).number() + 1.0)};
                put(ctx, { ctx.get(bar_1502, Value{"localBodies"}), count_1519, i_1524 });
            }
        }
    }
    put(ctx, { bar_1502, Value{"localCount"}, count_1519 });
    return {};
}

// IAS reference, line 2240
Row projectBodyOnly_2240_99(Context& ctx, const Row& args, Cell* dynamicEndpoints_1040, Cell* min_24, Cell* max_23, Cell* Contacts_431, Cell* abs_25, Cell* pushEdge_518) {
    Value p_1527 = args[0];
    Value over_1528 = args[1];
    Value sweep_1529 = args[2];
    Value residual_1530 = Value{0.0};
    Value cycle_1531 = ctx.get(p_1527, Value{"dynamicCycle"});
    {
        double _index1 = 1.0;
        const double _limit2 = static_cast<double>(ctx.length(ctx.get(p_1527, Value{"activeDynamic"})));
        for (; _index1 <= _limit2; ++_index1) {
            Value n_1532 = Value{_index1};
            Value bar_1533 = ctx.get(ctx.get(p_1527, Value{"activeDynamic"}), n_1532);
            const auto _values4 = Row{ctx.get(bar_1533, Value{"ownerA"}), ctx.get(bar_1533, Value{"ownerB"})};
            Value a_1534 = _values4[0];
            Value b_1535 = _values4[1];
            if ((((((ctx.get(bar_1533, Value{"cleanCycle"}) != cycle_1531) || (ctx.get(bar_1533, Value{"revA"}) != ctx.get(a_1534, Value{"revision"}))) || (ctx.get(bar_1533, Value{"revB"}) != ctx.get(b_1535, Value{"revision"}))) || ((ctx.get(bar_1533, Value{"rotateA"})).truth() && (ctx.get(bar_1533, Value{"frameA"}) != ctx.get(ctx.get(a_1534, Value{"dynamicChain"}), Value{"dynamicVersion"})))) || ((ctx.get(bar_1533, Value{"rotateB"})).truth() && (ctx.get(bar_1533, Value{"frameB"}) != ctx.get(ctx.get(b_1535, Value{"dynamicChain"}), Value{"dynamicVersion"}))))) {
                call(ctx, { dynamicEndpoints_1040->value, Row{bar_1533, over_1528, ctx.get(bar_1533, Value{"a"}), ctx.get(bar_1533, Value{"b"})} });
                if ((ctx.get(bar_1533, Value{"paired"})).truth()) {
                    put(ctx, { bar_1533, Value{"lastT"}, Value{} });
                }
                bodyNeighbours_2205_98(ctx, Row{bar_1533, p_1527, sweep_1529}, min_24, max_23);
                Value q_1536 = ctx.get(bar_1533, Value{"bodyBox"});
                const auto _values5 = Row{Value{1.0}, Value{0.0}, ctx.get(bar_1533, Value{"localCount"})};
                Value cursor_1537 = _values5[0];
                Value last_1538 = _values5[1];
                Value count_1539 = _values5[2];
                Value moved_1540 = Value{false};
                while ((cursor_1537 <= count_1539)) {
                    Value index_1541 = ctx.get(ctx.get(bar_1533, Value{"localBodies"}), cursor_1537);
                    Value idx_1542 = ctx.get(ctx.get(bar_1533, Value{"bodies"}), index_1541);
                    Value push_1543 = dynamicBody_2058_92(ctx, Row{bar_1533, ctx.get(ctx.get(p_1527, Value{"cols"}), idx_1542), ctx.get(ctx.get(p_1527, Value{"oldCols"}), idx_1542), sweep_1529, ctx.get(ctx.get(bar_1533, Value{"witnesses"}), idx_1542)}, Contacts_431, max_23, abs_25, min_24, pushEdge_518)[0];
                    if ((Value{0.0} < push_1543)) {
                        moved_1540 = Value{true};
                        if ((residual_1530 < push_1543)) {
                            residual_1530 = push_1543;
                        }
                        if ((!((insideBodyBox_2202_97(ctx, Row{ctx.get(bar_1533, Value{"a"}), q_1536})[0]).truth()) || !((insideBodyBox_2202_97(ctx, Row{ctx.get(bar_1533, Value{"b"}), q_1536})[0]).truth()))) {
                            {
                                double _index6 = ((index_1541).number() + 1.0);
                                const double _limit7 = static_cast<double>(ctx.length(ctx.get(bar_1533, Value{"bodies"})));
                                for (; _index6 <= _limit7; ++_index6) {
                                    Value j_1544 = Value{_index6};
                                    idx_1542 = ctx.get(ctx.get(bar_1533, Value{"bodies"}), j_1544);
                                    push_1543 = dynamicBody_2058_92(ctx, Row{bar_1533, ctx.get(ctx.get(p_1527, Value{"cols"}), idx_1542), ctx.get(ctx.get(p_1527, Value{"oldCols"}), idx_1542), sweep_1529, ctx.get(ctx.get(bar_1533, Value{"witnesses"}), idx_1542)}, Contacts_431, max_23, abs_25, min_24, pushEdge_518)[0];
                                    if ((residual_1530 < push_1543)) {
                                        residual_1530 = push_1543;
                                    }
                                }
                            }
                            break;
                        }
                    }
                    cursor_1537 = Value{((cursor_1537).number() + 1.0)};
                }
                if ((moved_1540).truth()) {
                    put(ctx, { bar_1533, Value{"cleanCycle"}, Value{} });
                }
                else {
                    {
                        const Value _table9 = bar_1533;
                        const Value _key10 = Value{"cleanCycle"};
                        const Value _table11 = bar_1533;
                        const Value _key12 = Value{"revA"};
                        const Value _table13 = bar_1533;
                        const Value _key14 = Value{"revB"};
                        const auto _values15 = Row{cycle_1531, ctx.get(a_1534, Value{"revision"}), ctx.get(b_1535, Value{"revision"})};
                        ctx.set(_table13, _key14, _values15[2]);
                        ctx.set(_table11, _key12, _values15[1]);
                        ctx.set(_table9, _key10, _values15[0]);
                    }
                    {
                        const Value _table16 = bar_1533;
                        const Value _key17 = Value{"frameA"};
                        const Value _table18 = bar_1533;
                        const Value _key19 = Value{"frameB"};
                        const auto _values20 = Row{ctx.get(ctx.get(a_1534, Value{"dynamicChain"}), Value{"dynamicVersion"}), ctx.get(ctx.get(b_1535, Value{"dynamicChain"}), Value{"dynamicVersion"})};
                        ctx.set(_table18, _key19, _values20[1]);
                        ctx.set(_table16, _key17, _values20[0]);
                    }
                }
            }
        }
    }
    return Row{residual_1530};
}

// IAS reference, line 2285
Row projectDynamic_2285_100(Context& ctx, const Row& args, Cell* sqrt_22, Cell* abs_25, Cell* max_23, Cell* dynamicEndpoints_1040, Cell* min_24, Cell* Contacts_431, Cell* pushEdge_518) {
    Value p_1546 = args[0];
    Value over_1547 = args[1];
    Value sweep_1548 = args[2];
    if ((ctx.get(p_1546, Value{"fastBody"})).truth()) {
        return projectBodyOnly_2240_99(ctx, Row{p_1546, over_1547, sweep_1548}, dynamicEndpoints_1040, min_24, max_23, Contacts_431, abs_25, pushEdge_518);
    }
    Value residual_1549 = Value{0.0};
    if ((ctx.get(p_1546, Value{"dynamic"})).truth()) {
        {
            const Value _table2 = ctx.get(p_1546, Value{"dynamicWatch"});
            for (int _index3 = 1;; ++_index3) {
                const Value _entry1 = ctx.get(_table2, Value{_index3});
                if (_entry1.isNil()) break;
                Value __1550 = Value{_index3};
                Value k_1551 = _entry1;
                updateDynamicPoint_1539_77(ctx, Row{p_1546, k_1551}, abs_25);
            }
        }
    }
    {
        const Value _table5 = ([&] { const Value _operand7 = ctx.get(p_1546, Value{"activeDynamic"}); return !_operand7.truth() ? ctx.table() : _operand7; }());
        for (int _index6 = 1;; ++_index6) {
            const Value _entry4 = ctx.get(_table5, Value{_index6});
            if (_entry4.isNil()) break;
            Value __1552 = Value{_index6};
            Value bar_1553 = _entry4;
            if ((!((ctx.get(p_1546, Value{"dynamicOnly"})).truth()) || !((unchangedBar_2180_95(ctx, Row{bar_1553, ctx.get(p_1546, Value{"dynamicCycle"})})[0]).truth()))) {
                if ((((ctx.get(bar_1553, Value{"paired"})).truth() && !((ctx.get(ctx.get(bar_1553, Value{"p"}), Value{"dynamicOnly"})).truth())) && !((sweep_1548).truth()))) {
                    {
                        double _index8 = 1.0;
                        const double _limit9 = 2.0;
                        for (; _index8 <= _limit9; ++_index8) {
                            Value side_1554 = Value{_index8};
                            Value s_1555 = ([&] { const Value _operand11 = ([&] { const Value _operand12 = Value{(side_1554 == Value{1.0})}; return _operand12.truth() ? ctx.get(bar_1553, Value{"ownerA"}) : _operand12; }()); return !_operand11.truth() ? ctx.get(bar_1553, Value{"ownerB"}) : _operand11; }());
                            if ((Value{1.0} < ctx.get(s_1555, Value{"dynamicIndex"}))) {
                                Value parent_1556 = ctx.get(ctx.get(s_1555, Value{"dynamicChain"}), Value{((ctx.get(s_1555, Value{"dynamicIndex"})).number() - 1.0)});
                                const auto _values13 = Row{Value{((ctx.get(s_1555, Value{1.0})).number() - (ctx.get(parent_1556, Value{1.0})).number())}, Value{((ctx.get(s_1555, Value{2.0})).number() - (ctx.get(parent_1556, Value{2.0})).number())}, Value{((ctx.get(s_1555, Value{3.0})).number() - (ctx.get(parent_1556, Value{3.0})).number())}};
                                Value x_1557 = _values13[0];
                                Value y_1558 = _values13[1];
                                Value z_1559 = _values13[2];
                                Value length_1560 = Value{std::sqrt(((((x_1557).number() * (x_1557).number()) + ((y_1558).number() * (y_1558).number())) + ((z_1559).number() * (z_1559).number())))};
                                Value delta_1561 = Value{((ctx.get(([&] { const Value _operand14 = ctx.get(s_1555, Value{"animation"}); return !_operand14.truth() ? s_1555 : _operand14; }()), Value{"length"})).number() - (length_1560).number())};
                                if (((Value{1e-7} < length_1560) && (Value{1e-7} < Value{std::abs((delta_1561).number())}))) {
                                    Value scale_1562 = Value{((delta_1561).number() / (length_1560).number())};
                                    translateNode_1606_79(ctx, Row{s_1555, Value{((x_1557).number() * (scale_1562).number())}, Value{((y_1558).number() * (scale_1562).number())}, Value{((z_1559).number() * (scale_1562).number())}, ctx.get(bar_1553, Value{"p"})}, min_24, abs_25);
                                    residual_1549 = Value{std::max((residual_1549).number(), std::abs((delta_1561).number()))};
                                }
                            }
                        }
                    }
                }
                call(ctx, { dynamicEndpoints_1040->value, Row{bar_1553, over_1547, ctx.get(bar_1553, Value{"a"}), ctx.get(bar_1553, Value{"b"})} });
                if (!((ctx.get(bar_1553, Value{"scan"})).truth())) {
                    dynamicNear_1553_78(ctx, Row{bar_1553, sweep_1548}, min_24, max_23);
                }
                Value moved_1563 = ([&] { const Value _operand15 = ([&] { const Value _operand16 = Value{(Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(bar_1553, Value{"hits"})))})}; return _operand16.truth() ? dynamicParticles_1952_90(ctx, Row{bar_1553}, sqrt_22, max_23, min_24, pushEdge_518, abs_25)[0] : _operand16; }()); return !_operand15.truth() ? Value{0.0} : _operand15; }());
                Value peak_1564 = moved_1563;
                if (((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(bar_1553, Value{"bodies"})))}) && !(((ctx.get(ctx.get(bar_1553, Value{"ownerA"}), Value{"pinned"})).truth() && (ctx.get(ctx.get(bar_1553, Value{"ownerB"}), Value{"pinned"})).truth())))) {
                    if ((ctx.get(bar_1553, Value{"paired"})).truth()) {
                        put(ctx, { bar_1553, Value{"lastT"}, Value{} });
                    }
                    if ((!((ctx.get(bar_1553, Value{"scanBodies"})).truth()) && (Value{0.0} < moved_1563))) {
                        dynamicNear_1553_78(ctx, Row{bar_1553, sweep_1548}, min_24, max_23);
                    }
                    const auto _values17 = Row{ctx.get(bar_1553, Value{"nearBodies"}), Value{1.0}, Value{0.0}};
                    Value near_1565 = _values17[0];
                    Value cursor_1566 = _values17[1];
                    Value last_1567 = _values17[2];
                    if ((ctx.get(bar_1553, Value{"scanBodies"})).truth()) {
                        near_1565 = Value{};
                    }
                    while (true) {
                        Value index_1568 = ([&] { const Value _operand18 = ([&] { const Value _operand19 = near_1565; return _operand19.truth() ? ctx.get(near_1565, cursor_1566) : _operand19; }()); return !_operand18.truth() ? ([&] { const Value _operand20 = Value{!((near_1565).truth())}; return _operand20.truth() ? Value{((last_1567).number() + 1.0)} : _operand20; }()) : _operand18; }());
                        if ((!((index_1568).truth()) || (Value{static_cast<double>(ctx.length(ctx.get(bar_1553, Value{"bodies"})))} < index_1568))) {
                            break;
                        }
                        {
                            const auto _values21 = Row{index_1568, Value{((cursor_1566).number() + 1.0)}};
                            cursor_1566 = _values21[1];
                            last_1567 = _values21[0];
                        }
                        Value id_1569 = ctx.get(ctx.get(bar_1553, Value{"bodies"}), index_1568);
                        moved_1563 = dynamicBody_2058_92(ctx, Row{bar_1553, ctx.get(ctx.get(p_1546, Value{"cols"}), id_1569), ctx.get(ctx.get(p_1546, Value{"oldCols"}), id_1569), sweep_1548, ctx.get(ctx.get(bar_1553, Value{"witnesses"}), id_1569)}, Contacts_431, max_23, abs_25, min_24, pushEdge_518)[0];
                        if ((Value{0.0} < moved_1563)) {
                            near_1565 = Value{};
                            peak_1564 = Value{std::max((peak_1564).number(), (moved_1563).number())};
                        }
                    }
                }
                if ((residual_1549 < peak_1564)) {
                    residual_1549 = peak_1564;
                }
                if ((ctx.get(p_1546, Value{"dynamicOnly"})).truth()) {
                    if ((Value{0.0} < peak_1564)) {
                        put(ctx, { bar_1553, Value{"cycle"}, Value{} });
                    }
                    else {
                        observeBar_2192_96(ctx, Row{bar_1553, ctx.get(p_1546, Value{"dynamicCycle"})});
                    }
                }
            }
        }
    }
    return Row{residual_1549};
}

// IAS reference, line 2343
Row projectGroups_2343_101(Context& ctx, const Row& args, Cell* max_23, Cell* linkProjection_669, Cell* projectDynamic_1545, Cell* sqrt_22, Cell* min_24) {
    Value p_1571 = args[0];
    Value poses_1572 = args[1];
    Value over_1573 = args[2];
    Value sweep_1574 = args[3];
    Value residual_1575 = Value{0.0};
    if ((ctx.get(p_1571, Value{"links"})).truth()) {
        {
            const Value _table2 = ctx.get(p_1571, Value{"links"});
            for (int _index3 = 1;; ++_index3) {
                const Value _entry1 = ctx.get(_table2, Value{_index3});
                if (_entry1.isNil()) break;
                Value __1576 = Value{_index3};
                Value row_1577 = _entry1;
                residual_1575 = call(ctx, { max_23->value, join({ Row{residual_1575}, call(ctx, { linkProjection_669->value, Row{row_1577, poses_1572} }) }) })[0];
                {
                    const Value _table5 = ctx.get(ctx.get(row_1577, Value{"source"}), Value{6.0});
                    for (int _index6 = 1;; ++_index6) {
                        const Value _entry4 = ctx.get(_table5, Value{_index6});
                        if (_entry4.isNil()) break;
                        Value __1578 = Value{_index6};
                        Value cap_1579 = _entry4;
                        const auto _values7 = Row{ctx.get(ctx.get(row_1577, Value{"a"}), ctx.get(cap_1579, Value{1.0})), ctx.get(ctx.get(row_1577, Value{"b"}), ctx.get(cap_1579, Value{1.0}))};
                        Value a_1580 = _values7[0];
                        Value b_1581 = _values7[1];
                        residual_1575 = call(ctx, { max_23->value, join({ Row{residual_1575}, capsuleContacts_1379_73(ctx, Row{p_1571, a_1580, b_1581, ctx.get(cap_1579, Value{2.0}), a_1580, b_1581, ctx.get(cap_1579, Value{3.0})}, sqrt_22, max_23, min_24) }) })[0];
                    }
                }
            }
        }
    }
    if ((ctx.get(p_1571, Value{"dynamic"})).truth()) {
        return call(ctx, { max_23->value, join({ Row{residual_1575}, call(ctx, { projectDynamic_1545->value, Row{p_1571, over_1573, sweep_1574} }) }) });
    }
    return Row{residual_1575};
}

// IAS reference, line 2359
Row reframe_2359_102(Context& ctx, const Row& args) {
    Value out_1583 = args[0];
    Value pose_1584 = args[1];
    Value src_1585 = args[2];
    Value dst_1586 = args[3];
    Value q_1587 = args[4];
    const auto _values1 = rotate_544_28(ctx, Row{q_1587, Value{((ctx.get(pose_1584, Value{1.0})).number() - (ctx.get(src_1585, Value{1.0})).number())}, Value{((ctx.get(pose_1584, Value{2.0})).number() - (ctx.get(src_1585, Value{2.0})).number())}, Value{((ctx.get(pose_1584, Value{3.0})).number() - (ctx.get(src_1585, Value{3.0})).number())}});
    Value x_1588 = _values1[0];
    Value y_1589 = _values1[1];
    Value z_1590 = _values1[2];
    {
        const Value _table2 = out_1583;
        const Value _key3 = Value{1.0};
        const Value _table4 = out_1583;
        const Value _key5 = Value{2.0};
        const Value _table6 = out_1583;
        const Value _key7 = Value{3.0};
        const auto _values8 = Row{Value{((ctx.get(dst_1586, Value{1.0})).number() + (x_1588).number())}, Value{((ctx.get(dst_1586, Value{2.0})).number() + (y_1589).number())}, Value{((ctx.get(dst_1586, Value{3.0})).number() + (z_1590).number())}};
        ctx.set(_table6, _key7, _values8[2]);
        ctx.set(_table4, _key5, _values8[1]);
        ctx.set(_table2, _key3, _values8[0]);
    }
    multiply_568_32(ctx, Row{out_1583, ctx.get(q_1587, Value{4.0}), ctx.get(q_1587, Value{5.0}), ctx.get(q_1587, Value{6.0}), ctx.get(q_1587, Value{7.0}), pose_1584});
    return Row{out_1583};
}

// IAS reference, line 2365
Row frameDelta_2365_103(Context& ctx, const Row& args) {
    Value q_1592 = args[0];
    Value src_1593 = args[1];
    Value dst_1594 = args[2];
    const auto _values1 = Row{ctx.get(dst_1594, Value{4.0}), ctx.get(dst_1594, Value{5.0}), ctx.get(dst_1594, Value{6.0}), ctx.get(dst_1594, Value{7.0})};
    Value i_1595 = _values1[0];
    Value j_1596 = _values1[1];
    Value k_1597 = _values1[2];
    Value w_1598 = _values1[3];
    const auto _values2 = Row{Value{(-(ctx.get(src_1593, Value{4.0})).number())}, Value{(-(ctx.get(src_1593, Value{5.0})).number())}, Value{(-(ctx.get(src_1593, Value{6.0})).number())}, ctx.get(src_1593, Value{7.0})};
    Value a_1599 = _values2[0];
    Value b_1600 = _values2[1];
    Value c_1601 = _values2[2];
    Value d_1602 = _values2[3];
    {
        const Value _table3 = q_1592;
        const Value _key4 = Value{4.0};
        const Value _table5 = q_1592;
        const Value _key6 = Value{5.0};
        const Value _table7 = q_1592;
        const Value _key8 = Value{6.0};
        const Value _table9 = q_1592;
        const Value _key10 = Value{7.0};
        const auto _values11 = Row{Value{(((((w_1598).number() * (a_1599).number()) + ((i_1595).number() * (d_1602).number())) + ((j_1596).number() * (c_1601).number())) - ((k_1597).number() * (b_1600).number()))}, Value{(((((w_1598).number() * (b_1600).number()) - ((i_1595).number() * (c_1601).number())) + ((j_1596).number() * (d_1602).number())) + ((k_1597).number() * (a_1599).number()))}, Value{(((((w_1598).number() * (c_1601).number()) + ((i_1595).number() * (b_1600).number())) - ((j_1596).number() * (a_1599).number())) + ((k_1597).number() * (d_1602).number()))}, Value{(((((w_1598).number() * (d_1602).number()) - ((i_1595).number() * (a_1599).number())) - ((j_1596).number() * (b_1600).number())) - ((k_1597).number() * (c_1601).number()))}};
        ctx.set(_table9, _key10, _values11[3]);
        ctx.set(_table7, _key8, _values11[2]);
        ctx.set(_table5, _key6, _values11[1]);
        ctx.set(_table3, _key4, _values11[0]);
    }
    return Row{q_1592};
}

// IAS reference, line 2371
Row attachedPose_2371_104(Context& ctx, const Row& args) {
    Value out_1603 = args[0];
    Value pose_1604 = args[1];
    Value src_1605 = args[2];
    Value dst_1606 = args[3];
    Value q_1607 = args[4];
    return reframe_2359_102(ctx, join({ Row{out_1603, pose_1604, src_1605, dst_1606}, frameDelta_2365_103(ctx, Row{q_1607, src_1605, dst_1606}) }));
}

// IAS reference, line 2374
Row branchPose_2374_105(Context& ctx, const Row& args) {
    Value ch_1609 = args[0];
    Value states_1610 = args[1];
    Value poses_1611 = args[2];
    Value over_1612 = args[3];
    if (!((ctx.get(ch_1609, Value{"attach"})).truth())) {
        return Row{poses_1611};
    }
    const auto _values1 = Row{ctx.get(poses_1611, ctx.get(ch_1609, Value{"attach"})), ctx.get(over_1612, ctx.get(ch_1609, Value{"attach"}))};
    Value src_1613 = _values1[0];
    Value dst_1614 = _values1[1];
    Value q_1615 = frameDelta_2365_103(ctx, Row{ctx.get(states_1610, Value{"delta"}), src_1613, dst_1614})[0];
    Value branch_1616 = ctx.get(states_1610, Value{"branch"});
    {
        const Value _table3 = ctx.get(ch_1609, Value{"j"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __1617 = Value{_index4};
            Value j_1618 = _entry2;
            Value id_1619 = ctx.get(ctx.get(j_1618, Value{1.0}), Value{1.0});
            put(ctx, { branch_1616, id_1619, reframe_2359_102(ctx, Row{([&] { const Value _operand5 = ctx.get(branch_1616, id_1619); return !_operand5.truth() ? ctx.table() : _operand5; }()), ctx.get(poses_1611, id_1619), src_1613, dst_1614, q_1615})[0] });
        }
    }
    return Row{branch_1616};
}

// IAS reference, line 2385
Row coneDirection_2385_106(Context& ctx, const Row& args, Cell* sqrt_22) {
    Value dx_1621 = args[0];
    Value dy_1622 = args[1];
    Value dz_1623 = args[2];
    Value a_1624 = args[3];
    Value b_1625 = args[4];
    Value c_1626 = args[5];
    Value dot_1627 = args[6];
    Value j_1628 = args[7];
    const auto _values1 = Row{ctx.get(j_1628, Value{4.0}), ctx.get(j_1628, Value{5.0})};
    Value cosine_1629 = _values1[0];
    Value sine_1630 = _values1[1];
    if (((cosine_1629 == Value{1.0}) && (sine_1630 == Value{0.0}))) {
        return Row{dx_1621, dy_1622, dz_1623};
    }
    if ((dot_1627 < Value{(-1.0)})) {
        dot_1627 = Value{(-1.0)};
    }
    else if ((Value{1.0} < dot_1627)) {
        dot_1627 = Value{1.0};
    }
    const auto _values2 = Row{Value{((a_1624).number() - ((dx_1621).number() * (dot_1627).number()))}, Value{((b_1625).number() - ((dy_1622).number() * (dot_1627).number()))}, Value{((c_1626).number() - ((dz_1623).number() * (dot_1627).number()))}};
    Value x_1631 = _values2[0];
    Value y_1632 = _values2[1];
    Value z_1633 = _values2[2];
    Value n_1634 = Value{((((x_1631).number() * (x_1631).number()) + ((y_1632).number() * (y_1632).number())) + ((z_1633).number() * (z_1633).number()))};
    if ((n_1634 < Value{1e-14})) {
        return Row{dx_1621, dy_1622, dz_1623};
    }
    Value inv_1635 = Value{(1.0 / std::sqrt((n_1634).number()))};
    return Row{Value{(((dx_1621).number() * (cosine_1629).number()) + (((x_1631).number() * (inv_1635).number()) * (sine_1630).number()))}, Value{(((dy_1622).number() * (cosine_1629).number()) + (((y_1632).number() * (inv_1635).number()) * (sine_1630).number()))}, Value{(((dz_1623).number() * (cosine_1629).number()) + (((z_1633).number() * (inv_1635).number()) * (sine_1630).number()))}};
}

// IAS reference, line 2399
Row groupsFor_2399_107(Context& ctx, const Row& args, Cell* masks_1636) {
    Value ch_1638 = args[0];
    if ((ctx.get(masks_1636->value, ch_1638)).truth()) {
        return Row{ctx.get(masks_1636->value, ch_1638)};
    }
    const auto _values1 = Row{ctx.table(), ctx.table(), ctx.table()};
    Value groups_1639 = _values1[0];
    Value byCollider_1640 = _values1[1];
    Value previous_1641 = _values1[2];
    const auto _values2 = Row{([&] { const Value _operand3 = ctx.get(ch_1638, Value{"segment_start"}); return !_operand3.truth() ? Value{1.0} : _operand3; }()), ([&] { const Value _operand4 = ctx.get(ch_1638, Value{"segment_count"}); return !_operand4.truth() ? Value{0.0} : _operand4; }())};
    Value start_1642 = _values2[0];
    Value count_1643 = _values2[1];
    {
        double _index5 = 2.0;
        const double _limit6 = static_cast<double>(ctx.length(ctx.get(ch_1638, Value{"j"})));
        for (; _index5 <= _limit6; ++_index5) {
            Value n_1644 = Value{_index5};
            Value current_1645 = ctx.table();
            Value segment_1646 = ([&] { const Value _operand8 = Value{(start_1642 <= Value{((n_1644).number() - 1.0)})}; return _operand8.truth() ? Value{(Value{((n_1644).number() - 1.0)} < Value{((start_1642).number() + (count_1643).number())})} : _operand8; }());
            {
                const Value _table10 = ctx.get(ctx.get(ctx.get(ch_1638, Value{"j"}), n_1644), Value{7.0});
                for (int _index11 = 1;; ++_index11) {
                    const Value _entry9 = ctx.get(_table10, Value{_index11});
                    if (_entry9.isNil()) break;
                    Value __1647 = Value{_index11};
                    Value idx_1648 = _entry9;
                    Value group_1649 = ctx.get(byCollider_1640, idx_1648);
                    if (!((group_1649).truth())) {
                        group_1649 = ([&] { auto _table12 = ctx.table(); put(ctx, { _table12, Value{"collider"}, idx_1648 }); return _table12; }());
                        put(ctx, { byCollider_1640, idx_1648, group_1649 });
                        put(ctx, { groups_1639, Value{(static_cast<double>(ctx.length(groups_1639)) + 1.0)}, group_1649 });
                    }
                    put(ctx, { group_1649, Value{(static_cast<double>(ctx.length(group_1649)) + 1.0)}, ([&] { const Value _operand13 = ([&] { const Value _operand14 = ([&] { const Value _operand15 = segment_1646; return _operand15.truth() ? ([&] { const Value _operand16 = ctx.get(previous_1641, idx_1648); return !_operand16.truth() ? Value{(n_1644 == Value{2.0})} : _operand16; }()) : _operand15; }()); return _operand14.truth() ? n_1644 : _operand14; }()); return !_operand13.truth() ? Value{(-(n_1644).number())} : _operand13; }()) });
                    put(ctx, { current_1645, idx_1648, Value{true} });
                }
            }
            previous_1641 = current_1645;
        }
    }
    put(ctx, { masks_1636->value, ch_1638, groups_1639 });
    return Row{groups_1639};
}

// IAS reference, line 2422
Row new_2422_108(Context& ctx, const Row& args, Cell* tailSetup_1650, Cell* masks_1636, Cell* max_23) {
    Value definitions_1651 = args[0];
    Value display_1652 = args[1];
    Value clockGuard_1653 = args[2];
    Value garment_1654 = args[3];
    Value obj_1655 = ([&] { auto _table1 = ctx.table(); put(ctx, { _table1, Value{"profiles"}, ctx.table() }); put(ctx, { _table1, Value{"overrides"}, ctx.table() }); put(ctx, { _table1, Value{"collisionNodes"}, ctx.table() }); put(ctx, { _table1, Value{"garment"}, garment_1654 }); return _table1; }());
    {
        const Value _table3 = definitions_1651;
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __1656 = Value{_index4};
            Value def_1657 = _entry2;
            Value p_1658 = ([&] { auto _table5 = ctx.table(); put(ctx, { _table5, Value{"def"}, def_1657 }); put(ctx, { _table5, Value{"display"}, display_1652 }); put(ctx, { _table5, Value{"clockGuard"}, clockGuard_1653 }); put(ctx, { _table5, Value{"cols"}, ctx.table() }); put(ctx, { _table5, Value{"oldCols"}, ctx.table() }); put(ctx, { _table5, Value{"colliders"}, ctx.table() }); put(ctx, { _table5, Value{"chains"}, ctx.table() }); put(ctx, { _table5, Value{"fat"}, ctx.table() }); put(ctx, { _table5, Value{"generation"}, Value{0.0} }); return _table5; }());
            put(ctx, { ctx.get(obj_1655, Value{"profiles"}), Value{(static_cast<double>(ctx.length(ctx.get(obj_1655, Value{"profiles"}))) + 1.0)}, p_1658 });
            put(ctx, { p_1658, Value{"coupled"}, ([&] { const Value _operand6 = ctx.get(def_1657, Value{"links"}); return !_operand6.truth() ? ctx.get(def_1657, Value{"dynamic"}) : _operand6; }()) });
            if ((ctx.get(p_1658, Value{"coupled"})).truth()) {
                put(ctx, { p_1658, Value{"nodes"}, ctx.table() });
            }
            const auto _values7 = Row{ctx.table(), ctx.table()};
            Value attachments_1659 = _values7[0];
            Value sharedRoots_1660 = _values7[1];
            {
                const Value _table9 = ctx.get(def_1657, Value{"chains"});
                for (int _index10 = 1;; ++_index10) {
                    const Value _entry8 = ctx.get(_table9, Value{_index10});
                    if (_entry8.isNil()) break;
                    Value __1661 = Value{_index10};
                    Value ch_1662 = _entry8;
                    if ((ctx.get(ch_1662, Value{"attach"})).truth()) {
                        put(ctx, { attachments_1659, ctx.get(ch_1662, Value{"attach"}), Value{true} });
                    }
                    if (!((ctx.get(ch_1662, Value{"root_swing"})).truth())) {
                        put(ctx, { sharedRoots_1660, ctx.get(ctx.get(ctx.get(ctx.get(ch_1662, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0}), Value{true} });
                    }
                }
            }
            put(ctx, { p_1658, Value{"order"}, ctx.get(def_1657, Value{"chains"}) });
            put(ctx, { p_1658, Value{"garmentOrder"}, ([&] { const Value _operand11 = garment_1654; return _operand11.truth() ? ctx.get(def_1657, Value{"poseChainOrder"}) : _operand11; }()) });
            {
                const Value _table13 = ctx.get(p_1658, Value{"order"});
                for (int _index14 = 1;; ++_index14) {
                    const Value _entry12 = ctx.get(_table13, Value{_index14});
                    if (_entry12.isNil()) break;
                    Value i_1663 = Value{_index14};
                    Value ch_1664 = _entry12;
                    Value groups_1665 = groupsFor_2399_107(ctx, Row{ch_1664}, masks_1636)[0];
                    {
                        const Value _table16 = groups_1665;
                        for (int _index17 = 1;; ++_index17) {
                            const Value _entry15 = ctx.get(_table16, Value{_index17});
                            if (_entry15.isNil()) break;
                            Value __1666 = Value{_index17};
                            Value group_1667 = _entry15;
                            Value idx_1668 = ctx.get(group_1667, Value{"collider"});
                            if (!((ctx.get(ctx.get(p_1658, Value{"cols"}), idx_1668)).truth())) {
                                put(ctx, { ctx.get(p_1658, Value{"colliders"}), Value{(static_cast<double>(ctx.length(ctx.get(p_1658, Value{"colliders"}))) + 1.0)}, idx_1668 });
                                {
                                    const Value _table18 = ctx.get(p_1658, Value{"cols"});
                                    const Value _key19 = idx_1668;
                                    const Value _table20 = ctx.get(p_1658, Value{"oldCols"});
                                    const Value _key21 = idx_1668;
                                    const Value _table22 = ctx.get(p_1658, Value{"fat"});
                                    const Value _key23 = idx_1668;
                                    const auto _values24 = Row{ctx.table(), ctx.table(), ctx.table()};
                                    ctx.set(_table22, _key23, _values24[2]);
                                    ctx.set(_table20, _key21, _values24[1]);
                                    ctx.set(_table18, _key19, _values24[0]);
                                }
                            }
                        }
                    }
                    Value states_1669 = ([&] { auto _table25 = ctx.table(); put(ctx, { _table25, Value{"groups"}, groups_1665 }); put(ctx, { _table25, Value{"active"}, ctx.table() }); put(ctx, { _table25, Value{"hits"}, ctx.table() }); put(ctx, { _table25, Value{"tick"}, Value{0.0} }); put(ctx, { _table25, Value{"dynamicFollow"}, ctx.get(ch_1664, Value{"dynamic_follow"}) }); return _table25; }());
                    put(ctx, { ctx.get(p_1658, Value{"chains"}), i_1663, states_1669 });
                    if ((garment_1654).truth()) {
                        put(ctx, { states_1669, Value{"garmentFrames"}, ctx.table() });
                    }
                    put(ctx, { states_1669, Value{"contact"}, ([&] { const Value _operand26 = ([&] { const Value _operand27 = Value{(Value{0.0} < Value{static_cast<double>(ctx.length(groups_1665))})}; return !_operand27.truth() ? Value{(ctx.get(p_1658, Value{"coupled"}) != Value{})} : _operand27; }()); return !_operand26.truth() ? Value{(ctx.get(states_1669, Value{"garmentFrames"}) != Value{})} : _operand26; }()) });
                    put(ctx, { states_1669, Value{"fullPose"}, ([&] { const Value _operand28 = Value{(ctx.get(p_1658, Value{"coupled"}) != Value{})}; return !_operand28.truth() ? Value{(ctx.get(states_1669, Value{"garmentFrames"}) != Value{})} : _operand28; }()) });
                    put(ctx, { states_1669, Value{"anchorOutput"}, ([&] { const Value _operand29 = ctx.get(states_1669, Value{"fullPose"}); return !_operand29.truth() ? Value{(Value{1.0} < Value{static_cast<double>(ctx.length(definitions_1651))})} : _operand29; }()) });
                    if ((ctx.get(ch_1664, Value{"attach"})).truth()) {
                        {
                            const Value _table30 = states_1669;
                            const Value _key31 = Value{"branch"};
                            const Value _table32 = states_1669;
                            const Value _key33 = Value{"delta"};
                            const Value _table34 = states_1669;
                            const Value _key35 = Value{"attachSample"};
                            const auto _values36 = Row{ctx.table(), ctx.table(), ctx.table()};
                            ctx.set(_table34, _key35, _values36[2]);
                            ctx.set(_table32, _key33, _values36[1]);
                            ctx.set(_table30, _key31, _values36[0]);
                        }
                    }
                    {
                        const Value _table38 = ctx.get(ch_1664, Value{"j"});
                        for (int _index39 = 1;; ++_index39) {
                            const Value _entry37 = ctx.get(_table38, Value{_index39});
                            if (_entry37.isNil()) break;
                            Value n_1670 = Value{_index39};
                            Value j_1671 = _entry37;
                            put(ctx, { states_1669, n_1670, ([&] { auto _table40 = ctx.table(); put(ctx, { _table40, Value{"node"}, ctx.get(ctx.get(j_1671, Value{1.0}), Value{1.0}) }); put(ctx, { _table40, Value{"before"}, ctx.table() }); put(ctx, { _table40, Value{"r"}, ctx.get(j_1671, Value{6.0}) }); put(ctx, { _table40, Value{"revision"}, Value{0.0} }); return _table40; }()) });
                            if (((Value{1.0} < n_1670) || (ctx.get(ch_1664, Value{"root_swing"})).truth())) {
                                Value id_1672 = ctx.get(ctx.get(j_1671, Value{1.0}), Value{1.0});
                                if ((ctx.get(p_1658, Value{"nodes"})).truth()) {
                                    put(ctx, { ctx.get(states_1669, n_1670), Value{"pinned"}, Value{(n_1670 == Value{1.0})} });
                                    put(ctx, { ctx.get(p_1658, Value{"nodes"}), id_1672, ([&] { auto _table41 = ctx.table(); put(ctx, { _table41, Value{"state"}, ctx.get(states_1669, n_1670) }); put(ctx, { _table41, Value{"radius"}, ctx.get(j_1671, Value{6.0}) }); return _table41; }()) });
                                }
                                if ((ctx.get(attachments_1659, id_1672)).truth()) {
                                    put(ctx, { states_1669, Value{"fullPose"}, Value{true} });
                                }
                                if (((ctx.get(attachments_1659, id_1672)).truth() || (ctx.get(sharedRoots_1660, id_1672)).truth())) {
                                    put(ctx, { states_1669, Value{"anchorOutput"}, Value{true} });
                                }
                                if (!((display_1652).truth())) {
                                    put(ctx, { ctx.get(obj_1655, Value{"overrides"}), id_1672, ctx.table() });
                                }
                                else if ((ctx.get(states_1669, Value{"contact"})).truth()) {
                                    put(ctx, { ctx.get(obj_1655, Value{"collisionNodes"}), id_1672, Value{true} });
                                }
                            }
                        }
                    }
                    {
                        const Value _table43 = groups_1665;
                        for (int _index44 = 1;; ++_index44) {
                            const Value _entry42 = ctx.get(_table43, Value{_index44});
                            if (_entry42.isNil()) break;
                            Value __1673 = Value{_index44};
                            Value group_1674 = _entry42;
                            {
                                const Value _table46 = group_1674;
                                for (int _index47 = 1;; ++_index47) {
                                    const Value _entry45 = ctx.get(_table46, Value{_index47});
                                    if (_entry45.isNil()) break;
                                    Value __1675 = Value{_index47};
                                    Value signed_1676 = _entry45;
                                    Value n_1677 = Value{std::abs((signed_1676).number())};
                                    Value k_1678 = ctx.get(states_1669, n_1677);
                                    if ((Value{0.0} < signed_1676)) {
                                        put(ctx, { k_1678, Value{"segmentBox"}, ([&] { const Value _operand48 = ctx.get(k_1678, Value{"segmentBox"}); return !_operand48.truth() ? ctx.table() : _operand48; }()) });
                                    }
                                    else {
                                        put(ctx, { k_1678, Value{"box"}, ([&] { const Value _operand49 = ctx.get(k_1678, Value{"box"}); return !_operand49.truth() ? ctx.table() : _operand49; }()) });
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if ((ctx.get(p_1658, Value{"coupled"})).truth()) {
                put(ctx, { p_1658, Value{"authoredChains"}, ctx.get(p_1658, Value{"chains"}) });
                if ((ctx.get(def_1657, Value{"dynamic"})).truth()) {
                    bindDynamic_1404_74(ctx, Row{p_1658}, max_23);
                    if ((((display_1652).truth() && (ctx.get(def_1657, Value{"tailRecovery"})).truth()) && !((ctx.get(def_1657, Value{"links"})).truth()))) {
                        put(ctx, { p_1658, Value{"tails"}, call(ctx, { tailSetup_1650->value, Row{p_1658, ctx.get(def_1657, Value{"tailRecovery"})} })[0] });
                    }
                }
            }
            if (((ctx.get(p_1658, Value{"fastBody"})).truth() && !((garment_1654).truth()))) {
                Value owners_1679 = ctx.table();
                put(ctx, { p_1658, Value{"independentFrames"}, Value{true} });
                {
                    const Value _table51 = ctx.get(p_1658, Value{"order"});
                    for (int _index52 = 1;; ++_index52) {
                        const Value _entry50 = ctx.get(_table51, Value{_index52});
                        if (_entry50.isNil()) break;
                        Value __1680 = Value{_index52};
                        Value ch_1681 = _entry50;
                        if (!((ctx.get(ch_1681, Value{"root_swing"})).truth())) {
                            put(ctx, { p_1658, Value{"independentFrames"}, Value{false} });
                            break;
                        }
                        {
                            const Value _table54 = ctx.get(ch_1681, Value{"j"});
                            for (int _index55 = 1;; ++_index55) {
                                const Value _entry53 = ctx.get(_table54, Value{_index55});
                                if (_entry53.isNil()) break;
                                Value __1682 = Value{_index55};
                                Value joint_1683 = _entry53;
                                Value id_1684 = ctx.get(ctx.get(joint_1683, Value{1.0}), Value{1.0});
                                if ((ctx.get(owners_1679, id_1684)).truth()) {
                                    put(ctx, { p_1658, Value{"independentFrames"}, Value{false} });
                                    break;
                                }
                                put(ctx, { owners_1679, id_1684, Value{true} });
                            }
                        }
                        if (!((ctx.get(p_1658, Value{"independentFrames"})).truth())) {
                            break;
                        }
                    }
                }
            }
            {
                const Value _table57 = ctx.get(p_1658, Value{"chains"});
                for (int _index58 = 1;; ++_index58) {
                    const Value _entry56 = ctx.get(_table57, Value{_index58});
                    if (_entry56.isNil()) break;
                    Value index_1685 = Value{_index58};
                    Value states_1686 = _entry56;
                    put(ctx, { states_1686, Value{"keepFitHistory"}, Value{(Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(states_1686, Value{"groups"})))})} });
                    put(ctx, { states_1686, Value{"lengthProjection"}, Value{true} });
                    {
                        const Value _table60 = ctx.get(ctx.get(ctx.get(p_1658, Value{"order"}), index_1685), Value{"j"});
                        for (int _index61 = 1;; ++_index61) {
                            const Value _entry59 = ctx.get(_table60, Value{_index61});
                            if (_entry59.isNil()) break;
                            Value n_1687 = Value{_index61};
                            Value j_1688 = _entry59;
                            if (((Value{1.0} < n_1687) && ((Value{(-1.0)} < ctx.get(j_1688, Value{4.0})) || (ctx.get(j_1688, Value{11.0})).truth()))) {
                                put(ctx, { states_1686, Value{"lengthProjection"}, Value{false} });
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    if (((garment_1654).truth() && (ctx.get(garment_1654, Value{"targets"})).truth())) {
        put(ctx, { obj_1655, Value{"direct"}, ctx.table() });
        {
            const Value _table63 = ctx.get(ctx.get(ctx.get(obj_1655, Value{"profiles"}), Value{1.0}), Value{"chains"});
            for (int _index64 = 1;; ++_index64) {
                const Value _entry62 = ctx.get(_table63, Value{_index64});
                if (_entry62.isNil()) break;
                Value __1689 = Value{_index64};
                Value states_1690 = _entry62;
                {
                    double _index65 = 2.0;
                    const double _limit66 = static_cast<double>(ctx.length(states_1690));
                    for (; _index65 <= _limit66; ++_index65) {
                        Value i_1691 = Value{_index65};
                        put(ctx, { ctx.get(obj_1655, Value{"direct"}), ctx.get(ctx.get(states_1690, i_1691), Value{"node"}), ctx.get(states_1690, i_1691) });
                    }
                }
            }
        }
    }
    return Row{obj_1655};
}

// IAS reference, line 2520
Row reset_2520_109(Context& ctx, const Row& args) {
    Value obj_1692 = args[0];
    put(ctx, { obj_1692, Value{"ratio"}, Value{} });
    {
        const Value _table2 = ctx.get(obj_1692, Value{"profiles"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __1693 = Value{_index3};
            Value p_1694 = _entry1;
            put(ctx, { p_1694, Value{"previousPose"}, Value{} });
            put(ctx, { p_1694, Value{"swingBodies"}, Value{} });
            if ((ctx.get(p_1694, Value{"tails"})).truth()) {
                put(ctx, { ctx.get(p_1694, Value{"tails"}), Value{"applied"}, Value{} });
            }
            {
                const Value _table5 = ctx.get(p_1694, Value{"colliders"});
                for (int _index6 = 1;; ++_index6) {
                    const Value _entry4 = ctx.get(_table5, Value{_index6});
                    if (_entry4.isNil()) break;
                    Value __1695 = Value{_index6};
                    Value idx_1696 = _entry4;
                    put(ctx, { ctx.get(ctx.get(p_1694, Value{"fat"}), idx_1696), Value{1.0}, Value{} });
                }
            }
            {
                const Value _table8 = ctx.get(p_1694, Value{"chains"});
                for (int _index9 = 1;; ++_index9) {
                    const Value _entry7 = ctx.get(_table8, Value{_index9});
                    if (_entry7.isNil()) break;
                    Value __1697 = Value{_index9};
                    Value states_1698 = _entry7;
                    {
                        const Value _table10 = states_1698;
                        const Value _key11 = Value{"timeRatio"};
                        const Value _table12 = states_1698;
                        const Value _key13 = Value{"lastRatio"};
                        const auto _values14 = Row{Value{}, Value{}};
                        ctx.set(_table12, _key13, _values14[1]);
                        ctx.set(_table10, _key11, _values14[0]);
                    }
                    put(ctx, { states_1698, Value{"lastTailContact"}, Value{} });
                    {
                        const Value _table15 = states_1698;
                        const Value _key16 = Value{"bounds"};
                        const Value _table17 = states_1698;
                        const Value _key18 = Value{"unchecked"};
                        const auto _values19 = Row{Value{}, Value{}};
                        ctx.set(_table17, _key18, _values19[1]);
                        ctx.set(_table15, _key16, _values19[0]);
                    }
                    {
                        const Value _table21 = states_1698;
                        for (int _index22 = 1;; ++_index22) {
                            const Value _entry20 = ctx.get(_table21, Value{_index22});
                            if (_entry20.isNil()) break;
                            Value __1699 = Value{_index22};
                            Value k_1700 = _entry20;
                            {
                                const Value _table23 = k_1700;
                                const Value _key24 = Value{1.0};
                                const Value _table25 = k_1700;
                                const Value _key26 = Value{2.0};
                                const Value _table27 = k_1700;
                                const Value _key28 = Value{3.0};
                                const Value _table29 = k_1700;
                                const Value _key30 = Value{"animation"};
                                const auto _values31 = Row{Value{}, Value{}, Value{}, Value{}};
                                ctx.set(_table29, _key30, _values31[3]);
                                ctx.set(_table27, _key28, _values31[2]);
                                ctx.set(_table25, _key26, _values31[1]);
                                ctx.set(_table23, _key24, _values31[0]);
                            }
                        }
                    }
                    if ((ctx.get(states_1698, Value{"contactGroups"})).truth()) {
                        for (const auto& _entry32 : ctx.pairs(ctx.get(states_1698, Value{"contactGroups"}))) {
                            Value __1701 = _entry32.first;
                            Value layout_1702 = _entry32.second;
                            {
                                const Value _table34 = layout_1702;
                                for (int _index35 = 1;; ++_index35) {
                                    const Value _entry33 = ctx.get(_table34, Value{_index35});
                                    if (_entry33.isNil()) break;
                                    Value __1703 = Value{_index35};
                                    Value pair_1704 = _entry33;
                                    put(ctx, { pair_1704, Value{"embedded"}, Value{} });
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return {};
}

// IAS reference, line 2546
Row prepareSnapshots_2546_110(Context& ctx, const Row& args) {
    Value obj_1705 = args[0];
    Value p_1706 = ctx.get(ctx.get(obj_1705, Value{"profiles"}), Value{1.0});
    if (((Value{static_cast<double>(ctx.length(ctx.get(obj_1705, Value{"profiles"})))} != Value{1.0}) || (ctx.get(p_1706, Value{"coupled"})).truth())) {
        return Row{};
    }
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value seen_1707 = _values1[0];
    Value view_1708 = _values1[1];
    {
        const Value _table3 = ctx.get(p_1706, Value{"order"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __1709 = Value{_index4};
            Value ch_1710 = _entry2;
            {
                double _index5 = (([&] { const Value _operand8 = ([&] { const Value _operand9 = ctx.get(ch_1710, Value{"root_swing"}); return _operand9.truth() ? Value{1.0} : _operand9; }()); return !_operand8.truth() ? Value{2.0} : _operand8; }())).number();
                const double _limit6 = static_cast<double>(ctx.length(ctx.get(ch_1710, Value{"j"})));
                for (; _index5 <= _limit6; ++_index5) {
                    Value n_1711 = Value{_index5};
                    Value id_1712 = ctx.get(ctx.get(ctx.get(ctx.get(ch_1710, Value{"j"}), n_1711), Value{1.0}), Value{1.0});
                    if ((ctx.get(seen_1707, id_1712)).truth()) {
                        return Row{};
                    }
                    put(ctx, { seen_1707, id_1712, Value{true} });
                }
            }
        }
    }
    {
        const Value _table11 = ctx.get(p_1706, Value{"order"});
        for (int _index12 = 1;; ++_index12) {
            const Value _entry10 = ctx.get(_table11, Value{_index12});
            if (_entry10.isNil()) break;
            Value i_1713 = Value{_index12};
            Value ch_1714 = _entry10;
            Value states_1715 = ctx.get(ctx.get(p_1706, Value{"chains"}), i_1713);
            put(ctx, { states_1715, Value{"directSnapshot"}, ([&] { const Value _operand13 = ([&] { const Value _operand14 = ctx.get(states_1715, Value{"contact"}); return _operand14.truth() ? Value{!((ctx.get(states_1715, Value{"fullPose"})).truth())} : _operand14; }()); return _operand13.truth() ? Value{!((ctx.get(states_1715, Value{"anchorOutput"})).truth())} : _operand13; }()) });
            {
                double _index15 = (([&] { const Value _operand18 = ([&] { const Value _operand19 = ctx.get(ch_1714, Value{"root_swing"}); return _operand19.truth() ? Value{1.0} : _operand19; }()); return !_operand18.truth() ? Value{2.0} : _operand18; }())).number();
                const double _limit16 = static_cast<double>(ctx.length(ctx.get(ch_1714, Value{"j"})));
                for (; _index15 <= _limit16; ++_index15) {
                    Value n_1716 = Value{_index15};
                    Value id_1717 = ctx.get(ctx.get(ctx.get(ctx.get(ch_1714, Value{"j"}), n_1716), Value{1.0}), Value{1.0});
                    put(ctx, { view_1708, id_1717, ([&] { const Value _operand20 = ([&] { const Value _operand21 = ctx.get(states_1715, Value{"directSnapshot"}); return _operand21.truth() ? ctx.get(states_1715, n_1716) : _operand21; }()); return !_operand20.truth() ? ctx.get(ctx.get(obj_1705, Value{"overrides"}), id_1717) : _operand20; }()) });
                }
            }
        }
    }
    put(ctx, { obj_1705, Value{"snapshots"}, view_1708 });
    return {};
}

// IAS reference, line 2567
Row remember_2567_111(Context& ctx, const Row& args) {
    Value state_1719 = args[0];
    Value old_1720 = ctx.get(state_1719, Value{"before"});
    {
        const Value _table1 = old_1720;
        const Value _key2 = Value{1.0};
        const Value _table3 = old_1720;
        const Value _key4 = Value{2.0};
        const Value _table5 = old_1720;
        const Value _key6 = Value{3.0};
        const auto _values7 = Row{ctx.get(state_1719, Value{1.0}), ctx.get(state_1719, Value{2.0}), ctx.get(state_1719, Value{3.0})};
        ctx.set(_table5, _key6, _values7[2]);
        ctx.set(_table3, _key4, _values7[1]);
        ctx.set(_table1, _key2, _values7[0]);
    }
    return {};
}

// IAS reference, line 2573
Row edgeFrame_2573_112(Context& ctx, const Row& args, Cell* sqrt_22, Cell* abs_25) {
    Value state_1722 = args[0];
    Value j_1723 = args[1];
    Value parent_1724 = args[2];
    Value target_1725 = args[3];
    const auto _values1 = Row{ctx.get(parent_1724, Value{"version"}), ctx.get(target_1725, Value{"version"})};
    Value pv_1726 = _values1[0];
    Value tv_1727 = _values1[1];
    if (((((pv_1726).truth() && (tv_1727).truth()) && (ctx.get(state_1722, Value{"parentVersion"}) == pv_1726)) && (ctx.get(state_1722, Value{"targetVersion"}) == tv_1727))) {
        return Row{};
    }
    {
        const Value _table2 = state_1722;
        const Value _key3 = Value{"parentVersion"};
        const Value _table4 = state_1722;
        const Value _key5 = Value{"targetVersion"};
        const auto _values6 = Row{pv_1726, tv_1727};
        ctx.set(_table4, _key5, _values6[1]);
        ctx.set(_table2, _key3, _values6[0]);
    }
    const auto _values7 = Row{Value{((ctx.get(target_1725, Value{1.0})).number() - (ctx.get(parent_1724, Value{1.0})).number())}, Value{((ctx.get(target_1725, Value{2.0})).number() - (ctx.get(parent_1724, Value{2.0})).number())}, Value{((ctx.get(target_1725, Value{3.0})).number() - (ctx.get(parent_1724, Value{3.0})).number())}};
    Value x_1728 = _values7[0];
    Value y_1729 = _values7[1];
    Value z_1730 = _values7[2];
    put(ctx, { state_1722, Value{"length"}, Value{std::sqrt(((((x_1728).number() * (x_1728).number()) + ((y_1729).number() * (y_1729).number())) + ((z_1730).number() * (z_1730).number())))} });
    if ((Value{1e-7} <= ctx.get(state_1722, Value{"length"}))) {
        {
            const Value _table8 = state_1722;
            const Value _key9 = Value{"ux"};
            const Value _table10 = state_1722;
            const Value _key11 = Value{"uy"};
            const Value _table12 = state_1722;
            const Value _key13 = Value{"uz"};
            const auto _values14 = Row{Value{((x_1728).number() / (ctx.get(state_1722, Value{"length"})).number())}, Value{((y_1729).number() / (ctx.get(state_1722, Value{"length"})).number())}, Value{((z_1730).number() / (ctx.get(state_1722, Value{"length"})).number())}};
            ctx.set(_table12, _key13, _values14[2]);
            ctx.set(_table10, _key11, _values14[1]);
            ctx.set(_table8, _key9, _values14[0]);
        }
    }
    else {
        {
            const Value _table15 = state_1722;
            const Value _key16 = Value{"ux"};
            const Value _table17 = state_1722;
            const Value _key18 = Value{"uy"};
            const Value _table19 = state_1722;
            const Value _key20 = Value{"uz"};
            const auto _values21 = Row{Value{0.0}, Value{0.0}, Value{1.0}};
            ctx.set(_table19, _key20, _values21[2]);
            ctx.set(_table17, _key18, _values21[1]);
            ctx.set(_table15, _key16, _values21[0]);
        }
    }
    if ((ctx.get(j_1723, Value{11.0})).truth()) {
        {
            const Value _table22 = state_1722;
            const Value _key23 = Value{"ax"};
            const Value _table24 = state_1722;
            const Value _key25 = Value{"ay"};
            const Value _table26 = state_1722;
            const Value _key27 = Value{"az"};
            const auto _values28 = rotate_544_28(ctx, Row{parent_1724, ctx.get(j_1723, Value{14.0}), ctx.get(j_1723, Value{15.0}), ctx.get(j_1723, Value{16.0})});
            ctx.set(_table26, _key27, _values28[2]);
            ctx.set(_table24, _key25, _values28[1]);
            ctx.set(_table22, _key23, _values28[0]);
        }
    }
    if ((ctx.get(j_1723, Value{8.0})).truth()) {
        const auto _values29 = rotate_544_28(ctx, Row{parent_1724, ctx.get(j_1723, Value{8.0}), ctx.get(j_1723, Value{9.0}), ctx.get(j_1723, Value{10.0})});
        Value rx_1731 = _values29[0];
        Value ry_1732 = _values29[1];
        Value rz_1733 = _values29[2];
        {
            const Value _table30 = state_1722;
            const Value _key31 = Value{"rx"};
            const Value _table32 = state_1722;
            const Value _key33 = Value{"ry"};
            const Value _table34 = state_1722;
            const Value _key35 = Value{"rz"};
            const auto _values36 = direction_551_30(ctx, Row{rx_1731, ry_1732, rz_1733, ctx.get(state_1722, Value{"ux"}), ctx.get(state_1722, Value{"uy"}), ctx.get(state_1722, Value{"uz"})}, sqrt_22);
            ctx.set(_table34, _key35, _values36[2]);
            ctx.set(_table32, _key33, _values36[1]);
            ctx.set(_table30, _key31, _values36[0]);
        }
        if (!((ctx.get(state_1722, Value{"ax"})).truth())) {
            Value delta_1734 = Value{((std::abs(((ctx.get(state_1722, Value{"rx"})).number() - (ctx.get(state_1722, Value{"ux"})).number())) + std::abs(((ctx.get(state_1722, Value{"ry"})).number() - (ctx.get(state_1722, Value{"uy"})).number()))) + std::abs(((ctx.get(state_1722, Value{"rz"})).number() - (ctx.get(state_1722, Value{"uz"})).number())))};
            put(ctx, { state_1722, Value{"freeDot"}, Value{(((ctx.get(j_1723, Value{4.0})).number() + (5.0 * (delta_1734).number())) + 1e-9)} });
        }
    }
    else {
        {
            const Value _table37 = state_1722;
            const Value _key38 = Value{"rx"};
            const Value _table39 = state_1722;
            const Value _key40 = Value{"ry"};
            const Value _table41 = state_1722;
            const Value _key42 = Value{"rz"};
            const auto _values43 = Row{ctx.get(state_1722, Value{"ux"}), ctx.get(state_1722, Value{"uy"}), ctx.get(state_1722, Value{"uz"})};
            ctx.set(_table41, _key42, _values43[2]);
            ctx.set(_table39, _key40, _values43[1]);
            ctx.set(_table37, _key38, _values43[0]);
        }
    }
    return {};
}

// IAS reference, line 2598
Row jointAxis_2598_113(Context& ctx, const Row& args) {
    Value state_1736 = args[0];
    Value frame_1737 = args[1];
    Value bent_1738 = args[2];
    Value qi_1739 = args[3];
    Value qj_1740 = args[4];
    Value qk_1741 = args[5];
    Value qw_1742 = args[6];
    const auto _values1 = Row{ctx.get(frame_1737, Value{"ax"}), ctx.get(frame_1737, Value{"ay"}), ctx.get(frame_1737, Value{"az"})};
    Value x_1743 = _values1[0];
    Value y_1744 = _values1[1];
    Value z_1745 = _values1[2];
    if ((bent_1738).truth()) {
        {
            const auto _values2 = rotateBy_540_27(ctx, Row{qi_1739, qj_1740, qk_1741, qw_1742, x_1743, y_1744, z_1745});
            z_1745 = _values2[2];
            y_1744 = _values2[1];
            x_1743 = _values2[0];
        }
    }
    Value axis_1746 = ([&] { const Value _operand3 = ctx.get(state_1736, Value{"axis"}); return !_operand3.truth() ? ctx.table() : _operand3; }());
    put(ctx, { state_1736, Value{"axis"}, axis_1746 });
    {
        const Value _table4 = axis_1746;
        const Value _key5 = Value{1.0};
        const Value _table6 = axis_1746;
        const Value _key7 = Value{2.0};
        const Value _table8 = axis_1746;
        const Value _key9 = Value{3.0};
        const auto _values10 = Row{x_1743, y_1744, z_1745};
        ctx.set(_table8, _key9, _values10[2]);
        ctx.set(_table6, _key7, _values10[1]);
        ctx.set(_table4, _key5, _values10[0]);
    }
    return Row{axis_1746};
}

// IAS reference, line 2609
Row bentReference_2609_114(Context& ctx, const Row& args, Cell* sqrt_22) {
    Value parent_1748 = args[0];
    Value x_1749 = args[1];
    Value y_1750 = args[2];
    Value z_1751 = args[3];
    Value dx_1752 = args[4];
    Value dy_1753 = args[5];
    Value dz_1754 = args[6];
    const auto _values1 = Row{ctx.get(parent_1748, Value{"ux"}), ctx.get(parent_1748, Value{"uy"}), ctx.get(parent_1748, Value{"uz"})};
    Value ax_1755 = _values1[0];
    Value ay_1756 = _values1[1];
    Value az_1757 = _values1[2];
    Value w_1758 = Value{(((1.0 + ((ax_1755).number() * (x_1749).number())) + ((ay_1756).number() * (y_1750).number())) + ((az_1757).number() * (z_1751).number()))};
    if ((w_1758 < Value{1e-7})) {
        const auto _values2 = swing_557_31(ctx, Row{ax_1755, ay_1756, az_1757, x_1749, y_1750, z_1751}, sqrt_22);
        Value i_1759 = _values2[0];
        Value j_1760 = _values2[1];
        Value k_1761 = _values2[2];
        Value q_1762 = _values2[3];
        return rotateBy_540_27(ctx, Row{i_1759, j_1760, k_1761, q_1762, dx_1752, dy_1753, dz_1754});
    }
    const auto _values3 = Row{Value{(((ay_1756).number() * (z_1751).number()) - ((az_1757).number() * (y_1750).number()))}, Value{(((az_1757).number() * (x_1749).number()) - ((ax_1755).number() * (z_1751).number()))}, Value{(((ax_1755).number() * (y_1750).number()) - ((ay_1756).number() * (x_1749).number()))}};
    Value i_1763 = _values3[0];
    Value j_1764 = _values3[1];
    Value k_1765 = _values3[2];
    const auto _values4 = Row{Value{(((j_1764).number() * (dz_1754).number()) - ((k_1765).number() * (dy_1753).number()))}, Value{(((k_1765).number() * (dx_1752).number()) - ((i_1763).number() * (dz_1754).number()))}, Value{(((i_1763).number() * (dy_1753).number()) - ((j_1764).number() * (dx_1752).number()))}};
    Value a_1766 = _values4[0];
    Value b_1767 = _values4[1];
    Value c_1768 = _values4[2];
    Value scale_1769 = Value{(2.0 / (((((i_1763).number() * (i_1763).number()) + ((j_1764).number() * (j_1764).number())) + ((k_1765).number() * (k_1765).number())) + ((w_1758).number() * (w_1758).number())))};
    return Row{Value{((dx_1752).number() + ((scale_1769).number() * ((((w_1758).number() * (a_1766).number()) + ((j_1764).number() * (c_1768).number())) - ((k_1765).number() * (b_1767).number()))))}, Value{((dy_1753).number() + ((scale_1769).number() * ((((w_1758).number() * (b_1767).number()) + ((k_1765).number() * (a_1766).number())) - ((i_1763).number() * (c_1768).number()))))}, Value{((dz_1754).number() + ((scale_1769).number() * ((((w_1758).number() * (c_1768).number()) + ((i_1763).number() * (b_1767).number())) - ((j_1764).number() * (a_1766).number()))))}};
}

// IAS reference, line 2623
Row fitChain_2623_115(Context& ctx, const Row& args, Cell* sqrt_22, Cell* abs_25, Cell* coneDirection_1620, Cell* atan2_2, Cell* min_24, Cell* max_23) {
    Value ch_1771 = args[0];
    Value states_1772 = args[1];
    Value first_1773 = args[2];
    Value checkProgress_1774 = args[3];
    Value joints_1775 = ctx.get(ch_1771, Value{"j"});
    Value prev_1776 = ctx.get(states_1772, Value{((first_1773).number() - 1.0)});
    const auto _values1 = Row{ctx.get(prev_1776, Value{1.0}), ctx.get(prev_1776, Value{2.0}), ctx.get(prev_1776, Value{3.0})};
    Value px_1777 = _values1[0];
    Value py_1778 = _values1[1];
    Value pz_1779 = _values1[2];
    Value bent_1780 = ctx.get(ch_1771, Value{"bend"});
    Value previousFrame_1781 = Value{};
    Value previousX_1782 = Value{};
    Value previousY_1783 = Value{};
    Value previousZ_1784 = Value{};
    Value unchanged_1785 = checkProgress_1774;
    Value keepHistory_1786 = ctx.get(states_1772, Value{"keepFitHistory"});
    if ((ctx.get(states_1772, Value{"lengthProjection"})).truth()) {
        Value n_1787 = first_1773;
        while ((n_1787 <= Value{static_cast<double>(ctx.length(states_1772))})) {
            Value b_1788 = ctx.get(states_1772, n_1787);
            const auto _values2 = Row{ctx.get(b_1788, Value{1.0}), ctx.get(b_1788, Value{2.0}), ctx.get(b_1788, Value{3.0})};
            Value x_1789 = _values2[0];
            Value y_1790 = _values2[1];
            Value z_1791 = _values2[2];
            const auto _values3 = Row{Value{((x_1789).number() - (px_1777).number())}, Value{((y_1790).number() - (py_1778).number())}, Value{((z_1791).number() - (pz_1779).number())}};
            Value sx_1792 = _values3[0];
            Value sy_1793 = _values3[1];
            Value sz_1794 = _values3[2];
            Value norm_1795 = Value{((((sx_1792).number() * (sx_1792).number()) + ((sy_1793).number() * (sy_1793).number())) + ((sz_1794).number() * (sz_1794).number()))};
            if ((norm_1795 < Value{1e-14})) {
                break;
            }
            Value inv_1796 = Value{(1.0 / std::sqrt((norm_1795).number()))};
            {
                const auto _values4 = Row{Value{((sx_1792).number() * (inv_1796).number())}, Value{((sy_1793).number() * (inv_1796).number())}, Value{((sz_1794).number() * (inv_1796).number())}};
                previousZ_1784 = _values4[2];
                previousY_1783 = _values4[1];
                previousX_1782 = _values4[0];
            }
            previousFrame_1781 = ([&] { const Value _operand5 = ctx.get(b_1788, Value{"animation"}); return !_operand5.truth() ? b_1788 : _operand5; }());
            Value length_1797 = ctx.get(previousFrame_1781, Value{"length"});
            {
                const auto _values6 = Row{Value{((px_1777).number() + ((previousX_1782).number() * (length_1797).number()))}, Value{((py_1778).number() + ((previousY_1783).number() * (length_1797).number()))}, Value{((pz_1779).number() + ((previousZ_1784).number() * (length_1797).number()))}};
                pz_1779 = _values6[2];
                py_1778 = _values6[1];
                px_1777 = _values6[0];
            }
            if ((((x_1789 != px_1777) || (y_1790 != py_1778)) || (z_1791 != pz_1779))) {
                put(ctx, { b_1788, Value{"revision"}, Value{((ctx.get(b_1788, Value{"revision"})).number() + 1.0)} });
            }
            if ((keepHistory_1786).truth()) {
                if (((unchanged_1785).truth() && (!((ctx.get(b_1788, Value{"fitX"})).truth()) || (Value{1e-7} < Value{((std::abs(((px_1777).number() - (ctx.get(b_1788, Value{"fitX"})).number())) + std::abs(((py_1778).number() - (ctx.get(b_1788, Value{"fitY"})).number()))) + std::abs(((pz_1779).number() - (ctx.get(b_1788, Value{"fitZ"})).number())))})))) {
                    unchanged_1785 = Value{false};
                }
                {
                    const Value _table7 = b_1788;
                    const Value _key8 = Value{"fitX"};
                    const Value _table9 = b_1788;
                    const Value _key10 = Value{"fitY"};
                    const Value _table11 = b_1788;
                    const Value _key12 = Value{"fitZ"};
                    const auto _values13 = Row{px_1777, py_1778, pz_1779};
                    ctx.set(_table11, _key12, _values13[2]);
                    ctx.set(_table9, _key10, _values13[1]);
                    ctx.set(_table7, _key8, _values13[0]);
                }
            }
            {
                const Value _table14 = b_1788;
                const Value _key15 = Value{1.0};
                const Value _table16 = b_1788;
                const Value _key17 = Value{2.0};
                const Value _table18 = b_1788;
                const Value _key19 = Value{3.0};
                const auto _values20 = Row{px_1777, py_1778, pz_1779};
                ctx.set(_table18, _key19, _values20[2]);
                ctx.set(_table16, _key17, _values20[1]);
                ctx.set(_table14, _key15, _values20[0]);
            }
            n_1787 = Value{((n_1787).number() + 1.0)};
        }
        if ((Value{static_cast<double>(ctx.length(states_1772))} < n_1787)) {
            return Row{([&] { const Value _operand21 = checkProgress_1774; return _operand21.truth() ? Value{!((unchanged_1785).truth())} : _operand21; }())};
        }
        if (((previousFrame_1781).truth() && (ctx.get(previousFrame_1781, Value{"length"}) < Value{1e-7}))) {
            {
                const auto _values22 = Row{ctx.get(previousFrame_1781, Value{"ux"}), ctx.get(previousFrame_1781, Value{"uy"}), ctx.get(previousFrame_1781, Value{"uz"})};
                previousZ_1784 = _values22[2];
                previousY_1783 = _values22[1];
                previousX_1782 = _values22[0];
            }
        }
        first_1773 = n_1787;
        prev_1776 = ctx.get(states_1772, Value{((n_1787).number() - 1.0)});
    }
    {
        double _index23 = (first_1773).number();
        const double _limit24 = static_cast<double>(ctx.length(states_1772));
        for (; _index23 <= _limit24; ++_index23) {
            Value n_1798 = Value{_index23};
            const auto _values26 = Row{ctx.get(states_1772, n_1798), ctx.get(joints_1775, n_1798)};
            Value b_1799 = _values26[0];
            Value j_1800 = _values26[1];
            Value f_1801 = ([&] { const Value _operand27 = ctx.get(b_1799, Value{"animation"}); return !_operand27.truth() ? b_1799 : _operand27; }());
            const auto _values28 = Row{ctx.get(b_1799, Value{1.0}), ctx.get(b_1799, Value{2.0}), ctx.get(b_1799, Value{3.0})};
            Value x_1802 = _values28[0];
            Value y_1803 = _values28[1];
            Value z_1804 = _values28[2];
            const auto _values29 = Row{Value{((x_1802).number() - (px_1777).number())}, Value{((y_1803).number() - (py_1778).number())}, Value{((z_1804).number() - (pz_1779).number())}};
            Value sx_1805 = _values29[0];
            Value sy_1806 = _values29[1];
            Value sz_1807 = _values29[2];
            Value norm_1808 = Value{((((sx_1805).number() * (sx_1805).number()) + ((sy_1806).number() * (sy_1806).number())) + ((sz_1807).number() * (sz_1807).number()))};
            Value length_1809 = ctx.get(f_1801, Value{"length"});
            if ((Value{1e-14} <= norm_1808)) {
                Value scale_1810 = Value{(1.0 / std::sqrt((norm_1808).number()))};
                {
                    const auto _values30 = Row{Value{((sx_1805).number() * (scale_1810).number())}, Value{((sy_1806).number() * (scale_1810).number())}, Value{((sz_1807).number() * (scale_1810).number())}};
                    sz_1807 = _values30[2];
                    sy_1806 = _values30[1];
                    sx_1805 = _values30[0];
                }
            }
            if ((((norm_1808 < Value{1e-14}) || (ctx.get(f_1801, Value{"ax"})).truth()) || (Value{(-1.0)} < ctx.get(j_1800, Value{4.0})))) {
                const auto _values31 = Row{ctx.get(f_1801, Value{"rx"}), ctx.get(f_1801, Value{"ry"}), ctx.get(f_1801, Value{"rz"})};
                Value dx_1811 = _values31[0];
                Value dy_1812 = _values31[1];
                Value dz_1813 = _values31[2];
                Value qi_1814 = Value{};
                Value qj_1815 = Value{};
                Value qk_1816 = Value{};
                Value qw_1817 = Value{};
                if (((bent_1780).truth() && (Value{2.0} < n_1798))) {
                    if (!((previousFrame_1781).truth())) {
                        Value a_1818 = ctx.get(states_1772, Value{((n_1798).number() - 2.0)});
                        previousFrame_1781 = ([&] { const Value _operand32 = ctx.get(prev_1776, Value{"animation"}); return !_operand32.truth() ? prev_1776 : _operand32; }());
                        {
                            const auto _values33 = direction_551_30(ctx, Row{Value{((px_1777).number() - (ctx.get(a_1818, Value{1.0})).number())}, Value{((py_1778).number() - (ctx.get(a_1818, Value{2.0})).number())}, Value{((pz_1779).number() - (ctx.get(a_1818, Value{3.0})).number())}, ctx.get(previousFrame_1781, Value{"ux"}), ctx.get(previousFrame_1781, Value{"uy"}), ctx.get(previousFrame_1781, Value{"uz"})}, sqrt_22);
                            previousZ_1784 = _values33[2];
                            previousY_1783 = _values33[1];
                            previousX_1782 = _values33[0];
                        }
                    }
                    if ((ctx.get(f_1801, Value{"ax"})).truth()) {
                        {
                            const auto _values34 = swing_557_31(ctx, Row{ctx.get(previousFrame_1781, Value{"ux"}), ctx.get(previousFrame_1781, Value{"uy"}), ctx.get(previousFrame_1781, Value{"uz"}), previousX_1782, previousY_1783, previousZ_1784}, sqrt_22);
                            qw_1817 = _values34[3];
                            qk_1816 = _values34[2];
                            qj_1815 = _values34[1];
                            qi_1814 = _values34[0];
                        }
                        {
                            const auto _values35 = rotateBy_540_27(ctx, Row{qi_1814, qj_1815, qk_1816, qw_1817, dx_1811, dy_1812, dz_1813});
                            dz_1813 = _values35[2];
                            dy_1812 = _values35[1];
                            dx_1811 = _values35[0];
                        }
                    }
                    else {
                        {
                            const auto _values36 = bentReference_2609_114(ctx, Row{previousFrame_1781, previousX_1782, previousY_1783, previousZ_1784, dx_1811, dy_1812, dz_1813}, sqrt_22);
                            dz_1813 = _values36[2];
                            dy_1812 = _values36[1];
                            dx_1811 = _values36[0];
                        }
                    }
                }
                if ((norm_1808 < Value{1e-14})) {
                    {
                        const auto _values37 = Row{dx_1811, dy_1812, dz_1813};
                        sz_1807 = _values37[2];
                        sy_1806 = _values37[1];
                        sx_1805 = _values37[0];
                    }
                }
                if ((ctx.get(f_1801, Value{"ax"})).truth()) {
                    Value axis_1819 = jointAxis_2598_113(ctx, Row{b_1799, f_1801, ([&] { const Value _operand38 = bent_1780; return _operand38.truth() ? Value{(Value{2.0} < n_1798)} : _operand38; }()), qi_1814, qj_1815, qk_1816, qw_1817})[0];
                    Value v_1820 = orientedLimit_680_45(ctx, Row{ctx.table(Row{dx_1811, dy_1812, dz_1813}), ctx.table(Row{sx_1805, sy_1806, sz_1807}), axis_1819, j_1800}, atan2_2, min_24, sqrt_22, max_23)[0];
                    {
                        const auto _values39 = Row{ctx.get(v_1820, Value{1.0}), ctx.get(v_1820, Value{2.0}), ctx.get(v_1820, Value{3.0})};
                        sz_1807 = _values39[2];
                        sy_1806 = _values39[1];
                        sx_1805 = _values39[0];
                    }
                }
                else {
                    Value dot_1821 = Value{((((dx_1811).number() * (sx_1805).number()) + ((dy_1812).number() * (sy_1806).number())) + ((dz_1813).number() * (sz_1807).number()))};
                    if (((dot_1821 < ctx.get(j_1800, Value{4.0})) && (Value{(-1.0)} < ctx.get(j_1800, Value{4.0})))) {
                        {
                            const auto _values40 = call(ctx, { coneDirection_1620->value, Row{dx_1811, dy_1812, dz_1813, sx_1805, sy_1806, sz_1807, dot_1821, j_1800} });
                            sz_1807 = _values40[2];
                            sy_1806 = _values40[1];
                            sx_1805 = _values40[0];
                        }
                    }
                }
            }
            {
                const auto _values41 = Row{Value{((px_1777).number() + ((sx_1805).number() * (length_1809).number()))}, Value{((py_1778).number() + ((sy_1806).number() * (length_1809).number()))}, Value{((pz_1779).number() + ((sz_1807).number() * (length_1809).number()))}};
                pz_1779 = _values41[2];
                py_1778 = _values41[1];
                px_1777 = _values41[0];
            }
            if ((((x_1802 != px_1777) || (y_1803 != py_1778)) || (z_1804 != pz_1779))) {
                put(ctx, { b_1799, Value{"revision"}, Value{((ctx.get(b_1799, Value{"revision"})).number() + 1.0)} });
            }
            if (((unchanged_1785).truth() && (!((ctx.get(b_1799, Value{"fitX"})).truth()) || (Value{1e-7} < Value{((std::abs(((px_1777).number() - (ctx.get(b_1799, Value{"fitX"})).number())) + std::abs(((py_1778).number() - (ctx.get(b_1799, Value{"fitY"})).number()))) + std::abs(((pz_1779).number() - (ctx.get(b_1799, Value{"fitZ"})).number())))})))) {
                unchanged_1785 = Value{false};
            }
            {
                const Value _table42 = b_1799;
                const Value _key43 = Value{1.0};
                const Value _table44 = b_1799;
                const Value _key45 = Value{2.0};
                const Value _table46 = b_1799;
                const Value _key47 = Value{3.0};
                const auto _values48 = Row{px_1777, py_1778, pz_1779};
                ctx.set(_table46, _key47, _values48[2]);
                ctx.set(_table44, _key45, _values48[1]);
                ctx.set(_table42, _key43, _values48[0]);
            }
            if ((keepHistory_1786).truth()) {
                {
                    const Value _table49 = b_1799;
                    const Value _key50 = Value{"fitX"};
                    const Value _table51 = b_1799;
                    const Value _key52 = Value{"fitY"};
                    const Value _table53 = b_1799;
                    const Value _key54 = Value{"fitZ"};
                    const auto _values55 = Row{px_1777, py_1778, pz_1779};
                    ctx.set(_table53, _key54, _values55[2]);
                    ctx.set(_table51, _key52, _values55[1]);
                    ctx.set(_table49, _key50, _values55[0]);
                }
            }
            previousFrame_1781 = f_1801;
            if ((length_1809 < Value{1e-7})) {
                {
                    const auto _values56 = Row{ctx.get(f_1801, Value{"ux"}), ctx.get(f_1801, Value{"uy"}), ctx.get(f_1801, Value{"uz"})};
                    previousZ_1784 = _values56[2];
                    previousY_1783 = _values56[1];
                    previousX_1782 = _values56[0];
                }
            }
            else {
                {
                    const auto _values57 = Row{sx_1805, sy_1806, sz_1807};
                    previousZ_1784 = _values57[2];
                    previousY_1783 = _values57[1];
                    previousX_1782 = _values57[0];
                }
            }
        }
    }
    return Row{([&] { const Value _operand58 = checkProgress_1774; return _operand58.truth() ? Value{!((unchanged_1785).truth())} : _operand58; }())};
}

// IAS reference, line 2716
Row pushEdge_2716_116(Context& ctx, const Row& args, Cell* min_24, Cell* max_23, Cell* sqrt_22, Cell* abs_25) {
    Value a_1822 = args[0];
    Value b_1823 = args[1];
    Value t_1824 = args[2];
    Value nx_1825 = args[3];
    Value ny_1826 = args[4];
    Value nz_1827 = args[5];
    Value depth_1828 = args[6];
    Value moveParent_1829 = args[7];
    if ((depth_1828 <= Value{1e-7})) {
        return Row{Value{0.0}};
    }
    Value length_1830 = ctx.get(([&] { const Value _operand1 = ctx.get(b_1823, Value{"animation"}); return !_operand1.truth() ? b_1823 : _operand1; }()), Value{"length"});
    if (!((moveParent_1829).truth())) {
        if ((Value{((t_1824).number() * (t_1824).number())} < Value{1e-12})) {
            return Row{Value{0.0}};
        }
        const auto _values2 = Row{Value{((ctx.get(b_1823, Value{1.0})).number() - (ctx.get(a_1822, Value{1.0})).number())}, Value{((ctx.get(b_1823, Value{2.0})).number() - (ctx.get(a_1822, Value{2.0})).number())}, Value{((ctx.get(b_1823, Value{3.0})).number() - (ctx.get(a_1822, Value{3.0})).number())}};
        Value dx_1831 = _values2[0];
        Value dy_1832 = _values2[1];
        Value dz_1833 = _values2[2];
        Value along_1834 = Value{((((dx_1831).number() * (nx_1825).number()) + ((dy_1832).number() * (ny_1826).number())) + ((dz_1833).number() * (nz_1827).number()))};
        const auto _values3 = Row{Value{((dx_1831).number() - ((along_1834).number() * (nx_1825).number()))}, Value{((dy_1832).number() - ((along_1834).number() * (ny_1826).number()))}, Value{((dz_1833).number() - ((along_1834).number() * (nz_1827).number()))}};
        Value tx_1835 = _values3[0];
        Value ty_1836 = _values3[1];
        Value tz_1837 = _values3[2];
        Value height_1838 = Value{std::min((length_1830).number(), std::max((-(length_1830).number()), ((along_1834).number() + ((depth_1828).number() / (t_1824).number()))))};
        Value side_1839 = Value{std::sqrt(std::max(0.0, (((length_1830).number() * (length_1830).number()) - ((height_1838).number() * (height_1838).number()))))};
        Value tangent2_1840 = Value{((((tx_1835).number() * (tx_1835).number()) + ((ty_1836).number() * (ty_1836).number())) + ((tz_1837).number() * (tz_1837).number()))};
        if ((Value{((1e-16 * (length_1830).number()) * (length_1830).number())} < tangent2_1840)) {
            Value inv_1841 = Value{(1.0 / std::sqrt((tangent2_1840).number()))};
            {
                const auto _values4 = Row{Value{((tx_1835).number() * (inv_1841).number())}, Value{((ty_1836).number() * (inv_1841).number())}, Value{((tz_1837).number() * (inv_1841).number())}};
                tz_1837 = _values4[2];
                ty_1836 = _values4[1];
                tx_1835 = _values4[0];
            }
        }
        else {
            if ((Value{std::abs((nx_1825).number())} < Value{.8})) {
                {
                    const auto _values5 = direction_551_30(ctx, Row{Value{0.0}, nz_1827, Value{(-(ny_1826).number())}, Value{0.0}, Value{0.0}, Value{1.0}}, sqrt_22);
                    tz_1837 = _values5[2];
                    ty_1836 = _values5[1];
                    tx_1835 = _values5[0];
                }
            }
            else {
                {
                    const auto _values6 = direction_551_30(ctx, Row{Value{(-(nz_1827).number())}, Value{0.0}, nx_1825, Value{0.0}, Value{1.0}, Value{0.0}}, sqrt_22);
                    tz_1837 = _values6[2];
                    ty_1836 = _values6[1];
                    tx_1835 = _values6[0];
                }
            }
        }
        const auto _values7 = Row{Value{(((height_1838).number() * (nx_1825).number()) + ((side_1839).number() * (tx_1835).number()))}, Value{(((height_1838).number() * (ny_1826).number()) + ((side_1839).number() * (ty_1836).number()))}, Value{(((height_1838).number() * (nz_1827).number()) + ((side_1839).number() * (tz_1837).number()))}};
        Value x_1842 = _values7[0];
        Value y_1843 = _values7[1];
        Value z_1844 = _values7[2];
        {
            const Value _table8 = b_1823;
            const Value _key9 = Value{1.0};
            const Value _table10 = b_1823;
            const Value _key11 = Value{2.0};
            const Value _table12 = b_1823;
            const Value _key13 = Value{3.0};
            const auto _values14 = Row{Value{((ctx.get(a_1822, Value{1.0})).number() + (x_1842).number())}, Value{((ctx.get(a_1822, Value{2.0})).number() + (y_1843).number())}, Value{((ctx.get(a_1822, Value{3.0})).number() + (z_1844).number())}};
            ctx.set(_table12, _key13, _values14[2]);
            ctx.set(_table10, _key11, _values14[1]);
            ctx.set(_table8, _key9, _values14[0]);
        }
        return call(ctx, { max_23->value, join({ Row{Value{std::abs(((x_1842).number() - (dx_1831).number()))}, Value{std::abs(((y_1843).number() - (dy_1832).number()))}}, Row{Value{std::abs(((z_1844).number() - (dz_1833).number()))}} }) });
    }
    Value wa_1845 = Value{(1.0 - (t_1824).number())};
    if ((t_1824 == Value{1.0})) {
        Value db_1846 = Value{std::min((depth_1828).number(), (length_1830).number())};
        {
            const Value _table15 = b_1823;
            const Value _key16 = Value{1.0};
            const Value _table17 = b_1823;
            const Value _key18 = Value{2.0};
            const Value _table19 = b_1823;
            const Value _key20 = Value{3.0};
            const auto _values21 = Row{Value{((ctx.get(b_1823, Value{1.0})).number() + ((db_1846).number() * (nx_1825).number()))}, Value{((ctx.get(b_1823, Value{2.0})).number() + ((db_1846).number() * (ny_1826).number()))}, Value{((ctx.get(b_1823, Value{3.0})).number() + ((db_1846).number() * (nz_1827).number()))}};
            ctx.set(_table19, _key20, _values21[2]);
            ctx.set(_table17, _key18, _values21[1]);
            ctx.set(_table15, _key16, _values21[0]);
        }
        return Row{db_1846};
    }
    else if ((t_1824 == Value{0.0})) {
        Value da_1847 = Value{std::min((depth_1828).number(), (length_1830).number())};
        {
            const Value _table22 = a_1822;
            const Value _key23 = Value{1.0};
            const Value _table24 = a_1822;
            const Value _key25 = Value{2.0};
            const Value _table26 = a_1822;
            const Value _key27 = Value{3.0};
            const auto _values28 = Row{Value{((ctx.get(a_1822, Value{1.0})).number() + ((da_1847).number() * (nx_1825).number()))}, Value{((ctx.get(a_1822, Value{2.0})).number() + ((da_1847).number() * (ny_1826).number()))}, Value{((ctx.get(a_1822, Value{3.0})).number() + ((da_1847).number() * (nz_1827).number()))}};
            ctx.set(_table26, _key27, _values28[2]);
            ctx.set(_table24, _key25, _values28[1]);
            ctx.set(_table22, _key23, _values28[0]);
        }
        return Row{da_1847};
    }
    Value scale_1848 = Value{std::min(((depth_1828).number() / (((wa_1845).number() * (wa_1845).number()) + ((t_1824).number() * (t_1824).number()))), ((length_1830).number() / std::max((wa_1845).number(), (t_1824).number())))};
    const auto _values29 = Row{Value{((wa_1845).number() * (scale_1848).number())}, Value{((t_1824).number() * (scale_1848).number())}};
    Value da_1849 = _values29[0];
    Value db_1850 = _values29[1];
    {
        const Value _table30 = a_1822;
        const Value _key31 = Value{1.0};
        const Value _table32 = a_1822;
        const Value _key33 = Value{2.0};
        const Value _table34 = a_1822;
        const Value _key35 = Value{3.0};
        const auto _values36 = Row{Value{((ctx.get(a_1822, Value{1.0})).number() + ((da_1849).number() * (nx_1825).number()))}, Value{((ctx.get(a_1822, Value{2.0})).number() + ((da_1849).number() * (ny_1826).number()))}, Value{((ctx.get(a_1822, Value{3.0})).number() + ((da_1849).number() * (nz_1827).number()))}};
        ctx.set(_table34, _key35, _values36[2]);
        ctx.set(_table32, _key33, _values36[1]);
        ctx.set(_table30, _key31, _values36[0]);
    }
    {
        const Value _table37 = b_1823;
        const Value _key38 = Value{1.0};
        const Value _table39 = b_1823;
        const Value _key40 = Value{2.0};
        const Value _table41 = b_1823;
        const Value _key42 = Value{3.0};
        const auto _values43 = Row{Value{((ctx.get(b_1823, Value{1.0})).number() + ((db_1850).number() * (nx_1825).number()))}, Value{((ctx.get(b_1823, Value{2.0})).number() + ((db_1850).number() * (ny_1826).number()))}, Value{((ctx.get(b_1823, Value{3.0})).number() + ((db_1850).number() * (nz_1827).number()))}};
        ctx.set(_table41, _key42, _values43[2]);
        ctx.set(_table39, _key40, _values43[1]);
        ctx.set(_table37, _key38, _values43[0]);
    }
    return Row{Value{std::max((da_1849).number(), (db_1850).number())}};
}

// IAS reference, line 2759
Row projectImpact_2759_117(Context& ctx, const Row& args, Cell* pushEdge_518) {
    Value a_1852 = args[0];
    Value b_1853 = args[1];
    Value c_1854 = args[2];
    Value t_1855 = args[3];
    Value v_1856 = args[4];
    Value nx_1857 = args[5];
    Value ny_1858 = args[6];
    Value nz_1859 = args[7];
    Value ra_1860 = args[8];
    Value rb_1861 = args[9];
    Value moveParent_1862 = args[10];
    Value dx_1863 = Value{((((ctx.get(a_1852, Value{1.0})).number() + ((t_1855).number() * ((ctx.get(b_1853, Value{1.0})).number() - (ctx.get(a_1852, Value{1.0})).number()))) - (ctx.get(c_1854, Value{1.0})).number()) - ((v_1856).number() * (ctx.get(c_1854, Value{4.0})).number()))};
    Value dy_1864 = Value{((((ctx.get(a_1852, Value{2.0})).number() + ((t_1855).number() * ((ctx.get(b_1853, Value{2.0})).number() - (ctx.get(a_1852, Value{2.0})).number()))) - (ctx.get(c_1854, Value{2.0})).number()) - ((v_1856).number() * (ctx.get(c_1854, Value{5.0})).number()))};
    Value dz_1865 = Value{((((ctx.get(a_1852, Value{3.0})).number() + ((t_1855).number() * ((ctx.get(b_1853, Value{3.0})).number() - (ctx.get(a_1852, Value{3.0})).number()))) - (ctx.get(c_1854, Value{3.0})).number()) - ((v_1856).number() * (ctx.get(c_1854, Value{6.0})).number()))};
    Value depth_1866 = Value{((((((ctx.get(c_1854, Value{8.0})).number() + (ra_1860).number()) + ((t_1855).number() * ((rb_1861).number() - (ra_1860).number()))) - ((dx_1863).number() * (nx_1857).number())) - ((dy_1864).number() * (ny_1858).number())) - ((dz_1865).number() * (nz_1859).number()))};
    if ((depth_1866 <= Value{1e-7})) {
        return Row{Value{0.0}};
    }
    return call(ctx, { pushEdge_518->value, Row{a_1852, b_1853, t_1855, nx_1857, ny_1858, nz_1859, depth_1866, moveParent_1862} });
}

// IAS reference, line 2772
Row supportPlane_2772_118(Context& ctx, const Row& args, Cell* max_23) {
    Value col_1868 = args[0];
    Value x_1869 = args[1];
    Value y_1870 = args[2];
    Value z_1871 = args[3];
    Value offset_1872 = Value{((((ctx.get(col_1868, Value{1.0})).number() * (x_1869).number()) + ((ctx.get(col_1868, Value{2.0})).number() * (y_1870).number())) + ((ctx.get(col_1868, Value{3.0})).number() * (z_1871).number()))};
    if ((ctx.get(col_1868, Value{9.0}) == Value{1.0})) {
        offset_1872 = Value{((offset_1872).number() + std::max(0.0, ((((ctx.get(col_1868, Value{4.0})).number() * (x_1869).number()) + ((ctx.get(col_1868, Value{5.0})).number() * (y_1870).number())) + ((ctx.get(col_1868, Value{6.0})).number() * (z_1871).number()))))};
    }
    return Row{Value{((((offset_1872).number() + (ctx.get(col_1868, Value{8.0})).number()) + (ctx.get(col_1868, Value{"worldRoundoff"})).number()) + 1e-7)}};
}

// IAS reference, line 2777
Row abovePlane_2777_119(Context& ctx, const Row& args) {
    Value a_1874 = args[0];
    Value b_1875 = args[1];
    Value ra_1876 = args[2];
    Value rb_1877 = args[3];
    Value x_1878 = args[4];
    Value y_1879 = args[5];
    Value z_1880 = args[6];
    Value plane_1881 = args[7];
    return Row{([&] { const Value _operand1 = Value{(Value{((plane_1881).number() + (ra_1876).number())} < Value{((((ctx.get(a_1874, Value{1.0})).number() * (x_1878).number()) + ((ctx.get(a_1874, Value{2.0})).number() * (y_1879).number())) + ((ctx.get(a_1874, Value{3.0})).number() * (z_1880).number()))})}; return _operand1.truth() ? Value{(Value{((plane_1881).number() + (rb_1877).number())} < Value{((((ctx.get(b_1875, Value{1.0})).number() * (x_1878).number()) + ((ctx.get(b_1875, Value{2.0})).number() * (y_1879).number())) + ((ctx.get(b_1875, Value{3.0})).number() * (z_1880).number()))})} : _operand1; }())};
}

// IAS reference, line 2781
Row sweptImpact_2781_120(Context& ctx, const Row& args, Cell* Contacts_431, Cell* max_23) {
    Value oldA_1883 = args[0];
    Value oldB_1884 = args[1];
    Value a_1885 = args[2];
    Value b_1886 = args[3];
    Value oldCol_1887 = args[4];
    Value col_1888 = args[5];
    Value ra_1889 = args[6];
    Value rb_1890 = args[7];
    Value witness_1891 = args[8];
    Value tip_1892 = args[9];
    Value ex_1893 = Value{};
    Value ey_1894 = Value{};
    Value ez_1895 = Value{};
    Value gap_1896 = Value{};
    if (((witness_1891).truth() && (ctx.get(witness_1891, Value{"sepX"})).truth())) {
        Value pad_1897 = ctx.get(col_1888, Value{"contactPad"});
        const auto _values1 = Row{ctx.get(witness_1891, Value{"sepX"}), ctx.get(witness_1891, Value{"sepY"}), ctx.get(witness_1891, Value{"sepZ"})};
        Value x_1898 = _values1[0];
        Value y_1899 = _values1[1];
        Value z_1900 = _values1[2];
        Value plane_1901 = supportPlane_2772_118(ctx, Row{col_1888, x_1898, y_1899, z_1900}, max_23)[0];
        put(ctx, { witness_1891, Value{"plane"}, plane_1901 });
        if (((abovePlane_2777_119(ctx, Row{a_1885, b_1886, ra_1889, rb_1890, x_1898, y_1899, z_1900, Value{((plane_1901).number() + (pad_1897).number())}})[0]).truth() && (pad_1897 < call(ctx, { ctx.get(Contacts_431->value, Value{"support"}), Row{oldA_1883, oldB_1884, oldCol_1887, ra_1889, rb_1890, x_1898, y_1899, z_1900} })[0]))) {
            return Row{Value{}, Value{}, Value{}, Value{}, Value{}, Value{true}};
        }
    }
    const auto _values2 = call(ctx, { ctx.get(Contacts_431->value, Value{"near"}), Row{a_1885, b_1886, col_1888, ra_1889, rb_1890} });
    Value near_1902 = _values2[0];
    Value side_1903 = _values2[1];
    if ((near_1902).truth()) {
        Value t_1904 = Value{};
        Value v_1905 = Value{};
        Value pad_1906 = ctx.get(col_1888, Value{"contactPad"});
        {
            const auto _values3 = call(ctx, { ctx.get(Contacts_431->value, Value{"closest"}), Row{a_1885, b_1886, col_1888, ra_1889, rb_1890} });
            gap_1896 = _values3[5];
            ez_1895 = _values3[4];
            ey_1894 = _values3[3];
            ex_1893 = _values3[2];
            v_1905 = _values3[1];
            t_1904 = _values3[0];
        }
        if ((tip_1892).truth()) {
            put(ctx, { tip_1892, Value{"tipRevision"}, ctx.get(b_1886, Value{"revision"}) });
            {
                const Value _table4 = tip_1892;
                const Value _key5 = Value{"tipGap"};
                const Value _table6 = tip_1892;
                const Value _key7 = Value{"tipNX"};
                const Value _table8 = tip_1892;
                const Value _key9 = Value{"tipNY"};
                const Value _table10 = tip_1892;
                const Value _key11 = Value{"tipNZ"};
                const auto _values12 = Row{gap_1896, ex_1893, ey_1894, ez_1895};
                ctx.set(_table10, _key11, _values12[3]);
                ctx.set(_table8, _key9, _values12[2]);
                ctx.set(_table6, _key7, _values12[1]);
                ctx.set(_table4, _key5, _values12[0]);
            }
        }
        if ((witness_1891).truth()) {
            put(ctx, { witness_1891, Value{"gap"}, gap_1896 });
            if ((pad_1906 < gap_1896)) {
                {
                    const Value _table13 = witness_1891;
                    const Value _key14 = Value{"sepX"};
                    const Value _table15 = witness_1891;
                    const Value _key16 = Value{"sepY"};
                    const Value _table17 = witness_1891;
                    const Value _key18 = Value{"sepZ"};
                    const auto _values19 = Row{ex_1893, ey_1894, ez_1895};
                    ctx.set(_table17, _key18, _values19[2]);
                    ctx.set(_table15, _key16, _values19[1]);
                    ctx.set(_table13, _key14, _values19[0]);
                }
                put(ctx, { witness_1891, Value{"plane"}, supportPlane_2772_118(ctx, Row{col_1888, ex_1893, ey_1894, ez_1895}, max_23)[0] });
            }
            else {
                {
                    const Value _table20 = witness_1891;
                    const Value _key21 = Value{"plane"};
                    const Value _table22 = witness_1891;
                    const Value _key23 = Value{"sepX"};
                    const auto _values24 = Row{Value{}, Value{}};
                    ctx.set(_table22, _key23, _values24[1]);
                    ctx.set(_table20, _key21, _values24[0]);
                }
            }
            if ((gap_1896 < Value{0.0})) {
                {
                    const Value _table25 = witness_1891;
                    const Value _key26 = Value{"s"};
                    const Value _table27 = witness_1891;
                    const Value _key28 = Value{"u"};
                    const Value _table29 = witness_1891;
                    const Value _key30 = Value{"x"};
                    const Value _table31 = witness_1891;
                    const Value _key32 = Value{"y"};
                    const Value _table33 = witness_1891;
                    const Value _key34 = Value{"z"};
                    const auto _values35 = Row{t_1904, v_1905, ex_1893, ey_1894, ez_1895};
                    ctx.set(_table33, _key34, _values35[4]);
                    ctx.set(_table31, _key32, _values35[3]);
                    ctx.set(_table29, _key30, _values35[2]);
                    ctx.set(_table27, _key28, _values35[1]);
                    ctx.set(_table25, _key26, _values35[0]);
                }
            }
        }
        if ((pad_1906 < gap_1896)) {
            if (((pad_1906 < call(ctx, { ctx.get(Contacts_431->value, Value{"support"}), Row{oldA_1883, oldB_1884, oldCol_1887, ra_1889, rb_1890, ex_1893, ey_1894, ez_1895} })[0]) && (pad_1906 < call(ctx, { ctx.get(Contacts_431->value, Value{"support"}), Row{a_1885, b_1886, col_1888, ra_1889, rb_1890, ex_1893, ey_1894, ez_1895} })[0]))) {
                return Row{Value{}, Value{}, Value{}, Value{}, Value{}, Value{true}};
            }
        }
        else if ((gap_1896 <= Value{0.0})) {
            const auto _values36 = Row{Value{(.5 * (ra_1889).number())}, Value{(.5 * (rb_1890).number())}};
            Value ha_1907 = _values36[0];
            Value hb_1908 = _values36[1];
            if (((pad_1906 < Value{((call(ctx, { ctx.get(Contacts_431->value, Value{"support"}), Row{oldA_1883, oldB_1884, oldCol_1887, ha_1907, hb_1908, ex_1893, ey_1894, ez_1895} })[0]).number() + (.5 * (ctx.get(oldCol_1887, Value{8.0})).number()))}) && (pad_1906 < Value{((call(ctx, { ctx.get(Contacts_431->value, Value{"support"}), Row{a_1885, b_1886, col_1888, ha_1907, hb_1908, ex_1893, ey_1894, ez_1895} })[0]).number() + (.5 * (ctx.get(col_1888, Value{8.0})).number()))}))) {
                return Row{};
            }
        }
    }
    else {
        Value bounds_1909 = ctx.get(col_1888, Value{"bounds"});
        if ((side_1903 < Value{0.0})) {
            Value i_1910 = Value{(-(side_1903).number())};
            Value lo_1911 = ctx.get(bounds_1909, i_1910);
            if (((((Value{((ctx.get(a_1885, i_1910)).number() + (ra_1889).number())} < lo_1911) && (Value{((ctx.get(oldA_1883, i_1910)).number() + (ra_1889).number())} < lo_1911)) && (Value{((ctx.get(b_1886, i_1910)).number() + (rb_1890).number())} < lo_1911)) && (Value{((ctx.get(oldB_1884, i_1910)).number() + (rb_1890).number())} < lo_1911))) {
                return Row{Value{}, Value{}, Value{}, Value{}, Value{}, Value{true}};
            }
        }
        else {
            Value hi_1912 = ctx.get(bounds_1909, Value{((side_1903).number() + 3.0)});
            if (((((hi_1912 < Value{((ctx.get(a_1885, side_1903)).number() - (ra_1889).number())}) && (hi_1912 < Value{((ctx.get(oldA_1883, side_1903)).number() - (ra_1889).number())})) && (hi_1912 < Value{((ctx.get(b_1886, side_1903)).number() - (rb_1890).number())})) && (hi_1912 < Value{((ctx.get(oldB_1884, side_1903)).number() - (rb_1890).number())}))) {
                return Row{Value{}, Value{}, Value{}, Value{}, Value{}, Value{true}};
            }
        }
    }
    const auto _values37 = call(ctx, { ctx.get(Contacts_431->value, Value{"find"}), Row{oldA_1883, oldB_1884, a_1885, b_1886, oldCol_1887, col_1888, ra_1889, rb_1890, near_1902} });
    Value t_1913 = _values37[0];
    Value v_1914 = _values37[1];
    Value nx_1915 = _values37[2];
    Value ny_1916 = _values37[3];
    Value nz_1917 = _values37[4];
    if (((((t_1913).truth() && (gap_1896).truth()) && (gap_1896 <= Value{0.0})) && (Value{.5} < Value{((((ex_1893).number() * (nx_1915).number()) + ((ey_1894).number() * (ny_1916).number())) + ((ez_1895).number() * (nz_1917).number()))}))) {
        return Row{};
    }
    return Row{t_1913, v_1914, nx_1915, ny_1916, nz_1917};
}

} // namespace ias::game::secondary::compiled
