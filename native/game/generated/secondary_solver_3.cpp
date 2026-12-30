// IAS secondary motion compiled by tools/native-port/emit.py.
#include "secondary_solver.hpp"

namespace ias::game::secondary::compiled {
// IAS reference, line 4318
Row dynamicPassLimit_4318_157(Context& ctx, const Row& args) {
    Value p_2856 = args[0];
    Value rounds_2857 = ([&] { const Value _operand1 = ctx.get(p_2856, Value{"frameRounds"}); return !_operand1.truth() ? Value{2.0} : _operand1; }());
    if (((ctx.get(p_2856, Value{"links"})).truth() && (rounds_2857 != ([&] { const Value _operand2 = ctx.get(p_2856, Value{"linkRounds"}); return !_operand2.truth() ? Value{2.0} : _operand2; }())))) {
        {
            const Value _table4 = ctx.get(p_2856, Value{"links"});
            for (int _index5 = 1;; ++_index5) {
                const Value _entry3 = ctx.get(_table4, Value{_index5});
                if (_entry3.isNil()) break;
                Value __2858 = Value{_index5};
                Value row_2859 = _entry3;
                Value strength_2860 = ctx.get(ctx.get(row_2859, Value{"source"}), Value{3.0});
                put(ctx, { row_2859, Value{"strength"}, ([&] { const Value _operand6 = ([&] { const Value _operand7 = ([&] { const Value _operand8 = ([&] { const Value _operand9 = Value{(rounds_2857 == Value{1.0})}; return _operand9.truth() ? Value{(Value{0.0} < strength_2860)} : _operand9; }()); return _operand8.truth() ? Value{(strength_2860 < Value{1.0})} : _operand8; }()); return _operand7.truth() ? Value{((strength_2860).number() * (2.0 - (strength_2860).number()))} : _operand7; }()); return !_operand6.truth() ? strength_2860 : _operand6; }()) });
            }
        }
        put(ctx, { p_2856, Value{"linkRounds"}, rounds_2857 });
    }
    return Row{rounds_2857};
}

// IAS reference, line 4336
Row solveIslands_4336_158(Context& ctx, const Row& args, Cell* linkProjection_669, Cell* max_23, Cell* projectDynamic_1545, Cell* sweptImpact_1882, Cell* fitChain_1770, Cell* stripFrames_765, Cell* sqrt_22, Cell* min_24, Cell* coneDirection_1620, Cell* activeContacts_1918, Cell* projectImpact_1851, Cell* pushEdge_518, Cell* Contacts_431, Cell* refreshEdge_2009, Cell* separateEdge_2137, Cell* projectPoint_2203, Cell* carryImpact_2039, Cell* pointPass_2218, Cell* displacePoint_2181, Cell* dynamicEndpoints_1040, Cell* atan2_2, Cell* abs_25) {
    Value p_2862 = args[0];
    Value poses_2863 = args[1];
    Value over_2864 = args[2];
    Value reset_2865 = args[3];
    if (!((ctx.get(p_2862, Value{"islands"})).truth())) {
        bindIslands_4242_153(ctx, Row{p_2862});
    }
    Value groups_2866 = ctx.get(p_2862, Value{"islands"});
    {
        double _index1 = 1.0;
        const double _limit2 = static_cast<double>(ctx.length(groups_2866));
        for (; _index1 <= _limit2; ++_index1) {
            Value g_2867 = Value{_index1};
            Value group_2868 = ctx.get(groups_2866, g_2867);
            put(ctx, { group_2868, Value{"sleeping"}, Value{false} });
            {
                const Value _table5 = ctx.get(group_2868, Value{"chains"});
                for (int _index6 = 1;; ++_index6) {
                    const Value _entry4 = ctx.get(_table5, Value{_index6});
                    if (_entry4.isNil()) break;
                    Value __2869 = Value{_index6};
                    Value states_2870 = _entry4;
                    put(ctx, { states_2870, Value{"stable"}, Value{false} });
                }
            }
        }
    }
    put(ctx, { p_2862, Value{"provisional"}, Value{} });
    const auto _values7 = Row{Value{false}, Value{false}};
    Value fitted_2871 = _values7[0];
    Value partial_2872 = _values7[1];
    Value passes_2873 = dynamicPassLimit_4318_157(ctx, Row{p_2862})[0];
    {
        double _index8 = 1.0;
        const double _limit9 = (passes_2873).number();
        for (; _index8 <= _limit9; ++_index8) {
            Value pass_2874 = Value{_index8};
            Value residual_2875 = Value{0.0};
            {
                double _index11 = 1.0;
                const double _limit12 = static_cast<double>(ctx.length(groups_2866));
                for (; _index11 <= _limit12; ++_index11) {
                    Value g_2876 = Value{_index11};
                    Value group_2877 = ctx.get(groups_2866, g_2876);
                    if (!((ctx.get(group_2877, Value{"sleeping"})).truth())) {
                        Value peak_2878 = Value{0.0};
                        {
                            double _index14 = 1.0;
                            const double _limit15 = static_cast<double>(ctx.length(ctx.get(group_2877, Value{"links"})));
                            for (; _index14 <= _limit15; ++_index14) {
                                Value i_2879 = Value{_index14};
                                Value row_2880 = ctx.get(ctx.get(group_2877, Value{"links"}), i_2879);
                                Value moved_2881 = call(ctx, { linkProjection_669->value, Row{row_2880, poses_2863} })[0];
                                if ((peak_2878 < moved_2881)) {
                                    peak_2878 = moved_2881;
                                }
                                {
                                    const Value _table18 = ctx.get(ctx.get(row_2880, Value{"source"}), Value{6.0});
                                    for (int _index19 = 1;; ++_index19) {
                                        const Value _entry17 = ctx.get(_table18, Value{_index19});
                                        if (_entry17.isNil()) break;
                                        Value __2882 = Value{_index19};
                                        Value cap_2883 = _entry17;
                                        const auto _values20 = Row{ctx.get(ctx.get(row_2880, Value{"a"}), ctx.get(cap_2883, Value{1.0})), ctx.get(ctx.get(row_2880, Value{"b"}), ctx.get(cap_2883, Value{1.0}))};
                                        Value a_2884 = _values20[0];
                                        Value b_2885 = _values20[1];
                                        peak_2878 = call(ctx, { max_23->value, join({ Row{peak_2878}, capsuleContacts_1379_73(ctx, Row{p_2862, a_2884, b_2885, ctx.get(cap_2883, Value{2.0}), a_2884, b_2885, ctx.get(cap_2883, Value{3.0})}, sqrt_22, max_23, min_24) }) })[0];
                                    }
                                }
                            }
                        }
                        put(ctx, { group_2877, Value{"peak"}, peak_2878 });
                        if ((residual_2875 < peak_2878)) {
                            residual_2875 = peak_2878;
                        }
                    }
                }
            }
            Value contact_2886 = Value{0.0};
            if ((ctx.get(p_2862, Value{"dynamic"})).truth()) {
                contact_2886 = call(ctx, { projectDynamic_1545->value, Row{p_2862, over_2864, ([&] { const Value _operand21 = ([&] { const Value _operand22 = Value{(pass_2874 == Value{1.0})}; return _operand22.truth() ? Value{!((reset_2865).truth())} : _operand22; }()); return _operand21.truth() ? sweptImpact_1882->value : _operand21; }())} })[0];
                residual_2875 = Value{std::max((residual_2875).number(), (contact_2886).number())};
            }
            if ((residual_2875 < Value{1e-6})) {
                partial_2872 = Value{true};
                break;
            }
            fitted_2871 = Value{true};
            {
                double _index23 = 1.0;
                const double _limit24 = static_cast<double>(ctx.length(groups_2866));
                for (; _index23 <= _limit24; ++_index23) {
                    Value g_2887 = Value{_index23};
                    Value group_2888 = ctx.get(groups_2866, g_2887);
                    if (!((ctx.get(group_2888, Value{"sleeping"})).truth())) {
                        Value quiet_2889 = ([&] { const Value _operand26 = Value{(ctx.get(group_2888, Value{"peak"}) == Value{0.0})}; return _operand26.truth() ? Value{!((ctx.get(group_2888, Value{"feedback"})).truth())} : _operand26; }());
                        Value stable_2890 = quiet_2889;
                        {
                            double _index27 = 1.0;
                            const double _limit28 = static_cast<double>(ctx.length(ctx.get(group_2888, Value{"chains"})));
                            for (; _index27 <= _limit28; ++_index27) {
                                Value i_2891 = Value{_index27};
                                Value states_2892 = ctx.get(ctx.get(group_2888, Value{"chains"}), i_2891);
                                if ((!((ctx.get(states_2892, Value{"stable"})).truth()) || !((quiet_2889).truth()))) {
                                    put(ctx, { states_2892, Value{"dynamicDirty"}, Value{} });
                                    Value ch_2893 = ctx.get(states_2892, Value{"chain"});
                                    Value changed_2894 = Value{};
                                    Value pushed_2895 = Value{};
                                    Value inside_2896 = Value{};
                                    if ((ctx.get(states_2892, Value{"pointContacts"})).truth()) {
                                        {
                                            const auto _values30 = fitPoints_4005_148(ctx, Row{states_2892, over_2864}, sqrt_22, coneDirection_1620);
                                            inside_2896 = _values30[1];
                                            changed_2894 = _values30[0];
                                        }
                                        if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(states_2892, Value{"groups"})))})) {
                                            pushed_2895 = revisitPoints_4064_149(ctx, Row{ch_2893, states_2892, p_2862, inside_2896}, activeContacts_1918, projectImpact_1851, pushEdge_518, Contacts_431, max_23, fitChain_1770, sqrt_22, min_24, sweptImpact_1882)[0];
                                        }
                                    }
                                    else {
                                        call(ctx, { fitChain_1770->value, Row{ch_2893, states_2892, Value{2.0}} });
                                        resolveEdges_3337_134(ctx, Row{ch_2893, states_2892, p_2862, reset_2865, Value{true}}, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, sweptImpact_1882, pointPass_2218, displacePoint_2181, sqrt_22, min_24);
                                        changed_2894 = Value{true};
                                    }
                                    put(ctx, { states_2892, Value{"stable"}, ([&] { const Value _operand31 = ([&] { const Value _operand32 = Value{!((changed_2894).truth())}; return _operand32.truth() ? Value{!((pushed_2895).truth())} : _operand32; }()); return _operand31.truth() ? Value{!((ctx.get(states_2892, Value{"unchecked"})).truth())} : _operand31; }()) });
                                    if (!((ctx.get(states_2892, Value{"stable"})).truth())) {
                                        stable_2890 = Value{false};
                                    }
                                    if (((pass_2874 < passes_2873) && ((pushed_2895).truth() || !((ctx.get(states_2892, Value{"pointContacts"})).truth())))) {
                                        {
                                            double _index33 = (([&] { const Value _operand36 = ([&] { const Value _operand37 = ctx.get(ch_2893, Value{"root_swing"}); return _operand37.truth() ? Value{1.0} : _operand37; }()); return !_operand36.truth() ? Value{2.0} : _operand36; }())).number();
                                            const double _limit34 = static_cast<double>(ctx.length(states_2892));
                                            for (; _index33 <= _limit34; ++_index33) {
                                                Value j_2897 = Value{_index33};
                                                Value k_2898 = ctx.get(states_2892, j_2897);
                                                Value out_2899 = ctx.get(over_2864, ctx.get(k_2898, Value{"node"}));
                                                {
                                                    const Value _table38 = out_2899;
                                                    const Value _key39 = Value{1.0};
                                                    const Value _table40 = out_2899;
                                                    const Value _key41 = Value{2.0};
                                                    const Value _table42 = out_2899;
                                                    const Value _key43 = Value{3.0};
                                                    const auto _values44 = Row{ctx.get(k_2898, Value{1.0}), ctx.get(k_2898, Value{2.0}), ctx.get(k_2898, Value{3.0})};
                                                    ctx.set(_table42, _key43, _values44[2]);
                                                    ctx.set(_table40, _key41, _values44[1]);
                                                    ctx.set(_table38, _key39, _values44[0]);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        put(ctx, { group_2888, Value{"sleeping"}, stable_2890 });
                    }
                }
            }
            if ((passes_2873 <= pass_2874)) {
                break;
            }
            if ((ctx.get(p_2862, Value{"offsetRows"})).truth()) {
                if ((ctx.get(ctx.get(p_2862, Value{"offsetRows"}), Value{"owners"})).truth()) {
                    {
                        const Value _table46 = ctx.get(ctx.get(p_2862, Value{"offsetRows"}), Value{"owners"});
                        for (int _index47 = 1;; ++_index47) {
                            const Value _entry45 = ctx.get(_table46, Value{_index47});
                            if (_entry45.isNil()) break;
                            Value __2900 = Value{_index47};
                            Value n_2901 = _entry45;
                            writeOverrides_3625_136(ctx, Row{ctx.get(ctx.get(p_2862, Value{"order"}), n_2901), ctx.get(ctx.get(p_2862, Value{"chains"}), n_2901), poses_2863, over_2864}, sqrt_22);
                        }
                    }
                }
                if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(p_2862, Value{"offsetRows"})))})) {
                    call(ctx, { stripFrames_765->value, Row{p_2862, poses_2863, over_2864, Value{true}, ctx.get(p_2862, Value{"offsetRows"})} });
                }
            }
        }
    }
    Value positions_2902 = ([&] { const Value _operand48 = ([&] { const Value _operand49 = ctx.get(p_2862, Value{"stream"}); return _operand49.truth() ? Value{!((ctx.get(p_2862, Value{"display"})).truth())} : _operand49; }()); return _operand48.truth() ? Value{!((reset_2865).truth())} : _operand48; }());
    if ((((((fitted_2871).truth() && ((ctx.get(p_2862, Value{"offsetRows"})).truth() || ((ctx.get(p_2862, Value{"stream"})).truth() && (ctx.get(p_2862, Value{"display"})).truth()))) && !((reset_2865).truth())) && !((partial_2872).truth())) && (Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(p_2862, Value{"stripRows"})))}))) {
        call(ctx, { stripFrames_765->value, Row{p_2862, poses_2863, over_2864, Value{true}} });
        {
            const Value _table51 = ctx.get(p_2862, Value{"order"});
            for (int _index52 = 1;; ++_index52) {
                const Value _entry50 = ctx.get(_table51, Value{_index52});
                if (_entry50.isNil()) break;
                Value n_2903 = Value{_index52};
                Value ch_2904 = _entry50;
                if (!((ctx.get(ctx.get(ctx.get(p_2862, Value{"chains"}), n_2903), Value{"stripOutput"})).truth())) {
                    writeOverrides_3625_136(ctx, Row{ch_2904, ctx.get(ctx.get(p_2862, Value{"chains"}), n_2903), poses_2863, over_2864}, sqrt_22);
                }
            }
        }
        rememberDynamic_2163_94(ctx, Row{p_2862, over_2864}, dynamicEndpoints_1040, sqrt_22, atan2_2, min_24, max_23, abs_25);
        return Row{};
    }
    if (((fitted_2871).truth() || (((ctx.get(p_2862, Value{"stream"})).truth() && (ctx.get(p_2862, Value{"display"})).truth()) && !((reset_2865).truth())))) {
        Value moved_2905 = Value{false};
        {
            const Value _table54 = ctx.get(p_2862, Value{"order"});
            for (int _index55 = 1;; ++_index55) {
                const Value _entry53 = ctx.get(_table54, Value{_index55});
                if (_entry53.isNil()) break;
                Value n_2906 = Value{_index55};
                Value ch_2907 = _entry53;
                Value states_2908 = ctx.get(ctx.get(p_2862, Value{"chains"}), n_2906);
                Value first_2909 = ([&] { const Value _operand56 = ([&] { const Value _operand57 = ctx.get(ch_2907, Value{"root_swing"}); return _operand57.truth() ? Value{1.0} : _operand57; }()); return !_operand56.truth() ? Value{2.0} : _operand56; }());
                if ((partial_2872).truth()) {
                    {
                        double _index58 = (first_2909).number();
                        const double _limit59 = static_cast<double>(ctx.length(states_2908));
                        for (; _index58 <= _limit59; ++_index58) {
                            Value i_2910 = Value{_index58};
                            Value k_2911 = ctx.get(states_2908, i_2910);
                            Value out_2912 = ctx.get(over_2864, ctx.get(k_2911, Value{"node"}));
                            if ((((ctx.get(k_2911, Value{1.0}) != ctx.get(out_2912, Value{1.0})) || (ctx.get(k_2911, Value{2.0}) != ctx.get(out_2912, Value{2.0}))) || (ctx.get(k_2911, Value{3.0}) != ctx.get(out_2912, Value{3.0})))) {
                                moved_2905 = Value{true};
                            }
                            {
                                const Value _table61 = k_2911;
                                const Value _key62 = Value{"savedX"};
                                const Value _table63 = k_2911;
                                const Value _key64 = Value{"savedY"};
                                const Value _table65 = k_2911;
                                const Value _key66 = Value{"savedZ"};
                                const auto _values67 = Row{ctx.get(k_2911, Value{1.0}), ctx.get(k_2911, Value{2.0}), ctx.get(k_2911, Value{3.0})};
                                ctx.set(_table65, _key66, _values67[2]);
                                ctx.set(_table63, _key64, _values67[1]);
                                ctx.set(_table61, _key62, _values67[0]);
                            }
                            {
                                const Value _table68 = k_2911;
                                const Value _key69 = Value{1.0};
                                const Value _table70 = k_2911;
                                const Value _key71 = Value{2.0};
                                const Value _table72 = k_2911;
                                const Value _key73 = Value{3.0};
                                const auto _values74 = Row{ctx.get(out_2912, Value{1.0}), ctx.get(out_2912, Value{2.0}), ctx.get(out_2912, Value{3.0})};
                                ctx.set(_table72, _key73, _values74[2]);
                                ctx.set(_table70, _key71, _values74[1]);
                                ctx.set(_table68, _key69, _values74[0]);
                            }
                        }
                    }
                }
                writeOverrides_3625_136(ctx, Row{ch_2907, states_2908, poses_2863, over_2864, positions_2902}, sqrt_22);
            }
        }
        if ((partial_2872).truth()) {
            if (((moved_2905).truth() && (ctx.get(p_2862, Value{"offsetRows"})).truth())) {
                call(ctx, { stripFrames_765->value, Row{p_2862, poses_2863, over_2864} });
            }
            {
                const Value _table76 = ctx.get(p_2862, Value{"order"});
                for (int _index77 = 1;; ++_index77) {
                    const Value _entry75 = ctx.get(_table76, Value{_index77});
                    if (_entry75.isNil()) break;
                    Value n_2913 = Value{_index77};
                    Value ch_2914 = _entry75;
                    Value states_2915 = ctx.get(ctx.get(p_2862, Value{"chains"}), n_2913);
                    {
                        double _index78 = (([&] { const Value _operand81 = ([&] { const Value _operand82 = ctx.get(ch_2914, Value{"root_swing"}); return _operand82.truth() ? Value{1.0} : _operand82; }()); return !_operand81.truth() ? Value{2.0} : _operand81; }())).number();
                        const double _limit79 = static_cast<double>(ctx.length(states_2915));
                        for (; _index78 <= _limit79; ++_index78) {
                            Value i_2916 = Value{_index78};
                            Value k_2917 = ctx.get(states_2915, i_2916);
                            {
                                const Value _table83 = k_2917;
                                const Value _key84 = Value{1.0};
                                const Value _table85 = k_2917;
                                const Value _key86 = Value{2.0};
                                const Value _table87 = k_2917;
                                const Value _key88 = Value{3.0};
                                const auto _values89 = Row{ctx.get(k_2917, Value{"savedX"}), ctx.get(k_2917, Value{"savedY"}), ctx.get(k_2917, Value{"savedZ"})};
                                ctx.set(_table87, _key88, _values89[2]);
                                ctx.set(_table85, _key86, _values89[1]);
                                ctx.set(_table83, _key84, _values89[0]);
                            }
                        }
                    }
                }
            }
        }
    }
    if (!((positions_2902).truth())) {
        call(ctx, { stripFrames_765->value, Row{p_2862, poses_2863, over_2864} });
    }
    rememberDynamic_2163_94(ctx, Row{p_2862, over_2864}, dynamicEndpoints_1040, sqrt_22, atan2_2, min_24, max_23, abs_25);
    return {};
}

// IAS reference, line 4473
Row componentSignature_4473_159(Context& ctx, const Row& args) {
    Value g_2919 = args[0];
    Value names_2920 = args[1];
    if ((((!((ctx.get(g_2919, Value{"stream"})).truth()) || (ctx.get(g_2919, Value{"dynamic"})).truth()) || (ctx.get(g_2919, Value{"live"})).truth()) || (Value{static_cast<double>(ctx.length(ctx.get(g_2919, Value{"links"})))} == Value{0.0}))) {
        return Row{};
    }
    const auto _values1 = Row{ctx.table(), ctx.table(), ctx.table(), ctx.table()};
    auto* chains_2921 = ctx.cell(_values1[0]);
    Value order_2922 = _values1[1];
    auto* index_2923 = ctx.cell(_values1[2]);
    Value signature_2924 = _values1[3];
    {
        const Value _table3 = ctx.get(g_2919, Value{"links"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __2927 = Value{_index4};
            Value row_2928 = _entry2;
            if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(ctx.get(row_2928, Value{"source"}), Value{6.0})))})) {
                return Row{};
            }
            include_4476_160(ctx, Row{ctx.get(row_2928, Value{"a"})}, index_2923, chains_2921);
            include_4476_160(ctx, Row{ctx.get(row_2928, Value{"b"})}, index_2923, chains_2921);
        }
    }
    {
        const Value _table6 = ctx.get(g_2919, Value{"chains"});
        for (int _index7 = 1;; ++_index7) {
            const Value _entry5 = ctx.get(_table6, Value{_index7});
            if (_entry5.isNil()) break;
            Value n_2929 = Value{_index7};
            Value states_2930 = _entry5;
            if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(states_2930, Value{"groups"})))})) {
                return Row{};
            }
            include_4476_160(ctx, Row{states_2930}, index_2923, chains_2921);
            put(ctx, { order_2922, ctx.get(index_2923->value, states_2930), ctx.get(ctx.get(g_2919, Value{"order"}), n_2929) });
        }
    }
    const auto _values8 = Row{ctx.table(), ctx.table()};
    Value particles_2931 = _values8[0];
    Value writable_2932 = _values8[1];
    {
        const Value _table10 = chains_2921->value;
        for (int _index11 = 1;; ++_index11) {
            const Value _entry9 = ctx.get(_table10, Value{_index11});
            if (_entry9.isNil()) break;
            Value n_2933 = Value{_index11};
            Value states_2934 = _entry9;
            {
                double _index12 = 1.0;
                const double _limit13 = static_cast<double>(ctx.length(states_2934));
                for (; _index12 <= _limit13; ++_index12) {
                    Value i_2935 = Value{_index12};
                    Value name_2936 = ctx.get(names_2920, ctx.get(ctx.get(states_2934, i_2935), Value{"node"}));
                    if (!((name_2936).truth())) {
                        return Row{};
                    }
                    put(ctx, { signature_2924, Value{(static_cast<double>(ctx.length(signature_2924)) + 1.0)}, concat(ctx, { Value{static_cast<double>(ctx.length(name_2936))}, concat(ctx, { Value{"/"}, name_2936 }) }) });
                    put(ctx, { particles_2931, Value{(static_cast<double>(ctx.length(particles_2931)) + 1.0)}, ctx.get(states_2934, i_2935) });
                    put(ctx, { writable_2932, Value{static_cast<double>(ctx.length(particles_2931))}, ([&] { const Value _operand15 = Value{(Value{1.0} < i_2935)}; return !_operand15.truth() ? ctx.get(ctx.get(order_2922, n_2933), Value{"root_swing"}) : _operand15; }()) });
                }
            }
            put(ctx, { signature_2924, Value{(static_cast<double>(ctx.length(signature_2924)) + 1.0)}, Value{";"} });
        }
    }
    {
        const Value _table17 = ctx.get(g_2919, Value{"links"});
        for (int _index18 = 1;; ++_index18) {
            const Value _entry16 = ctx.get(_table17, Value{_index18});
            if (_entry16.isNil()) break;
            Value __2937 = Value{_index18};
            Value row_2938 = _entry16;
            put(ctx, { signature_2924, Value{(static_cast<double>(ctx.length(signature_2924)) + 1.0)}, concat(ctx, { ctx.get(index_2923->value, ctx.get(row_2938, Value{"a"})), concat(ctx, { Value{"/"}, concat(ctx, { ctx.get(index_2923->value, ctx.get(row_2938, Value{"b"})), Value{";"} }) }) }) });
        }
    }
    {
        const Value _table19 = g_2919;
        const Value _key20 = Value{"snapshotChains"};
        const Value _table21 = g_2919;
        const Value _key22 = Value{"snapshotOrder"};
        const auto _values23 = Row{chains_2921->value, order_2922};
        ctx.set(_table21, _key22, _values23[1]);
        ctx.set(_table19, _key20, _values23[0]);
    }
    {
        const Value _table24 = g_2919;
        const Value _key25 = Value{"particles"};
        const Value _table26 = g_2919;
        const Value _key27 = Value{"writable"};
        const auto _values28 = Row{particles_2931, writable_2932};
        ctx.set(_table26, _key27, _values28[1]);
        ctx.set(_table24, _key25, _values28[0]);
    }
    return call(ctx, { ctx.get(ctx.global("table"), Value{"concat"}), Row{signature_2924} });
}

// IAS reference, line 4476
Row include_4476_160(Context& ctx, const Row& args, Cell* index_2923, Cell* chains_2921) {
    Value states_2926 = args[0];
    if (!((ctx.get(index_2923->value, states_2926)).truth())) {
        put(ctx, { chains_2921->value, Value{(static_cast<double>(ctx.length(chains_2921->value)) + 1.0)}, states_2926 });
        put(ctx, { index_2923->value, states_2926, Value{static_cast<double>(ctx.length(chains_2921->value))} });
    }
    return {};
}

// IAS reference, line 4512
Row equalSettings_4512_161(Context& ctx, const Row& args) {
    Value a_2940 = args[0];
    Value b_2941 = args[1];
    Value omit_2942 = args[2];
    if ((a_2940 == b_2941)) {
        return Row{Value{true}};
    }
    if (((call(ctx, { ctx.global("type"), Row{a_2940} })[0] != Value{"table"}) || (call(ctx, { ctx.global("type"), Row{b_2941} })[0] != Value{"table"}))) {
        return Row{Value{false}};
    }
    for (const auto& _entry1 : ctx.pairs(a_2940)) {
        Value k_2943 = _entry1.first;
        Value v_2944 = _entry1.second;
        if (((k_2943 != omit_2942) && !((equalSettings_4512_161(ctx, Row{v_2944, ctx.get(b_2941, k_2943)})[0]).truth()))) {
            return Row{Value{false}};
        }
    }
    for (const auto& _entry2 : ctx.pairs(b_2941)) {
        Value k_2945 = _entry2.first;
        if (((k_2945 != omit_2942) && (ctx.get(a_2940, k_2945) == Value{}))) {
            return Row{Value{false}};
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 4524
Row equalProgram_4524_162(Context& ctx, const Row& args) {
    Value a_2947 = args[0];
    Value b_2948 = args[1];
    if (((ctx.get(a_2947, Value{"direct"}) != ctx.get(b_2948, Value{"direct"})) || (ctx.get(a_2947, Value{"display"}) != ctx.get(b_2948, Value{"display"})))) {
        return Row{Value{false}};
    }
    if ((((ctx.get(a_2947, Value{"linkSchedule"}) != ctx.get(b_2948, Value{"linkSchedule"})) || (ctx.get(a_2947, Value{"guided"}) != ctx.get(b_2948, Value{"guided"}))) || (ctx.get(a_2947, Value{"fixed"}) != ctx.get(b_2948, Value{"fixed"})))) {
        return Row{Value{false}};
    }
    {
        const Value _table2 = ctx.get(a_2947, Value{"snapshotOrder"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value n_2949 = Value{_index3};
            Value ch_2950 = _entry1;
            Value other_2951 = ctx.get(ctx.get(b_2948, Value{"snapshotOrder"}), n_2949);
            if ((Value{(ctx.get(ctx.get(ctx.get(a_2947, Value{"snapshotChains"}), n_2949), Value{"garmentFrames"}) != Value{})} != Value{(ctx.get(ctx.get(ctx.get(b_2948, Value{"snapshotChains"}), n_2949), Value{"garmentFrames"}) != Value{})})) {
                return Row{Value{false}};
            }
            if (!((equalSettings_4512_161(ctx, Row{ch_2950, other_2951, Value{"j"}})[0]).truth())) {
                return Row{Value{false}};
            }
            {
                const Value _table5 = ctx.get(ch_2950, Value{"j"});
                for (int _index6 = 1;; ++_index6) {
                    const Value _entry4 = ctx.get(_table5, Value{_index6});
                    if (_entry4.isNil()) break;
                    Value i_2952 = Value{_index6};
                    Value j_2953 = _entry4;
                    if (!((equalSettings_4512_161(ctx, Row{j_2953, ctx.get(ctx.get(other_2951, Value{"j"}), i_2952), Value{1.0}})[0]).truth())) {
                        return Row{Value{false}};
                    }
                }
            }
        }
    }
    {
        const Value _table8 = ctx.get(a_2947, Value{"links"});
        for (int _index9 = 1;; ++_index9) {
            const Value _entry7 = ctx.get(_table8, Value{_index9});
            if (_entry7.isNil()) break;
            Value n_2954 = Value{_index9};
            Value row_2955 = _entry7;
            const auto _values10 = Row{ctx.get(row_2955, Value{"source"}), ctx.get(ctx.get(ctx.get(b_2948, Value{"links"}), n_2954), Value{"source"})};
            Value x_2956 = _values10[0];
            Value y_2957 = _values10[1];
            {
                double _index11 = 3.0;
                const double _limit12 = 5.0;
                for (; _index11 <= _limit12; ++_index11) {
                    Value i_2958 = Value{_index11};
                    if ((ctx.get(x_2956, i_2958) != ctx.get(y_2957, i_2958))) {
                        return Row{Value{false}};
                    }
                }
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 4545
Row priorSample_4545_163(Context& ctx, const Row& args) {
    Value g_2960 = args[0];
    Value tick_2961 = args[1];
    Value samples_2962 = ([&] { const Value _operand1 = ctx.get(g_2960, Value{"prior"}); return !_operand1.truth() ? ctx.table() : _operand1; }());
    put(ctx, { g_2960, Value{"prior"}, samples_2962 });
    Value prior_2963 = ([&] { const Value _operand2 = ctx.get(samples_2962, tick_2961); return !_operand2.truth() ? ctx.table() : _operand2; }());
    put(ctx, { samples_2962, tick_2961, prior_2963 });
    if ((ctx.global("IASPalComponentKernels")).truth()) {
        call(ctx, { ctx.get(ctx.global("IASPalComponentKernels"), Value{"priorSample"}), Row{ctx.get(g_2960, Value{"particles"}), prior_2963, ctx.get(g_2960, Value{"display"})} });
        return Row{prior_2963};
    }
    const auto _values3 = Row{ctx.get(g_2960, Value{"particles"}), ctx.get(g_2960, Value{"display"}), Value{0.0}};
    Value particles_2964 = _values3[0];
    Value display_2965 = _values3[1];
    Value n_2966 = _values3[2];
    {
        double _index4 = 1.0;
        const double _limit5 = static_cast<double>(ctx.length(particles_2964));
        for (; _index4 <= _limit5; ++_index4) {
            Value i_2967 = Value{_index4};
            Value k_2968 = ctx.get(particles_2964, i_2967);
            {
                const Value _table7 = prior_2963;
                const Value _key8 = Value{((n_2966).number() + 1.0)};
                const Value _table9 = prior_2963;
                const Value _key10 = Value{((n_2966).number() + 2.0)};
                const Value _table11 = prior_2963;
                const Value _key12 = Value{((n_2966).number() + 3.0)};
                const auto _values13 = Row{ctx.get(k_2968, Value{1.0}), ctx.get(k_2968, Value{2.0}), ctx.get(k_2968, Value{3.0})};
                ctx.set(_table11, _key12, _values13[2]);
                ctx.set(_table9, _key10, _values13[1]);
                ctx.set(_table7, _key8, _values13[0]);
            }
            if ((display_2965).truth()) {
                {
                    const Value _table14 = prior_2963;
                    const Value _key15 = Value{((n_2966).number() + 4.0)};
                    const Value _table16 = prior_2963;
                    const Value _key17 = Value{((n_2966).number() + 5.0)};
                    const Value _table18 = prior_2963;
                    const Value _key19 = Value{((n_2966).number() + 6.0)};
                    const auto _values20 = Row{ctx.get(k_2968, Value{"requestX"}), ctx.get(k_2968, Value{"requestY"}), ctx.get(k_2968, Value{"requestZ"})};
                    ctx.set(_table18, _key19, _values20[2]);
                    ctx.set(_table16, _key17, _values20[1]);
                    ctx.set(_table14, _key15, _values20[0]);
                }
                n_2966 = Value{((n_2966).number() + 6.0)};
            }
            else {
                {
                    const Value _table21 = prior_2963;
                    const Value _key22 = Value{((n_2966).number() + 4.0)};
                    const Value _table23 = prior_2963;
                    const Value _key24 = Value{((n_2966).number() + 5.0)};
                    const Value _table25 = prior_2963;
                    const Value _key26 = Value{((n_2966).number() + 6.0)};
                    const auto _values27 = Row{ctx.get(k_2968, Value{7.0}), ctx.get(k_2968, Value{8.0}), ctx.get(k_2968, Value{9.0})};
                    ctx.set(_table25, _key26, _values27[2]);
                    ctx.set(_table23, _key24, _values27[1]);
                    ctx.set(_table21, _key22, _values27[0]);
                }
                {
                    const Value _table28 = prior_2963;
                    const Value _key29 = Value{((n_2966).number() + 7.0)};
                    const Value _table30 = prior_2963;
                    const Value _key31 = Value{((n_2966).number() + 8.0)};
                    const Value _table32 = prior_2963;
                    const Value _key33 = Value{((n_2966).number() + 9.0)};
                    const auto _values34 = Row{ctx.get(k_2968, Value{"vx"}), ctx.get(k_2968, Value{"vy"}), ctx.get(k_2968, Value{"vz"})};
                    ctx.set(_table32, _key33, _values34[2]);
                    ctx.set(_table30, _key31, _values34[1]);
                    ctx.set(_table28, _key29, _values34[0]);
                }
                n_2966 = Value{((n_2966).number() + 9.0)};
            }
        }
    }
    return Row{prior_2963};
}

// IAS reference, line 4570
Row sameFrames_4570_164(Context& ctx, const Row& args) {
    Value g_2970 = args[0];
    Value targets_2971 = args[1];
    Value over_2972 = args[2];
    Value entry_2973 = args[3];
    if ((ctx.get(entry_2973, Value{"rounds"}) != ctx.get(g_2970, Value{"frameRounds"}))) {
        return Row{Value{false}};
    }
    Value peer_2974 = ctx.get(entry_2973, Value{"group"});
    if ((ctx.get(g_2970, Value{"peer"}) != ctx.get(peer_2974, Value{"programId"}))) {
        if (!((equalProgram_4524_162(ctx, Row{g_2970, peer_2974})[0]).truth())) {
            return Row{Value{false}};
        }
        put(ctx, { g_2970, Value{"peer"}, ctx.get(peer_2974, Value{"programId"}) });
    }
    Value prior_2975 = ctx.get(entry_2973, Value{"prior"});
    if (((ctx.get(g_2970, Value{"history"})).truth() && (ctx.get(g_2970, Value{"history"}) == ctx.get(entry_2973, Value{"before"})))) {
        prior_2975 = Value{};
    }
    if ((ctx.global("IASPalComponentKernels")).truth()) {
        return call(ctx, { ctx.get(ctx.global("IASPalComponentKernels"), Value{"sameFrames"}), Row{ctx.get(g_2970, Value{"particles"}), ctx.get(entry_2973, Value{"particles"}), targets_2971, ctx.get(entry_2973, Value{"targets"}), over_2972, prior_2975, ctx.get(g_2970, Value{"display"})} });
    }
    const auto _values1 = Row{ctx.get(g_2970, Value{"particles"}), ctx.get(entry_2973, Value{"particles"}), ctx.get(entry_2973, Value{"targets"})};
    Value particles_2976 = _values1[0];
    Value other_2977 = _values1[1];
    Value frames_2978 = _values1[2];
    const auto _values2 = Row{ctx.get(g_2970, Value{"display"}), Value{0.0}};
    Value display_2979 = _values2[0];
    Value offset_2980 = _values2[1];
    {
        double _index3 = 1.0;
        const double _limit4 = static_cast<double>(ctx.length(particles_2976));
        for (; _index3 <= _limit4; ++_index3) {
            Value i_2981 = Value{_index3};
            const auto _values6 = Row{ctx.get(particles_2976, i_2981), ctx.get(other_2977, i_2981)};
            Value k_2982 = _values6[0];
            Value state_2983 = _values6[1];
            if ((prior_2975).truth()) {
                if ((((ctx.get(k_2982, Value{1.0}) != ctx.get(prior_2975, Value{((offset_2980).number() + 1.0)})) || (ctx.get(k_2982, Value{2.0}) != ctx.get(prior_2975, Value{((offset_2980).number() + 2.0)}))) || (ctx.get(k_2982, Value{3.0}) != ctx.get(prior_2975, Value{((offset_2980).number() + 3.0)})))) {
                    return Row{Value{false}};
                }
                if ((display_2979).truth()) {
                    if ((((ctx.get(k_2982, Value{"requestX"}) != ctx.get(prior_2975, Value{((offset_2980).number() + 4.0)})) || (ctx.get(k_2982, Value{"requestY"}) != ctx.get(prior_2975, Value{((offset_2980).number() + 5.0)}))) || (ctx.get(k_2982, Value{"requestZ"}) != ctx.get(prior_2975, Value{((offset_2980).number() + 6.0)})))) {
                        return Row{Value{false}};
                    }
                    offset_2980 = Value{((offset_2980).number() + 6.0)};
                }
                else {
                    if (((((((ctx.get(k_2982, Value{7.0}) != ctx.get(prior_2975, Value{((offset_2980).number() + 4.0)})) || (ctx.get(k_2982, Value{8.0}) != ctx.get(prior_2975, Value{((offset_2980).number() + 5.0)}))) || (ctx.get(k_2982, Value{9.0}) != ctx.get(prior_2975, Value{((offset_2980).number() + 6.0)}))) || (ctx.get(k_2982, Value{"vx"}) != ctx.get(prior_2975, Value{((offset_2980).number() + 7.0)}))) || (ctx.get(k_2982, Value{"vy"}) != ctx.get(prior_2975, Value{((offset_2980).number() + 8.0)}))) || (ctx.get(k_2982, Value{"vz"}) != ctx.get(prior_2975, Value{((offset_2980).number() + 9.0)})))) {
                        return Row{Value{false}};
                    }
                    offset_2980 = Value{((offset_2980).number() + 9.0)};
                }
            }
            const auto _values7 = Row{ctx.get(targets_2971, ctx.get(k_2982, Value{"node"})), ctx.get(frames_2978, ctx.get(state_2983, Value{"node"}))};
            Value a_2984 = _values7[0];
            Value b_2985 = _values7[1];
            if (((a_2984 != b_2985) && (((((((ctx.get(a_2984, Value{1.0}) != ctx.get(b_2985, Value{1.0})) || (ctx.get(a_2984, Value{2.0}) != ctx.get(b_2985, Value{2.0}))) || (ctx.get(a_2984, Value{3.0}) != ctx.get(b_2985, Value{3.0}))) || (ctx.get(a_2984, Value{4.0}) != ctx.get(b_2985, Value{4.0}))) || (ctx.get(a_2984, Value{5.0}) != ctx.get(b_2985, Value{5.0}))) || (ctx.get(a_2984, Value{6.0}) != ctx.get(b_2985, Value{6.0}))) || (ctx.get(a_2984, Value{7.0}) != ctx.get(b_2985, Value{7.0}))))) {
                return Row{Value{false}};
            }
            if ((display_2979).truth()) {
                Value request_2986 = ([&] { const Value _operand8 = ctx.get(over_2972, ctx.get(k_2982, Value{"node"})); return !_operand8.truth() ? a_2984 : _operand8; }());
                if ((((ctx.get(request_2986, Value{1.0}) != ctx.get(state_2983, Value{"requestX"})) || (ctx.get(request_2986, Value{2.0}) != ctx.get(state_2983, Value{"requestY"}))) || (ctx.get(request_2986, Value{3.0}) != ctx.get(state_2983, Value{"requestZ"})))) {
                    return Row{Value{false}};
                }
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 4616
Row adoptComponent_4616_165(Context& ctx, const Row& args) {
    Value g_2988 = args[0];
    Value over_2989 = args[1];
    Value entry_2990 = args[2];
    if ((ctx.global("IASPalComponentKernels")).truth()) {
        return call(ctx, { ctx.get(ctx.global("IASPalComponentKernels"), Value{"adoptComponent"}), Row{ctx.get(g_2988, Value{"particles"}), ctx.get(entry_2990, Value{"particles"}), ctx.get(g_2988, Value{"writable"}), over_2989, ctx.get(entry_2990, Value{"over"}), ctx.get(g_2988, Value{"display"})} });
    }
    const auto _values1 = Row{ctx.get(g_2988, Value{"particles"}), ctx.get(entry_2990, Value{"particles"}), ctx.get(entry_2990, Value{"over"})};
    Value particles_2991 = _values1[0];
    Value other_2992 = _values1[1];
    Value outputs_2993 = _values1[2];
    const auto _values2 = Row{ctx.get(g_2988, Value{"writable"}), ctx.get(g_2988, Value{"display"})};
    Value writable_2994 = _values2[0];
    Value display_2995 = _values2[1];
    {
        double _index3 = 1.0;
        const double _limit4 = static_cast<double>(ctx.length(particles_2991));
        for (; _index3 <= _limit4; ++_index3) {
            Value i_2996 = Value{_index3};
            const auto _values6 = Row{ctx.get(particles_2991, i_2996), ctx.get(other_2992, i_2996)};
            Value k_2997 = _values6[0];
            Value src_2998 = _values6[1];
            {
                const Value _table7 = k_2997;
                const Value _key8 = Value{1.0};
                const Value _table9 = k_2997;
                const Value _key10 = Value{2.0};
                const Value _table11 = k_2997;
                const Value _key12 = Value{3.0};
                const auto _values13 = Row{ctx.get(src_2998, Value{1.0}), ctx.get(src_2998, Value{2.0}), ctx.get(src_2998, Value{3.0})};
                ctx.set(_table11, _key12, _values13[2]);
                ctx.set(_table9, _key10, _values13[1]);
                ctx.set(_table7, _key8, _values13[0]);
            }
            if ((display_2995).truth()) {
                {
                    const Value _table14 = k_2997;
                    const Value _key15 = Value{"requestX"};
                    const Value _table16 = k_2997;
                    const Value _key17 = Value{"requestY"};
                    const Value _table18 = k_2997;
                    const Value _key19 = Value{"requestZ"};
                    const auto _values20 = Row{ctx.get(src_2998, Value{"requestX"}), ctx.get(src_2998, Value{"requestY"}), ctx.get(src_2998, Value{"requestZ"})};
                    ctx.set(_table18, _key19, _values20[2]);
                    ctx.set(_table16, _key17, _values20[1]);
                    ctx.set(_table14, _key15, _values20[0]);
                }
            }
            else {
                {
                    const Value _table21 = k_2997;
                    const Value _key22 = Value{7.0};
                    const Value _table23 = k_2997;
                    const Value _key24 = Value{8.0};
                    const Value _table25 = k_2997;
                    const Value _key26 = Value{9.0};
                    const auto _values27 = Row{ctx.get(src_2998, Value{7.0}), ctx.get(src_2998, Value{8.0}), ctx.get(src_2998, Value{9.0})};
                    ctx.set(_table25, _key26, _values27[2]);
                    ctx.set(_table23, _key24, _values27[1]);
                    ctx.set(_table21, _key22, _values27[0]);
                }
                {
                    const Value _table28 = k_2997;
                    const Value _key29 = Value{"vx"};
                    const Value _table30 = k_2997;
                    const Value _key31 = Value{"vy"};
                    const Value _table32 = k_2997;
                    const Value _key33 = Value{"vz"};
                    const auto _values34 = Row{ctx.get(src_2998, Value{"vx"}), ctx.get(src_2998, Value{"vy"}), ctx.get(src_2998, Value{"vz"})};
                    ctx.set(_table32, _key33, _values34[2]);
                    ctx.set(_table30, _key31, _values34[1]);
                    ctx.set(_table28, _key29, _values34[0]);
                }
            }
            if ((((over_2989).truth() && (outputs_2993).truth()) && (ctx.get(writable_2994, i_2996)).truth())) {
                const auto _values35 = Row{ctx.get(over_2989, ctx.get(k_2997, Value{"node"})), ctx.get(outputs_2993, ctx.get(src_2998, Value{"node"}))};
                Value dst_2999 = _values35[0];
                Value out_3000 = _values35[1];
                {
                    const Value _table36 = dst_2999;
                    const Value _key37 = Value{1.0};
                    const Value _table38 = dst_2999;
                    const Value _key39 = Value{2.0};
                    const Value _table40 = dst_2999;
                    const Value _key41 = Value{3.0};
                    const auto _values42 = Row{ctx.get(out_3000, Value{1.0}), ctx.get(out_3000, Value{2.0}), ctx.get(out_3000, Value{3.0})};
                    ctx.set(_table40, _key41, _values42[2]);
                    ctx.set(_table38, _key39, _values42[1]);
                    ctx.set(_table36, _key37, _values42[0]);
                }
                {
                    const Value _table43 = dst_2999;
                    const Value _key44 = Value{4.0};
                    const Value _table45 = dst_2999;
                    const Value _key46 = Value{5.0};
                    const Value _table47 = dst_2999;
                    const Value _key48 = Value{6.0};
                    const Value _table49 = dst_2999;
                    const Value _key50 = Value{7.0};
                    const auto _values51 = Row{ctx.get(out_3000, Value{4.0}), ctx.get(out_3000, Value{5.0}), ctx.get(out_3000, Value{6.0}), ctx.get(out_3000, Value{7.0})};
                    ctx.set(_table49, _key50, _values51[3]);
                    ctx.set(_table47, _key48, _values51[2]);
                    ctx.set(_table45, _key46, _values51[1]);
                    ctx.set(_table43, _key44, _values51[0]);
                }
            }
        }
    }
    return {};
}

// IAS reference, line 4642
Row outputMap_4642_166(Context& ctx, const Row& args) {
    Value p_3002 = args[0];
    Value g_3003 = args[1];
    if (((!((ctx.get(p_3002, Value{"allStream"})).truth()) || (Value{static_cast<double>(ctx.length(ctx.get(g_3003, Value{"chains"})))} != Value{static_cast<double>(ctx.length(ctx.get(p_3002, Value{"chains"})))})) || (ctx.get(ctx.get(p_3002, Value{"def"}), Value{"nested"})).truth())) {
        return Row{};
    }
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value parents_3004 = _values1[0];
    Value indices_3005 = _values1[1];
    {
        const Value _table3 = ctx.get(ctx.get(p_3002, Value{"def"}), Value{"localBones"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __3006 = Value{_index4};
            Value b_3007 = _entry2;
            if ((ctx.get(b_3007, Value{7.0})).truth()) {
                return Row{};
            }
            put(ctx, { parents_3004, ctx.get(b_3007, Value{1.0}), ctx.get(b_3007, Value{2.0}) });
        }
    }
    Value count_3008 = Value{0.0};
    {
        const Value _table6 = ctx.get(g_3003, Value{"order"});
        for (int _index7 = 1;; ++_index7) {
            const Value _entry5 = ctx.get(_table6, Value{_index7});
            if (_entry5.isNil()) break;
            Value __3009 = Value{_index7};
            Value ch_3010 = _entry5;
            if (((ctx.get(ch_3010, Value{"attach"})).truth() || (ctx.get(ch_3010, Value{"root_swing"})).truth())) {
                return Row{};
            }
            {
                double _index8 = 2.0;
                const double _limit9 = static_cast<double>(ctx.length(ctx.get(ch_3010, Value{"j"})));
                for (; _index8 <= _limit9; ++_index8) {
                    Value i_3011 = Value{_index8};
                    if ((ctx.get(parents_3004, ctx.get(ctx.get(ctx.get(ctx.get(ch_3010, Value{"j"}), i_3011), Value{1.0}), Value{1.0})) != ctx.get(ctx.get(ctx.get(ctx.get(ch_3010, Value{"j"}), Value{((i_3011).number() - 1.0)}), Value{1.0}), Value{1.0}))) {
                        return Row{};
                    }
                    count_3008 = Value{((count_3008).number() + 1.0)};
                }
            }
        }
    }
    if ((count_3008 != Value{static_cast<double>(ctx.length(ctx.get(ctx.get(p_3002, Value{"def"}), Value{"localBones"})))})) {
        return Row{};
    }
    {
        const Value _table12 = ctx.get(g_3003, Value{"particles"});
        for (int _index13 = 1;; ++_index13) {
            const Value _entry11 = ctx.get(_table12, Value{_index13});
            if (_entry11.isNil()) break;
            Value i_3012 = Value{_index13};
            Value state_3013 = _entry11;
            if ((ctx.get(ctx.get(g_3003, Value{"writable"}), i_3012)).truth()) {
                put(ctx, { indices_3005, ctx.get(state_3013, Value{"node"}), i_3012 });
            }
        }
    }
    return Row{indices_3005};
}

// IAS reference, line 4665
Row borrowComponents_4665_167(Context& ctx, const Row& args, Cell* generation_3014) {
    Value p_3016 = args[0];
    Value targets_3017 = args[1];
    Value over_3018 = args[2];
    Value reset_3019 = args[3];
    Value bucket_3020 = ctx.get(p_3016, Value{"bucket"});
    if (((bucket_3020).truth() && !((ctx.get(p_3016, Value{"borrowable"})).truth()))) {
        Value names_3021 = ctx.table();
        {
            const Value _table2 = ([&] { const Value _operand4 = ctx.get(ctx.get(p_3016, Value{"def"}), Value{"guards"}); return !_operand4.truth() ? ctx.table() : _operand4; }());
            for (int _index3 = 1;; ++_index3) {
                const Value _entry1 = ctx.get(_table2, Value{_index3});
                if (_entry1.isNil()) break;
                Value __3022 = Value{_index3};
                Value row_3023 = _entry1;
                put(ctx, { names_3021, ctx.get(row_3023, Value{1.0}), ctx.get(row_3023, Value{2.0}) });
            }
        }
        {
            const Value _table6 = ctx.get(ctx.get(p_3016, Value{"def"}), Value{"localBones"});
            for (int _index7 = 1;; ++_index7) {
                const Value _entry5 = ctx.get(_table6, Value{_index7});
                if (_entry5.isNil()) break;
                Value __3024 = Value{_index7};
                Value b_3025 = _entry5;
                put(ctx, { names_3021, ctx.get(b_3025, Value{1.0}), ctx.get(b_3025, Value{6.0}) });
            }
        }
        put(ctx, { p_3016, Value{"borrowable"}, ctx.table() });
        {
            const Value _table9 = ctx.get(p_3016, Value{"schedules"});
            for (int _index10 = 1;; ++_index10) {
                const Value _entry8 = ctx.get(_table9, Value{_index10});
                if (_entry8.isNil()) break;
                Value __3026 = Value{_index10};
                Value g_3027 = _entry8;
                put(ctx, { g_3027, Value{"signature"}, componentSignature_4473_159(ctx, Row{g_3027, names_3021})[0] });
                if ((ctx.get(g_3027, Value{"signature"})).truth()) {
                    put(ctx, { g_3027, Value{"programId"}, ctx.table() });
                    put(ctx, { g_3027, Value{"fixed"}, ([&] { const Value _operand11 = ctx.get(ctx.get(p_3016, Value{"def"}), Value{"fixed_dt"}); return !_operand11.truth() ? Value{(1.0 / 60.0)} : _operand11; }()) });
                    put(ctx, { ctx.get(p_3016, Value{"borrowable"}), Value{(static_cast<double>(ctx.length(ctx.get(p_3016, Value{"borrowable"}))) + 1.0)}, g_3027 });
                    if ((((Value{static_cast<double>(ctx.length(ctx.get(p_3016, Value{"schedules"})))} == Value{1.0}) && (ctx.get(p_3016, Value{"allStream"})).truth()) && (Value{static_cast<double>(ctx.length(ctx.get(g_3027, Value{"chains"})))} == Value{static_cast<double>(ctx.length(ctx.get(p_3016, Value{"chains"})))}))) {
                        put(ctx, { p_3016, Value{"whole"}, g_3027 });
                        if ((ctx.get(p_3016, Value{"display"})).truth()) {
                            put(ctx, { g_3027, Value{"outputMap"}, outputMap_4642_166(ctx, Row{p_3016, g_3027})[0] });
                        }
                    }
                }
            }
        }
    }
    put(ctx, { p_3016, Value{"bucket"}, Value{} });
    if (!((ctx.get(p_3016, Value{"borrowable"})).truth())) {
        return Row{};
    }
    {
        const Value _table13 = ctx.get(p_3016, Value{"borrowable"});
        for (int _index14 = 1;; ++_index14) {
            const Value _entry12 = ctx.get(_table13, Value{_index14});
            if (_entry12.isNil()) break;
            Value __3028 = Value{_index14};
            Value g_3029 = _entry12;
            put(ctx, { g_3029, Value{"frameRounds"}, ctx.get(p_3016, Value{"frameRounds"}) });
            Value before_3030 = ctx.get(g_3029, Value{"history"});
            Value entry_3031 = ([&] { const Value _operand15 = bucket_3020; return _operand15.truth() ? ctx.get(bucket_3020, ctx.get(g_3029, Value{"signature"})) : _operand15; }());
            {
                const Value _table16 = g_3029;
                const Value _key17 = Value{"record"};
                const Value _table18 = g_3029;
                const Value _key19 = Value{"replay"};
                const auto _values20 = Row{Value{}, Value{}};
                ctx.set(_table18, _key19, _values20[1]);
                ctx.set(_table16, _key17, _values20[0]);
            }
            while ((entry_3031).truth()) {
                if ((sameFrames_4570_164(ctx, Row{g_3029, targets_3017, over_3018, entry_3031})[0]).truth()) {
                    break;
                }
                entry_3031 = ctx.get(bucket_3020, entry_3031);
            }
            Value reuse_3032 = Value{(entry_3031 != Value{})};
            if ((entry_3031).truth()) {
                adoptComponent_4616_165(ctx, Row{g_3029, over_3018, entry_3031});
                if ((((ctx.get(g_3029, Value{"outputMap"})).truth() && (ctx.get(ctx.get(entry_3031, Value{"group"}), Value{"outputMap"})).truth()) && !((reset_3019).truth()))) {
                    if ((ctx.get(ctx.get(entry_3031, Value{"group"}), Value{"published"}) == ctx.get(entry_3031, Value{"history"}))) {
                        put(ctx, { g_3029, Value{"replay"}, ctx.get(ctx.get(entry_3031, Value{"group"}), Value{"writes"}) });
                    }
                }
                put(ctx, { g_3029, Value{"history"}, ctx.get(entry_3031, Value{"history"}) });
            }
            else {
                put(ctx, { g_3029, Value{"history"}, Value{} });
                if ((bucket_3020).truth()) {
                    generation_3014->value = Value{((generation_3014->value).number() + 1.0)};
                    put(ctx, { g_3029, Value{"history"}, generation_3014->value });
                    Value tick_3033 = ([&] { const Value _operand21 = ctx.get(p_3016, Value{"saveTick"}); return !_operand21.truth() ? Value{0.0} : _operand21; }());
                    Value prior_3034 = ([&] { const Value _operand22 = Value{!((reset_3019).truth())}; return _operand22.truth() ? priorSample_4545_163(ctx, Row{g_3029, tick_3033})[0] : _operand22; }());
                    Value records_3035 = ([&] { const Value _operand23 = ctx.get(g_3029, Value{"records"}); return !_operand23.truth() ? ctx.table() : _operand23; }());
                    put(ctx, { g_3029, Value{"records"}, records_3035 });
                    Value record_3036 = ([&] { const Value _operand24 = ctx.get(records_3035, tick_3033); return !_operand24.truth() ? ([&] { auto _table25 = ctx.table(); put(ctx, { _table25, Value{"group"}, g_3029 }); return _table25; }()) : _operand24; }());
                    put(ctx, { records_3035, tick_3033, record_3036 });
                    {
                        const Value _table26 = record_3036;
                        const Value _key27 = Value{"particles"};
                        const Value _table28 = record_3036;
                        const Value _key29 = Value{"targets"};
                        const auto _values30 = Row{ctx.get(g_3029, Value{"particles"}), targets_3017};
                        ctx.set(_table28, _key29, _values30[1]);
                        ctx.set(_table26, _key27, _values30[0]);
                    }
                    put(ctx, { record_3036, Value{"over"}, ([&] { const Value _operand31 = ([&] { const Value _operand32 = ([&] { const Value _operand33 = reset_3019; return !_operand33.truth() ? ctx.get(g_3029, Value{"display"}) : _operand33; }()); return !_operand32.truth() ? Value{!((ctx.get(g_3029, Value{"direct"})).truth())} : _operand32; }()); return _operand31.truth() ? over_3018 : _operand31; }()) });
                    {
                        const Value _table34 = record_3036;
                        const Value _key35 = Value{"history"};
                        const Value _table36 = record_3036;
                        const Value _key37 = Value{"before"};
                        const auto _values38 = Row{generation_3014->value, before_3030};
                        ctx.set(_table36, _key37, _values38[1]);
                        ctx.set(_table34, _key35, _values38[0]);
                    }
                    {
                        const Value _table39 = record_3036;
                        const Value _key40 = Value{"bucket"};
                        const Value _table41 = record_3036;
                        const Value _key42 = Value{"rounds"};
                        const Value _table43 = record_3036;
                        const Value _key44 = Value{"prior"};
                        const auto _values45 = Row{bucket_3020, ctx.get(p_3016, Value{"frameRounds"}), prior_3034};
                        ctx.set(_table43, _key44, _values45[2]);
                        ctx.set(_table41, _key42, _values45[1]);
                        ctx.set(_table39, _key40, _values45[0]);
                    }
                    put(ctx, { g_3029, Value{"record"}, record_3036 });
                }
            }
            put(ctx, { g_3029, Value{"borrowed"}, reuse_3032 });
            {
                const Value _table47 = ctx.get(g_3029, Value{"chains"});
                for (int _index48 = 1;; ++_index48) {
                    const Value _entry46 = ctx.get(_table47, Value{_index48});
                    if (_entry46.isNil()) break;
                    Value __3037 = Value{_index48};
                    Value states_3038 = _entry46;
                    put(ctx, { states_3038, Value{"borrowed"}, reuse_3032 });
                }
            }
        }
    }
    return {};
}

// IAS reference, line 4728
Row saveComponent_4728_168(Context& ctx, const Row& args) {
    Value g_3040 = args[0];
    Value tick_3041 = args[1];
    Value record_3042 = ctx.get(g_3040, Value{"record"});
    if (!((record_3042).truth())) {
        return Row{};
    }
    put(ctx, { g_3040, Value{"record"}, Value{} });
    Value bucket_3043 = ctx.get(record_3042, Value{"bucket"});
    put(ctx, { record_3042, Value{"bucket"}, Value{} });
    put(ctx, { bucket_3043, record_3042, ctx.get(bucket_3043, ctx.get(g_3040, Value{"signature"})) });
    put(ctx, { bucket_3043, ctx.get(g_3040, Value{"signature"}), record_3042 });
    if (!((tick_3041).truth())) {
        return Row{};
    }
    Value pool_3044 = ([&] { const Value _operand1 = ctx.get(g_3040, Value{"pool"}); return !_operand1.truth() ? ctx.table() : _operand1; }());
    put(ctx, { g_3040, Value{"pool"}, pool_3044 });
    Value slot_3045 = ctx.get(pool_3044, tick_3041);
    if (!((slot_3045).truth())) {
        slot_3045 = ([&] { auto _table2 = ctx.table(); put(ctx, { _table2, Value{"particles"}, ctx.table() }); put(ctx, { _table2, Value{"targets"}, ctx.table() }); put(ctx, { _table2, Value{"over"}, ctx.table() }); return _table2; }());
        put(ctx, { pool_3044, tick_3041, slot_3045 });
        {
            const Value _table4 = ctx.get(g_3040, Value{"particles"});
            for (int _index5 = 1;; ++_index5) {
                const Value _entry3 = ctx.get(_table4, Value{_index5});
                if (_entry3.isNil()) break;
                Value i_3046 = Value{_index5};
                Value state_3047 = _entry3;
                put(ctx, { ctx.get(slot_3045, Value{"particles"}), i_3046, ([&] { auto _table6 = ctx.table(); put(ctx, { _table6, Value{"node"}, ctx.get(state_3047, Value{"node"}) }); return _table6; }()) });
                {
                    const Value _table7 = ctx.get(slot_3045, Value{"targets"});
                    const Value _key8 = ctx.get(state_3047, Value{"node"});
                    const Value _table9 = ctx.get(slot_3045, Value{"over"});
                    const Value _key10 = ctx.get(state_3047, Value{"node"});
                    const auto _values11 = Row{ctx.table(), ctx.table()};
                    ctx.set(_table9, _key10, _values11[1]);
                    ctx.set(_table7, _key8, _values11[0]);
                }
            }
        }
    }
    if ((ctx.global("IASPalComponentKernels")).truth()) {
        call(ctx, { ctx.get(ctx.global("IASPalComponentKernels"), Value{"saveComponent"}), Row{ctx.get(g_3040, Value{"particles"}), ctx.get(record_3042, Value{"targets"}), ctx.get(record_3042, Value{"over"}), ctx.get(slot_3045, Value{"particles"}), ctx.get(slot_3045, Value{"targets"}), ctx.get(slot_3045, Value{"over"})} });
        {
            const Value _table12 = record_3042;
            const Value _key13 = Value{"particles"};
            const Value _table14 = record_3042;
            const Value _key15 = Value{"targets"};
            const Value _table16 = record_3042;
            const Value _key17 = Value{"over"};
            const auto _values18 = Row{ctx.get(slot_3045, Value{"particles"}), ctx.get(slot_3045, Value{"targets"}), ([&] { const Value _operand19 = ctx.get(record_3042, Value{"over"}); return _operand19.truth() ? ctx.get(slot_3045, Value{"over"}) : _operand19; }())};
            ctx.set(_table16, _key17, _values18[2]);
            ctx.set(_table14, _key15, _values18[1]);
            ctx.set(_table12, _key13, _values18[0]);
        }
        return Row{};
    }
    {
        const Value _table21 = ctx.get(g_3040, Value{"particles"});
        for (int _index22 = 1;; ++_index22) {
            const Value _entry20 = ctx.get(_table21, Value{_index22});
            if (_entry20.isNil()) break;
            Value i_3048 = Value{_index22};
            Value state_3049 = _entry20;
            const auto _values23 = Row{ctx.get(state_3049, Value{"node"}), ctx.get(ctx.get(slot_3045, Value{"particles"}), i_3048)};
            Value id_3050 = _values23[0];
            Value k_3051 = _values23[1];
            {
                const Value _table24 = k_3051;
                const Value _key25 = Value{1.0};
                const Value _table26 = k_3051;
                const Value _key27 = Value{2.0};
                const Value _table28 = k_3051;
                const Value _key29 = Value{3.0};
                const auto _values30 = Row{ctx.get(state_3049, Value{1.0}), ctx.get(state_3049, Value{2.0}), ctx.get(state_3049, Value{3.0})};
                ctx.set(_table28, _key29, _values30[2]);
                ctx.set(_table26, _key27, _values30[1]);
                ctx.set(_table24, _key25, _values30[0]);
            }
            {
                const Value _table31 = k_3051;
                const Value _key32 = Value{7.0};
                const Value _table33 = k_3051;
                const Value _key34 = Value{8.0};
                const Value _table35 = k_3051;
                const Value _key36 = Value{9.0};
                const auto _values37 = Row{ctx.get(state_3049, Value{7.0}), ctx.get(state_3049, Value{8.0}), ctx.get(state_3049, Value{9.0})};
                ctx.set(_table35, _key36, _values37[2]);
                ctx.set(_table33, _key34, _values37[1]);
                ctx.set(_table31, _key32, _values37[0]);
            }
            {
                const Value _table38 = k_3051;
                const Value _key39 = Value{"vx"};
                const Value _table40 = k_3051;
                const Value _key41 = Value{"vy"};
                const Value _table42 = k_3051;
                const Value _key43 = Value{"vz"};
                const auto _values44 = Row{ctx.get(state_3049, Value{"vx"}), ctx.get(state_3049, Value{"vy"}), ctx.get(state_3049, Value{"vz"})};
                ctx.set(_table42, _key43, _values44[2]);
                ctx.set(_table40, _key41, _values44[1]);
                ctx.set(_table38, _key39, _values44[0]);
            }
            const auto _values45 = Row{ctx.get(ctx.get(slot_3045, Value{"targets"}), id_3050), ctx.get(ctx.get(record_3042, Value{"targets"}), id_3050)};
            Value target_3052 = _values45[0];
            Value src_3053 = _values45[1];
            const auto _values46 = Row{ctx.get(ctx.get(slot_3045, Value{"over"}), id_3050), ([&] { const Value _operand47 = ctx.get(record_3042, Value{"over"}); return _operand47.truth() ? ctx.get(ctx.get(record_3042, Value{"over"}), id_3050) : _operand47; }())};
            Value out_3054 = _values46[0];
            Value row_3055 = _values46[1];
            {
                double _index48 = 1.0;
                const double _limit49 = 7.0;
                for (; _index48 <= _limit49; ++_index48) {
                    Value j_3056 = Value{_index48};
                    put(ctx, { target_3052, j_3056, ctx.get(src_3053, j_3056) });
                }
            }
            if ((row_3055).truth()) {
                {
                    double _index51 = 1.0;
                    const double _limit52 = 7.0;
                    for (; _index51 <= _limit52; ++_index51) {
                        Value j_3057 = Value{_index51};
                        put(ctx, { out_3054, j_3057, ctx.get(row_3055, j_3057) });
                    }
                }
            }
        }
    }
    {
        const Value _table54 = record_3042;
        const Value _key55 = Value{"particles"};
        const Value _table56 = record_3042;
        const Value _key57 = Value{"targets"};
        const Value _table58 = record_3042;
        const Value _key59 = Value{"over"};
        const auto _values60 = Row{ctx.get(slot_3045, Value{"particles"}), ctx.get(slot_3045, Value{"targets"}), ([&] { const Value _operand61 = ctx.get(record_3042, Value{"over"}); return _operand61.truth() ? ctx.get(slot_3045, Value{"over"}) : _operand61; }())};
        ctx.set(_table58, _key59, _values60[2]);
        ctx.set(_table56, _key57, _values60[1]);
        ctx.set(_table54, _key55, _values60[0]);
    }
    return {};
}

// IAS reference, line 4771
Row followView_4771_169(Context& ctx, const Row& args) {
    Value s_3058 = args[0];
    Value pose_3059 = args[1];
    Value scope_3060 = args[2];
    const auto _values1 = Row{ctx.get(ctx.get(ctx.get(s_3058, Value{"sim"}), Value{"profiles"}), Value{1.0}), ctx.get(ctx.get(ctx.get(s_3058, Value{"display"}), Value{"profiles"}), Value{1.0})};
    Value fixed_3061 = _values1[0];
    Value shown_3062 = _values1[1];
    const auto _values2 = Row{ctx.get(fixed_3061, Value{"whole"}), ctx.get(shown_3062, Value{"whole"})};
    Value g_3063 = _values2[0];
    Value view_3064 = _values2[1];
    if (!((((((view_3064).truth() && (ctx.get(view_3064, Value{"outputMap"})).truth()) && (g_3063).truth()) && (ctx.get(g_3063, Value{"history"})).truth()) && (ctx.get(view_3064, Value{"history"})).truth()))) {
        return Row{};
    }
    Value leader_3065 = ([&] { const Value _operand3 = ctx.get(scope_3060, Value{"completed"}); return _operand3.truth() ? ctx.get(ctx.get(scope_3060, Value{"completed"}), ctx.get(g_3063, Value{"signature"})) : _operand3; }());
    if (!((leader_3065).truth())) {
        return Row{};
    }
    const auto _values4 = Row{ctx.get(ctx.get(ctx.get(ctx.get(leader_3065, Value{"sim"}), Value{"profiles"}), Value{1.0}), Value{"whole"}), ctx.get(ctx.get(ctx.get(ctx.get(leader_3065, Value{"display"}), Value{"profiles"}), Value{1.0}), Value{"whole"})};
    Value a_3066 = _values4[0];
    Value b_3067 = _values4[1];
    if ((((ctx.get(g_3063, Value{"peer"}) != ctx.get(a_3066, Value{"programId"})) || (ctx.get(view_3064, Value{"peer"}) != ctx.get(b_3067, Value{"programId"}))) || (ctx.get(b_3067, Value{"published"}) != ctx.get(b_3067, Value{"history"})))) {
        return Row{};
    }
    const auto _values5 = Row{ctx.get(ctx.get(a_3066, Value{"records"}), Value{0.0}), ctx.get(ctx.get(b_3067, Value{"records"}), Value{0.0})};
    Value saved_3068 = _values5[0];
    Value visible_3069 = _values5[1];
    if (((ctx.get(saved_3068, Value{"before"}) != ctx.get(g_3063, Value{"history"})) || (ctx.get(visible_3069, Value{"before"}) != ctx.get(view_3064, Value{"history"})))) {
        return Row{};
    }
    if (!((call(ctx, { ctx.get(ctx.get(s_3058, Value{"garment"}), Value{"sameTargets"}), Row{fixed_3061, pose_3059, ctx.get(ctx.get(ctx.get(leader_3065, Value{"sim"}), Value{"profiles"}), Value{1.0}), ctx.get(leader_3065, Value{"previous"})} })[0]).truth())) {
        return Row{};
    }
    const auto _values6 = Row{ctx.get(a_3066, Value{"particles"}), ctx.get(g_3063, Value{"particles"})};
    Value src_3070 = _values6[0];
    Value dst_3071 = _values6[1];
    const auto _values7 = Row{ctx.get(s_3058, Value{"current"}), ctx.get(leader_3065, Value{"prior"})};
    Value prior_3072 = _values7[0];
    Value other_3073 = _values7[1];
    if ((ctx.get(s_3058, Value{"copiedAnchor"}) != ctx.get(saved_3068, Value{"before"}))) {
        {
            double _index8 = 1.0;
            const double _limit9 = static_cast<double>(ctx.length(dst_3071));
            for (; _index8 <= _limit9; ++_index8) {
                Value i_3074 = Value{_index8};
                if ((ctx.get(ctx.get(g_3063, Value{"writable"}), i_3074)).truth()) {
                    const auto _values11 = Row{ctx.get(prior_3072, ctx.get(ctx.get(dst_3071, i_3074), Value{"node"})), ctx.get(other_3073, ctx.get(ctx.get(src_3070, i_3074), Value{"node"}))};
                    Value x_3075 = _values11[0];
                    Value y_3076 = _values11[1];
                    if ((((ctx.get(x_3075, Value{1.0}) != ctx.get(y_3076, Value{1.0})) || (ctx.get(x_3075, Value{2.0}) != ctx.get(y_3076, Value{2.0}))) || (ctx.get(x_3075, Value{3.0}) != ctx.get(y_3076, Value{3.0})))) {
                        return Row{};
                    }
                }
            }
        }
    }
    put(ctx, { s_3058, Value{"copiedAnchor"}, ctx.get(saved_3068, Value{"history"}) });
    Value current_3077 = ([&] { const Value _operand12 = ctx.get(s_3058, Value{"older"}); return !_operand12.truth() ? ctx.table() : _operand12; }());
    {
        double _index13 = 1.0;
        const double _limit14 = static_cast<double>(ctx.length(dst_3071));
        for (; _index13 <= _limit14; ++_index13) {
            Value i_3078 = Value{_index13};
            if ((ctx.get(ctx.get(g_3063, Value{"writable"}), i_3078)).truth()) {
                Value id_3079 = ctx.get(ctx.get(dst_3071, i_3078), Value{"node"});
                const auto _values16 = Row{([&] { const Value _operand17 = ctx.get(current_3077, id_3079); return !_operand17.truth() ? ctx.table() : _operand17; }()), ctx.get(ctx.get(leader_3065, Value{"current"}), ctx.get(ctx.get(src_3070, i_3078), Value{"node"}))};
                Value x_3080 = _values16[0];
                Value y_3081 = _values16[1];
                {
                    const Value _table18 = x_3080;
                    const Value _key19 = Value{1.0};
                    const Value _table20 = x_3080;
                    const Value _key21 = Value{2.0};
                    const Value _table22 = x_3080;
                    const Value _key23 = Value{3.0};
                    const Value _table24 = x_3080;
                    const Value _key25 = Value{4.0};
                    const auto _values26 = Row{ctx.get(y_3081, Value{1.0}), ctx.get(y_3081, Value{2.0}), ctx.get(y_3081, Value{3.0}), Value{}};
                    ctx.set(_table24, _key25, _values26[3]);
                    ctx.set(_table22, _key23, _values26[2]);
                    ctx.set(_table20, _key21, _values26[1]);
                    ctx.set(_table18, _key19, _values26[0]);
                }
                put(ctx, { current_3077, id_3079, x_3080 });
            }
        }
    }
    {
        const Value _table27 = s_3058;
        const Value _key28 = Value{"older"};
        const Value _table29 = s_3058;
        const Value _key30 = Value{"prior"};
        const Value _table31 = s_3058;
        const Value _key32 = Value{"current"};
        const auto _values33 = Row{ctx.get(s_3058, Value{"prior"}), prior_3072, current_3077};
        ctx.set(_table31, _key32, _values33[2]);
        ctx.set(_table29, _key30, _values33[1]);
        ctx.set(_table27, _key28, _values33[0]);
    }
    adoptComponent_4616_165(ctx, Row{g_3063, Value{}, saved_3068});
    adoptComponent_4616_165(ctx, Row{view_3064, Value{}, visible_3069});
    {
        const Value _table34 = fixed_3061;
        const Value _key35 = Value{"targets"};
        const Value _table36 = shown_3062;
        const Value _key37 = Value{"targets"};
        const auto _values38 = Row{Value{}, Value{}};
        ctx.set(_table36, _key37, _values38[1]);
        ctx.set(_table34, _key35, _values38[0]);
    }
    {
        const Value _table39 = g_3063;
        const Value _key40 = Value{"history"};
        const Value _table41 = view_3064;
        const Value _key42 = Value{"history"};
        const auto _values43 = Row{ctx.get(saved_3068, Value{"history"}), ctx.get(visible_3069, Value{"history"})};
        ctx.set(_table41, _key42, _values43[1]);
        ctx.set(_table39, _key40, _values43[0]);
    }
    put(ctx, { view_3064, Value{"replay"}, ctx.get(b_3067, Value{"writes"}) });
    {
        const Value _table44 = s_3058;
        const Value _key45 = Value{"previous"};
        const Value _table46 = s_3058;
        const Value _key47 = Value{"lastFixed"};
        const Value _table48 = s_3058;
        const Value _key49 = Value{"nearTick"};
        const auto _values50 = Row{pose_3059, pose_3059, Value{true}};
        ctx.set(_table48, _key49, _values50[2]);
        ctx.set(_table46, _key47, _values50[1]);
        ctx.set(_table44, _key45, _values50[0]);
    }
    return Row{Value{true}};
}

// IAS reference, line 4814
Row componentTick_4814_170(Context& ctx, const Row& args) {
    Value obj_3082 = args[0];
    Value scope_3083 = args[1];
    Value tick_3084 = args[2];
    Value intermediate_3085 = args[3];
    Value p_3086 = ctx.get(ctx.get(obj_3082, Value{"profiles"}), Value{1.0});
    if (!((ctx.get(p_3086, Value{"schedules"})).truth())) {
        return Row{};
    }
    Value bucket_3087 = Value{};
    if ((((scope_3083).truth() && (ctx.get(scope_3083, Value{"components"})).truth()) && !((ctx.get(obj_3082, Value{"live"})).truth()))) {
        bucket_3087 = ctx.get(scope_3083, Value{((-(tick_3084).number()) - 1.0)});
        if (!((bucket_3087).truth())) {
            bucket_3087 = ctx.table();
            put(ctx, { scope_3083, Value{((-(tick_3084).number()) - 1.0)}, bucket_3087 });
        }
    }
    put(ctx, { p_3086, Value{"bucket"}, bucket_3087 });
    put(ctx, { p_3086, Value{"saveTick"}, ([&] { const Value _operand1 = ([&] { const Value _operand2 = intermediate_3085; return _operand2.truth() ? bucket_3087 : _operand2; }()); return _operand1.truth() ? tick_3084 : _operand1; }()) });
    return {};
}

// IAS reference, line 4828
Row compliantStrips_4828_171(Context& ctx, const Row& args) {
    Value def_3089 = args[0];
    if ((!((ctx.get(def_3089, Value{"links"})).truth()) || (ctx.get(def_3089, Value{"nested"})).truth())) {
        return Row{Value{false}};
    }
    {
        const Value _table2 = ctx.get(def_3089, Value{"links"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __3090 = Value{_index3};
            Value link_3091 = _entry1;
            if ((!((ctx.get(link_3091, Value{5.0})).truth()) || (Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(link_3091, Value{6.0})))}))) {
                return Row{Value{false}};
            }
            if ((Value{static_cast<double>(ctx.length(ctx.get(ctx.get(ctx.get(def_3089, Value{"chains"}), ctx.get(link_3091, Value{1.0})), Value{"j"})))} != Value{static_cast<double>(ctx.length(ctx.get(ctx.get(ctx.get(def_3089, Value{"chains"}), ctx.get(link_3091, Value{2.0})), Value{"j"})))})) {
                return Row{Value{false}};
            }
            if (((((Value{static_cast<double>(ctx.length(ctx.get(ctx.get(ctx.get(def_3089, Value{"chains"}), ctx.get(link_3091, Value{1.0})), Value{"j"})))} <= Value{3.0}) || (ctx.get(link_3091, Value{4.0}) <= Value{1e-6})) || (ctx.get(link_3091, Value{3.0}) <= Value{1e-5})) || (Value{.25} < ctx.get(link_3091, Value{3.0})))) {
                return Row{Value{false}};
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 4847
Row compactCapsules_4847_172(Context& ctx, const Row& args) {
    Value def_3093 = args[0];
    if ((!((ctx.get(def_3093, Value{"dynamic"})).truth()) || (Value{static_cast<double>(ctx.length(ctx.get(def_3093, Value{"dynamic"})))} == Value{0.0}))) {
        return Row{Value{false}};
    }
    auto* strip_3094 = ctx.cell(ctx.table());
    if ((ctx.get(def_3093, Value{"links"})).truth()) {
        {
            const Value _table2 = ctx.get(def_3093, Value{"links"});
            for (int _index3 = 1;; ++_index3) {
                const Value _entry1 = ctx.get(_table2, Value{_index3});
                if (_entry1.isNil()) break;
                Value __3099 = Value{_index3};
                Value link_3100 = _entry1;
                if ((!((include_4850_173(ctx, Row{ctx.get(ctx.get(def_3093, Value{"chains"}), ctx.get(link_3100, Value{1.0}))}, strip_3094)[0]).truth()) || !((include_4850_173(ctx, Row{ctx.get(ctx.get(def_3093, Value{"chains"}), ctx.get(link_3100, Value{2.0}))}, strip_3094)[0]).truth()))) {
                    return Row{Value{false}};
                }
            }
        }
    }
    else {
        {
            const Value _table5 = ctx.get(def_3093, Value{"chains"});
            for (int _index6 = 1;; ++_index6) {
                const Value _entry4 = ctx.get(_table5, Value{_index6});
                if (_entry4.isNil()) break;
                Value __3101 = Value{_index6};
                Value chain_3102 = _entry4;
                if (!((include_4850_173(ctx, Row{chain_3102}, strip_3094)[0]).truth())) {
                    return Row{Value{false}};
                }
            }
        }
    }
    {
        const Value _table8 = ctx.get(def_3093, Value{"dynamic"});
        for (int _index9 = 1;; ++_index9) {
            const Value _entry7 = ctx.get(_table8, Value{_index9});
            if (_entry7.isNil()) break;
            Value __3103 = Value{_index9};
            Value bar_3104 = _entry7;
            Value c_3105 = ctx.get(ctx.get(def_3093, Value{"cols"}), ctx.get(bar_3104, Value{1.0}));
            if (((((((ctx.get(c_3105, Value{10.0}) != Value{1.0}) || (ctx.get(c_3105, Value{11.0})).truth()) || (ctx.get(bar_3104, Value{4.0})).truth()) || (ctx.get(c_3105, Value{1.0}) == ctx.get(c_3105, Value{2.0}))) || !((ctx.get(strip_3094->value, ctx.get(c_3105, Value{1.0}))).truth())) || !((ctx.get(strip_3094->value, ctx.get(c_3105, Value{2.0}))).truth()))) {
                return Row{Value{false}};
            }
            if (((Value{static_cast<double>(ctx.length(ctx.get(bar_3104, Value{2.0})))} == Value{0.0}) || (Value{16.0} < Value{static_cast<double>(ctx.length(ctx.get(bar_3104, Value{2.0})))}))) {
                return Row{Value{false}};
            }
            if (((!((ctx.get(bar_3104, Value{3.0})).truth()) || (Value{static_cast<double>(ctx.length(ctx.get(bar_3104, Value{3.0})))} == Value{0.0})) || (Value{4.0} < Value{static_cast<double>(ctx.length(ctx.get(bar_3104, Value{3.0})))}))) {
                return Row{Value{false}};
            }
            {
                const Value _table11 = ctx.get(bar_3104, Value{2.0});
                for (int _index12 = 1;; ++_index12) {
                    const Value _entry10 = ctx.get(_table11, Value{_index12});
                    if (_entry10.isNil()) break;
                    Value __3106 = Value{_index12};
                    Value id_3107 = _entry10;
                    if (!((ctx.get(strip_3094->value, id_3107)).truth())) {
                        return Row{Value{false}};
                    }
                }
            }
            {
                const Value _table14 = ctx.get(bar_3104, Value{3.0});
                for (int _index15 = 1;; ++_index15) {
                    const Value _entry13 = ctx.get(_table14, Value{_index15});
                    if (_entry13.isNil()) break;
                    Value __3108 = Value{_index15};
                    Value id_3109 = _entry13;
                    Value body_3110 = ctx.get(ctx.get(def_3093, Value{"cols"}), id_3109);
                    if (((ctx.get(body_3110, Value{10.0}) == Value{2.0}) || (ctx.get(body_3110, Value{11.0})).truth())) {
                        return Row{Value{false}};
                    }
                }
            }
            {
                double _index16 = 3.0;
                const double _limit17 = 6.0;
                const double _stride18 = 3.0;
                if (_stride18 == 0) throw std::runtime_error("zero loop stride");
                for (; _stride18 > 0 ? _index16 <= _limit17 : _index16 >= _limit17; _index16 += _stride18) {
                    Value i_3111 = Value{_index16};
                    const auto _values19 = Row{ctx.get(c_3105, i_3111), ctx.get(c_3105, Value{((i_3111).number() + 1.0)}), ctx.get(c_3105, Value{((i_3111).number() + 2.0)})};
                    Value x_3112 = _values19[0];
                    Value y_3113 = _values19[1];
                    Value z_3114 = _values19[2];
                    if ((Value{1e-12} < Value{((((x_3112).number() * (x_3112).number()) + ((y_3113).number() * (y_3113).number())) + ((z_3114).number() * (z_3114).number()))})) {
                        return Row{Value{false}};
                    }
                }
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 4850
Row include_4850_173(Context& ctx, const Row& args, Cell* strip_3094) {
    Value chain_3096 = args[0];
    if ((Value{0.0} < ([&] { const Value _operand1 = ctx.get(chain_3096, Value{"segment_count"}); return !_operand1.truth() ? Value{0.0} : _operand1; }()))) {
        return Row{Value{false}};
    }
    {
        double _index2 = 2.0;
        const double _limit3 = static_cast<double>(ctx.length(ctx.get(chain_3096, Value{"j"})));
        for (; _index2 <= _limit3; ++_index2) {
            Value i_3097 = Value{_index2};
            Value joint_3098 = ctx.get(ctx.get(chain_3096, Value{"j"}), i_3097);
            if ((ctx.get(joint_3098, Value{11.0})).truth()) {
                return Row{Value{false}};
            }
            put(ctx, { strip_3094->value, ctx.get(ctx.get(joint_3098, Value{1.0}), Value{1.0}), Value{true} });
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 4890
Row startCapsuleFrames_4890_174(Context& ctx, const Row& args, Cell* sqrt_22) {
    Value rows_3116 = args[0];
    Value poses_3117 = args[1];
    Value over_3118 = args[2];
    {
        double _index1 = 1.0;
        const double _limit2 = static_cast<double>(ctx.length(rows_3116));
        for (; _index1 <= _limit2; ++_index1) {
            Value i_3119 = Value{_index1};
            Value row_3120 = ctx.get(rows_3116, i_3119);
            const auto _values4 = Row{ctx.get(row_3120, Value{1.0}), ctx.get(row_3120, Value{2.0})};
            Value a_3121 = _values4[0];
            Value b_3122 = _values4[1];
            if ((ctx.get(a_3121, Value{"dynamicIndex"}) == Value{static_cast<double>(ctx.length(ctx.get(a_3121, Value{"dynamicChain"})))})) {
                {
                    const auto _values5 = Row{b_3122, a_3121};
                    b_3122 = _values5[1];
                    a_3121 = _values5[0];
                }
            }
            Value f_3123 = ([&] { const Value _operand6 = ctx.get(b_3122, Value{"animation"}); return !_operand6.truth() ? b_3122 : _operand6; }());
            const auto _values7 = Row{ctx.get(f_3123, Value{"ux"}), ctx.get(f_3123, Value{"uy"}), ctx.get(f_3123, Value{"uz"})};
            Value ax_3124 = _values7[0];
            Value ay_3125 = _values7[1];
            Value az_3126 = _values7[2];
            const auto _values8 = direction_551_30(ctx, Row{Value{((ctx.get(b_3122, Value{1.0})).number() - (ctx.get(a_3121, Value{1.0})).number())}, Value{((ctx.get(b_3122, Value{2.0})).number() - (ctx.get(a_3121, Value{2.0})).number())}, Value{((ctx.get(b_3122, Value{3.0})).number() - (ctx.get(a_3121, Value{3.0})).number())}, ax_3124, ay_3125, az_3126}, sqrt_22);
            Value x_3127 = _values8[0];
            Value y_3128 = _values8[1];
            Value z_3129 = _values8[2];
            const auto _values9 = swing_557_31(ctx, Row{ax_3124, ay_3125, az_3126, x_3127, y_3128, z_3129}, sqrt_22);
            Value u_3130 = _values9[0];
            Value v_3131 = _values9[1];
            Value w_3132 = _values9[2];
            Value r_3133 = _values9[3];
            Value id_3134 = ctx.get(row_3120, Value{5.0});
            multiply_568_32(ctx, Row{ctx.get(over_3118, id_3134), u_3130, v_3131, w_3132, r_3133, ctx.get(poses_3117, id_3134)});
        }
    }
    return {};
}

// IAS reference, line 4906
Row projectStripCapsules_4906_175(Context& ctx, const Row& args, Cell* dynamicEndpoints_1040, Cell* sqrt_22, Cell* min_24, Cell* pushEdge_518, Cell* abs_25, Cell* max_23, Cell* Contacts_431) {
    Value p_3136 = args[0];
    Value over_3137 = args[1];
    Value sweep_3138 = args[2];
    Value peak_3139 = Value{0.0};
    Value active_3140 = ctx.get(p_3136, Value{"activeDynamic"});
    {
        double _index1 = 1.0;
        const double _limit2 = static_cast<double>(ctx.length(active_3140));
        for (; _index1 <= _limit2; ++_index1) {
            Value n_3141 = Value{_index1};
            Value bar_3142 = ctx.get(active_3140, n_3141);
            const auto _values4 = Row{ctx.get(bar_3142, Value{"a"}), ctx.get(bar_3142, Value{"b"})};
            Value a_3143 = _values4[0];
            Value b_3144 = _values4[1];
            if (((sweep_3138).truth() || (ctx.get(bar_3142, Value{"atJoints"})).truth())) {
                call(ctx, { dynamicEndpoints_1040->value, Row{bar_3142, over_3137, a_3143, b_3144} });
                if (!((ctx.get(bar_3142, Value{"atJoints"})).truth())) {
                    const auto _values5 = Row{ctx.get(bar_3142, Value{"ownerA"}), ctx.get(bar_3142, Value{"ownerB"})};
                    Value u_3145 = _values5[0];
                    Value v_3146 = _values5[1];
                    {
                        const Value _table6 = bar_3142;
                        const Value _key7 = Value{"ax"};
                        const Value _table8 = bar_3142;
                        const Value _key9 = Value{"ay"};
                        const Value _table10 = bar_3142;
                        const Value _key11 = Value{"az"};
                        const auto _values12 = Row{Value{((ctx.get(a_3143, Value{1.0})).number() - (ctx.get(u_3145, Value{1.0})).number())}, Value{((ctx.get(a_3143, Value{2.0})).number() - (ctx.get(u_3145, Value{2.0})).number())}, Value{((ctx.get(a_3143, Value{3.0})).number() - (ctx.get(u_3145, Value{3.0})).number())}};
                        ctx.set(_table10, _key11, _values12[2]);
                        ctx.set(_table8, _key9, _values12[1]);
                        ctx.set(_table6, _key7, _values12[0]);
                    }
                    {
                        const Value _table13 = bar_3142;
                        const Value _key14 = Value{"bx"};
                        const Value _table15 = bar_3142;
                        const Value _key16 = Value{"by"};
                        const Value _table17 = bar_3142;
                        const Value _key18 = Value{"bz"};
                        const auto _values19 = Row{Value{((ctx.get(b_3144, Value{1.0})).number() - (ctx.get(v_3146, Value{1.0})).number())}, Value{((ctx.get(b_3144, Value{2.0})).number() - (ctx.get(v_3146, Value{2.0})).number())}, Value{((ctx.get(b_3144, Value{3.0})).number() - (ctx.get(v_3146, Value{3.0})).number())}};
                        ctx.set(_table17, _key18, _values19[2]);
                        ctx.set(_table15, _key16, _values19[1]);
                        ctx.set(_table13, _key14, _values19[0]);
                    }
                }
            }
            else {
                const auto _values20 = Row{ctx.get(bar_3142, Value{"ownerA"}), ctx.get(bar_3142, Value{"ownerB"})};
                Value u_3147 = _values20[0];
                Value v_3148 = _values20[1];
                {
                    const Value _table21 = a_3143;
                    const Value _key22 = Value{1.0};
                    const Value _table23 = a_3143;
                    const Value _key24 = Value{2.0};
                    const Value _table25 = a_3143;
                    const Value _key26 = Value{3.0};
                    const auto _values27 = Row{Value{((ctx.get(u_3147, Value{1.0})).number() + (ctx.get(bar_3142, Value{"ax"})).number())}, Value{((ctx.get(u_3147, Value{2.0})).number() + (ctx.get(bar_3142, Value{"ay"})).number())}, Value{((ctx.get(u_3147, Value{3.0})).number() + (ctx.get(bar_3142, Value{"az"})).number())}};
                    ctx.set(_table25, _key26, _values27[2]);
                    ctx.set(_table23, _key24, _values27[1]);
                    ctx.set(_table21, _key22, _values27[0]);
                }
                {
                    const Value _table28 = b_3144;
                    const Value _key29 = Value{1.0};
                    const Value _table30 = b_3144;
                    const Value _key31 = Value{2.0};
                    const Value _table32 = b_3144;
                    const Value _key33 = Value{3.0};
                    const auto _values34 = Row{Value{((ctx.get(v_3148, Value{1.0})).number() + (ctx.get(bar_3142, Value{"bx"})).number())}, Value{((ctx.get(v_3148, Value{2.0})).number() + (ctx.get(bar_3142, Value{"by"})).number())}, Value{((ctx.get(v_3148, Value{3.0})).number() + (ctx.get(bar_3142, Value{"bz"})).number())}};
                    ctx.set(_table32, _key33, _values34[2]);
                    ctx.set(_table30, _key31, _values34[1]);
                    ctx.set(_table28, _key29, _values34[0]);
                }
            }
            Value pushed_3149 = projectOuterParticles_1901_89(ctx, Row{bar_3142, p_3136, Value{true}, sweep_3138}, sqrt_22, min_24, pushEdge_518, abs_25, max_23)[0];
            if ((peak_3139 < pushed_3149)) {
                peak_3139 = pushed_3149;
            }
            {
                double _index35 = 1.0;
                const double _limit36 = static_cast<double>(ctx.length(ctx.get(bar_3142, Value{"bodies"})));
                for (; _index35 <= _limit36; ++_index35) {
                    Value i_3150 = Value{_index35};
                    Value id_3151 = ctx.get(ctx.get(bar_3142, Value{"bodies"}), i_3150);
                    Value delta_3152 = dynamicBody_2058_92(ctx, Row{bar_3142, ctx.get(ctx.get(p_3136, Value{"cols"}), id_3151), ctx.get(ctx.get(p_3136, Value{"oldCols"}), id_3151), sweep_3138, ctx.get(ctx.get(bar_3142, Value{"witnesses"}), id_3151)}, Contacts_431, max_23, abs_25, min_24, pushEdge_518)[0];
                    if ((peak_3139 < delta_3152)) {
                        peak_3139 = delta_3152;
                    }
                }
            }
        }
    }
    return Row{peak_3139};
}

// IAS reference, line 4939
Row canSampleStrips_4939_176(Context& ctx, const Row& args) {
    auto* def_3153 = ctx.cell(args[0]);
    if ((ctx.get(def_3153->value, Value{"links"})).truth()) {
        if (!((compliantStrips_4828_171(ctx, Row{def_3153->value})[0]).truth())) {
            return Row{Value{false}};
        }
    }
    else if (((ctx.get(def_3153->value, Value{"nested"})).truth() || !((ctx.get(def_3153->value, Value{"dynamic"})).truth()))) {
        return Row{Value{false}};
    }
    const auto _values1 = Row{ctx.table(), ctx.table(), ctx.table(), ctx.table()};
    auto* external_3154 = ctx.cell(_values1[0]);
    Value bones_3155 = _values1[1];
    Value owned_3156 = _values1[2];
    auto* required_3157 = ctx.cell(_values1[3]);
    {
        const Value _table3 = ctx.get(def_3153->value, Value{"sources"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __3158 = Value{_index4};
            Value id_3159 = _entry2;
            put(ctx, { external_3154->value, id_3159, Value{true} });
        }
    }
    {
        const Value _table6 = ctx.get(def_3153->value, Value{"localBones"});
        for (int _index7 = 1;; ++_index7) {
            const Value _entry5 = ctx.get(_table6, Value{_index7});
            if (_entry5.isNil()) break;
            Value __3160 = Value{_index7};
            Value bone_3161 = _entry5;
            const auto _values8 = Row{ctx.get(bone_3161, Value{1.0}), ctx.get(bone_3161, Value{2.0})};
            Value id_3162 = _values8[0];
            Value parent_3163 = _values8[1];
            if (((((ctx.get(bone_3161, Value{7.0})).truth() || (ctx.get(external_3154->value, id_3162)).truth()) || (ctx.get(bones_3155, id_3162)).truth()) || !(((ctx.get(external_3154->value, parent_3163)).truth() || (ctx.get(bones_3155, parent_3163)).truth())))) {
                return Row{Value{false}};
            }
            if ((ctx.get(external_3154->value, parent_3163)).truth()) {
                put(ctx, { required_3157->value, parent_3163, Value{true} });
            }
            put(ctx, { bones_3155, id_3162, parent_3163 });
        }
    }
    {
        const Value _table10 = ctx.get(def_3153->value, Value{"rules"});
        for (int _index11 = 1;; ++_index11) {
            const Value _entry9 = ctx.get(_table10, Value{_index11});
            if (_entry9.isNil()) break;
            Value __3164 = Value{_index11};
            Value rule_3165 = _entry9;
            if ((ctx.get(external_3154->value, ctx.get(rule_3165, Value{"target"}))).truth()) {
                return Row{Value{false}};
            }
            {
                const Value _table13 = ctx.get(rule_3165, Value{"inputs"});
                for (int _index14 = 1;; ++_index14) {
                    const Value _entry12 = ctx.get(_table13, Value{_index14});
                    if (_entry12.isNil()) break;
                    Value __3166 = Value{_index14};
                    Value input_3167 = _entry12;
                    {
                        const Value _table15 = required_3157->value;
                        const Value _key16 = ctx.get(input_3167, Value{1.0});
                        const Value _table17 = required_3157->value;
                        const Value _key18 = ctx.get(input_3167, Value{2.0});
                        const auto _values19 = Row{Value{true}, Value{true}};
                        ctx.set(_table17, _key18, _values19[1]);
                        ctx.set(_table15, _key16, _values19[0]);
                    }
                    if ((!((ctx.get(external_3154->value, ctx.get(input_3167, Value{1.0}))).truth()) || !((ctx.get(external_3154->value, ctx.get(input_3167, Value{2.0}))).truth()))) {
                        return Row{Value{false}};
                    }
                }
            }
        }
    }
    {
        const Value _table21 = ctx.get(def_3153->value, Value{"chains"});
        for (int _index22 = 1;; ++_index22) {
            const Value _entry20 = ctx.get(_table21, Value{_index22});
            if (_entry20.isNil()) break;
            Value __3171 = Value{_index22};
            Value ch_3172 = _entry20;
            Value parent_3173 = ctx.get(ctx.get(ctx.get(ctx.get(ch_3172, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0});
            put(ctx, { required_3157->value, parent_3173, Value{true} });
            if ((((ctx.get(ch_3172, Value{"attach"})).truth() || (ctx.get(ch_3172, Value{"root_swing"})).truth()) || !((ctx.get(external_3154->value, parent_3173)).truth()))) {
                return Row{Value{false}};
            }
            {
                double _index23 = 2.0;
                const double _limit24 = static_cast<double>(ctx.length(ctx.get(ch_3172, Value{"j"})));
                for (; _index23 <= _limit24; ++_index23) {
                    Value i_3174 = Value{_index23};
                    Value j_3175 = ctx.get(ctx.get(ch_3172, Value{"j"}), i_3174);
                    Value node_3176 = ctx.get(ctx.get(j_3175, Value{1.0}), Value{1.0});
                    if (((ctx.get(owned_3156, node_3176)).truth() || (ctx.get(bones_3155, node_3176) != parent_3173))) {
                        return Row{Value{false}};
                    }
                    {
                        const Value _table27 = ctx.get(j_3175, Value{7.0});
                        for (int _index28 = 1;; ++_index28) {
                            const Value _entry26 = ctx.get(_table27, Value{_index28});
                            if (_entry26.isNil()) break;
                            Value __3177 = Value{_index28};
                            Value index_3178 = _entry26;
                            if (!((animated_4960_177(ctx, Row{index_3178}, def_3153, required_3157, external_3154)[0]).truth())) {
                                return Row{Value{false}};
                            }
                        }
                    }
                    put(ctx, { owned_3156, node_3176, Value{true} });
                    parent_3173 = node_3176;
                }
            }
        }
    }
    for (const auto& _entry29 : ctx.pairs(bones_3155)) {
        Value node_3179 = _entry29.first;
        if (!((ctx.get(owned_3156, node_3179)).truth())) {
            return Row{Value{false}};
        }
    }
    Value compact_3180 = compactCapsules_4847_172(ctx, Row{def_3153->value})[0];
    if ((!((compact_3180).truth()) && !((ctx.get(def_3153->value, Value{"links"})).truth()))) {
        return Row{Value{false}};
    }
    {
        const Value _table31 = ([&] { const Value _operand33 = ctx.get(def_3153->value, Value{"dynamic"}); return !_operand33.truth() ? ctx.table() : _operand33; }());
        for (int _index32 = 1;; ++_index32) {
            const Value _entry30 = ctx.get(_table31, Value{_index32});
            if (_entry30.isNil()) break;
            Value __3181 = Value{_index32};
            Value bar_3182 = _entry30;
            Value c_3183 = ctx.get(ctx.get(def_3153->value, Value{"cols"}), ctx.get(bar_3182, Value{1.0}));
            if (!((compact_3180).truth())) {
                if (((((ctx.get(c_3183, Value{10.0}) == Value{2.0}) || (ctx.get(c_3183, Value{3.0}) != Value{0.0})) || (ctx.get(c_3183, Value{4.0}) != Value{0.0})) || (ctx.get(c_3183, Value{5.0}) != Value{0.0}))) {
                    return Row{Value{false}};
                }
                if (((ctx.get(c_3183, Value{10.0}) == Value{1.0}) && (((ctx.get(c_3183, Value{6.0}) != Value{0.0}) || (ctx.get(c_3183, Value{7.0}) != Value{0.0})) || (ctx.get(c_3183, Value{8.0}) != Value{0.0})))) {
                    return Row{Value{false}};
                }
            }
            if ((ctx.get(bar_3182, Value{4.0})).truth()) {
                put(ctx, { required_3157->value, ctx.get(ctx.get(bar_3182, Value{4.0}), Value{1.0}), Value{true} });
            }
            if (((ctx.get(bar_3182, Value{4.0})).truth() && !((ctx.get(external_3154->value, ctx.get(ctx.get(bar_3182, Value{4.0}), Value{1.0}))).truth()))) {
                return Row{Value{false}};
            }
            {
                const Value _table35 = ([&] { const Value _operand37 = ctx.get(bar_3182, Value{3.0}); return !_operand37.truth() ? ctx.table() : _operand37; }());
                for (int _index36 = 1;; ++_index36) {
                    const Value _entry34 = ctx.get(_table35, Value{_index36});
                    if (_entry34.isNil()) break;
                    Value __3184 = Value{_index36};
                    Value index_3185 = _entry34;
                    if (!((animated_4960_177(ctx, Row{index_3185}, def_3153, required_3157, external_3154)[0]).truth())) {
                        return Row{Value{false}};
                    }
                }
            }
        }
    }
    return Row{Value{true}, compact_3180, required_3157->value};
}

// IAS reference, line 4960
Row animated_4960_177(Context& ctx, const Row& args, Cell* def_3153, Cell* required_3157, Cell* external_3154) {
    Value index_3169 = args[0];
    Value c_3170 = ctx.get(ctx.get(def_3153->value, Value{"cols"}), index_3169);
    put(ctx, { required_3157->value, ctx.get(c_3170, Value{1.0}), Value{true} });
    if ((ctx.get(c_3170, Value{10.0}) == Value{1.0})) {
        put(ctx, { required_3157->value, ctx.get(c_3170, Value{2.0}), Value{true} });
    }
    return Row{([&] { const Value _operand1 = ctx.get(external_3154->value, ctx.get(c_3170, Value{1.0})); return _operand1.truth() ? ([&] { const Value _operand2 = Value{(ctx.get(c_3170, Value{10.0}) != Value{1.0})}; return !_operand2.truth() ? ctx.get(external_3154->value, ctx.get(c_3170, Value{2.0})) : _operand2; }()) : _operand1; }())};
}

// IAS reference, line 5003
Row contactViews_5003_178(Context& ctx, const Row& args, Cell* U_3, Cell* M_21) {
    Value def_3186 = args[0];
    Value unit_3187 = args[1];
    if (!(((ctx.get(def_3186, Value{"dynamic"})).truth() || (ctx.get(def_3186, Value{"links"})).truth()))) {
        return Row{};
    }
    return poseViews_1170_65(ctx, Row{def_3186, Value{false}, Value{false}, unit_3187}, U_3, M_21);
}

// IAS reference, line 5011
Row prepareStrips_5011_179(Context& ctx, const Row& args, Cell* min_24, Cell* max_23) {
    Value p_3189 = args[0];
    if (!((ctx.get(p_3189, Value{"islands"})).truth())) {
        bindIslands_4242_153(ctx, Row{p_3189});
    }
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value movable_3190 = _values1[0];
    Value links_3191 = _values1[1];
    if ((ctx.get(p_3189, Value{"compact"})).truth()) {
        put(ctx, { p_3189, Value{"capsuleStop"}, ([&] { const Value _operand2 = ([&] { const Value _operand3 = ([&] { const Value _operand4 = ctx.get(p_3189, Value{"dynamicOnly"}); return _operand4.truth() ? Value{!((ctx.get(p_3189, Value{"display"})).truth())} : _operand4; }()); return _operand3.truth() ? Value{.0007} : _operand3; }()); return !_operand2.truth() ? Value{.0014} : _operand2; }()) });
        {
            const Value _table6 = ctx.get(p_3189, Value{"activeDynamic"});
            for (int _index7 = 1;; ++_index7) {
                const Value _entry5 = ctx.get(_table6, Value{_index7});
                if (_entry5.isNil()) break;
                Value __3192 = Value{_index7};
                Value bar_3193 = _entry5;
                put(ctx, { p_3189, Value{"capsuleStop"}, Value{std::min((ctx.get(p_3189, Value{"capsuleStop"})).number(), ((ctx.get(ctx.get(bar_3193, Value{"shape"}), Value{9.0})).number() * .05))} });
                const auto _values8 = Row{ctx.get(ctx.get(bar_3193, Value{"ownerA"}), Value{"dynamicChain"}), ctx.get(ctx.get(bar_3193, Value{"ownerB"}), Value{"dynamicChain"})};
                Value a_3194 = _values8[0];
                Value b_3195 = _values8[1];
                {
                    const Value _table10 = ctx.get(p_3189, Value{"links"});
                    for (int _index11 = 1;; ++_index11) {
                        const Value _entry9 = ctx.get(_table10, Value{_index11});
                        if (_entry9.isNil()) break;
                        Value __3196 = Value{_index11};
                        Value row_3197 = _entry9;
                        if ((((ctx.get(row_3197, Value{"a"}) == a_3194) && (ctx.get(row_3197, Value{"b"}) == b_3195)) || ((ctx.get(row_3197, Value{"a"}) == b_3195) && (ctx.get(row_3197, Value{"b"}) == a_3194)))) {
                            put(ctx, { row_3197, Value{"refine"}, Value{!((ctx.get(p_3189, Value{"display"})).truth())} });
                        }
                    }
                }
            }
        }
    }
    {
        const Value _table12 = p_3189;
        const Value _key13 = Value{"movable"};
        const Value _table14 = p_3189;
        const Value _key15 = Value{"relaxation"};
        const auto _values16 = Row{movable_3190, links_3191};
        ctx.set(_table14, _key15, _values16[1]);
        ctx.set(_table12, _key13, _values16[0]);
    }
    put(ctx, { p_3189, Value{"stripPasses"}, Value{0.0} });
    {
        const Value _table18 = ctx.get(p_3189, Value{"islands"});
        for (int _index19 = 1;; ++_index19) {
            const Value _entry17 = ctx.get(_table18, Value{_index19});
            if (_entry17.isNil()) break;
            Value __3198 = Value{_index19};
            Value group_3199 = _entry17;
            if (((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(group_3199, Value{"links"})))}) || (ctx.get(group_3199, Value{"feedback"})).truth())) {
                Value longest_3200 = Value{0.0};
                {
                    const Value _table21 = ctx.get(group_3199, Value{"chains"});
                    for (int _index22 = 1;; ++_index22) {
                        const Value _entry20 = ctx.get(_table21, Value{_index22});
                        if (_entry20.isNil()) break;
                        Value __3201 = Value{_index22};
                        Value states_3202 = _entry20;
                        put(ctx, { movable_3190, Value{(static_cast<double>(ctx.length(movable_3190)) + 1.0)}, states_3202 });
                        longest_3200 = Value{std::max((longest_3200).number(), static_cast<double>(ctx.length(states_3202)))};
                    }
                }
                if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(group_3199, Value{"links"})))})) {
                    Value simple_3203 = ([&] { const Value _operand23 = ([&] { const Value _operand24 = ([&] { const Value _operand25 = ctx.get(p_3189, Value{"guided"}); return _operand25.truth() ? Value{!((ctx.get(p_3189, Value{"dynamic"})).truth())} : _operand25; }()); return _operand24.truth() ? Value{!((ctx.get(group_3199, Value{"feedback"})).truth())} : _operand24; }()); return _operand23.truth() ? Value{(longest_3200 <= Value{6.0})} : _operand23; }());
                    Value passes_3204 = ([&] { const Value _operand26 = ([&] { const Value _operand27 = ([&] { const Value _operand28 = simple_3203; return _operand28.truth() ? ctx.get(p_3189, Value{"display"}) : _operand28; }()); return _operand27.truth() ? Value{1.0} : _operand27; }()); return !_operand26.truth() ? Value{2.0} : _operand26; }());
                    Value coupled_3205 = ([&] { const Value _operand29 = ctx.get(p_3189, Value{"compact"}); return _operand29.truth() ? ctx.get(group_3199, Value{"hasCapsules"}) : _operand29; }());
                    {
                        const Value _table31 = ctx.get(group_3199, Value{"links"});
                        for (int _index32 = 1;; ++_index32) {
                            const Value _entry30 = ctx.get(_table31, Value{_index32});
                            if (_entry30.isNil()) break;
                            Value __3206 = Value{_index32};
                            Value row_3207 = _entry30;
                            if (((coupled_3205).truth() && !((ctx.get(row_3207, Value{"refine"})).truth()))) {
                                put(ctx, { row_3207, Value{"passes"}, Value{1.0} });
                                Value gain_3208 = Value{(2.0 * (1.0 - std::pow((1.0 - ((ctx.get(ctx.get(row_3207, Value{"source"}), Value{3.0})).number() / 2.0)), 16.0)))};
                                put(ctx, { row_3207, Value{"combined"}, Value{std::min(.96, (gain_3208).number())} });
                                if ((ctx.get(p_3189, Value{"display"})).truth()) {
                                    Value widths_3209 = ctx.table();
                                    {
                                        double _index33 = 1.0;
                                        const double _limit34 = static_cast<double>(ctx.length(ctx.get(row_3207, Value{"edges"})));
                                        const double _stride35 = 3.0;
                                        if (_stride35 == 0) throw std::runtime_error("zero loop stride");
                                        for (; _stride35 > 0 ? _index33 <= _limit34 : _index33 >= _limit34; _index33 += _stride35) {
                                            Value i_3210 = Value{_index33};
                                            put(ctx, { widths_3209, Value{(static_cast<double>(ctx.length(widths_3209)) + 1.0)}, ctx.get(ctx.get(row_3207, Value{"edges"}), i_3210) });
                                        }
                                    }
                                    put(ctx, { row_3207, Value{"width"}, ([&] { auto _table36 = ctx.table(); put(ctx, { _table36, Value{"edges"}, widths_3209 }); put(ctx, { _table36, Value{"limit"}, ctx.get(row_3207, Value{"limit"}) }); put(ctx, { _table36, Value{"strength"}, Value{std::min(1.0, (gain_3208).number())} }); return _table36; }()) });
                                }
                            }
                            else {
                                put(ctx, { row_3207, Value{"passes"}, passes_3204 });
                                put(ctx, { row_3207, Value{"combined"}, Value{std::min((([&] { const Value _operand37 = ([&] { const Value _operand38 = simple_3203; return _operand38.truth() ? Value{.9} : _operand38; }()); return !_operand37.truth() ? Value{.68} : _operand37; }())).number(), (1.0 - std::pow((1.0 - (ctx.get(ctx.get(row_3207, Value{"source"}), Value{3.0})).number()), (16.0 / (ctx.get(row_3207, Value{"passes"})).number()))))} });
                            }
                            put(ctx, { p_3189, Value{"stripPasses"}, Value{std::max((ctx.get(p_3189, Value{"stripPasses"})).number(), (ctx.get(row_3207, Value{"passes"})).number())} });
                            {
                                const Value _table39 = ctx.get(row_3207, Value{"a"});
                                const Value _key40 = Value{"strip"};
                                const Value _table41 = ctx.get(row_3207, Value{"b"});
                                const Value _key42 = Value{"strip"};
                                const auto _values43 = Row{Value{true}, Value{true}};
                                ctx.set(_table41, _key42, _values43[1]);
                                ctx.set(_table39, _key40, _values43[0]);
                            }
                            put(ctx, { links_3191, Value{(static_cast<double>(ctx.length(links_3191)) + 1.0)}, row_3207 });
                        }
                    }
                }
            }
        }
    }
    return {};
}

// IAS reference, line 5071
Row solveStrips_5071_180(Context& ctx, const Row& args, Cell* min_24, Cell* linkProjection_669, Cell* sweptImpact_1882, Cell* projectDynamic_1545, Cell* max_23, Cell* fitChain_1770, Cell* stripFrames_765, Cell* sqrt_22, Cell* dynamicEndpoints_1040, Cell* pushEdge_518, Cell* abs_25, Cell* Contacts_431, Cell* coneDirection_1620, Cell* activeContacts_1918, Cell* projectImpact_1851, Cell* refreshEdge_2009, Cell* separateEdge_2137, Cell* projectPoint_2203, Cell* carryImpact_2039, Cell* pointPass_2218, Cell* displacePoint_2181, Cell* atan2_2) {
    Value p_3212 = args[0];
    Value poses_3213 = args[1];
    Value over_3214 = args[2];
    Value positionsOnly_3215 = args[3];
    if (!((ctx.get(p_3212, Value{"movable"})).truth())) {
        prepareStrips_5011_179(ctx, Row{p_3212}, min_24, max_23);
    }
    const auto _values1 = Row{ctx.get(p_3212, Value{"relaxation"}), ctx.get(p_3212, Value{"movable"})};
    Value links_3216 = _values1[0];
    Value movable_3217 = _values1[1];
    Value rounds_3218 = dynamicPassLimit_4318_157(ctx, Row{p_3212})[0];
    Value passes_3219 = Value{std::min((rounds_3218).number(), (ctx.get(p_3212, Value{"stripPasses"})).number())};
    Value stop_3220 = ctx.get(p_3212, Value{"capsuleStop"});
    Value compact_3221 = ctx.get(p_3212, Value{"compact"});
    Value rows_3222 = ([&] { const Value _operand2 = compact_3221; return _operand2.truth() ? ctx.get(p_3212, Value{"offsetRows"}) : _operand2; }());
    if ((compact_3221).truth()) {
        put(ctx, { p_3212, Value{"projectingStrips"}, Value{true} });
        if ((rows_3222).truth()) {
            startCapsuleFrames_4890_174(ctx, Row{rows_3222, poses_3213, over_3214}, sqrt_22);
        }
    }
    {
        double _index3 = 1.0;
        const double _limit4 = (rounds_3218).number();
        for (; _index3 <= _limit4; ++_index3) {
            Value pass_3223 = Value{_index3};
            Value peak_3224 = Value{0.0};
            Value more_3225 = Value{false};
            if ((pass_3223 <= passes_3219)) {
                {
                    double _index6 = 1.0;
                    const double _limit7 = static_cast<double>(ctx.length(links_3216));
                    for (; _index6 <= _limit7; ++_index6) {
                        Value i_3226 = Value{_index6};
                        Value row_3227 = ctx.get(links_3216, i_3226);
                        if (((pass_3223 <= ctx.get(row_3227, Value{"passes"})) && ((pass_3223 == Value{1.0}) || !((ctx.get(row_3227, Value{"settled"})).truth())))) {
                            Value gain_3228 = ctx.get(row_3227, Value{"combined"});
                            Value last_3229 = ctx.get(row_3227, Value{"passes"});
                            if (((rounds_3218 == Value{1.0}) && (Value{1.0} < last_3229))) {
                                gain_3228 = Value{std::min(.9, ((gain_3228).number() * (2.0 - (gain_3228).number())))};
                                last_3229 = Value{1.0};
                            }
                            Value residual_3230 = call(ctx, { linkProjection_669->value, Row{row_3227, poses_3213, gain_3228} })[0];
                            if ((ctx.get(row_3227, Value{"refine"})).truth()) {
                                put(ctx, { row_3227, Value{"settled"}, Value{(residual_3230 <= Value{.0015})} });
                            }
                            if ((((compact_3221).truth() && !((ctx.get(row_3227, Value{"settled"})).truth())) && (pass_3223 < last_3229))) {
                                more_3225 = Value{true};
                            }
                            if ((Value{0.0} < residual_3230)) {
                                {
                                    const Value _table9 = ctx.get(row_3227, Value{"a"});
                                    const Value _key10 = Value{"linkMoved"};
                                    const Value _table11 = ctx.get(row_3227, Value{"b"});
                                    const Value _key12 = Value{"linkMoved"};
                                    const auto _values13 = Row{last_3229, last_3229};
                                    ctx.set(_table11, _key12, _values13[1]);
                                    ctx.set(_table9, _key10, _values13[0]);
                                }
                                if ((peak_3224 < residual_3230)) {
                                    peak_3224 = residual_3230;
                                }
                            }
                        }
                    }
                }
            }
            Value dynamic_3231 = Value{0.0};
            if ((compact_3221).truth()) {
                dynamic_3231 = projectStripCapsules_4906_175(ctx, Row{p_3212, over_3214, ([&] { const Value _operand14 = Value{(pass_3223 == Value{1.0})}; return _operand14.truth() ? sweptImpact_1882->value : _operand14; }())}, dynamicEndpoints_1040, sqrt_22, min_24, pushEdge_518, abs_25, max_23, Contacts_431)[0];
                if ((((ctx.get(p_3212, Value{"display"})).truth() && (pass_3223 < rounds_3218)) && (stop_3220 < dynamic_3231))) {
                    {
                        double _index15 = 1.0;
                        const double _limit16 = static_cast<double>(ctx.length(links_3216));
                        for (; _index15 <= _limit16; ++_index15) {
                            Value i_3232 = Value{_index15};
                            Value row_3233 = ctx.get(links_3216, i_3232);
                            if (((ctx.get(row_3233, Value{"width"})).truth() && (Value{0.0} < call(ctx, { linkProjection_669->value, Row{ctx.get(row_3233, Value{"width"}), poses_3213} })[0]))) {
                                {
                                    const Value _table18 = ctx.get(row_3233, Value{"a"});
                                    const Value _key19 = Value{"linkMoved"};
                                    const Value _table20 = ctx.get(row_3233, Value{"b"});
                                    const Value _key21 = Value{"linkMoved"};
                                    const auto _values22 = Row{pass_3223, pass_3223};
                                    ctx.set(_table20, _key21, _values22[1]);
                                    ctx.set(_table18, _key19, _values22[0]);
                                }
                            }
                        }
                    }
                }
            }
            else if ((ctx.get(p_3212, Value{"dynamic"})).truth()) {
                dynamic_3231 = call(ctx, { projectDynamic_1545->value, Row{p_3212, over_3214, ([&] { const Value _operand23 = Value{(pass_3223 == Value{1.0})}; return _operand23.truth() ? sweptImpact_1882->value : _operand23; }())} })[0];
            }
            if (((peak_3224 == Value{0.0}) && (dynamic_3231 == Value{0.0}))) {
                break;
            }
            {
                double _index24 = 1.0;
                const double _limit25 = static_cast<double>(ctx.length(movable_3217));
                for (; _index24 <= _limit25; ++_index24) {
                    Value i_3234 = Value{_index24};
                    Value states_3235 = ctx.get(movable_3217, i_3234);
                    if (((ctx.get(states_3235, Value{"linkMoved"})).truth() || (ctx.get(states_3235, Value{"dynamicDirty"})).truth())) {
                        Value ch_3236 = ctx.get(states_3235, Value{"chain"});
                        Value first_3237 = ([&] { const Value _operand27 = ([&] { const Value _operand28 = ctx.get(states_3235, Value{"linkMoved"}); return _operand28.truth() ? Value{2.0} : _operand28; }()); return !_operand27.truth() ? Value{std::max(2.0, (ctx.get(states_3235, Value{"dynamicDirty"})).number())} : _operand27; }());
                        if ((ctx.get(states_3235, Value{"pointContacts"})).truth()) {
                            Value inside_3238 = Value{};
                            if ((first_3237 == Value{2.0})) {
                                const auto _values29 = fitPoints_4005_148(ctx, Row{states_3235}, sqrt_22, coneDirection_1620);
                                Value __3239 = _values29[0];
                                Value checked_3240 = _values29[1];
                                inside_3238 = checked_3240;
                            }
                            else {
                                call(ctx, { fitChain_1770->value, Row{ch_3236, states_3235, first_3237} });
                            }
                            if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(states_3235, Value{"groups"})))})) {
                                revisitPoints_4064_149(ctx, Row{ch_3236, states_3235, p_3212, inside_3238, first_3237}, activeContacts_1918, projectImpact_1851, pushEdge_518, Contacts_431, max_23, fitChain_1770, sqrt_22, min_24, sweptImpact_1882);
                            }
                        }
                        else {
                            call(ctx, { fitChain_1770->value, Row{ch_3236, states_3235, first_3237} });
                            resolveEdges_3337_134(ctx, Row{ch_3236, states_3235, p_3212, Value{false}, Value{true}}, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, sweptImpact_1882, pointPass_2218, displacePoint_2181, sqrt_22, min_24);
                        }
                        {
                            const Value _table30 = states_3235;
                            const Value _key31 = Value{"linkMoved"};
                            const Value _table32 = states_3235;
                            const Value _key33 = Value{"dynamicDirty"};
                            const auto _values34 = Row{Value{}, Value{}};
                            ctx.set(_table32, _key33, _values34[1]);
                            ctx.set(_table30, _key31, _values34[0]);
                        }
                    }
                }
            }
            if ((compact_3221).truth()) {
                if ((!((more_3225).truth()) && (dynamic_3231 <= stop_3220))) {
                    break;
                }
            }
            else {
                if ((((peak_3224 < Value{1e-6}) || ((passes_3219 <= pass_3223) && (ctx.get(p_3212, Value{"live"})).truth())) && (dynamic_3231 < Value{1e-5}))) {
                    break;
                }
                if (((passes_3219 <= pass_3223) && !((ctx.get(p_3212, Value{"dynamic"})).truth()))) {
                    break;
                }
            }
        }
    }
    if ((compact_3221).truth()) {
        put(ctx, { p_3212, Value{"projectingStrips"}, Value{} });
        if ((((positionsOnly_3215).truth() && (rows_3222).truth()) && (ctx.get(p_3212, Value{"dynamicOnly"})).truth())) {
            startCapsuleFrames_4890_174(ctx, Row{rows_3222, poses_3213, over_3214}, sqrt_22);
        }
        else if (((positionsOnly_3215).truth() && (rows_3222).truth())) {
            call(ctx, { stripFrames_765->value, Row{p_3212, poses_3213, over_3214, Value{true}, rows_3222} });
        }
    }
    if (!((positionsOnly_3215).truth())) {
        {
            double _index35 = 1.0;
            const double _limit36 = static_cast<double>(ctx.length(ctx.get(p_3212, Value{"chains"})));
            for (; _index35 <= _limit36; ++_index35) {
                Value n_3241 = Value{_index35};
                Value states_3242 = ctx.get(ctx.get(p_3212, Value{"chains"}), n_3241);
                if (!((ctx.get(states_3242, Value{"strip"})).truth())) {
                    writeOverrides_3625_136(ctx, Row{ctx.get(ctx.get(p_3212, Value{"order"}), n_3241), states_3242, poses_3213, over_3214}, sqrt_22);
                }
            }
        }
        if (!((ctx.get(p_3212, Value{"dynamicOnly"})).truth())) {
            call(ctx, { stripFrames_765->value, Row{p_3212, poses_3213, over_3214, Value{true}} });
        }
    }
    rememberDynamic_2163_94(ctx, Row{p_3212, over_3214}, dynamicEndpoints_1040, sqrt_22, atan2_2, min_24, max_23, abs_25);
    return {};
}

// IAS reference, line 5181
Row prepareGuidedLinks_5181_181(Context& ctx, const Row& args, Cell* sqrt_22, Cell* max_23) {
    Value obj_3244 = args[0];
    Value p_3245 = args[1];
    Value targets_3246 = args[2];
    Value fixed_3247 = args[3];
    if ((ctx.get(p_3245, Value{"dynamicOnly"})).truth()) {
        if (!((ctx.get(p_3245, Value{"compact"})).truth())) {
            {
                const Value _table1 = p_3245;
                const Value _key2 = Value{"compact"};
                const Value _table3 = p_3245;
                const Value _key4 = Value{"links"};
                const auto _values5 = Row{Value{true}, ctx.table()};
                ctx.set(_table3, _key4, _values5[1]);
                ctx.set(_table1, _key2, _values5[0]);
            }
            if ((ctx.get(p_3245, Value{"dynamicRotation"})).truth()) {
                put(ctx, { p_3245, Value{"offsetRows"}, ctx.table() });
                Value seen_3248 = ctx.table();
                {
                    const Value _table7 = ctx.get(p_3245, Value{"dynamic"});
                    for (int _index8 = 1;; ++_index8) {
                        const Value _entry6 = ctx.get(_table7, Value{_index8});
                        if (_entry6.isNil()) break;
                        Value __3249 = Value{_index8};
                        Value bar_3250 = _entry6;
                        if (!((ctx.get(bar_3250, Value{"atJoints"})).truth())) {
                            {
                                const Value _table10 = ctx.table(Row{ctx.get(bar_3250, Value{"ownerA"}), ctx.get(bar_3250, Value{"ownerB"})});
                                for (int _index11 = 1;; ++_index11) {
                                    const Value _entry9 = ctx.get(_table10, Value{_index11});
                                    if (_entry9.isNil()) break;
                                    Value __3251 = Value{_index11};
                                    Value owner_3252 = _entry9;
                                    if (((ctx.get(owner_3252, Value{"rotationReaders"})).truth() && !((ctx.get(seen_3248, owner_3252)).truth()))) {
                                        const auto _values12 = Row{ctx.get(owner_3252, Value{"dynamicChain"}), ctx.get(owner_3252, Value{"dynamicIndex"})};
                                        Value chain_3253 = _values12[0];
                                        Value index_3254 = _values12[1];
                                        Value peer_3255 = ctx.get(chain_3253, ([&] { const Value _operand13 = ([&] { const Value _operand14 = Value{(index_3254 < Value{static_cast<double>(ctx.length(chain_3253))})}; return _operand14.truth() ? Value{((index_3254).number() + 1.0)} : _operand14; }()); return !_operand13.truth() ? Value{((index_3254).number() - 1.0)} : _operand13; }()));
                                        put(ctx, { ctx.get(p_3245, Value{"offsetRows"}), Value{(static_cast<double>(ctx.length(ctx.get(p_3245, Value{"offsetRows"}))) + 1.0)}, ctx.table(Row{owner_3252, peer_3255, Value{}, Value{}, ctx.get(owner_3252, Value{"node"})}) });
                                        put(ctx, { seen_3248, owner_3252, Value{true} });
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return Row{};
    }
    put(ctx, { p_3245, Value{"guided"}, Value{true} });
    prepareLinks_807_52(ctx, Row{p_3245, targets_3246, fixed_3247}, sqrt_22, max_23);
    if (((ctx.get(ctx.get(obj_3244, Value{"garment"}), Value{"compact"})).truth() && !((ctx.get(p_3245, Value{"compact"})).truth()))) {
        put(ctx, { p_3245, Value{"compact"}, Value{true} });
        if ((ctx.get(p_3245, Value{"dynamicRotation"})).truth()) {
            put(ctx, { p_3245, Value{"offsetRows"}, call(ctx, { ctx.global("assert"), offsetStripRows_4136_150(ctx, Row{p_3245}) })[0] });
        }
    }
    return {};
}

// IAS reference, line 5217
Row resolveStripPoints_5217_182(Context& ctx, const Row& args, Cell* sweptImpact_1882, Cell* activeContacts_1918, Cell* refreshEdge_2009, Cell* separateEdge_2137, Cell* projectPoint_2203, Cell* projectImpact_1851, Cell* max_23, Cell* pushEdge_518, Cell* Contacts_431, Cell* carryImpact_2039, Cell* fitChain_1770, Cell* pointPass_2218, Cell* displacePoint_2181, Cell* sqrt_22, Cell* min_24) {
    Value ch_3257 = args[0];
    Value states_3258 = args[1];
    Value p_3259 = args[2];
    Value reset_3260 = args[3];
    if ((Value{static_cast<double>(ctx.length(ctx.get(states_3258, Value{"groups"})))} == Value{0.0})) {
        return Row{};
    }
    if ((reset_3260).truth()) {
        put(ctx, { states_3258, Value{"pointList"}, Value{} });
        return resolveEdges_3337_134(ctx, Row{ch_3257, states_3258, p_3259, Value{true}}, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, sweptImpact_1882, pointPass_2218, displacePoint_2181, sqrt_22, min_24);
    }
    Value points_3261 = ctx.get(states_3258, Value{"pointList"});
    if (((points_3261 == Value{}) && !((ctx.get(states_3258, Value{"contactGroups"})).truth()))) {
        return resolveEdges_3337_134(ctx, Row{ch_3257, states_3258, p_3259, Value{false}, Value{false}, Value{!((ctx.get(p_3259, Value{"display"})).truth())}}, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, sweptImpact_1882, pointPass_2218, displacePoint_2181, sqrt_22, min_24);
    }
    if ((points_3261 == Value{})) {
        points_3261 = Value{false};
        if ((([&] { const Value _operand1 = ctx.get(ch_3257, Value{"segment_count"}); return !_operand1.truth() ? Value{0.0} : _operand1; }()) == Value{0.0})) {
            points_3261 = ctx.table();
            {
                const Value _table3 = ctx.get(states_3258, Value{"groups"});
                for (int _index4 = 1;; ++_index4) {
                    const Value _entry2 = ctx.get(_table3, Value{_index4});
                    if (_entry2.isNil()) break;
                    Value i_3262 = Value{_index4};
                    Value group_3263 = _entry2;
                    Value layout_3264 = ctx.get(ctx.get(states_3258, Value{"contactGroups"}), i_3262);
                    Value c_3265 = ctx.get(ctx.get(p_3259, Value{"cols"}), ctx.get(group_3263, Value{"collider"}));
                    if (((!((layout_3264).truth()) || (ctx.get(c_3265, Value{"inside"})).truth()) || (ctx.get(c_3265, Value{9.0}) == Value{2.0}))) {
                        points_3261 = Value{false};
                        break;
                    }
                    {
                        const Value _table6 = layout_3264;
                        for (int _index7 = 1;; ++_index7) {
                            const Value _entry5 = ctx.get(_table6, Value{_index7});
                            if (_entry5.isNil()) break;
                            Value __3266 = Value{_index7};
                            Value pair_3267 = _entry5;
                            if ((((ctx.get(pair_3267, Value{"useEdge"})).truth() || (ctx.get(ctx.get(ctx.get(ch_3257, Value{"j"}), ctx.get(pair_3267, Value{"node"})), Value{11.0})).truth()) || (Value{24.0} <= Value{static_cast<double>(ctx.length(points_3261))}))) {
                                points_3261 = Value{false};
                                break;
                            }
                            put(ctx, { points_3261, Value{(static_cast<double>(ctx.length(points_3261)) + 1.0)}, pair_3267 });
                        }
                    }
                    if (!((points_3261).truth())) {
                        break;
                    }
                }
            }
        }
        if ((points_3261).truth()) {
            put(ctx, { points_3261, Value{"suffix"}, ctx.table() });
            {
                double _index8 = 3.0;
                const double _limit9 = static_cast<double>(ctx.length(states_3258));
                for (; _index8 <= _limit9; ++_index8) {
                    Value first_3268 = Value{_index8};
                    Value suffix_3269 = ctx.table();
                    {
                        const Value _table12 = points_3261;
                        for (int _index13 = 1;; ++_index13) {
                            const Value _entry11 = ctx.get(_table12, Value{_index13});
                            if (_entry11.isNil()) break;
                            Value __3270 = Value{_index13};
                            Value pair_3271 = _entry11;
                            if ((first_3268 <= ctx.get(pair_3271, Value{"node"}))) {
                                put(ctx, { suffix_3269, Value{(static_cast<double>(ctx.length(suffix_3269)) + 1.0)}, pair_3271 });
                            }
                        }
                    }
                    put(ctx, { ctx.get(points_3261, Value{"suffix"}), first_3268, suffix_3269 });
                }
            }
        }
        put(ctx, { states_3258, Value{"pointList"}, points_3261 });
    }
    if (!((points_3261).truth())) {
        return resolveEdges_3337_134(ctx, Row{ch_3257, states_3258, p_3259, Value{false}, Value{false}, Value{!((ctx.get(p_3259, Value{"display"})).truth())}}, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, sweptImpact_1882, pointPass_2218, displacePoint_2181, sqrt_22, min_24);
    }
    put(ctx, { states_3258, Value{"tick"}, Value{((ctx.get(states_3258, Value{"tick"})).number() + 1.0)} });
    Value pending_3272 = Value{false};
    {
        double _index14 = 1.0;
        const double _limit15 = static_cast<double>(ctx.length(points_3261));
        for (; _index14 <= _limit15; ++_index14) {
            Value i_3273 = Value{_index14};
            Value pair_3274 = ctx.get(points_3261, i_3273);
            const auto _values17 = Row{ctx.get(pair_3274, Value{"b"}), ctx.get(pair_3274, Value{"rB"}), ctx.get(ctx.get(p_3259, Value{"cols"}), ctx.get(pair_3274, Value{"collider"}))};
            Value b_3275 = _values17[0];
            Value r_3276 = _values17[1];
            Value c_3277 = _values17[2];
            const auto _values18 = Row{ctx.get(b_3275, Value{"before"}), ctx.get(c_3277, Value{"bounds"})};
            Value prior_3278 = _values18[0];
            Value box_3279 = _values18[1];
            {
                const Value _table19 = pair_3274;
                const Value _key20 = Value{"tick"};
                const Value _table21 = pair_3274;
                const Value _key22 = Value{"body"};
                const auto _values23 = Row{ctx.get(states_3258, Value{"tick"}), c_3277};
                ctx.set(_table21, _key22, _values23[1]);
                ctx.set(_table19, _key20, _values23[0]);
            }
            {
                const Value _table24 = pair_3274;
                const Value _key25 = Value{"pointV"};
                const Value _table26 = pair_3274;
                const Value _key27 = Value{"plane"};
                const Value _table28 = pair_3274;
                const Value _key29 = Value{"tipRevision"};
                const auto _values30 = Row{Value{}, Value{}, Value{}};
                ctx.set(_table28, _key29, _values30[2]);
                ctx.set(_table26, _key27, _values30[1]);
                ctx.set(_table24, _key25, _values30[0]);
            }
            if ((((((((ctx.get(box_3279, Value{3.0}) <= Value{((ctx.get(b_3275, Value{3.0})).number() + (r_3276).number())}) || (ctx.get(box_3279, Value{3.0}) <= Value{((ctx.get(prior_3278, Value{3.0})).number() + (r_3276).number())})) && ((Value{((ctx.get(b_3275, Value{3.0})).number() - (r_3276).number())} <= ctx.get(box_3279, Value{6.0})) || (Value{((ctx.get(prior_3278, Value{3.0})).number() - (r_3276).number())} <= ctx.get(box_3279, Value{6.0})))) && ((ctx.get(box_3279, Value{1.0}) <= Value{((ctx.get(b_3275, Value{1.0})).number() + (r_3276).number())}) || (ctx.get(box_3279, Value{1.0}) <= Value{((ctx.get(prior_3278, Value{1.0})).number() + (r_3276).number())}))) && ((Value{((ctx.get(b_3275, Value{1.0})).number() - (r_3276).number())} <= ctx.get(box_3279, Value{4.0})) || (Value{((ctx.get(prior_3278, Value{1.0})).number() - (r_3276).number())} <= ctx.get(box_3279, Value{4.0})))) && ((ctx.get(box_3279, Value{2.0}) <= Value{((ctx.get(b_3275, Value{2.0})).number() + (r_3276).number())}) || (ctx.get(box_3279, Value{2.0}) <= Value{((ctx.get(prior_3278, Value{2.0})).number() + (r_3276).number())}))) && ((Value{((ctx.get(b_3275, Value{2.0})).number() - (r_3276).number())} <= ctx.get(box_3279, Value{5.0})) || (Value{((ctx.get(prior_3278, Value{2.0})).number() - (r_3276).number())} <= ctx.get(box_3279, Value{5.0}))))) {
                const auto _values31 = call(ctx, { sweptImpact_1882->value, Row{prior_3278, prior_3278, b_3275, b_3275, ctx.get(ctx.get(p_3259, Value{"oldCols"}), ctx.get(pair_3274, Value{"collider"})), c_3277, r_3276, r_3276, Value{}, pair_3274} });
                Value hit_3280 = _values31[0];
                Value v_3281 = _values31[1];
                Value x_3282 = _values31[2];
                Value y_3283 = _values31[3];
                Value z_3284 = _values31[4];
                if ((hit_3280).truth()) {
                    {
                        const Value _table32 = pair_3274;
                        const Value _key33 = Value{"pointV"};
                        const Value _table34 = pair_3274;
                        const Value _key35 = Value{"px"};
                        const Value _table36 = pair_3274;
                        const Value _key37 = Value{"py"};
                        const Value _table38 = pair_3274;
                        const Value _key39 = Value{"pz"};
                        const auto _values40 = Row{v_3281, x_3282, y_3283, z_3284};
                        ctx.set(_table38, _key39, _values40[3]);
                        ctx.set(_table36, _key37, _values40[2]);
                        ctx.set(_table34, _key35, _values40[1]);
                        ctx.set(_table32, _key33, _values40[0]);
                    }
                }
                if (((hit_3280).truth() || ((ctx.get(pair_3274, Value{"tipRevision"})).truth() && (ctx.get(pair_3274, Value{"tipGap"}) < Value{(-1e-7)})))) {
                    pending_3272 = Value{true};
                }
            }
        }
    }
    put(ctx, { points_3261, Value{"clear"}, Value{!((pending_3272).truth())} });
    if ((pending_3272).truth()) {
        revisitPoints_4064_149(ctx, Row{ch_3257, states_3258, p_3259, Value{false}}, activeContacts_1918, projectImpact_1851, pushEdge_518, Contacts_431, max_23, fitChain_1770, sqrt_22, min_24, sweptImpact_1882);
    }
    return {};
}

// IAS reference, line 5284
Row directStep_5284_183(Context& ctx, const Row& args, Cell* integrate_2333, Cell* generation_3014, Cell* updateColliderBounds_487, Cell* Contacts_431, Cell* abs_25, Cell* sqrt_22, Cell* sweptImpact_1882, Cell* activeContacts_1918, Cell* refreshEdge_2009, Cell* separateEdge_2137, Cell* projectPoint_2203, Cell* projectImpact_1851, Cell* max_23, Cell* pushEdge_518, Cell* carryImpact_2039, Cell* fitChain_1770, Cell* pointPass_2218, Cell* displacePoint_2181, Cell* min_24, Cell* linkProjection_669, Cell* projectDynamic_1545, Cell* stripFrames_765, Cell* coneDirection_1620, Cell* dynamicEndpoints_1040, Cell* atan2_2) {
    Value obj_3286 = args[0];
    Value raw_3287 = args[1];
    Value reset_3288 = args[2];
    Value fitGroups_3289 = args[3];
    Value p_3290 = ctx.get(ctx.get(obj_3286, Value{"profiles"}), Value{1.0});
    Value targets_3291 = call(ctx, { ctx.get(ctx.get(obj_3286, Value{"garment"}), Value{"targets"}), Row{raw_3287, p_3290} })[0];
    put(ctx, { p_3290, Value{"targets"}, targets_3291 });
    if (((ctx.get(p_3290, Value{"bucket"})).truth() || (ctx.get(p_3290, Value{"borrowable"})).truth())) {
        borrowComponents_4665_167(ctx, Row{p_3290, targets_3291, ctx.get(obj_3286, Value{"overrides"}), reset_3288}, generation_3014);
        if ((ctx.get(ctx.get(p_3290, Value{"directGroup"}), Value{"borrowed"})).truth()) {
            return Row{([&] { const Value _operand1 = ([&] { const Value _operand2 = reset_3288; return _operand2.truth() ? ctx.get(obj_3286, Value{"overrides"}) : _operand2; }()); return !_operand1.truth() ? ctx.get(obj_3286, Value{"direct"}) : _operand1; }())};
        }
    }
    collider_points_586_34(ctx, Row{p_3290, raw_3287}, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22);
    {
        double _index3 = 1.0;
        const double _limit4 = static_cast<double>(ctx.length(ctx.get(p_3290, Value{"chains"})));
        for (; _index3 <= _limit4; ++_index3) {
            Value n_3292 = Value{_index3};
            const auto _values6 = Row{ctx.get(ctx.get(p_3290, Value{"order"}), n_3292), ctx.get(ctx.get(p_3290, Value{"chains"}), n_3292)};
            Value ch_3293 = _values6[0];
            Value states_3294 = _values6[1];
            put(ctx, { states_3294, Value{"garmentFrames"}, targets_3291 });
            call(ctx, { integrate_2333->value, Row{ch_3293, states_3294, targets_3291, ctx.get(obj_3286, Value{"overrides"}), reset_3288} });
            resolveStripPoints_5217_182(ctx, Row{ch_3293, states_3294, p_3290, reset_3288}, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, pointPass_2218, displacePoint_2181, sqrt_22, min_24);
            if ((reset_3288).truth()) {
                writeOverrides_3625_136(ctx, Row{ch_3293, states_3294, targets_3291, ctx.get(obj_3286, Value{"overrides"})}, sqrt_22);
            }
        }
    }
    prepareGuidedLinks_5181_181(ctx, Row{obj_3286, p_3290, targets_3291}, sqrt_22, max_23);
    if ((reset_3288).truth()) {
        if ((ctx.get(p_3290, Value{"dynamicOnly"})).truth()) {
            call(ctx, { fitGroups_3289, Row{p_3290, targets_3291, ctx.get(obj_3286, Value{"overrides"}), Value{true}} });
        }
        else {
            solveIslands_4336_158(ctx, Row{p_3290, targets_3291, ctx.get(obj_3286, Value{"overrides"}), Value{true}}, linkProjection_669, max_23, projectDynamic_1545, sweptImpact_1882, fitChain_1770, stripFrames_765, sqrt_22, min_24, coneDirection_1620, activeContacts_1918, projectImpact_1851, pushEdge_518, Contacts_431, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, dynamicEndpoints_1040, atan2_2, abs_25);
        }
        {
            const Value _table8 = ctx.get(p_3290, Value{"chains"});
            for (int _index9 = 1;; ++_index9) {
                const Value _entry7 = ctx.get(_table8, Value{_index9});
                if (_entry7.isNil()) break;
                Value __3295 = Value{_index9};
                Value states_3296 = _entry7;
                put(ctx, { states_3296, Value{"dynamicDirty"}, Value{} });
            }
        }
    }
    else {
        solveStrips_5071_180(ctx, Row{p_3290, targets_3291, ctx.get(obj_3286, Value{"overrides"}), Value{!((ctx.get(obj_3286, Value{"live"})).truth())}}, min_24, linkProjection_669, sweptImpact_1882, projectDynamic_1545, max_23, fitChain_1770, stripFrames_765, sqrt_22, dynamicEndpoints_1040, pushEdge_518, abs_25, Contacts_431, coneDirection_1620, activeContacts_1918, projectImpact_1851, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, atan2_2);
    }
    if (((ctx.get(p_3290, Value{"directGroup"})).truth() && (ctx.get(ctx.get(p_3290, Value{"directGroup"}), Value{"record"})).truth())) {
        saveComponent_4728_168(ctx, Row{ctx.get(p_3290, Value{"directGroup"}), ctx.get(p_3290, Value{"saveTick"})});
    }
    return Row{([&] { const Value _operand10 = ([&] { const Value _operand11 = ([&] { const Value _operand12 = reset_3288; return !_operand12.truth() ? ctx.get(obj_3286, Value{"live"}) : _operand12; }()); return _operand11.truth() ? ctx.get(obj_3286, Value{"overrides"}) : _operand11; }()); return !_operand10.truth() ? ctx.get(obj_3286, Value{"direct"}) : _operand10; }())};
}

// IAS reference, line 5312
Row directDisplay_5312_184(Context& ctx, const Row& args, Cell* edgeFrame_1721, Cell* fitChain_1770, Cell* recoverTails_2648, Cell* generation_3014, Cell* updateColliderBounds_487, Cell* Contacts_431, Cell* abs_25, Cell* sqrt_22, Cell* max_23, Cell* min_24, Cell* sweptImpact_1882, Cell* activeContacts_1918, Cell* refreshEdge_2009, Cell* separateEdge_2137, Cell* projectPoint_2203, Cell* projectImpact_1851, Cell* pushEdge_518, Cell* carryImpact_2039, Cell* pointPass_2218, Cell* displacePoint_2181, Cell* linkProjection_669, Cell* projectDynamic_1545, Cell* stripFrames_765, Cell* dynamicEndpoints_1040, Cell* coneDirection_1620, Cell* atan2_2) {
    Value obj_3298 = args[0];
    Value raw_3299 = args[1];
    Value over_3300 = args[2];
    Value reset_3301 = args[3];
    Value sameSample_3302 = args[4];
    Value dt_3303 = args[5];
    Value p_3304 = ctx.get(ctx.get(obj_3298, Value{"profiles"}), Value{1.0});
    Value fixed_3305 = ([&] { const Value _operand1 = sameSample_3302; return _operand1.truth() ? ctx.get(ctx.get(sameSample_3302, Value{"profiles"}), Value{1.0}) : _operand1; }());
    if ((reset_3301).truth()) {
        put(ctx, { p_3304, Value{"tailClock"}, Value{} });
    }
    else if ((ctx.get(p_3304, Value{"tails"})).truth()) {
        put(ctx, { p_3304, Value{"tailClock"}, Value{((([&] { const Value _operand2 = ctx.get(p_3304, Value{"tailClock"}); return !_operand2.truth() ? Value{0.0} : _operand2; }())).number() + (([&] { const Value _operand3 = dt_3303; return !_operand3.truth() ? Value{(1.0 / 60.0)} : _operand3; }())).number())} });
    }
    Value targets_3306 = ([&] { const Value _operand4 = ([&] { const Value _operand5 = fixed_3305; return _operand5.truth() ? ctx.get(fixed_3305, Value{"targets"}) : _operand5; }()); return !_operand4.truth() ? call(ctx, { ctx.get(ctx.get(obj_3298, Value{"garment"}), Value{"targets"}), Row{raw_3299, p_3304} })[0] : _operand4; }());
    if (((ctx.get(p_3304, Value{"bucket"})).truth() || (ctx.get(p_3304, Value{"borrowable"})).truth())) {
        borrowComponents_4665_167(ctx, Row{p_3304, targets_3306, over_3300, reset_3301}, generation_3014);
        if ((ctx.get(ctx.get(p_3304, Value{"directGroup"}), Value{"borrowed"})).truth()) {
            return Row{over_3300};
        }
    }
    if ((((fixed_3305).truth() && (ctx.get(fixed_3305, Value{"directGroup"})).truth()) && (ctx.get(ctx.get(fixed_3305, Value{"directGroup"}), Value{"borrowed"})).truth())) {
        fixed_3305 = Value{};
    }
    collider_points_586_34(ctx, Row{p_3304, raw_3299, fixed_3305}, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22);
    {
        double _index6 = 1.0;
        const double _limit7 = static_cast<double>(ctx.length(ctx.get(p_3304, Value{"chains"})));
        for (; _index6 <= _limit7; ++_index6) {
            Value n_3307 = Value{_index6};
            const auto _values9 = Row{ctx.get(ctx.get(p_3304, Value{"order"}), n_3307), ctx.get(ctx.get(p_3304, Value{"chains"}), n_3307)};
            Value ch_3308 = _values9[0];
            Value states_3309 = _values9[1];
            put(ctx, { states_3309, Value{"garmentFrames"}, targets_3306 });
            if ((reset_3301).truth()) {
                put(ctx, { states_3309, Value{"pointList"}, Value{} });
            }
            Value base_3310 = ([&] { const Value _operand10 = fixed_3305; return _operand10.truth() ? ctx.get(ctx.get(fixed_3305, Value{"chains"}), n_3307) : _operand10; }());
            Value bias_3311 = ([&] { const Value _operand11 = ([&] { const Value _operand12 = ctx.get(p_3304, Value{"tails"}); return _operand12.truth() ? tailWeight_3975_147(ctx, Row{p_3304, states_3309, ch_3308, targets_3306, dt_3303, reset_3301}, abs_25, max_23, min_24)[0] : _operand12; }()); return !_operand11.truth() ? Value{0.0} : _operand11; }());
            {
                double _index13 = 1.0;
                const double _limit14 = static_cast<double>(ctx.length(states_3309));
                for (; _index13 <= _limit14; ++_index13) {
                    Value j_3312 = Value{_index13};
                    Value k_3313 = ctx.get(states_3309, j_3312);
                    remember_2567_111(ctx, Row{k_3313});
                    Value shown_3314 = ([&] { const Value _operand16 = ctx.get(over_3300, ctx.get(k_3313, Value{"node"})); return !_operand16.truth() ? ctx.get(raw_3299, ctx.get(k_3313, Value{"node"})) : _operand16; }());
                    const auto _values17 = Row{ctx.get(shown_3314, Value{1.0}), ctx.get(shown_3314, Value{2.0}), ctx.get(shown_3314, Value{3.0})};
                    Value x_3315 = _values17[0];
                    Value y_3316 = _values17[1];
                    Value z_3317 = _values17[2];
                    if (((Value{1.0} < j_3312) && !((reset_3301).truth()))) {
                        put(ctx, { k_3313, Value{1.0}, Value{((x_3315).number() + (((ctx.get(k_3313, Value{1.0})).number() - (ctx.get(k_3313, Value{"requestX"})).number()) / 3.0))} });
                        put(ctx, { k_3313, Value{2.0}, Value{((y_3316).number() + (((ctx.get(k_3313, Value{2.0})).number() - (ctx.get(k_3313, Value{"requestY"})).number()) / 3.0))} });
                        put(ctx, { k_3313, Value{3.0}, Value{((z_3317).number() + (((ctx.get(k_3313, Value{3.0})).number() - (ctx.get(k_3313, Value{"requestZ"})).number()) / 3.0))} });
                        if ((Value{0.0} < bias_3311)) {
                            Value goal_3318 = ctx.get(targets_3306, ctx.get(k_3313, Value{"node"}));
                            Value w_3319 = Value{((bias_3311).number() * ((j_3312).number() - 1.0))};
                            if ((j_3312 == Value{static_cast<double>(ctx.length(states_3309))})) {
                                w_3319 = Value{((w_3319).number() * .5)};
                            }
                            put(ctx, { k_3313, Value{1.0}, Value{((ctx.get(k_3313, Value{1.0})).number() + (((ctx.get(goal_3318, Value{1.0})).number() - (ctx.get(k_3313, Value{1.0})).number()) * (w_3319).number()))} });
                            put(ctx, { k_3313, Value{2.0}, Value{((ctx.get(k_3313, Value{2.0})).number() + (((ctx.get(goal_3318, Value{2.0})).number() - (ctx.get(k_3313, Value{2.0})).number()) * (w_3319).number()))} });
                            put(ctx, { k_3313, Value{3.0}, Value{((ctx.get(k_3313, Value{3.0})).number() + (((ctx.get(goal_3318, Value{3.0})).number() - (ctx.get(k_3313, Value{3.0})).number()) * (w_3319).number()))} });
                        }
                        put(ctx, { k_3313, Value{"animation"}, ([&] { const Value _operand18 = ([&] { const Value _operand19 = Value{(j_3312 < Value{static_cast<double>(ctx.length(states_3309))})}; return _operand19.truth() ? base_3310 : _operand19; }()); return _operand18.truth() ? ctx.get(base_3310, j_3312) : _operand18; }()) });
                        if (!((ctx.get(k_3313, Value{"animation"})).truth())) {
                            call(ctx, { edgeFrame_1721->value, Row{k_3313, ctx.get(ctx.get(ch_3308, Value{"j"}), j_3312), ctx.get(targets_3306, ctx.get(ctx.get(states_3309, Value{((j_3312).number() - 1.0)}), Value{"node"})), ctx.get(targets_3306, ctx.get(k_3313, Value{"node"}))} });
                        }
                    }
                    else {
                        {
                            const Value _table20 = k_3313;
                            const Value _key21 = Value{1.0};
                            const Value _table22 = k_3313;
                            const Value _key23 = Value{2.0};
                            const Value _table24 = k_3313;
                            const Value _key25 = Value{3.0};
                            const auto _values26 = Row{x_3315, y_3316, z_3317};
                            ctx.set(_table24, _key25, _values26[2]);
                            ctx.set(_table22, _key23, _values26[1]);
                            ctx.set(_table20, _key21, _values26[0]);
                        }
                    }
                    {
                        const Value _table27 = k_3313;
                        const Value _key28 = Value{"requestX"};
                        const Value _table29 = k_3313;
                        const Value _key30 = Value{"requestY"};
                        const Value _table31 = k_3313;
                        const Value _key32 = Value{"requestZ"};
                        const auto _values33 = Row{x_3315, y_3316, z_3317};
                        ctx.set(_table31, _key32, _values33[2]);
                        ctx.set(_table29, _key30, _values33[1]);
                        ctx.set(_table27, _key28, _values33[0]);
                    }
                }
            }
            if (!((reset_3301).truth())) {
                call(ctx, { fitChain_1770->value, Row{ch_3308, states_3309, Value{2.0}} });
                resolveStripPoints_5217_182(ctx, Row{ch_3308, states_3309, p_3304, Value{false}}, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, pointPass_2218, displacePoint_2181, sqrt_22, min_24);
            }
        }
    }
    if (!((reset_3301).truth())) {
        prepareGuidedLinks_5181_181(ctx, Row{obj_3298, p_3304, targets_3306, fixed_3305}, sqrt_22, max_23);
        solveStrips_5071_180(ctx, Row{p_3304, targets_3306, over_3300, Value{false}}, min_24, linkProjection_669, sweptImpact_1882, projectDynamic_1545, max_23, fitChain_1770, stripFrames_765, sqrt_22, dynamicEndpoints_1040, pushEdge_518, abs_25, Contacts_431, coneDirection_1620, activeContacts_1918, projectImpact_1851, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, atan2_2);
        if ((ctx.get(p_3304, Value{"tails"})).truth()) {
            call(ctx, { recoverTails_2648->value, Row{p_3304, targets_3306, over_3300, ([&] { const Value _operand34 = dt_3303; return !_operand34.truth() ? Value{(1.0 / 60.0)} : _operand34; }())} });
        }
    }
    else {
        rememberDynamic_2163_94(ctx, Row{p_3304, over_3300}, dynamicEndpoints_1040, sqrt_22, atan2_2, min_24, max_23, abs_25);
    }
    if (((ctx.get(p_3304, Value{"directGroup"})).truth() && (ctx.get(ctx.get(p_3304, Value{"directGroup"}), Value{"record"})).truth())) {
        saveComponent_4728_168(ctx, Row{ctx.get(p_3304, Value{"directGroup"})});
    }
    return Row{over_3300};
}

// IAS reference, line 5381
Row prepareSchedules_5381_185(Context& ctx, const Row& args) {
    Value p_3321 = args[0];
    Value over_3322 = args[1];
    Value components_3323 = linkComponents_1085_62(ctx, Row{p_3321})[0];
    Value schedules_3324 = ctx.table();
    Value active_3325 = ctx.table();
    {
        const Value _table2 = ([&] { const Value _operand4 = ctx.get(p_3321, Value{"activeDynamic"}); return !_operand4.truth() ? ctx.table() : _operand4; }());
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __3326 = Value{_index3};
            Value bar_3327 = _entry1;
            put(ctx, { active_3325, bar_3327, Value{true} });
        }
    }
    {
        const Value _table6 = components_3323;
        for (int _index7 = 1;; ++_index7) {
            const Value _entry5 = ctx.get(_table6, Value{_index7});
            if (_entry5.isNil()) break;
            Value __3328 = Value{_index7};
            Value g_3329 = _entry5;
            if (((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(g_3329, Value{"links"})))}) || (ctx.get(g_3329, Value{"bars"})).truth())) {
                Value links_3330 = ctx.table();
                {
                    const Value _table9 = ctx.get(g_3329, Value{"links"});
                    for (int _index10 = 1;; ++_index10) {
                        const Value _entry8 = ctx.get(_table9, Value{_index10});
                        if (_entry8.isNil()) break;
                        Value i_3331 = Value{_index10};
                        Value row_3332 = _entry8;
                        put(ctx, { links_3330, i_3331, ctx.get(row_3332, Value{"source"}) });
                    }
                }
                put(ctx, { g_3329, Value{"def"}, ([&] { auto _table11 = ctx.table(); put(ctx, { _table11, Value{"chains"}, ctx.get(ctx.get(p_3321, Value{"def"}), Value{"chains"}) }); put(ctx, { _table11, Value{"cols"}, ctx.get(ctx.get(p_3321, Value{"def"}), Value{"cols"}) }); put(ctx, { _table11, Value{"links"}, links_3330 }); put(ctx, { _table11, Value{"nested"}, ctx.get(g_3329, Value{"nested"}) }); return _table11; }()) });
                {
                    const Value _table12 = g_3329;
                    const Value _key13 = Value{"nodes"};
                    const Value _table14 = g_3329;
                    const Value _key15 = Value{"display"};
                    const Value _table16 = g_3329;
                    const Value _key17 = Value{"clockGuard"};
                    const auto _values18 = Row{ctx.get(p_3321, Value{"nodes"}), ctx.get(p_3321, Value{"display"}), ctx.get(p_3321, Value{"clockGuard"})};
                    ctx.set(_table16, _key17, _values18[2]);
                    ctx.set(_table14, _key15, _values18[1]);
                    ctx.set(_table12, _key13, _values18[0]);
                }
                if ((ctx.get(g_3329, Value{"bars"})).truth()) {
                    {
                        const Value _table19 = g_3329;
                        const Value _key20 = Value{"dynamic"};
                        const Value _table21 = g_3329;
                        const Value _key22 = Value{"activeDynamic"};
                        const Value _table23 = g_3329;
                        const Value _key24 = Value{"dynamicWatch"};
                        const auto _values25 = Row{ctx.table(), ctx.table(), ctx.table()};
                        ctx.set(_table23, _key24, _values25[2]);
                        ctx.set(_table21, _key22, _values25[1]);
                        ctx.set(_table19, _key20, _values25[0]);
                    }
                    Value watched_3333 = ctx.table();
                    {
                        const Value _table27 = ctx.get(g_3329, Value{"bars"});
                        for (int _index28 = 1;; ++_index28) {
                            const Value _entry26 = ctx.get(_table27, Value{_index28});
                            if (_entry26.isNil()) break;
                            Value __3334 = Value{_index28};
                            Value index_3335 = _entry26;
                            Value bar_3336 = ctx.get(ctx.get(p_3321, Value{"dynamic"}), index_3335);
                            put(ctx, { ctx.get(g_3329, Value{"dynamic"}), Value{(static_cast<double>(ctx.length(ctx.get(g_3329, Value{"dynamic"}))) + 1.0)}, bar_3336 });
                            if ((ctx.get(active_3325, bar_3336)).truth()) {
                                put(ctx, { ctx.get(g_3329, Value{"activeDynamic"}), Value{(static_cast<double>(ctx.length(ctx.get(g_3329, Value{"activeDynamic"}))) + 1.0)}, bar_3336 });
                            }
                            if (!((ctx.get(bar_3336, Value{"atJoints"})).truth())) {
                                put(ctx, { g_3329, Value{"dynamicRotation"}, Value{true} });
                            }
                            {
                                const Value _table30 = ctx.get(bar_3336, Value{"hits"});
                                for (int _index31 = 1;; ++_index31) {
                                    const Value _entry29 = ctx.get(_table30, Value{_index31});
                                    if (_entry29.isNil()) break;
                                    Value __3337 = Value{_index31};
                                    Value point_3338 = _entry29;
                                    Value k_3339 = ctx.get(point_3338, Value{"state"});
                                    if (((ctx.get(k_3339, Value{"watch"})).truth() && !((ctx.get(watched_3333, k_3339)).truth()))) {
                                        put(ctx, { ctx.get(g_3329, Value{"dynamicWatch"}), Value{(static_cast<double>(ctx.length(ctx.get(g_3329, Value{"dynamicWatch"}))) + 1.0)}, k_3339 });
                                        put(ctx, { watched_3333, k_3339, Value{true} });
                                    }
                                }
                            }
                        }
                    }
                }
                put(ctx, { g_3329, Value{"linkSchedule"}, bindLinkSchedule_4174_151(ctx, Row{g_3329, over_3322})[0] });
                if (((((ctx.get(g_3329, Value{"linkSchedule"}) == Value{"islands"}) && !((ctx.get(g_3329, Value{"offsetRows"})).truth())) && (Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(g_3329, Value{"links"})))})) && (compliantStrips_4828_171(ctx, Row{ctx.get(g_3329, Value{"def"})})[0]).truth())) {
                    put(ctx, { g_3329, Value{"linkSchedule"}, Value{"strips"} });
                    put(ctx, { g_3329, Value{"guided"}, ([&] { const Value _operand32 = ctx.get(p_3321, Value{"garmentOrder"}); return _operand32.truth() ? Value{!((ctx.get(g_3329, Value{"dynamic"})).truth())} : _operand32; }()) });
                }
                put(ctx, { schedules_3324, Value{(static_cast<double>(ctx.length(schedules_3324)) + 1.0)}, g_3329 });
            }
        }
    }
    return Row{schedules_3324, components_3323};
}

// IAS reference, line 5427
Row bindIndependent_5427_186(Context& ctx, const Row& args, Cell* max_23) {
    auto* s_3340 = ctx.cell(args[0]);
    const auto _values1 = Row{ctx.get(s_3340->value, Value{"sim"}), ctx.get(s_3340->value, Value{"display"})};
    Value sim_3341 = _values1[0];
    Value display_3342 = _values1[1];
    put(ctx, { ctx.get(ctx.get(sim_3341, Value{"profiles"}), Value{1.0}), Value{"tailRecovery"}, Value{(ctx.get(ctx.get(ctx.get(display_3342, Value{"profiles"}), Value{1.0}), Value{"tails"}) != Value{})} });
    const auto _values2 = Row{ctx.get(ctx.get(sim_3341, Value{"profiles"}), Value{1.0}), ctx.get(ctx.get(display_3342, Value{"profiles"}), Value{1.0})};
    Value p_3343 = _values2[0];
    Value q_3344 = _values2[1];
    if (!((ctx.get(p_3343, Value{"coupled"})).truth())) {
        if (!((ctx.get(s_3340->value, Value{"garment"})).truth())) {
            return Row{};
        }
        Value swept_3345 = Value{false};
        {
            const Value _table4 = ctx.get(p_3343, Value{"order"});
            for (int _index5 = 1;; ++_index5) {
                const Value _entry3 = ctx.get(_table4, Value{_index5});
                if (_entry3.isNil()) break;
                Value __3346 = Value{_index5};
                Value ch_3347 = _entry3;
                if ((Value{0.0} < ([&] { const Value _operand6 = ctx.get(ch_3347, Value{"segment_count"}); return !_operand6.truth() ? Value{0.0} : _operand6; }()))) {
                    swept_3345 = Value{true};
                    break;
                }
            }
        }
        if ((!((swept_3345).truth()) && !((ctx.get(ctx.get(p_3343, Value{"def"}), Value{"contactSubset"})).truth()))) {
            {
                const Value _table7 = p_3343;
                const Value _key8 = Value{"pointProfile"};
                const Value _table9 = q_3344;
                const Value _key10 = Value{"pointProfile"};
                const auto _values11 = Row{Value{true}, Value{true}};
                ctx.set(_table9, _key10, _values11[1]);
                ctx.set(_table7, _key8, _values11[0]);
            }
        }
    }
    if ((ctx.get(sim_3341, Value{"direct"})).truth()) {
        if (((ctx.get(ctx.get(s_3340->value, Value{"def"}), Value{"links"})).truth() && !((ctx.get(ctx.get(s_3340->value, Value{"def"}), Value{"dynamic"})).truth()))) {
            {
                const Value _table13 = ctx.table(Row{p_3343, q_3344});
                for (int _index14 = 1;; ++_index14) {
                    const Value _entry12 = ctx.get(_table13, Value{_index14});
                    if (_entry12.isNil()) break;
                    Value __3348 = Value{_index14};
                    Value profile_3349 = _entry12;
                    bindLinks_750_50(ctx, Row{profile_3349}, max_23);
                    put(ctx, { profile_3349, Value{"directGroup"}, ([&] { auto _table15 = ctx.table(); put(ctx, { _table15, Value{"direct"}, Value{true} }); put(ctx, { _table15, Value{"stream"}, Value{true} }); put(ctx, { _table15, Value{"display"}, ctx.get(profile_3349, Value{"display"}) }); put(ctx, { _table15, Value{"chains"}, ctx.get(profile_3349, Value{"chains"}) }); put(ctx, { _table15, Value{"order"}, ctx.get(profile_3349, Value{"order"}) }); put(ctx, { _table15, Value{"links"}, ctx.get(profile_3349, Value{"links"}) }); return _table15; }()) });
                    put(ctx, { profile_3349, Value{"schedules"}, ctx.table(Row{ctx.get(profile_3349, Value{"directGroup"})}) });
                }
            }
        }
        return Row{};
    }
    Value groups_3350 = Value{};
    Value views_3351 = Value{};
    if (((ctx.get(p_3343, Value{"coupled"})).truth() && ((ctx.get(ctx.get(s_3340->value, Value{"def"}), Value{"links"})).truth() || !((ctx.get(p_3343, Value{"dynamicOnly"})).truth())))) {
        if ((ctx.get(ctx.get(s_3340->value, Value{"def"}), Value{"links"})).truth()) {
            bindLinks_750_50(ctx, Row{p_3343}, max_23);
            bindLinks_750_50(ctx, Row{q_3344}, max_23);
        }
        else {
            {
                const Value _table16 = p_3343;
                const Value _key17 = Value{"links"};
                const Value _table18 = p_3343;
                const Value _key19 = Value{"stripRows"};
                const Value _table20 = q_3344;
                const Value _key21 = Value{"links"};
                const Value _table22 = q_3344;
                const Value _key23 = Value{"stripRows"};
                const auto _values24 = Row{ctx.table(), ctx.table(), ctx.table(), ctx.table()};
                ctx.set(_table22, _key23, _values24[3]);
                ctx.set(_table20, _key21, _values24[2]);
                ctx.set(_table18, _key19, _values24[1]);
                ctx.set(_table16, _key17, _values24[0]);
            }
        }
        {
            const Value _table25 = p_3343;
            const Value _key26 = Value{"schedules"};
            const auto _values27 = prepareSchedules_5381_185(ctx, Row{p_3343, ctx.get(sim_3341, Value{"overrides"})});
            groups_3350 = _values27[1];
            ctx.set(_table25, _key26, _values27[0]);
        }
        {
            const Value _table28 = q_3344;
            const Value _key29 = Value{"schedules"};
            const auto _values30 = prepareSchedules_5381_185(ctx, Row{q_3344, ctx.get(sim_3341, Value{"overrides"})});
            views_3351 = _values30[1];
            ctx.set(_table28, _key29, _values30[0]);
        }
    }
    else {
        groups_3350 = linkComponents_1085_62(ctx, Row{p_3343})[0];
        views_3351 = linkComponents_1085_62(ctx, Row{q_3344})[0];
    }
    const auto _values31 = Row{ctx.table(), ctx.table(), ctx.table()};
    auto* bones_3352 = ctx.cell(_values31[0]);
    auto* reader_3353 = ctx.cell(_values31[1]);
    auto* external_3354 = ctx.cell(_values31[2]);
    {
        const Value _table33 = ctx.get(ctx.get(s_3340->value, Value{"def"}), Value{"sources"});
        for (int _index34 = 1;; ++_index34) {
            const Value _entry32 = ctx.get(_table33, Value{_index34});
            if (_entry32.isNil()) break;
            Value __3355 = Value{_index34};
            Value id_3356 = _entry32;
            put(ctx, { external_3354->value, id_3356, Value{true} });
        }
    }
    {
        const Value _table36 = ctx.get(ctx.get(s_3340->value, Value{"def"}), Value{"localBones"});
        for (int _index37 = 1;; ++_index37) {
            const Value _entry35 = ctx.get(_table36, Value{_index37});
            if (_entry35.isNil()) break;
            Value __3357 = Value{_index37};
            Value b_3358 = _entry35;
            put(ctx, { bones_3352->value, ctx.get(b_3358, Value{1.0}), b_3358 });
            if ((ctx.get(b_3358, Value{7.0})).truth()) {
                put(ctx, { reader_3353->value, ctx.get(b_3358, Value{1.0}), Value{true} });
            }
        }
    }
    {
        const Value _table39 = ctx.get(ctx.get(s_3340->value, Value{"def"}), Value{"rules"});
        for (int _index40 = 1;; ++_index40) {
            const Value _entry38 = ctx.get(_table39, Value{_index40});
            if (_entry38.isNil()) break;
            Value __3359 = Value{_index40};
            Value rule_3360 = _entry38;
            {
                const Value _table42 = ctx.get(rule_3360, Value{"inputs"});
                for (int _index43 = 1;; ++_index43) {
                    const Value _entry41 = ctx.get(_table42, Value{_index43});
                    if (_entry41.isNil()) break;
                    Value __3361 = Value{_index43};
                    Value input_3362 = _entry41;
                    {
                        const Value _table44 = reader_3353->value;
                        const Value _key45 = ctx.get(input_3362, Value{1.0});
                        const Value _table46 = reader_3353->value;
                        const Value _key47 = ctx.get(input_3362, Value{2.0});
                        const auto _values48 = Row{Value{true}, Value{true}};
                        ctx.set(_table46, _key47, _values48[1]);
                        ctx.set(_table44, _key45, _values48[0]);
                    }
                }
            }
        }
    }
    {
        const Value _table50 = ctx.get(p_3343, Value{"colliders"});
        for (int _index51 = 1;; ++_index51) {
            const Value _entry49 = ctx.get(_table50, Value{_index51});
            if (_entry49.isNil()) break;
            Value __3363 = Value{_index51};
            Value i_3364 = _entry49;
            Value c_3365 = ctx.get(ctx.get(ctx.get(s_3340->value, Value{"def"}), Value{"cols"}), i_3364);
            {
                const Value _table52 = reader_3353->value;
                const Value _key53 = ctx.get(c_3365, Value{1.0});
                const Value _table54 = reader_3353->value;
                const Value _key55 = ctx.get(c_3365, Value{2.0});
                const auto _values56 = Row{Value{true}, Value{true}};
                ctx.set(_table54, _key55, _values56[1]);
                ctx.set(_table52, _key53, _values56[0]);
            }
        }
    }
    {
        const Value _table58 = ([&] { const Value _operand60 = ctx.get(p_3343, Value{"dynamic"}); return !_operand60.truth() ? ctx.table() : _operand60; }());
        for (int _index59 = 1;; ++_index59) {
            const Value _entry57 = ctx.get(_table58, Value{_index59});
            if (_entry57.isNil()) break;
            Value __3366 = Value{_index59};
            Value bar_3367 = _entry57;
            if ((ctx.get(bar_3367, Value{"facing"})).truth()) {
                put(ctx, { reader_3353->value, ctx.get(ctx.get(bar_3367, Value{"facing"}), Value{1.0}), Value{true} });
            }
        }
    }
    Value owner_3368 = ctx.table();
    {
        const Value _table62 = groups_3350;
        for (int _index63 = 1;; ++_index63) {
            const Value _entry61 = ctx.get(_table62, Value{_index63});
            if (_entry61.isNil()) break;
            Value __3369 = Value{_index63};
            Value g_3370 = _entry61;
            {
                const Value _table65 = ctx.get(g_3370, Value{"order"});
                for (int _index66 = 1;; ++_index66) {
                    const Value _entry64 = ctx.get(_table65, Value{_index66});
                    if (_entry64.isNil()) break;
                    Value __3371 = Value{_index66};
                    Value ch_3372 = _entry64;
                    if ((ctx.get(ch_3372, Value{"attach"})).truth()) {
                        put(ctx, { reader_3353->value, ctx.get(ch_3372, Value{"attach"}), Value{true} });
                    }
                    if (!((ctx.get(ch_3372, Value{"root_swing"})).truth())) {
                        put(ctx, { reader_3353->value, ctx.get(ctx.get(ctx.get(ctx.get(ch_3372, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0}), Value{true} });
                    }
                    {
                        double _index67 = (([&] { const Value _operand70 = ([&] { const Value _operand71 = ctx.get(ch_3372, Value{"root_swing"}); return _operand71.truth() ? Value{1.0} : _operand71; }()); return !_operand70.truth() ? Value{2.0} : _operand70; }())).number();
                        const double _limit68 = static_cast<double>(ctx.length(ctx.get(ch_3372, Value{"j"})));
                        for (; _index67 <= _limit68; ++_index67) {
                            Value j_3373 = Value{_index67};
                            Value id_3374 = ctx.get(ctx.get(ctx.get(ctx.get(ch_3372, Value{"j"}), j_3373), Value{1.0}), Value{1.0});
                            if ((ctx.get(owner_3368, id_3374)).truth()) {
                                put(ctx, { reader_3353->value, id_3374, Value{true} });
                            }
                            put(ctx, { owner_3368, id_3374, ch_3372 });
                        }
                    }
                }
            }
        }
    }
    auto* inherited_3375 = ctx.cell(ctx.table());
    {
        double _index72 = static_cast<double>(ctx.length(ctx.get(ctx.get(s_3340->value, Value{"def"}), Value{"localBones"})));
        const double _limit73 = 1.0;
        const double _stride74 = (-1.0);
        if (_stride74 == 0) throw std::runtime_error("zero loop stride");
        for (; _stride74 > 0 ? _index72 <= _limit73 : _index72 >= _limit73; _index72 += _stride74) {
            Value i_3376 = Value{_index72};
            Value b_3377 = ctx.get(ctx.get(ctx.get(s_3340->value, Value{"def"}), Value{"localBones"}), i_3376);
            if ((((ctx.get(inherited_3375->value, ctx.get(b_3377, Value{1.0}))).truth() || !((ctx.get(owner_3368, ctx.get(b_3377, Value{1.0}))).truth())) || (ctx.get(owner_3368, ctx.get(b_3377, Value{1.0})) != ctx.get(owner_3368, ctx.get(b_3377, Value{2.0}))))) {
                put(ctx, { inherited_3375->value, ctx.get(b_3377, Value{2.0}), Value{true} });
            }
            if ((((ctx.get(reader_3353->value, ctx.get(b_3377, Value{1.0}))).truth() || !((ctx.get(owner_3368, ctx.get(b_3377, Value{1.0}))).truth())) || (ctx.get(owner_3368, ctx.get(b_3377, Value{1.0})) != ctx.get(owner_3368, ctx.get(b_3377, Value{2.0}))))) {
                put(ctx, { reader_3353->value, ctx.get(b_3377, Value{2.0}), Value{true} });
            }
        }
    }
    const auto _values75 = Row{ctx.table(), Value{0.0}};
    Value nodes_3388 = _values75[0];
    Value count_3389 = _values75[1];
    Value readers_3390 = Value{false};
    {
        const Value _table77 = groups_3350;
        for (int _index78 = 1;; ++_index78) {
            const Value _entry76 = ctx.get(_table77, Value{_index78});
            if (_entry76.isNil()) break;
            Value i_3391 = Value{_index78};
            Value g_3392 = _entry76;
            Value positions_3393 = ([&] { const Value _operand79 = ([&] { const Value _operand80 = ctx.get(p_3343, Value{"schedules"}); return _operand80.truth() ? Value{(ctx.get(g_3392, Value{"linkSchedule"}) != Value{"ordered"})} : _operand80; }()); return _operand79.truth() ? Value{!((ctx.get(g_3392, Value{"dynamicRotation"})).truth())} : _operand79; }());
            Value stream_3394 = positions_3393;
            {
                const Value _table82 = ctx.get(g_3392, Value{"indices"});
                for (int _index83 = 1;; ++_index83) {
                    const Value _entry81 = ctx.get(_table82, Value{_index83});
                    if (_entry81.isNil()) break;
                    Value __3395 = Value{_index83};
                    Value n_3396 = _entry81;
                    Value ch_3397 = ctx.get(ctx.get(p_3343, Value{"order"}), n_3396);
                    const auto _values84 = independent_5517_187(ctx, Row{ch_3397}, external_3354, bones_3352, inherited_3375, reader_3353, s_3340);
                    Value sampled_3398 = _values84[0];
                    Value publish_3399 = _values84[1];
                    if ((sampled_3398).truth()) {
                        {
                            const Value _table85 = ctx.get(ctx.get(p_3343, Value{"chains"}), n_3396);
                            const Value _key86 = Value{"stream"};
                            const Value _table87 = ctx.get(ctx.get(q_3344, Value{"chains"}), n_3396);
                            const Value _key88 = Value{"stream"};
                            const auto _values89 = Row{Value{true}, Value{true}};
                            ctx.set(_table87, _key88, _values89[1]);
                            ctx.set(_table85, _key86, _values89[0]);
                        }
                        if ((publish_3399).truth()) {
                            {
                                const Value _table90 = ctx.get(ctx.get(p_3343, Value{"chains"}), n_3396);
                                const Value _key91 = Value{"publishDriven"};
                                const Value _table92 = ctx.get(ctx.get(q_3344, Value{"chains"}), n_3396);
                                const Value _key93 = Value{"publishDriven"};
                                const auto _values94 = Row{Value{true}, Value{true}};
                                ctx.set(_table92, _key93, _values94[1]);
                                ctx.set(_table90, _key91, _values94[0]);
                            }
                            readers_3390 = Value{true};
                        }
                    }
                    if ((!((sampled_3398).truth()) || (publish_3399).truth())) {
                        stream_3394 = Value{false};
                    }
                }
            }
            {
                const Value _table95 = g_3392;
                const Value _key96 = Value{"stream"};
                const Value _table97 = ctx.get(views_3351, i_3391);
                const Value _key98 = Value{"stream"};
                const auto _values99 = Row{stream_3394, stream_3394};
                ctx.set(_table97, _key98, _values99[1]);
                ctx.set(_table95, _key96, _values99[0]);
            }
            if ((stream_3394).truth()) {
                {
                    const Value _table101 = ctx.get(ctx.get(views_3351, i_3391), Value{"links"});
                    for (int _index102 = 1;; ++_index102) {
                        const Value _entry100 = ctx.get(_table101, Value{_index102});
                        if (_entry100.isNil()) break;
                        Value __3400 = Value{_index102};
                        Value row_3401 = _entry100;
                        if ((ctx.get(row_3401, Value{"edges"})).truth()) {
                            {
                                const Value _table103 = ctx.get(row_3401, Value{"a"});
                                const Value _key104 = Value{"stripOutput"};
                                const Value _table105 = ctx.get(row_3401, Value{"b"});
                                const Value _key106 = Value{"stripOutput"};
                                const auto _values107 = Row{Value{true}, Value{true}};
                                ctx.set(_table105, _key106, _values107[1]);
                                ctx.set(_table103, _key104, _values107[0]);
                            }
                        }
                    }
                }
            }
            {
                const Value _table109 = ctx.get(g_3392, Value{"indices"});
                for (int _index110 = 1;; ++_index110) {
                    const Value _entry108 = ctx.get(_table109, Value{_index110});
                    if (_entry108.isNil()) break;
                    Value __3402 = Value{_index110};
                    Value n_3403 = _entry108;
                    const auto _values111 = Row{ctx.get(ctx.get(p_3343, Value{"chains"}), n_3403), ctx.get(ctx.get(q_3344, Value{"chains"}), n_3403)};
                    Value states_3404 = _values111[0];
                    Value view_3405 = _values111[1];
                    Value ch_3406 = ctx.get(ctx.get(p_3343, Value{"order"}), n_3403);
                    if ((ctx.get(states_3404, Value{"stream"})).truth()) {
                        if ((((positions_3393).truth() && !((ctx.get(states_3404, Value{"publishDriven"})).truth())) && ((stream_3394).truth() || (ctx.get(g_3392, Value{"linkSchedule"}) == Value{"strips"})))) {
                            put(ctx, { states_3404, Value{"fullPose"}, Value{false} });
                            if ((ctx.get(g_3392, Value{"linkSchedule"})).truth()) {
                                put(ctx, { view_3405, Value{"fullPose"}, Value{false} });
                                put(ctx, { view_3405, Value{"deferRotation"}, Value{true} });
                                if ((((ctx.get(g_3392, Value{"linkSchedule"}) == Value{"strips"}) && !((ctx.get(g_3392, Value{"dynamic"})).truth())) && !((ctx.get(g_3392, Value{"nested"})).truth()))) {
                                    {
                                        const Value _table112 = states_3404;
                                        const Value _key113 = Value{"finalOnly"};
                                        const Value _table114 = view_3405;
                                        const Value _key115 = Value{"finalOnly"};
                                        const auto _values116 = Row{Value{true}, Value{true}};
                                        ctx.set(_table114, _key115, _values116[1]);
                                        ctx.set(_table112, _key113, _values116[0]);
                                    }
                                }
                            }
                        }
                        {
                            double _index117 = (([&] { const Value _operand120 = ([&] { const Value _operand121 = ctx.get(ch_3406, Value{"root_swing"}); return _operand121.truth() ? Value{1.0} : _operand121; }()); return !_operand120.truth() ? Value{2.0} : _operand120; }())).number();
                            const double _limit118 = static_cast<double>(ctx.length(states_3404));
                            for (; _index117 <= _limit118; ++_index117) {
                                Value j_3407 = Value{_index117};
                                put(ctx, { nodes_3388, ctx.get(ctx.get(states_3404, j_3407), Value{"node"}), ([&] { const Value _operand122 = ([&] { const Value _operand123 = ctx.get(states_3404, Value{"fullPose"}); return _operand123.truth() ? Value{2.0} : _operand123; }()); return !_operand122.truth() ? Value{1.0} : _operand122; }()) });
                                count_3389 = Value{((count_3389).number() + 1.0)};
                            }
                        }
                    }
                }
            }
        }
    }
    if ((count_3389 == Value{0.0})) {
        return Row{};
    }
    Value snapshots_3408 = ctx.table();
    {
        const Value _table125 = ctx.get(p_3343, Value{"order"});
        for (int _index126 = 1;; ++_index126) {
            const Value _entry124 = ctx.get(_table125, Value{_index126});
            if (_entry124.isNil()) break;
            Value n_3409 = Value{_index126};
            Value ch_3410 = _entry124;
            Value states_3411 = ctx.get(ctx.get(p_3343, Value{"chains"}), n_3409);
            put(ctx, { states_3411, Value{"directSnapshot"}, ([&] { const Value _operand127 = ([&] { const Value _operand128 = ctx.get(states_3411, Value{"stream"}); return _operand128.truth() ? Value{!((ctx.get(ctx.get(ctx.get(q_3344, Value{"chains"}), n_3409), Value{"deferRotation"})).truth())} : _operand128; }()); return _operand127.truth() ? Value{!((ctx.get(states_3411, Value{"fullPose"})).truth())} : _operand127; }()) });
            {
                double _index129 = (([&] { const Value _operand132 = ([&] { const Value _operand133 = ctx.get(ch_3410, Value{"root_swing"}); return _operand133.truth() ? Value{1.0} : _operand133; }()); return !_operand132.truth() ? Value{2.0} : _operand132; }())).number();
                const double _limit130 = static_cast<double>(ctx.length(states_3411));
                for (; _index129 <= _limit130; ++_index129) {
                    Value j_3412 = Value{_index129};
                    Value id_3413 = ctx.get(ctx.get(states_3411, j_3412), Value{"node"});
                    put(ctx, { snapshots_3408, id_3413, ([&] { const Value _operand134 = ([&] { const Value _operand135 = ctx.get(states_3411, Value{"directSnapshot"}); return _operand135.truth() ? ctx.get(states_3411, j_3412) : _operand135; }()); return !_operand134.truth() ? ctx.get(ctx.get(sim_3341, Value{"overrides"}), id_3413) : _operand134; }()) });
                }
            }
        }
    }
    put(ctx, { sim_3341, Value{"snapshots"}, snapshots_3408 });
    {
        const Value _table137 = ctx.get(s_3340->value, Value{"anchors"});
        for (int _index138 = 1;; ++_index138) {
            const Value _entry136 = ctx.get(_table137, Value{_index138});
            if (_entry136.isNil()) break;
            Value __3414 = Value{_index138};
            Value anchor_3415 = _entry136;
            {
                const Value _table140 = anchor_3415;
                for (int _index141 = 1;; ++_index141) {
                    const Value _entry139 = ctx.get(_table140, Value{_index141});
                    if (_entry139.isNil()) break;
                    Value __3416 = Value{_index141};
                    Value id_3417 = _entry139;
                    if ((ctx.get(nodes_3388, id_3417) == Value{1.0})) {
                        put(ctx, { anchor_3415, Value{"positions"}, nodes_3388 });
                        break;
                    }
                }
            }
        }
    }
    if ((ctx.get(s_3340->value, Value{"garment"})).truth()) {
        put(ctx, { p_3343, Value{"allStream"}, ([&] { const Value _operand142 = Value{!((readers_3390).truth())}; return _operand142.truth() ? Value{(count_3389 == Value{static_cast<double>(ctx.length(ctx.get(ctx.get(s_3340->value, Value{"def"}), Value{"localBones"})))})} : _operand142; }()) });
        put(ctx, { q_3344, Value{"allStream"}, ctx.get(p_3343, Value{"allStream"}) });
        Value complete_3418 = Value{true};
        {
            const Value _table144 = ctx.get(ctx.get(s_3340->value, Value{"def"}), Value{"localBones"});
            for (int _index145 = 1;; ++_index145) {
                const Value _entry143 = ctx.get(_table144, Value{_index145});
                if (_entry143.isNil()) break;
                Value __3419 = Value{_index145};
                Value b_3420 = _entry143;
                if (((ctx.get(b_3420, Value{7.0})).truth() || !((ctx.get(ctx.get(sim_3341, Value{"overrides"}), ctx.get(b_3420, Value{1.0}))).truth()))) {
                    complete_3418 = Value{false};
                    break;
                }
            }
        }
        put(ctx, { ctx.get(s_3340->value, Value{"garment"}), Value{"allDriven"}, complete_3418 });
        call(ctx, { ctx.get(ctx.get(s_3340->value, Value{"garment"}), Value{"bindStreams"}), Row{nodes_3388, ctx.get(p_3343, Value{"allStream"})} });
    }
    return {};
}

// IAS reference, line 5517
Row independent_5517_187(Context& ctx, const Row& args, Cell* external_3354, Cell* bones_3352, Cell* inherited_3375, Cell* reader_3353, Cell* s_3340) {
    Value ch_3379 = args[0];
    if ((ctx.get(ch_3379, Value{"attach"})).truth()) {
        return Row{Value{false}};
    }
    Value publish_3380 = Value{false};
    Value first_3381 = ([&] { const Value _operand1 = ([&] { const Value _operand2 = ctx.get(ch_3379, Value{"root_swing"}); return _operand2.truth() ? Value{1.0} : _operand2; }()); return !_operand1.truth() ? Value{2.0} : _operand1; }());
    Value parent_3382 = ctx.get(ctx.get(ctx.get(ctx.get(ch_3379, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0});
    if (((first_3381 == Value{2.0}) && !((ctx.get(external_3354->value, parent_3382)).truth()))) {
        return Row{Value{false}};
    }
    {
        double _index3 = (first_3381).number();
        const double _limit4 = static_cast<double>(ctx.length(ctx.get(ch_3379, Value{"j"})));
        for (; _index3 <= _limit4; ++_index3) {
            Value i_3383 = Value{_index3};
            Value id_3384 = ctx.get(ctx.get(ctx.get(ctx.get(ch_3379, Value{"j"}), i_3383), Value{1.0}), Value{1.0});
            Value b_3385 = ctx.get(bones_3352->value, id_3384);
            if (((!((b_3385).truth()) || (ctx.get(b_3385, Value{7.0})).truth()) || (ctx.get(inherited_3375->value, id_3384)).truth())) {
                return Row{Value{false}};
            }
            if ((ctx.get(reader_3353->value, id_3384)).truth()) {
                publish_3380 = Value{true};
            }
            if ((i_3383 == Value{1.0})) {
                if (!((ctx.get(external_3354->value, ctx.get(b_3385, Value{2.0}))).truth())) {
                    return Row{Value{false}};
                }
            }
            else if ((ctx.get(b_3385, Value{2.0}) != parent_3382)) {
                return Row{Value{false}};
            }
            if ((ctx.get(b_3385, Value{5.0})).truth()) {
                {
                    const Value _table7 = ctx.get(ctx.get(ctx.get(ctx.get(s_3340->value, Value{"def"}), Value{"rules"}), ctx.get(b_3385, Value{5.0})), Value{"inputs"});
                    for (int _index8 = 1;; ++_index8) {
                        const Value _entry6 = ctx.get(_table7, Value{_index8});
                        if (_entry6.isNil()) break;
                        Value __3386 = Value{_index8};
                        Value input_3387 = _entry6;
                        if ((!((ctx.get(external_3354->value, ctx.get(input_3387, Value{1.0}))).truth()) || !((ctx.get(external_3354->value, ctx.get(input_3387, Value{2.0}))).truth()))) {
                            return Row{Value{false}};
                        }
                    }
                }
            }
            parent_3382 = id_3384;
        }
    }
    return Row{Value{true}, publish_3380};
}

// IAS reference, line 5626
Row bindLive_5626_188(Context& ctx, const Row& args) {
    Value obj_3421 = args[0];
    Value p_3422 = ctx.get(ctx.get(obj_3421, Value{"profiles"}), Value{1.0});
    if ((((!((ctx.get(p_3422, Value{"dynamic"})).truth()) || (ctx.get(ctx.get(p_3422, Value{"def"}), Value{"nested"})).truth()) || (ctx.get(p_3422, Value{"tailRecovery"})).truth()) || (ctx.get(ctx.get(p_3422, Value{"def"}), Value{"shareable"})).truth())) {
        return Row{};
    }
    if (((ctx.get(obj_3421, Value{"garment"})).truth() && !(((ctx.get(obj_3421, Value{"direct"})).truth() || (ctx.get(p_3422, Value{"allStream"})).truth())))) {
        return Row{};
    }
    {
        const Value _table2 = ctx.get(p_3422, Value{"order"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __3423 = Value{_index3};
            Value ch_3424 = _entry1;
            if ((ctx.get(ch_3424, Value{"attach"})).truth()) {
                return Row{};
            }
        }
    }
    {
        const Value _table5 = ([&] { const Value _operand7 = ctx.get(p_3422, Value{"schedules"}); return !_operand7.truth() ? ctx.table() : _operand7; }());
        for (int _index6 = 1;; ++_index6) {
            const Value _entry4 = ctx.get(_table5, Value{_index6});
            if (_entry4.isNil()) break;
            Value __3425 = Value{_index6};
            Value g_3426 = _entry4;
            {
                const Value _table8 = g_3426;
                const Value _key9 = Value{"display"};
                const Value _table10 = g_3426;
                const Value _key11 = Value{"live"};
                const auto _values12 = Row{Value{true}, Value{true}};
                ctx.set(_table10, _key11, _values12[1]);
                ctx.set(_table8, _key9, _values12[0]);
            }
        }
    }
    {
        const Value _table14 = ctx.get(p_3422, Value{"activeDynamic"});
        for (int _index15 = 1;; ++_index15) {
            const Value _entry13 = ctx.get(_table14, Value{_index15});
            if (_entry13.isNil()) break;
            Value __3427 = Value{_index15};
            Value bar_3428 = _entry13;
            put(ctx, { bar_3428, Value{"relaxBridge"}, spansChains_4306_156(ctx, Row{bar_3428})[0] });
        }
    }
    {
        const Value _table16 = obj_3421;
        const Value _key17 = Value{"live"};
        const Value _table18 = p_3422;
        const Value _key19 = Value{"live"};
        const auto _values20 = Row{Value{true}, Value{true}};
        ctx.set(_table18, _key19, _values20[1]);
        ctx.set(_table16, _key17, _values20[0]);
    }
    return Row{Value{true}};
}

// IAS reference, line 5646
Row solveScheduled_5646_189(Context& ctx, const Row& args, Cell* sqrt_22, Cell* max_23, Cell* min_24, Cell* linkProjection_669, Cell* sweptImpact_1882, Cell* projectDynamic_1545, Cell* fitChain_1770, Cell* stripFrames_765, Cell* dynamicEndpoints_1040, Cell* pushEdge_518, Cell* abs_25, Cell* Contacts_431, Cell* coneDirection_1620, Cell* activeContacts_1918, Cell* projectImpact_1851, Cell* refreshEdge_2009, Cell* separateEdge_2137, Cell* projectPoint_2203, Cell* carryImpact_2039, Cell* pointPass_2218, Cell* displacePoint_2181, Cell* atan2_2) {
    Value p_3430 = args[0];
    Value poses_3431 = args[1];
    Value over_3432 = args[2];
    Value reset_3433 = args[3];
    Value fixed_3434 = args[4];
    Value ordered_3435 = args[5];
    put(ctx, { p_3430, Value{"targets"}, poses_3431 });
    prepareLinks_807_52(ctx, Row{p_3430, poses_3431, fixed_3434}, sqrt_22, max_23);
    if (!((ctx.get(p_3430, Value{"schedules"})).truth())) {
        put(ctx, { p_3430, Value{"schedules"}, prepareSchedules_5381_185(ctx, Row{p_3430, over_3432})[0] });
    }
    {
        const Value _table2 = ctx.get(p_3430, Value{"schedules"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __3436 = Value{_index3};
            Value g_3437 = _entry1;
            {
                const Value _table4 = g_3437;
                const Value _key5 = Value{"cols"};
                const Value _table6 = g_3437;
                const Value _key7 = Value{"oldCols"};
                const Value _table8 = g_3437;
                const Value _key9 = Value{"fat"};
                const Value _table10 = g_3437;
                const Value _key11 = Value{"generation"};
                const auto _values12 = Row{ctx.get(p_3430, Value{"cols"}), ctx.get(p_3430, Value{"oldCols"}), ctx.get(p_3430, Value{"fat"}), ctx.get(p_3430, Value{"generation"})};
                ctx.set(_table10, _key11, _values12[3]);
                ctx.set(_table8, _key9, _values12[2]);
                ctx.set(_table6, _key7, _values12[1]);
                ctx.set(_table4, _key5, _values12[0]);
            }
            put(ctx, { g_3437, Value{"frameRounds"}, ctx.get(p_3430, Value{"frameRounds"}) });
            if ((ctx.get(g_3437, Value{"borrowed"})).truth()) {
            }
            else if ((ctx.get(g_3437, Value{"linkSchedule"}) == Value{"ordered"})) {
                call(ctx, { ordered_3435, Row{g_3437, poses_3431, over_3432, reset_3433} });
            }
            else if (((ctx.get(g_3437, Value{"linkSchedule"}) == Value{"strips"}) && !((reset_3433).truth()))) {
                Value positions_3438 = ([&] { const Value _operand13 = ctx.get(g_3437, Value{"stream"}); return _operand13.truth() ? Value{!((ctx.get(g_3437, Value{"display"})).truth())} : _operand13; }());
                solveStrips_5071_180(ctx, Row{g_3437, poses_3431, over_3432, positions_3438}, min_24, linkProjection_669, sweptImpact_1882, projectDynamic_1545, max_23, fitChain_1770, stripFrames_765, sqrt_22, dynamicEndpoints_1040, pushEdge_518, abs_25, Contacts_431, coneDirection_1620, activeContacts_1918, projectImpact_1851, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, atan2_2);
                if ((positions_3438).truth()) {
                    {
                        const Value _table15 = ctx.get(g_3437, Value{"order"});
                        for (int _index16 = 1;; ++_index16) {
                            const Value _entry14 = ctx.get(_table15, Value{_index16});
                            if (_entry14.isNil()) break;
                            Value n_3439 = Value{_index16};
                            Value ch_3440 = _entry14;
                            writeOverrides_3625_136(ctx, Row{ch_3440, ctx.get(ctx.get(g_3437, Value{"chains"}), n_3439), poses_3431, over_3432, Value{true}}, sqrt_22);
                        }
                    }
                }
            }
            else {
                solveIslands_4336_158(ctx, Row{g_3437, poses_3431, over_3432, reset_3433}, linkProjection_669, max_23, projectDynamic_1545, sweptImpact_1882, fitChain_1770, stripFrames_765, sqrt_22, min_24, coneDirection_1620, activeContacts_1918, projectImpact_1851, pushEdge_518, Contacts_431, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, dynamicEndpoints_1040, atan2_2, abs_25);
                if ((ctx.get(g_3437, Value{"linkSchedule"}) == Value{"strips"})) {
                    {
                        const Value _table18 = ctx.get(g_3437, Value{"chains"});
                        for (int _index19 = 1;; ++_index19) {
                            const Value _entry17 = ctx.get(_table18, Value{_index19});
                            if (_entry17.isNil()) break;
                            Value __3441 = Value{_index19};
                            Value states_3442 = _entry17;
                            put(ctx, { states_3442, Value{"dynamicDirty"}, Value{} });
                        }
                    }
                }
            }
            if ((ctx.get(g_3437, Value{"record"})).truth()) {
                saveComponent_4728_168(ctx, Row{g_3437, ctx.get(p_3430, Value{"saveTick"})});
            }
        }
    }
    return {};
}

// IAS reference, line 5674
Row solveOrdered_5674_190(Context& ctx, const Row& args, Cell* sweptImpact_1882, Cell* edgeFrame_1721, Cell* fitChain_1770, Cell* stripFrames_765, Cell* max_23, Cell* linkProjection_669, Cell* projectDynamic_1545, Cell* sqrt_22, Cell* min_24, Cell* activeContacts_1918, Cell* refreshEdge_2009, Cell* separateEdge_2137, Cell* projectPoint_2203, Cell* projectImpact_1851, Cell* pushEdge_518, Cell* Contacts_431, Cell* carryImpact_2039, Cell* pointPass_2218, Cell* displacePoint_2181, Cell* dynamicEndpoints_1040, Cell* atan2_2, Cell* abs_25) {
    Value p_3444 = args[0];
    Value poses_3445 = args[1];
    Value over_3446 = args[2];
    Value reset_3447 = args[3];
    Value passes_3448 = dynamicPassLimit_4318_157(ctx, Row{p_3444})[0];
    {
        double _index1 = 1.0;
        const double _limit2 = (passes_3448).number();
        for (; _index1 <= _limit2; ++_index1) {
            Value pass_3449 = Value{_index1};
            Value residual_3450 = projectGroups_2343_101(ctx, Row{p_3444, poses_3445, over_3446, ([&] { const Value _operand4 = ([&] { const Value _operand5 = Value{(pass_3449 == Value{1.0})}; return _operand5.truth() ? Value{!((reset_3447).truth())} : _operand5; }()); return _operand4.truth() ? sweptImpact_1882->value : _operand4; }())}, max_23, linkProjection_669, projectDynamic_1545, sqrt_22, min_24)[0];
            if ((residual_3450 < Value{1e-6})) {
                if (((Value{1.0} < pass_3449) && (ctx.get(p_3444, Value{"deferred"})).truth())) {
                    finishOrdered_4222_152(ctx, Row{p_3444, poses_3445, over_3446}, sqrt_22);
                }
                break;
            }
            {
                const Value _table7 = ctx.get(p_3444, Value{"order"});
                for (int _index8 = 1;; ++_index8) {
                    const Value _entry6 = ctx.get(_table7, Value{_index8});
                    if (_entry6.isNil()) break;
                    Value n_3451 = Value{_index8};
                    Value ch_3452 = _entry6;
                    Value states_3453 = ctx.get(ctx.get(p_3444, Value{"chains"}), n_3451);
                    if ((ctx.get(ch_3452, Value{"attach"})).truth()) {
                        Value branch_3454 = ([&] { const Value _operand9 = ctx.get(states_3453, Value{"garmentFrames"}); return !_operand9.truth() ? branchPose_2374_105(ctx, Row{ch_3452, states_3453, poses_3445, over_3446})[0] : _operand9; }());
                        Value root_3455 = ctx.get(branch_3454, ctx.get(ctx.get(ctx.get(ctx.get(ch_3452, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0}));
                        {
                            const Value _table10 = ctx.get(states_3453, Value{1.0});
                            const Value _key11 = Value{1.0};
                            const Value _table12 = ctx.get(states_3453, Value{1.0});
                            const Value _key13 = Value{2.0};
                            const Value _table14 = ctx.get(states_3453, Value{1.0});
                            const Value _key15 = Value{3.0};
                            const auto _values16 = Row{ctx.get(root_3455, Value{1.0}), ctx.get(root_3455, Value{2.0}), ctx.get(root_3455, Value{3.0})};
                            ctx.set(_table14, _key15, _values16[2]);
                            ctx.set(_table12, _key13, _values16[1]);
                            ctx.set(_table10, _key11, _values16[0]);
                        }
                        {
                            double _index17 = 2.0;
                            const double _limit18 = static_cast<double>(ctx.length(ctx.get(ch_3452, Value{"j"})));
                            for (; _index17 <= _limit18; ++_index17) {
                                Value i_3456 = Value{_index17};
                                put(ctx, { ctx.get(states_3453, i_3456), Value{"animation"}, Value{} });
                                call(ctx, { edgeFrame_1721->value, Row{ctx.get(states_3453, i_3456), ctx.get(ctx.get(ch_3452, Value{"j"}), i_3456), ctx.get(branch_3454, ctx.get(ctx.get(ctx.get(ctx.get(ch_3452, Value{"j"}), Value{((i_3456).number() - 1.0)}), Value{1.0}), Value{1.0})), ctx.get(branch_3454, ctx.get(ctx.get(ctx.get(ctx.get(ch_3452, Value{"j"}), i_3456), Value{1.0}), Value{1.0}))} });
                            }
                        }
                    }
                    else if ((!((ctx.get(ch_3452, Value{"root_swing"})).truth()) && (ctx.get(over_3446, ctx.get(ctx.get(ctx.get(ctx.get(ch_3452, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0}))).truth())) {
                        Value root_3457 = ctx.get(over_3446, ctx.get(ctx.get(ctx.get(ctx.get(ch_3452, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0}));
                        {
                            const Value _table20 = ctx.get(states_3453, Value{1.0});
                            const Value _key21 = Value{1.0};
                            const Value _table22 = ctx.get(states_3453, Value{1.0});
                            const Value _key23 = Value{2.0};
                            const Value _table24 = ctx.get(states_3453, Value{1.0});
                            const Value _key25 = Value{3.0};
                            const auto _values26 = Row{ctx.get(root_3457, Value{1.0}), ctx.get(root_3457, Value{2.0}), ctx.get(root_3457, Value{3.0})};
                            ctx.set(_table24, _key25, _values26[2]);
                            ctx.set(_table22, _key23, _values26[1]);
                            ctx.set(_table20, _key21, _values26[0]);
                        }
                    }
                    call(ctx, { fitChain_1770->value, Row{ch_3452, states_3453, Value{2.0}} });
                    resolveEdges_3337_134(ctx, Row{ch_3452, states_3453, p_3444, reset_3447, Value{true}}, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, sweptImpact_1882, pointPass_2218, displacePoint_2181, sqrt_22, min_24);
                    if ((((ctx.get(p_3444, Value{"deferred"})).truth() && !((ctx.get(states_3453, Value{"publishFrames"})).truth())) && (pass_3449 < passes_3448))) {
                        {
                            double _index27 = 1.0;
                            const double _limit28 = static_cast<double>(ctx.length(states_3453));
                            for (; _index27 <= _limit28; ++_index27) {
                                Value i_3458 = Value{_index27};
                                Value k_3459 = ctx.get(states_3453, i_3458);
                                {
                                    const Value _table30 = k_3459;
                                    const Value _key31 = Value{"completeX"};
                                    const Value _table32 = k_3459;
                                    const Value _key33 = Value{"completeY"};
                                    const Value _table34 = k_3459;
                                    const Value _key35 = Value{"completeZ"};
                                    const auto _values36 = Row{ctx.get(k_3459, Value{1.0}), ctx.get(k_3459, Value{2.0}), ctx.get(k_3459, Value{3.0})};
                                    ctx.set(_table34, _key35, _values36[2]);
                                    ctx.set(_table32, _key33, _values36[1]);
                                    ctx.set(_table30, _key31, _values36[0]);
                                }
                                if (((Value{1.0} < i_3458) || (ctx.get(ch_3452, Value{"root_swing"})).truth())) {
                                    Value out_3460 = ctx.get(over_3446, ctx.get(k_3459, Value{"node"}));
                                    {
                                        const Value _table37 = out_3460;
                                        const Value _key38 = Value{1.0};
                                        const Value _table39 = out_3460;
                                        const Value _key40 = Value{2.0};
                                        const Value _table41 = out_3460;
                                        const Value _key42 = Value{3.0};
                                        const auto _values43 = Row{ctx.get(k_3459, Value{1.0}), ctx.get(k_3459, Value{2.0}), ctx.get(k_3459, Value{3.0})};
                                        ctx.set(_table41, _key42, _values43[2]);
                                        ctx.set(_table39, _key40, _values43[1]);
                                        ctx.set(_table37, _key38, _values43[0]);
                                    }
                                }
                            }
                        }
                    }
                    else {
                        writeOverrides_3625_136(ctx, Row{ch_3452, states_3453, poses_3445, over_3446}, sqrt_22);
                    }
                }
            }
            if ((pass_3449 < passes_3448)) {
                call(ctx, { stripFrames_765->value, Row{p_3444, poses_3445, over_3446} });
            }
        }
    }
    call(ctx, { stripFrames_765->value, Row{p_3444, poses_3445, over_3446} });
    rememberDynamic_2163_94(ctx, Row{p_3444, over_3446}, dynamicEndpoints_1040, sqrt_22, atan2_2, min_24, max_23, abs_25);
    return {};
}

// IAS reference, line 5718
Row fitGroups_5718_191(Context& ctx, const Row& args, Cell* solveOrdered_3443, Cell* sweptImpact_1882, Cell* fitChain_1770, Cell* max_23, Cell* abs_25, Cell* sqrt_22, Cell* min_24, Cell* linkProjection_669, Cell* projectDynamic_1545, Cell* stripFrames_765, Cell* dynamicEndpoints_1040, Cell* pushEdge_518, Cell* Contacts_431, Cell* coneDirection_1620, Cell* activeContacts_1918, Cell* projectImpact_1851, Cell* refreshEdge_2009, Cell* separateEdge_2137, Cell* projectPoint_2203, Cell* carryImpact_2039, Cell* pointPass_2218, Cell* displacePoint_2181, Cell* atan2_2, Cell* edgeFrame_1721) {
    Value p_3462 = args[0];
    Value poses_3463 = args[1];
    Value over_3464 = args[2];
    Value reset_3465 = args[3];
    Value fixed_3466 = args[4];
    if ((ctx.get(p_3462, Value{"allStream"})).truth()) {
        poses_3463 = ctx.get(p_3462, Value{"streamTargets"});
    }
    else if ((ctx.get(p_3462, Value{"garmentOrder"})).truth()) {
        Value targets_3467 = ctx.get(p_3462, Value{"mergedTargets"});
        if (!((targets_3467).truth())) {
            put(ctx, { p_3462, Value{"mergedMeta"}, ctx.table() });
            targets_3467 = call(ctx, { ctx.global("setmetatable"), Row{ctx.table(), ctx.get(p_3462, Value{"mergedMeta"})} })[0];
            put(ctx, { p_3462, Value{"mergedTargets"}, targets_3467 });
        }
        put(ctx, { ctx.get(p_3462, Value{"mergedMeta"}), Value{"__index"}, ([&] { const Value _operand1 = ctx.get(p_3462, Value{"streamTargets"}); return !_operand1.truth() ? poses_3463 : _operand1; }()) });
        {
            const Value _table3 = ctx.get(p_3462, Value{"chains"});
            for (int _index4 = 1;; ++_index4) {
                const Value _entry2 = ctx.get(_table3, Value{_index4});
                if (_entry2.isNil()) break;
                Value __3468 = Value{_index4};
                Value states_3469 = _entry2;
                if (!((ctx.get(states_3469, Value{"stream"})).truth())) {
                    for (const auto& _entry5 : ctx.pairs(ctx.get(states_3469, Value{"garmentFrames"}))) {
                        Value node_3470 = _entry5.first;
                        Value row_3471 = _entry5.second;
                        put(ctx, { targets_3467, node_3470, row_3471 });
                    }
                }
            }
        }
        poses_3463 = targets_3467;
    }
    if (((ctx.get(p_3462, Value{"schedules"})).truth() || (ctx.get(ctx.get(p_3462, Value{"def"}), Value{"links"})).truth())) {
        return solveScheduled_5646_189(ctx, Row{p_3462, poses_3463, over_3464, reset_3465, fixed_3466, solveOrdered_3443->value}, sqrt_22, max_23, min_24, linkProjection_669, sweptImpact_1882, projectDynamic_1545, fitChain_1770, stripFrames_765, dynamicEndpoints_1040, pushEdge_518, abs_25, Contacts_431, coneDirection_1620, activeContacts_1918, projectImpact_1851, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, atan2_2);
    }
    if ((ctx.get(p_3462, Value{"dynamicOnly"})).truth()) {
        put(ctx, { p_3462, Value{"dynamicCycle"}, Value{((([&] { const Value _operand6 = ctx.get(p_3462, Value{"dynamicCycle"}); return !_operand6.truth() ? Value{0.0} : _operand6; }())).number() + 1.0)} });
        {
            const Value _table8 = ctx.get(p_3462, Value{"dynamicPoints"});
            for (int _index9 = 1;; ++_index9) {
                const Value _entry7 = ctx.get(_table8, Value{_index9});
                if (_entry7.isNil()) break;
                Value __3472 = Value{_index9};
                Value k_3473 = _entry7;
                {
                    const Value _table10 = k_3473;
                    const Value _key11 = Value{"groupX"};
                    const Value _table12 = k_3473;
                    const Value _key13 = Value{"groupY"};
                    const Value _table14 = k_3473;
                    const Value _key15 = Value{"groupZ"};
                    const auto _values16 = Row{ctx.get(k_3473, Value{1.0}), ctx.get(k_3473, Value{2.0}), ctx.get(k_3473, Value{3.0})};
                    ctx.set(_table14, _key15, _values16[2]);
                    ctx.set(_table12, _key13, _values16[1]);
                    ctx.set(_table10, _key11, _values16[0]);
                }
            }
        }
        Value passes_3474 = dynamicPassLimit_4318_157(ctx, Row{p_3462})[0];
        {
            double _index17 = 1.0;
            const double _limit18 = (passes_3474).number();
            for (; _index17 <= _limit18; ++_index17) {
                Value pass_3475 = Value{_index17};
                put(ctx, { p_3462, Value{"groupPass"}, pass_3475 });
                put(ctx, { p_3462, Value{"terminalProjection"}, Value{(pass_3475 == passes_3474)} });
                Value residual_3476 = projectGroups_2343_101(ctx, Row{p_3462, poses_3463, over_3464, ([&] { const Value _operand20 = ([&] { const Value _operand21 = Value{(pass_3475 == Value{1.0})}; return _operand21.truth() ? Value{!((reset_3465).truth())} : _operand21; }()); return _operand20.truth() ? sweptImpact_1882->value : _operand20; }())}, max_23, linkProjection_669, projectDynamic_1545, sqrt_22, min_24)[0];
                Value changed_3477 = Value{false};
                {
                    const Value _table23 = ctx.get(p_3462, Value{"order"});
                    for (int _index24 = 1;; ++_index24) {
                        const Value _entry22 = ctx.get(_table23, Value{_index24});
                        if (_entry22.isNil()) break;
                        Value n_3478 = Value{_index24};
                        Value ch_3479 = _entry22;
                        Value states_3480 = ctx.get(ctx.get(p_3462, Value{"chains"}), n_3478);
                        if ((ctx.get(states_3480, Value{"dynamicDirty"})).truth()) {
                            call(ctx, { fitChain_1770->value, join({ Row{ch_3479, states_3480}, Row{Value{std::max(2.0, (ctx.get(states_3480, Value{"dynamicDirty"})).number())}} }) });
                            resolveEdges_3337_134(ctx, Row{ch_3479, states_3480, p_3462, reset_3465, Value{true}}, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, sweptImpact_1882, pointPass_2218, displacePoint_2181, sqrt_22, min_24);
                            put(ctx, { states_3480, Value{"dynamicDirty"}, Value{} });
                            {
                                const Value _table26 = states_3480;
                                for (int _index27 = 1;; ++_index27) {
                                    const Value _entry25 = ctx.get(_table26, Value{_index27});
                                    if (_entry25.isNil()) break;
                                    Value __3481 = Value{_index27};
                                    Value k_3482 = _entry25;
                                    if ((ctx.get(k_3482, Value{"groupX"})).truth()) {
                                        const auto _values28 = Row{ctx.get(k_3482, Value{1.0}), ctx.get(k_3482, Value{2.0}), ctx.get(k_3482, Value{3.0})};
                                        Value x_3483 = _values28[0];
                                        Value y_3484 = _values28[1];
                                        Value z_3485 = _values28[2];
                                        if ((Value{1e-7} < Value{((std::abs(((x_3483).number() - (ctx.get(k_3482, Value{"groupX"})).number())) + std::abs(((y_3484).number() - (ctx.get(k_3482, Value{"groupY"})).number()))) + std::abs(((z_3485).number() - (ctx.get(k_3482, Value{"groupZ"})).number())))})) {
                                            changed_3477 = Value{true};
                                        }
                                        {
                                            const Value _table29 = k_3482;
                                            const Value _key30 = Value{"groupX"};
                                            const Value _table31 = k_3482;
                                            const Value _key32 = Value{"groupY"};
                                            const Value _table33 = k_3482;
                                            const Value _key34 = Value{"groupZ"};
                                            const auto _values35 = Row{x_3483, y_3484, z_3485};
                                            ctx.set(_table33, _key34, _values35[2]);
                                            ctx.set(_table31, _key32, _values35[1]);
                                            ctx.set(_table29, _key30, _values35[0]);
                                        }
                                    }
                                }
                            }
                            if ((ctx.get(states_3480, Value{"groupFrames"})).truth()) {
                                put(ctx, { states_3480, Value{"dynamicVersion"}, Value{((([&] { const Value _operand36 = ctx.get(states_3480, Value{"dynamicVersion"}); return !_operand36.truth() ? Value{0.0} : _operand36; }())).number() + 1.0)} });
                                publishOffsetFrames_3883_145(ctx, Row{ch_3479, states_3480, poses_3463, over_3464, Value{2.0}}, max_23, sqrt_22);
                            }
                            put(ctx, { states_3480, Value{"dynamicWrite"}, Value{true} });
                        }
                    }
                }
                if (((residual_3476 < Value{1e-6}) || !((changed_3477).truth()))) {
                    break;
                }
            }
        }
        {
            const Value _table38 = ctx.get(p_3462, Value{"order"});
            for (int _index39 = 1;; ++_index39) {
                const Value _entry37 = ctx.get(_table38, Value{_index39});
                if (_entry37.isNil()) break;
                Value n_3486 = Value{_index39};
                Value ch_3487 = _entry37;
                Value states_3488 = ctx.get(ctx.get(p_3462, Value{"chains"}), n_3486);
                if ((ctx.get(states_3488, Value{"dynamicWrite"})).truth()) {
                    Value published_3489 = ([&] { const Value _operand40 = ([&] { const Value _operand41 = ctx.get(p_3462, Value{"independentFrames"}); return _operand41.truth() ? Value{!((reset_3465).truth())} : _operand41; }()); return _operand40.truth() ? ctx.get(states_3488, Value{"groupFrames"}) : _operand40; }());
                    writeOverrides_3625_136(ctx, Row{ch_3487, states_3488, poses_3463, over_3464, Value{}, published_3489}, sqrt_22);
                    put(ctx, { states_3488, Value{"dynamicWrite"}, Value{} });
                }
            }
        }
        rememberDynamic_2163_94(ctx, Row{p_3462, over_3464}, dynamicEndpoints_1040, sqrt_22, atan2_2, min_24, max_23, abs_25);
        return Row{};
    }
    solveOrdered_5674_190(ctx, Row{p_3462, poses_3463, over_3464, reset_3465}, sweptImpact_1882, edgeFrame_1721, fitChain_1770, stripFrames_765, max_23, linkProjection_669, projectDynamic_1545, sqrt_22, min_24, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, pushEdge_518, Contacts_431, carryImpact_2039, pointPass_2218, displacePoint_2181, dynamicEndpoints_1040, atan2_2, abs_25);
    return {};
}

// IAS reference, line 5786
Row publishGarment_5786_192(Context& ctx, const Row& args) {
    Value garment_3491 = args[0];
    Value ch_3492 = args[1];
    Value over_3493 = args[2];
    {
        double _index1 = (([&] { const Value _operand4 = ([&] { const Value _operand5 = ctx.get(ch_3492, Value{"root_swing"}); return _operand5.truth() ? Value{1.0} : _operand5; }()); return !_operand4.truth() ? Value{2.0} : _operand4; }())).number();
        const double _limit2 = static_cast<double>(ctx.length(ctx.get(ch_3492, Value{"j"})));
        for (; _index1 <= _limit2; ++_index1) {
            Value n_3494 = Value{_index1};
            Value node_3495 = ctx.get(ctx.get(ctx.get(ctx.get(ch_3492, Value{"j"}), n_3494), Value{1.0}), Value{1.0});
            call(ctx, { ctx.get(garment_3491, Value{"publish"}), Row{node_3495, ctx.get(over_3493, node_3495)} });
        }
    }
    return {};
}

// IAS reference, line 5792
Row prepareSwing_5792_193(Context& ctx, const Row& args, Cell* projectDynamic_1545, Cell* sweptImpact_1882, Cell* updateColliderBounds_487, Cell* Contacts_431, Cell* abs_25, Cell* sqrt_22, Cell* dynamicEndpoints_1040, Cell* atan2_2, Cell* min_24, Cell* max_23) {
    auto* obj_3496 = ctx.cell(args[0]);
    auto* ordinary_3497 = ctx.cell(args[1]);
    auto* p_3498 = ctx.cell(ctx.get(ctx.get(obj_3496->value, Value{"profiles"}), Value{1.0}));
    if (((ctx.get(p_3498->value, Value{"dynamicRotation"})).truth() || (ctx.get(p_3498->value, Value{"dynamicOnly"})).truth())) {
        return Row{};
    }
    {
        const Value _table2 = ctx.get(p_3498->value, Value{"order"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __3499 = Value{_index3};
            Value ch_3500 = _entry1;
            if ((Value{0.0} < ([&] { const Value _operand4 = ctx.get(ch_3500, Value{"segment_count"}); return !_operand4.truth() ? Value{0.0} : _operand4; }()))) {
                return Row{};
            }
        }
    }
    auto* fast_3501 = ctx.cell(call(ctx, { ctx.get(ordinary_3497->value, Value{"bindSwingContacts"}), Row{p_3498->value, ctx.get(obj_3496->value, Value{"overrides"})} })[0]);
    if (!((fast_3501->value).truth())) {
        return Row{};
    }
    put(ctx, { p_3498->value, Value{"swingBodies"}, ctx.table() });
    {
        const Value _table6 = ctx.get(p_3498->value, Value{"activeDynamic"});
        for (int _index7 = 1;; ++_index7) {
            const Value _entry5 = ctx.get(_table6, Value{_index7});
            if (_entry5.isNil()) break;
            Value __3502 = Value{_index7};
            Value bar_3503 = _entry5;
            {
                const Value _table9 = ctx.get(bar_3503, Value{"bodies"});
                for (int _index10 = 1;; ++_index10) {
                    const Value _entry8 = ctx.get(_table9, Value{_index10});
                    if (_entry8.isNil()) break;
                    Value __3504 = Value{_index10};
                    Value index_3505 = _entry8;
                    put(ctx, { ctx.get(p_3498->value, Value{"swingBodies"}), index_3505, Value{true} });
                }
            }
        }
    }
    put(ctx, { fast_3501->value, Value{"projectBars"}, ctx.function([p_3498, projectDynamic_1545, obj_3496, sweptImpact_1882](Context& host, const Row& args) { return projectBars_5806_194(host, args, p_3498, projectDynamic_1545, obj_3496, sweptImpact_1882); }, {p_3498, projectDynamic_1545, obj_3496, sweptImpact_1882}) });
    put(ctx, { obj_3496->value, Value{"swing"}, ctx.function([p_3498, ordinary_3497, fast_3501, obj_3496, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, dynamicEndpoints_1040, atan2_2, min_24, max_23](Context& host, const Row& args) { return swing_5814_195(host, args, p_3498, ordinary_3497, fast_3501, obj_3496, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, dynamicEndpoints_1040, atan2_2, min_24, max_23); }, {p_3498, ordinary_3497, fast_3501, obj_3496, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, dynamicEndpoints_1040, atan2_2, min_24, max_23}) });
    return {};
}

// IAS reference, line 5806
Row projectBars_5806_194(Context& ctx, const Row& args, Cell* p_3498, Cell* projectDynamic_1545, Cell* obj_3496, Cell* sweptImpact_1882) {
    Value pass_3506 = args[0];
    if ((pass_3506 == Value{1.0})) {
        {
            const Value _table2 = ctx.get(p_3498->value, Value{"activeDynamic"});
            for (int _index3 = 1;; ++_index3) {
                const Value _entry1 = ctx.get(_table2, Value{_index3});
                if (_entry1.isNil()) break;
                Value __3507 = Value{_index3};
                Value bar_3508 = _entry1;
                {
                    const Value _table4 = ctx.get(bar_3508, Value{"ownerA"});
                    const Value _key5 = Value{"length"};
                    const Value _table6 = ctx.get(bar_3508, Value{"ownerB"});
                    const Value _key7 = Value{"length"};
                    const auto _values8 = Row{ctx.get(ctx.get(bar_3508, Value{"ownerA"}), Value{"len"}), ctx.get(ctx.get(bar_3508, Value{"ownerB"}), Value{"len"})};
                    ctx.set(_table6, _key7, _values8[1]);
                    ctx.set(_table4, _key5, _values8[0]);
                }
            }
        }
    }
    return call(ctx, { projectDynamic_1545->value, Row{p_3498->value, ctx.get(obj_3496->value, Value{"overrides"}), ([&] { const Value _operand9 = Value{(pass_3506 == Value{1.0})}; return _operand9.truth() ? sweptImpact_1882->value : _operand9; }())} });
}

// IAS reference, line 5814
Row swing_5814_195(Context& ctx, const Row& args, Cell* p_3498, Cell* ordinary_3497, Cell* fast_3501, Cell* obj_3496, Cell* updateColliderBounds_487, Cell* Contacts_431, Cell* abs_25, Cell* sqrt_22, Cell* dynamicEndpoints_1040, Cell* atan2_2, Cell* min_24, Cell* max_23) {
    Value inputs_3509 = args[0];
    Value shared_3510 = args[1];
    collider_points_586_34(ctx, Row{p_3498->value, inputs_3509, Value{}, Value{}, shared_3510}, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22);
    call(ctx, { ctx.get(ordinary_3497->value, Value{"swingStep"}), Row{fast_3501->value, inputs_3509, ctx.get(obj_3496->value, Value{"overrides"}), Value{false}} });
    rememberDynamic_2163_94(ctx, Row{p_3498->value, ctx.get(obj_3496->value, Value{"overrides"})}, dynamicEndpoints_1040, sqrt_22, atan2_2, min_24, max_23, abs_25);
    return Row{ctx.get(obj_3496->value, Value{"overrides"})};
}

// IAS reference, line 5822
Row step_5822_196(Context& ctx, const Row& args, Cell* directStep_3285, Cell* fitGroups_3461, Cell* integrate_2333, Cell* updateColliderBounds_487, Cell* Contacts_431, Cell* abs_25, Cell* sqrt_22, Cell* generation_3014, Cell* sweptImpact_1882, Cell* activeContacts_1918, Cell* refreshEdge_2009, Cell* separateEdge_2137, Cell* projectPoint_2203, Cell* projectImpact_1851, Cell* max_23, Cell* pushEdge_518, Cell* carryImpact_2039, Cell* fitChain_1770, Cell* pointPass_2218, Cell* displacePoint_2181, Cell* min_24, Cell* solveOrdered_3443, Cell* linkProjection_669, Cell* projectDynamic_1545, Cell* stripFrames_765, Cell* dynamicEndpoints_1040, Cell* coneDirection_1620, Cell* atan2_2, Cell* edgeFrame_1721) {
    Value obj_3511 = args[0];
    Value poses_3512 = args[1];
    Value reset_3513 = args[2];
    Value positionsOnly_3514 = args[3];
    Value historyOnly_3515 = args[4];
    if ((ctx.get(obj_3511, Value{"direct"})).truth()) {
        return call(ctx, { directStep_3285->value, Row{obj_3511, poses_3512, reset_3513, fitGroups_3461->value} });
    }
    Value garment_3516 = ctx.get(obj_3511, Value{"garment"});
    if (((garment_3516).truth() && (ctx.get(garment_3516, Value{"directInputs"})).truth())) {
        call(ctx, { ctx.get(garment_3516, Value{"directInputs"}), Row{ctx.get(ctx.get(obj_3511, Value{"profiles"}), Value{1.0}), poses_3512} });
        garment_3516 = Value{};
    }
    else if ((garment_3516).truth()) {
        call(ctx, { ctx.get(garment_3516, Value{"begin"}), Row{poses_3512} });
    }
    {
        const Value _table2 = ctx.get(obj_3511, Value{"profiles"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __3517 = Value{_index3};
            Value p_3518 = _entry1;
            collider_points_586_34(ctx, Row{p_3518, ([&] { const Value _operand4 = ([&] { const Value _operand5 = ([&] { const Value _operand6 = garment_3516; return _operand6.truth() ? ctx.get(garment_3516, Value{"colliderPose"}) : _operand6; }()); return _operand5.truth() ? call(ctx, { ctx.get(garment_3516, Value{"colliderPose"}), Row{p_3518} })[0] : _operand5; }()); return !_operand4.truth() ? poses_3512 : _operand4; }())}, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22);
            if (((garment_3516).truth() && (ctx.get(garment_3516, Value{"streamInputs"})).truth())) {
                call(ctx, { ctx.get(garment_3516, Value{"streamInputs"}), Row{p_3518, poses_3512} });
            }
            if (((ctx.get(p_3518, Value{"bucket"})).truth() || (ctx.get(p_3518, Value{"borrowable"})).truth())) {
                borrowComponents_4665_167(ctx, Row{p_3518, ([&] { const Value _operand7 = ctx.get(p_3518, Value{"streamTargets"}); return !_operand7.truth() ? poses_3512 : _operand7; }()), ctx.get(obj_3511, Value{"overrides"}), reset_3513}, generation_3014);
                if (((ctx.get(p_3518, Value{"whole"})).truth() && (ctx.get(ctx.get(p_3518, Value{"whole"}), Value{"borrowed"})).truth())) {
                    put(ctx, { p_3518, Value{"targets"}, Value{} });
                    return Row{([&] { const Value _operand8 = ([&] { const Value _operand9 = ([&] { const Value _operand10 = positionsOnly_3514; return _operand10.truth() ? Value{!((reset_3513).truth())} : _operand10; }()); return _operand9.truth() ? ctx.get(obj_3511, Value{"snapshots"}) : _operand9; }()); return !_operand8.truth() ? ctx.get(obj_3511, Value{"overrides"}) : _operand8; }())};
                }
            }
            {
                double _index11 = 1.0;
                const double _limit12 = static_cast<double>(ctx.length(ctx.get(p_3518, Value{"order"})));
                for (; _index11 <= _limit12; ++_index11) {
                    Value ordinal_3519 = Value{_index11};
                    Value n_3520 = ([&] { const Value _operand14 = ([&] { const Value _operand15 = ctx.get(p_3518, Value{"garmentOrder"}); return _operand15.truth() ? ctx.get(ctx.get(p_3518, Value{"garmentOrder"}), ordinal_3519) : _operand15; }()); return !_operand14.truth() ? ordinal_3519 : _operand14; }());
                    const auto _values16 = Row{ctx.get(ctx.get(p_3518, Value{"order"}), n_3520), ctx.get(ctx.get(p_3518, Value{"chains"}), n_3520)};
                    Value ch_3521 = _values16[0];
                    Value states_3522 = _values16[1];
                    const auto _values17 = Row{poses_3512, garment_3516};
                    Value target_3523 = _values17[0];
                    Value driver_3524 = _values17[1];
                    if (!((ctx.get(states_3522, Value{"borrowed"})).truth())) {
                        if ((ctx.get(states_3522, Value{"stream"})).truth()) {
                            driver_3524 = Value{};
                            if ((ctx.get(p_3518, Value{"streamTargets"})).truth()) {
                                target_3523 = ctx.get(p_3518, Value{"streamTargets"});
                                put(ctx, { states_3522, Value{"garmentFrames"}, target_3523 });
                            }
                        }
                        else if ((garment_3516).truth()) {
                            target_3523 = call(ctx, { ctx.get(garment_3516, Value{"chain"}), Row{states_3522} })[0];
                        }
                        else {
                            target_3523 = branchPose_2374_105(ctx, Row{ch_3521, states_3522, poses_3512, ctx.get(obj_3511, Value{"overrides"})})[0];
                        }
                        call(ctx, { integrate_2333->value, Row{ch_3521, states_3522, target_3523, ctx.get(obj_3511, Value{"overrides"}), reset_3513, driver_3524} });
                        if (((ctx.get(states_3522, Value{"stream"})).truth() && !((ctx.get(p_3518, Value{"pointProfile"})).truth()))) {
                            resolveStripPoints_5217_182(ctx, Row{ch_3521, states_3522, p_3518, reset_3513}, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, pointPass_2218, displacePoint_2181, sqrt_22, min_24);
                        }
                        else {
                            resolveEdges_3337_134(ctx, Row{ch_3521, states_3522, p_3518, reset_3513, Value{false}, Value{!((reset_3513).truth())}}, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, sweptImpact_1882, pointPass_2218, displacePoint_2181, sqrt_22, min_24);
                        }
                        if (((ctx.get(p_3518, Value{"independentFrames"})).truth() && !((reset_3513).truth()))) {
                            publishOffsetFrames_3883_145(ctx, Row{ch_3521, states_3522, poses_3512, ctx.get(obj_3511, Value{"overrides"}), Value{2.0}}, max_23, sqrt_22);
                            put(ctx, { states_3522, Value{"dynamicWrite"}, Value{true} });
                        }
                        else if ((((reset_3513).truth() || !((ctx.get(states_3522, Value{"finalOnly"})).truth())) && (!((historyOnly_3515).truth()) || (ctx.get(states_3522, Value{"anchorOutput"})).truth()))) {
                            writeOverrides_3625_136(ctx, Row{ch_3521, states_3522, poses_3512, ctx.get(obj_3511, Value{"overrides"}), ([&] { const Value _operand18 = ([&] { const Value _operand19 = positionsOnly_3514; return _operand19.truth() ? Value{!((reset_3513).truth())} : _operand19; }()); return _operand18.truth() ? ctx.get(states_3522, Value{"contact"}) : _operand18; }())}, sqrt_22);
                        }
                        if (((garment_3516).truth() && ((driver_3524).truth() || (ctx.get(states_3522, Value{"publishDriven"})).truth()))) {
                            publishGarment_5786_192(ctx, Row{garment_3516, ch_3521, ctx.get(obj_3511, Value{"overrides"})});
                        }
                    }
                }
            }
            if ((ctx.get(p_3518, Value{"coupled"})).truth()) {
                fitGroups_5718_191(ctx, Row{p_3518, poses_3512, ctx.get(obj_3511, Value{"overrides"}), reset_3513}, solveOrdered_3443, sweptImpact_1882, fitChain_1770, max_23, abs_25, sqrt_22, min_24, linkProjection_669, projectDynamic_1545, stripFrames_765, dynamicEndpoints_1040, pushEdge_518, Contacts_431, coneDirection_1620, activeContacts_1918, projectImpact_1851, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, atan2_2, edgeFrame_1721);
            }
        }
    }
    return Row{([&] { const Value _operand20 = ([&] { const Value _operand21 = ([&] { const Value _operand22 = positionsOnly_3514; return _operand22.truth() ? Value{!((reset_3513).truth())} : _operand22; }()); return _operand21.truth() ? ctx.get(obj_3511, Value{"snapshots"}) : _operand21; }()); return !_operand20.truth() ? ctx.get(obj_3511, Value{"overrides"}) : _operand20; }())};
}

} // namespace ias::game::secondary::compiled
