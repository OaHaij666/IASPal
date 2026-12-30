// IAS secondary motion compiled by tools/native-port/emit.py.
#include "secondary_solver.hpp"

namespace ias::game::secondary::compiled {
// IAS reference, line 2851
Row activeContacts_2851_121(Context& ctx, const Row& args) {
    Value states_1919 = args[0];
    Value p_1920 = args[1];
    Value first_1921 = args[2];
    Value chain_1922 = ctx.get(states_1919, Value{"bounds"});
    Value rebuild_1923 = Value{!((chain_1922).truth())};
    if ((chain_1922).truth()) {
        Value checkOld_1924 = ([&] { const Value _operand1 = Value{!((first_1921).truth())}; return _operand1.truth() ? ctx.get(states_1919, Value{"unchecked"}) : _operand1; }());
        {
            double _index2 = (([&] { const Value _operand5 = first_1921; return !_operand5.truth() ? Value{1.0} : _operand5; }())).number();
            const double _limit3 = static_cast<double>(ctx.length(states_1919));
            for (; _index2 <= _limit3; ++_index2) {
                Value i_1925 = Value{_index2};
                Value k_1926 = ctx.get(states_1919, i_1925);
                if (((((((ctx.get(k_1926, Value{1.0}) < ctx.get(k_1926, Value{"minX"})) || (ctx.get(k_1926, Value{"maxX"}) < ctx.get(k_1926, Value{1.0}))) || (ctx.get(k_1926, Value{2.0}) < ctx.get(k_1926, Value{"minY"}))) || (ctx.get(k_1926, Value{"maxY"}) < ctx.get(k_1926, Value{2.0}))) || (ctx.get(k_1926, Value{3.0}) < ctx.get(k_1926, Value{"minZ"}))) || (ctx.get(k_1926, Value{"maxZ"}) < ctx.get(k_1926, Value{3.0})))) {
                    rebuild_1923 = Value{true};
                    break;
                }
                if (((checkOld_1924).truth() && (ctx.get(ctx.get(k_1926, Value{"before"}), Value{1.0})).truth())) {
                    Value old_1927 = ctx.get(k_1926, Value{"before"});
                    if (((((((ctx.get(old_1927, Value{1.0}) < ctx.get(k_1926, Value{"minX"})) || (ctx.get(k_1926, Value{"maxX"}) < ctx.get(old_1927, Value{1.0}))) || (ctx.get(old_1927, Value{2.0}) < ctx.get(k_1926, Value{"minY"}))) || (ctx.get(k_1926, Value{"maxY"}) < ctx.get(old_1927, Value{2.0}))) || (ctx.get(old_1927, Value{3.0}) < ctx.get(k_1926, Value{"minZ"}))) || (ctx.get(k_1926, Value{"maxZ"}) < ctx.get(old_1927, Value{3.0})))) {
                        rebuild_1923 = Value{true};
                        break;
                    }
                }
            }
        }
        put(ctx, { states_1919, Value{"unchecked"}, Value{} });
        if ((!((rebuild_1923).truth()) && (ctx.get(states_1919, Value{"generation"}) == ctx.get(p_1920, Value{"generation"})))) {
            return Row{ctx.get(states_1919, Value{"active"})};
        }
    }
    put(ctx, { states_1919, Value{"generation"}, ctx.get(p_1920, Value{"generation"}) });
    if ((rebuild_1923).truth()) {
        chain_1922 = ([&] { const Value _operand6 = chain_1922; return !_operand6.truth() ? ctx.table() : _operand6; }());
        put(ctx, { states_1919, Value{"bounds"}, chain_1922 });
        Value minX_1928 = Value{};
        Value minY_1929 = Value{};
        Value minZ_1930 = Value{};
        Value maxX_1931 = Value{};
        Value maxY_1932 = Value{};
        Value maxZ_1933 = Value{};
        Value prevLX_1934 = Value{};
        Value prevLY_1935 = Value{};
        Value prevLZ_1936 = Value{};
        Value prevHX_1937 = Value{};
        Value prevHY_1938 = Value{};
        Value prevHZ_1939 = Value{};
        {
            double _index7 = 1.0;
            const double _limit8 = static_cast<double>(ctx.length(states_1919));
            for (; _index7 <= _limit8; ++_index7) {
                Value i_1940 = Value{_index7};
                Value k_1941 = ctx.get(states_1919, i_1940);
                const auto _values10 = Row{ctx.get(k_1941, Value{"before"}), ctx.get(k_1941, Value{"box"})};
                Value old_1942 = _values10[0];
                Value box_1943 = _values10[1];
                const auto _values11 = Row{ctx.get(k_1941, Value{1.0}), ctx.get(k_1941, Value{2.0}), ctx.get(k_1941, Value{3.0})};
                Value hx_1944 = _values11[0];
                Value hy_1945 = _values11[1];
                Value hz_1946 = _values11[2];
                const auto _values12 = Row{([&] { const Value _operand13 = ctx.get(old_1942, Value{1.0}); return !_operand13.truth() ? hx_1944 : _operand13; }()), ([&] { const Value _operand14 = ctx.get(old_1942, Value{2.0}); return !_operand14.truth() ? hy_1945 : _operand14; }()), ([&] { const Value _operand15 = ctx.get(old_1942, Value{3.0}); return !_operand15.truth() ? hz_1946 : _operand15; }())};
                Value lx_1947 = _values12[0];
                Value ly_1948 = _values12[1];
                Value lz_1949 = _values12[2];
                if ((hx_1944 < lx_1947)) {
                    {
                        const auto _values16 = Row{hx_1944, lx_1947};
                        hx_1944 = _values16[1];
                        lx_1947 = _values16[0];
                    }
                }
                if ((hy_1945 < ly_1948)) {
                    {
                        const auto _values17 = Row{hy_1945, ly_1948};
                        hy_1945 = _values17[1];
                        ly_1948 = _values17[0];
                    }
                }
                if ((hz_1946 < lz_1949)) {
                    {
                        const auto _values18 = Row{hz_1946, lz_1949};
                        hz_1946 = _values18[1];
                        lz_1949 = _values18[0];
                    }
                }
                {
                    const auto _values19 = Row{Value{((lx_1947).number() - .015)}, Value{((ly_1948).number() - .015)}, Value{((lz_1949).number() - .015)}};
                    lz_1949 = _values19[2];
                    ly_1948 = _values19[1];
                    lx_1947 = _values19[0];
                }
                {
                    const auto _values20 = Row{Value{((hx_1944).number() + .015)}, Value{((hy_1945).number() + .015)}, Value{((hz_1946).number() + .015)}};
                    hz_1946 = _values20[2];
                    hy_1945 = _values20[1];
                    hx_1944 = _values20[0];
                }
                {
                    const Value _table21 = k_1941;
                    const Value _key22 = Value{"minX"};
                    const Value _table23 = k_1941;
                    const Value _key24 = Value{"minY"};
                    const Value _table25 = k_1941;
                    const Value _key26 = Value{"minZ"};
                    const auto _values27 = Row{lx_1947, ly_1948, lz_1949};
                    ctx.set(_table25, _key26, _values27[2]);
                    ctx.set(_table23, _key24, _values27[1]);
                    ctx.set(_table21, _key22, _values27[0]);
                }
                {
                    const Value _table28 = k_1941;
                    const Value _key29 = Value{"maxX"};
                    const Value _table30 = k_1941;
                    const Value _key31 = Value{"maxY"};
                    const Value _table32 = k_1941;
                    const Value _key33 = Value{"maxZ"};
                    const auto _values34 = Row{hx_1944, hy_1945, hz_1946};
                    ctx.set(_table32, _key33, _values34[2]);
                    ctx.set(_table30, _key31, _values34[1]);
                    ctx.set(_table28, _key29, _values34[0]);
                }
                Value r_1950 = ctx.get(k_1941, Value{"r"});
                {
                    const auto _values35 = Row{Value{((lx_1947).number() - (r_1950).number())}, Value{((ly_1948).number() - (r_1950).number())}, Value{((lz_1949).number() - (r_1950).number())}};
                    lz_1949 = _values35[2];
                    ly_1948 = _values35[1];
                    lx_1947 = _values35[0];
                }
                {
                    const auto _values36 = Row{Value{((hx_1944).number() + (r_1950).number())}, Value{((hy_1945).number() + (r_1950).number())}, Value{((hz_1946).number() + (r_1950).number())}};
                    hz_1946 = _values36[2];
                    hy_1945 = _values36[1];
                    hx_1944 = _values36[0];
                }
                if ((box_1943).truth()) {
                    {
                        const Value _table37 = box_1943;
                        const Value _key38 = Value{1.0};
                        const Value _table39 = box_1943;
                        const Value _key40 = Value{2.0};
                        const Value _table41 = box_1943;
                        const Value _key42 = Value{3.0};
                        const Value _table43 = box_1943;
                        const Value _key44 = Value{4.0};
                        const Value _table45 = box_1943;
                        const Value _key46 = Value{5.0};
                        const Value _table47 = box_1943;
                        const Value _key48 = Value{6.0};
                        const auto _values49 = Row{lx_1947, ly_1948, lz_1949, hx_1944, hy_1945, hz_1946};
                        ctx.set(_table47, _key48, _values49[5]);
                        ctx.set(_table45, _key46, _values49[4]);
                        ctx.set(_table43, _key44, _values49[3]);
                        ctx.set(_table41, _key42, _values49[2]);
                        ctx.set(_table39, _key40, _values49[1]);
                        ctx.set(_table37, _key38, _values49[0]);
                    }
                }
                Value segment_1951 = ctx.get(k_1941, Value{"segmentBox"});
                if ((segment_1951).truth()) {
                    put(ctx, { segment_1951, Value{1.0}, ([&] { const Value _operand50 = ([&] { const Value _operand51 = Value{(lx_1947 < prevLX_1934)}; return _operand51.truth() ? lx_1947 : _operand51; }()); return !_operand50.truth() ? prevLX_1934 : _operand50; }()) });
                    put(ctx, { segment_1951, Value{2.0}, ([&] { const Value _operand52 = ([&] { const Value _operand53 = Value{(ly_1948 < prevLY_1935)}; return _operand53.truth() ? ly_1948 : _operand53; }()); return !_operand52.truth() ? prevLY_1935 : _operand52; }()) });
                    put(ctx, { segment_1951, Value{3.0}, ([&] { const Value _operand54 = ([&] { const Value _operand55 = Value{(lz_1949 < prevLZ_1936)}; return _operand55.truth() ? lz_1949 : _operand55; }()); return !_operand54.truth() ? prevLZ_1936 : _operand54; }()) });
                    put(ctx, { segment_1951, Value{4.0}, ([&] { const Value _operand56 = ([&] { const Value _operand57 = Value{(prevHX_1937 < hx_1944)}; return _operand57.truth() ? hx_1944 : _operand57; }()); return !_operand56.truth() ? prevHX_1937 : _operand56; }()) });
                    put(ctx, { segment_1951, Value{5.0}, ([&] { const Value _operand58 = ([&] { const Value _operand59 = Value{(prevHY_1938 < hy_1945)}; return _operand59.truth() ? hy_1945 : _operand59; }()); return !_operand58.truth() ? prevHY_1938 : _operand58; }()) });
                    put(ctx, { segment_1951, Value{6.0}, ([&] { const Value _operand60 = ([&] { const Value _operand61 = Value{(prevHZ_1939 < hz_1946)}; return _operand61.truth() ? hz_1946 : _operand61; }()); return !_operand60.truth() ? prevHZ_1939 : _operand60; }()) });
                }
                if ((prevLX_1934).truth()) {
                    if ((lx_1947 < minX_1928)) {
                        minX_1928 = lx_1947;
                    }
                    if ((ly_1948 < minY_1929)) {
                        minY_1929 = ly_1948;
                    }
                    if ((lz_1949 < minZ_1930)) {
                        minZ_1930 = lz_1949;
                    }
                    if ((maxX_1931 < hx_1944)) {
                        maxX_1931 = hx_1944;
                    }
                    if ((maxY_1932 < hy_1945)) {
                        maxY_1932 = hy_1945;
                    }
                    if ((maxZ_1933 < hz_1946)) {
                        maxZ_1933 = hz_1946;
                    }
                }
                else {
                    {
                        const auto _values62 = Row{lx_1947, ly_1948, lz_1949, hx_1944, hy_1945, hz_1946};
                        maxZ_1933 = _values62[5];
                        maxY_1932 = _values62[4];
                        maxX_1931 = _values62[3];
                        minZ_1930 = _values62[2];
                        minY_1929 = _values62[1];
                        minX_1928 = _values62[0];
                    }
                }
                {
                    const auto _values63 = Row{lx_1947, ly_1948, lz_1949, hx_1944, hy_1945, hz_1946};
                    prevHZ_1939 = _values63[5];
                    prevHY_1938 = _values63[4];
                    prevHX_1937 = _values63[3];
                    prevLZ_1936 = _values63[2];
                    prevLY_1935 = _values63[1];
                    prevLX_1934 = _values63[0];
                }
            }
        }
        {
            const Value _table64 = chain_1922;
            const Value _key65 = Value{1.0};
            const Value _table66 = chain_1922;
            const Value _key67 = Value{2.0};
            const Value _table68 = chain_1922;
            const Value _key69 = Value{3.0};
            const Value _table70 = chain_1922;
            const Value _key71 = Value{4.0};
            const Value _table72 = chain_1922;
            const Value _key73 = Value{5.0};
            const Value _table74 = chain_1922;
            const Value _key75 = Value{6.0};
            const auto _values76 = Row{minX_1928, minY_1929, minZ_1930, maxX_1931, maxY_1932, maxZ_1933};
            ctx.set(_table74, _key75, _values76[5]);
            ctx.set(_table72, _key73, _values76[4]);
            ctx.set(_table70, _key71, _values76[3]);
            ctx.set(_table68, _key69, _values76[2]);
            ctx.set(_table66, _key67, _values76[1]);
            ctx.set(_table64, _key65, _values76[0]);
        }
    }
    const auto _values77 = Row{ctx.get(states_1919, Value{"active"}), Value{0.0}};
    Value active_1952 = _values77[0];
    Value count_1953 = _values77[1];
    Value layouts_1954 = ctx.get(states_1919, Value{"contactGroups"});
    if (!((layouts_1954).truth())) {
        layouts_1954 = ctx.table();
        put(ctx, { states_1919, Value{"contactGroups"}, layouts_1954 });
    }
    {
        double _index78 = 1.0;
        const double _limit79 = static_cast<double>(ctx.length(ctx.get(states_1919, Value{"groups"})));
        for (; _index78 <= _limit79; ++_index78) {
            Value i_1955 = Value{_index78};
            Value group_1956 = ctx.get(ctx.get(states_1919, Value{"groups"}), i_1955);
            Value box_1957 = ctx.get(ctx.get(p_1920, Value{"fat"}), ctx.get(group_1956, Value{"collider"}));
            if (((!((ctx.get(box_1957, Value{1.0})).truth()) || (ctx.get(ctx.get(states_1919, Value{"hits"}), group_1956) == ctx.get(states_1919, Value{"tick"}))) || ((((((ctx.get(chain_1922, Value{1.0}) <= ctx.get(box_1957, Value{4.0})) && (ctx.get(box_1957, Value{1.0}) <= ctx.get(chain_1922, Value{4.0}))) && (ctx.get(chain_1922, Value{2.0}) <= ctx.get(box_1957, Value{5.0}))) && (ctx.get(box_1957, Value{2.0}) <= ctx.get(chain_1922, Value{5.0}))) && (ctx.get(chain_1922, Value{3.0}) <= ctx.get(box_1957, Value{6.0}))) && (ctx.get(box_1957, Value{3.0}) <= ctx.get(chain_1922, Value{6.0}))))) {
                Value layout_1958 = ctx.get(layouts_1954, i_1955);
                if (!((layout_1958).truth())) {
                    if (((ctx.get(p_1920, Value{"clockGuard"})).truth() && (ctx.get(ctx.get(p_1920, Value{"clockGuard"}), ctx.get(group_1956, Value{"collider"}))).truth())) {
                        put(ctx, { ctx.get(p_1920, Value{"clockGuard"}), Value{"fixed"}, Value{true} });
                    }
                    layout_1958 = ctx.table();
                    put(ctx, { layouts_1954, i_1955, layout_1958 });
                    {
                        double _index81 = 1.0;
                        const double _limit82 = static_cast<double>(ctx.length(group_1956));
                        for (; _index81 <= _limit82; ++_index81) {
                            Value j_1959 = Value{_index81};
                            Value signed_1960 = ctx.get(group_1956, j_1959);
                            Value n_1961 = Value{std::abs((signed_1960).number())};
                            const auto _values84 = Row{ctx.get(states_1919, Value{((n_1961).number() - 1.0)}), ctx.get(states_1919, n_1961)};
                            Value a_1962 = _values84[0];
                            Value b_1963 = _values84[1];
                            Value useEdge_1964 = Value{(Value{0.0} < signed_1960)};
                            Value pair_1965 = ([&] { auto _table85 = ctx.table(); put(ctx, { _table85, Value{"node"}, n_1961 }); put(ctx, { _table85, Value{"collider"}, ctx.get(group_1956, Value{"collider"}) }); put(ctx, { _table85, Value{"group"}, group_1956 }); put(ctx, { _table85, Value{"useEdge"}, useEdge_1964 }); put(ctx, { _table85, Value{"moveParent"}, ([&] { const Value _operand86 = Value{(Value{0.0} < signed_1960)}; return _operand86.truth() ? Value{(Value{2.0} < n_1961)} : _operand86; }()) }); put(ctx, { _table85, Value{"rA"}, ctx.get(a_1962, Value{"r"}) }); put(ctx, { _table85, Value{"rB"}, ctx.get(b_1963, Value{"r"}) }); put(ctx, { _table85, Value{"a"}, a_1962 }); put(ctx, { _table85, Value{"b"}, b_1963 }); put(ctx, { _table85, Value{"box"}, ([&] { const Value _operand87 = ([&] { const Value _operand88 = useEdge_1964; return _operand88.truth() ? ctx.get(b_1963, Value{"segmentBox"}) : _operand88; }()); return !_operand87.truth() ? ctx.get(b_1963, Value{"box"}) : _operand87; }()) }); return _table85; }());
                            put(ctx, { layout_1958, j_1959, pair_1965 });
                        }
                    }
                }
                const auto _values89 = Row{ctx.get(box_1957, Value{1.0}), ctx.get(box_1957, Value{2.0}), ctx.get(box_1957, Value{3.0}), ctx.get(box_1957, Value{4.0}), ctx.get(box_1957, Value{5.0}), ctx.get(box_1957, Value{6.0})};
                Value lx_1966 = _values89[0];
                Value ly_1967 = _values89[1];
                Value lz_1968 = _values89[2];
                Value hx_1969 = _values89[3];
                Value hy_1970 = _values89[4];
                Value hz_1971 = _values89[5];
                {
                    double _index90 = 1.0;
                    const double _limit91 = static_cast<double>(ctx.length(layout_1958));
                    for (; _index90 <= _limit91; ++_index90) {
                        Value j_1972 = Value{_index90};
                        Value pair_1973 = ctx.get(layout_1958, j_1972);
                        Value edge_1974 = ctx.get(pair_1973, Value{"box"});
                        if (((!((lx_1966).truth()) || ((((((ctx.get(edge_1974, Value{1.0}) <= hx_1969) && (lx_1966 <= ctx.get(edge_1974, Value{4.0}))) && (ctx.get(edge_1974, Value{2.0}) <= hy_1970)) && (ly_1967 <= ctx.get(edge_1974, Value{5.0}))) && (ctx.get(edge_1974, Value{3.0}) <= hz_1971)) && (lz_1968 <= ctx.get(edge_1974, Value{6.0})))) || ((ctx.get(pair_1973, Value{"tick"}) == ctx.get(states_1919, Value{"tick"})) && ((ctx.get(pair_1973, Value{"t"})).truth() || (ctx.get(pair_1973, Value{"pointV"})).truth())))) {
                            count_1953 = Value{((count_1953).number() + 1.0)};
                            put(ctx, { active_1952, count_1953, pair_1973 });
                        }
                    }
                }
            }
        }
    }
    {
        double _index93 = ((count_1953).number() + 1.0);
        const double _limit94 = static_cast<double>(ctx.length(active_1952));
        for (; _index93 <= _limit94; ++_index93) {
            Value i_1975 = Value{_index93};
            put(ctx, { active_1952, i_1975, Value{} });
        }
    }
    return Row{active_1952, Value{true}};
}

// IAS reference, line 2959
Row preparePair_2959_122(Context& ctx, const Row& args, Cell* sqrt_22, Cell* min_24, Cell* sweptImpact_1882) {
    Value pair_1977 = args[0];
    Value states_1978 = args[1];
    Value p_1979 = args[2];
    Value reset_1980 = args[3];
    const auto _values1 = Row{ctx.get(pair_1977, Value{"node"}), ctx.get(pair_1977, Value{"collider"})};
    Value n_1981 = _values1[0];
    Value idx_1982 = _values1[1];
    put(ctx, { pair_1977, Value{"tick"}, ctx.get(states_1978, Value{"tick"}) });
    put(ctx, { pair_1977, Value{"simple"}, Value{false} });
    put(ctx, { pair_1977, Value{"testA"}, Value{} });
    {
        const Value _table2 = pair_1977;
        const Value _key3 = Value{"t"};
        const Value _table4 = pair_1977;
        const Value _key5 = Value{"pointV"};
        const Value _table6 = pair_1977;
        const Value _key7 = Value{"plane"};
        const Value _table8 = pair_1977;
        const Value _key9 = Value{"tipRevision"};
        const auto _values10 = Row{Value{}, Value{}, Value{}, Value{}};
        ctx.set(_table8, _key9, _values10[3]);
        ctx.set(_table6, _key7, _values10[2]);
        ctx.set(_table4, _key5, _values10[1]);
        ctx.set(_table2, _key3, _values10[0]);
    }
    const auto _values11 = Row{ctx.get(pair_1977, Value{"a"}), ctx.get(pair_1977, Value{"b"}), ctx.get(ctx.get(p_1979, Value{"cols"}), idx_1982)};
    Value a_1983 = _values11[0];
    Value b_1984 = _values11[1];
    Value c_1985 = _values11[2];
    put(ctx, { pair_1977, Value{"body"}, c_1985 });
    if ((ctx.get(c_1985, Value{"inside"})).truth()) {
        return Row{};
    }
    put(ctx, { pair_1977, Value{"edgeActive"}, ctx.get(pair_1977, Value{"useEdge"}) });
    if ((((ctx.get(pair_1977, Value{"useEdge"})).truth() && (n_1981 == Value{2.0})) && (ctx.get(c_1985, Value{9.0}) != Value{2.0}))) {
        const auto _values12 = Row{ctx.get(a_1983, Value{1.0}), ctx.get(a_1983, Value{2.0}), ctx.get(a_1983, Value{3.0}), ctx.get(pair_1977, Value{"rA"})};
        Value x_1986 = _values12[0];
        Value y_1987 = _values12[1];
        Value z_1988 = _values12[2];
        Value r_1989 = _values12[3];
        if (((((x_1986 != ctx.get(c_1985, Value{"rootX"})) || (y_1987 != ctx.get(c_1985, Value{"rootY"}))) || (z_1988 != ctx.get(c_1985, Value{"rootZ"}))) || (r_1989 != ctx.get(c_1985, Value{"rootRadius"})))) {
            Value box_1990 = ctx.get(c_1985, Value{"box"});
            Value pad_1991 = Value{(((r_1989).number() + .002) + (ctx.get(c_1985, Value{"supportRoundoff"})).number())};
            Value gap_1992 = Value{.003};
            if (((((((ctx.get(box_1990, Value{3.0}) <= Value{((z_1988).number() + (pad_1991).number())}) && (Value{((z_1988).number() - (pad_1991).number())} <= ctx.get(box_1990, Value{6.0}))) && (ctx.get(box_1990, Value{1.0}) <= Value{((x_1986).number() + (pad_1991).number())})) && (Value{((x_1986).number() - (pad_1991).number())} <= ctx.get(box_1990, Value{4.0}))) && (ctx.get(box_1990, Value{2.0}) <= Value{((y_1987).number() + (pad_1991).number())})) && (Value{((y_1987).number() - (pad_1991).number())} <= ctx.get(box_1990, Value{5.0})))) {
                const auto _values13 = Row{Value{((x_1986).number() - (ctx.get(c_1985, Value{1.0})).number())}, Value{((y_1987).number() - (ctx.get(c_1985, Value{2.0})).number())}, Value{((z_1988).number() - (ctx.get(c_1985, Value{3.0})).number())}};
                Value dx_1993 = _values13[0];
                Value dy_1994 = _values13[1];
                Value dz_1995 = _values13[2];
                if (((ctx.get(c_1985, Value{9.0}) == Value{1.0}) && (Value{1e-24} < ctx.get(c_1985, Value{"axis2"})))) {
                    const auto _values14 = Row{ctx.get(c_1985, Value{4.0}), ctx.get(c_1985, Value{5.0}), ctx.get(c_1985, Value{6.0})};
                    Value ux_1996 = _values14[0];
                    Value uy_1997 = _values14[1];
                    Value uz_1998 = _values14[2];
                    Value along_1999 = Value{((((ux_1996).number() * (dx_1993).number()) + ((uy_1997).number() * (dy_1994).number())) + ((uz_1998).number() * (dz_1995).number()))};
                    if ((Value{0.0} < along_1999)) {
                        Value v_2000 = ([&] { const Value _operand15 = ([&] { const Value _operand16 = Value{(along_1999 < ctx.get(c_1985, Value{"axis2"}))}; return _operand16.truth() ? Value{((along_1999).number() / (ctx.get(c_1985, Value{"axis2"})).number())} : _operand16; }()); return !_operand15.truth() ? Value{1.0} : _operand15; }());
                        {
                            const auto _values17 = Row{Value{((dx_1993).number() - ((v_2000).number() * (ux_1996).number()))}, Value{((dy_1994).number() - ((v_2000).number() * (uy_1997).number()))}, Value{((dz_1995).number() - ((v_2000).number() * (uz_1998).number()))}};
                            dz_1995 = _values17[2];
                            dy_1994 = _values17[1];
                            dx_1993 = _values17[0];
                        }
                    }
                }
                gap_1992 = Value{((std::sqrt(((((dx_1993).number() * (dx_1993).number()) + ((dy_1994).number() * (dy_1994).number())) + ((dz_1995).number() * (dz_1995).number()))) - (r_1989).number()) - (ctx.get(c_1985, Value{8.0})).number())};
            }
            {
                const Value _table18 = c_1985;
                const Value _key19 = Value{"rootX"};
                const Value _table20 = c_1985;
                const Value _key21 = Value{"rootY"};
                const Value _table22 = c_1985;
                const Value _key23 = Value{"rootZ"};
                const Value _table24 = c_1985;
                const Value _key25 = Value{"rootRadius"};
                const Value _table26 = c_1985;
                const Value _key27 = Value{"rootGap"};
                const auto _values28 = Row{x_1986, y_1987, z_1988, r_1989, gap_1992};
                ctx.set(_table26, _key27, _values28[4]);
                ctx.set(_table24, _key25, _values28[3]);
                ctx.set(_table22, _key23, _values28[2]);
                ctx.set(_table20, _key21, _values28[1]);
                ctx.set(_table18, _key19, _values28[0]);
            }
        }
        Value gap_2001 = ctx.get(c_1985, Value{"rootGap"});
        Value release_2002 = Value{std::min(.002, (.05 * ((ctx.get(pair_1977, Value{"rA"})).number() + (ctx.get(c_1985, Value{8.0})).number())))};
        put(ctx, { pair_1977, Value{"edgeActive"}, Value{(([&] { const Value _operand29 = ([&] { const Value _operand30 = ctx.get(pair_1977, Value{"embedded"}); return _operand30.truth() ? release_2002 : _operand30; }()); return !_operand29.truth() ? Value{0.0} : _operand29; }()) < gap_2001)} });
        put(ctx, { pair_1977, Value{"embedded"}, Value{!((ctx.get(pair_1977, Value{"edgeActive"})).truth())} });
    }
    if ((!((reset_1980).truth()) && (ctx.get(c_1985, Value{9.0}) != Value{2.0}))) {
        Value tipClear_2003 = Value{};
        if ((ctx.get(pair_1977, Value{"edgeActive"})).truth()) {
            {
                const Value _table31 = pair_1977;
                const Value _key32 = Value{"revA"};
                const Value _table33 = pair_1977;
                const Value _key34 = Value{"revB"};
                const Value _table35 = pair_1977;
                const Value _key36 = Value{"gap"};
                const auto _values37 = Row{ctx.get(a_1983, Value{"revision"}), ctx.get(b_1984, Value{"revision"}), Value{}};
                ctx.set(_table35, _key36, _values37[2]);
                ctx.set(_table33, _key34, _values37[1]);
                ctx.set(_table31, _key32, _values37[0]);
            }
            {
                const Value _table38 = pair_1977;
                const Value _key39 = Value{"t"};
                const Value _table40 = pair_1977;
                const Value _key41 = Value{"v"};
                const Value _table42 = pair_1977;
                const Value _key43 = Value{"nx"};
                const Value _table44 = pair_1977;
                const Value _key45 = Value{"ny"};
                const Value _table46 = pair_1977;
                const Value _key47 = Value{"nz"};
                const auto _values48 = call(ctx, { sweptImpact_1882->value, Row{ctx.get(a_1983, Value{"before"}), ctx.get(b_1984, Value{"before"}), a_1983, b_1984, ctx.get(ctx.get(p_1979, Value{"oldCols"}), idx_1982), ctx.get(ctx.get(p_1979, Value{"cols"}), idx_1982), ctx.get(pair_1977, Value{"rA"}), ctx.get(pair_1977, Value{"rB"}), pair_1977} });
                tipClear_2003 = _values48[5];
                ctx.set(_table46, _key47, _values48[4]);
                ctx.set(_table44, _key45, _values48[3]);
                ctx.set(_table42, _key43, _values48[2]);
                ctx.set(_table40, _key41, _values48[1]);
                ctx.set(_table38, _key39, _values48[0]);
            }
        }
        if ((!((ctx.get(pair_1977, Value{"moveParent"})).truth()) && !((tipClear_2003).truth()))) {
            const auto _values49 = call(ctx, { sweptImpact_1882->value, Row{ctx.get(b_1984, Value{"before"}), ctx.get(b_1984, Value{"before"}), b_1984, b_1984, ctx.get(ctx.get(p_1979, Value{"oldCols"}), idx_1982), c_1985, ctx.get(pair_1977, Value{"rB"}), ctx.get(pair_1977, Value{"rB"}), Value{}, pair_1977} });
            Value hit_2004 = _values49[0];
            Value v_2005 = _values49[1];
            Value nx_2006 = _values49[2];
            Value ny_2007 = _values49[3];
            Value nz_2008 = _values49[4];
            if ((hit_2004).truth()) {
                {
                    const Value _table50 = pair_1977;
                    const Value _key51 = Value{"pointV"};
                    const Value _table52 = pair_1977;
                    const Value _key53 = Value{"px"};
                    const Value _table54 = pair_1977;
                    const Value _key55 = Value{"py"};
                    const Value _table56 = pair_1977;
                    const Value _key57 = Value{"pz"};
                    const auto _values58 = Row{v_2005, nx_2006, ny_2007, nz_2008};
                    ctx.set(_table56, _key57, _values58[3]);
                    ctx.set(_table54, _key55, _values58[2]);
                    ctx.set(_table52, _key53, _values58[1]);
                    ctx.set(_table50, _key51, _values58[0]);
                }
            }
        }
        if (((ctx.get(pair_1977, Value{"t"})).truth() || (ctx.get(pair_1977, Value{"pointV"})).truth())) {
            put(ctx, { ctx.get(states_1978, Value{"hits"}), ctx.get(pair_1977, Value{"group"}), ctx.get(states_1978, Value{"tick"}) });
        }
    }
    else {
        put(ctx, { pair_1977, Value{"revA"}, Value{} });
    }
    put(ctx, { pair_1977, Value{"simple"}, ([&] { const Value _operand59 = ([&] { const Value _operand60 = ([&] { const Value _operand61 = ctx.get(pair_1977, Value{"moveParent"}); return _operand61.truth() ? Value{(ctx.get(c_1985, Value{9.0}) != Value{2.0})} : _operand61; }()); return _operand60.truth() ? ctx.get(pair_1977, Value{"edgeActive"}) : _operand60; }()); return _operand59.truth() ? Value{!((ctx.get(pair_1977, Value{"t"})).truth())} : _operand59; }()) });
    return {};
}

// IAS reference, line 3019
Row refreshEdge_3019_123(Context& ctx, const Row& args, Cell* Contacts_431, Cell* max_23) {
    Value pair_2010 = args[0];
    Value a_2011 = args[1];
    Value b_2012 = args[2];
    Value c_2013 = args[3];
    Value ra_2014 = args[4];
    Value rb_2015 = args[5];
    if ((call(ctx, { ctx.get(Contacts_431->value, Value{"near"}), Row{a_2011, b_2012, c_2013, ra_2014, rb_2015} })[0]).truth()) {
        const auto _values1 = call(ctx, { ctx.get(Contacts_431->value, Value{"closest"}), Row{a_2011, b_2012, c_2013, ra_2014, rb_2015} });
        Value t_2016 = _values1[0];
        Value u_2017 = _values1[1];
        Value x_2018 = _values1[2];
        Value y_2019 = _values1[3];
        Value z_2020 = _values1[4];
        Value gap_2021 = _values1[5];
        put(ctx, { pair_2010, Value{"gap"}, gap_2021 });
        if ((gap_2021 < Value{0.0})) {
            {
                const Value _table2 = pair_2010;
                const Value _key3 = Value{"s"};
                const Value _table4 = pair_2010;
                const Value _key5 = Value{"u"};
                const Value _table6 = pair_2010;
                const Value _key7 = Value{"x"};
                const Value _table8 = pair_2010;
                const Value _key9 = Value{"y"};
                const Value _table10 = pair_2010;
                const Value _key11 = Value{"z"};
                const auto _values12 = Row{t_2016, u_2017, x_2018, y_2019, z_2020};
                ctx.set(_table10, _key11, _values12[4]);
                ctx.set(_table8, _key9, _values12[3]);
                ctx.set(_table6, _key7, _values12[2]);
                ctx.set(_table4, _key5, _values12[1]);
                ctx.set(_table2, _key3, _values12[0]);
            }
        }
        else {
            {
                const Value _table13 = pair_2010;
                const Value _key14 = Value{"sepX"};
                const Value _table15 = pair_2010;
                const Value _key16 = Value{"sepY"};
                const Value _table17 = pair_2010;
                const Value _key18 = Value{"sepZ"};
                const auto _values19 = Row{x_2018, y_2019, z_2020};
                ctx.set(_table17, _key18, _values19[2]);
                ctx.set(_table15, _key16, _values19[1]);
                ctx.set(_table13, _key14, _values19[0]);
            }
            put(ctx, { pair_2010, Value{"plane"}, supportPlane_2772_118(ctx, Row{c_2013, x_2018, y_2019, z_2020}, max_23)[0] });
        }
    }
    return {};
}

// IAS reference, line 3037
Row carryNormal_3037_124(Context& ctx, const Row& args, Cell* min_24, Cell* max_23) {
    Value a_2023 = args[0];
    Value b_2024 = args[1];
    Value moveParent_2025 = args[2];
    Value t_2026 = args[3];
    Value nx_2027 = args[4];
    Value ny_2028 = args[5];
    Value nz_2029 = args[6];
    Value travel_2030 = args[7];
    if ((travel_2030 <= Value{1e-8})) {
        return Row{};
    }
    Value wa_2031 = Value{(1.0 - (t_2026).number())};
    Value actualA_2032 = Value{(((((ctx.get(a_2023, Value{1.0})).number() - (ctx.get(ctx.get(a_2023, Value{"before"}), Value{1.0})).number()) * (nx_2027).number()) + (((ctx.get(a_2023, Value{2.0})).number() - (ctx.get(ctx.get(a_2023, Value{"before"}), Value{2.0})).number()) * (ny_2028).number())) + (((ctx.get(a_2023, Value{3.0})).number() - (ctx.get(ctx.get(a_2023, Value{"before"}), Value{3.0})).number()) * (nz_2029).number()))};
    Value actualB_2033 = Value{(((((ctx.get(b_2024, Value{1.0})).number() - (ctx.get(ctx.get(b_2024, Value{"before"}), Value{1.0})).number()) * (nx_2027).number()) + (((ctx.get(b_2024, Value{2.0})).number() - (ctx.get(ctx.get(b_2024, Value{"before"}), Value{2.0})).number()) * (ny_2028).number())) + (((ctx.get(b_2024, Value{3.0})).number() - (ctx.get(ctx.get(b_2024, Value{"before"}), Value{3.0})).number()) * (nz_2029).number()))};
    Value velA_2034 = ([&] { const Value _operand1 = ([&] { const Value _operand2 = moveParent_2025; return _operand2.truth() ? Value{((((ctx.get(a_2023, Value{"vx"})).number() * (nx_2027).number()) + ((ctx.get(a_2023, Value{"vy"})).number() * (ny_2028).number())) + ((ctx.get(a_2023, Value{"vz"})).number() * (nz_2029).number()))} : _operand2; }()); return !_operand1.truth() ? actualA_2032 : _operand1; }());
    Value velB_2035 = Value{((((ctx.get(b_2024, Value{"vx"})).number() * (nx_2027).number()) + ((ctx.get(b_2024, Value{"vy"})).number() * (ny_2028).number())) + ((ctx.get(b_2024, Value{"vz"})).number() * (nz_2029).number()))};
    Value gain_2036 = Value{((std::min((travel_2030).number(), (((wa_2031).number() * (actualA_2032).number()) + ((t_2026).number() * (actualB_2033).number()))) - ((wa_2031).number() * (velA_2034).number())) - ((t_2026).number() * (velB_2035).number()))};
    if ((gain_2036 <= Value{0.0})) {
        return Row{};
    }
    if (!((moveParent_2025).truth())) {
        wa_2031 = Value{0.0};
    }
    Value mass_2037 = Value{(((wa_2031).number() * (wa_2031).number()) + ((t_2026).number() * (t_2026).number()))};
    if ((mass_2037 < Value{1e-8})) {
        return Row{};
    }
    Value impulse_2038 = Value{std::min(((gain_2036).number() / (mass_2037).number()), ((travel_2030).number() / std::max((wa_2031).number(), (t_2026).number())))};
    {
        const Value _table3 = a_2023;
        const Value _key4 = Value{"vx"};
        const Value _table5 = a_2023;
        const Value _key6 = Value{"vy"};
        const Value _table7 = a_2023;
        const Value _key8 = Value{"vz"};
        const auto _values9 = Row{Value{((ctx.get(a_2023, Value{"vx"})).number() + (((wa_2031).number() * (impulse_2038).number()) * (nx_2027).number()))}, Value{((ctx.get(a_2023, Value{"vy"})).number() + (((wa_2031).number() * (impulse_2038).number()) * (ny_2028).number()))}, Value{((ctx.get(a_2023, Value{"vz"})).number() + (((wa_2031).number() * (impulse_2038).number()) * (nz_2029).number()))}};
        ctx.set(_table7, _key8, _values9[2]);
        ctx.set(_table5, _key6, _values9[1]);
        ctx.set(_table3, _key4, _values9[0]);
    }
    {
        const Value _table10 = b_2024;
        const Value _key11 = Value{"vx"};
        const Value _table12 = b_2024;
        const Value _key13 = Value{"vy"};
        const Value _table14 = b_2024;
        const Value _key15 = Value{"vz"};
        const auto _values16 = Row{Value{((ctx.get(b_2024, Value{"vx"})).number() + (((t_2026).number() * (impulse_2038).number()) * (nx_2027).number()))}, Value{((ctx.get(b_2024, Value{"vy"})).number() + (((t_2026).number() * (impulse_2038).number()) * (ny_2028).number()))}, Value{((ctx.get(b_2024, Value{"vz"})).number() + (((t_2026).number() * (impulse_2038).number()) * (nz_2029).number()))}};
        ctx.set(_table14, _key15, _values16[2]);
        ctx.set(_table12, _key13, _values16[1]);
        ctx.set(_table10, _key11, _values16[0]);
    }
    return {};
}

// IAS reference, line 3055
Row carryImpact_3055_125(Context& ctx, const Row& args, Cell* min_24, Cell* max_23) {
    Value pair_2040 = args[0];
    Value p_2041 = args[1];
    Value t_2042 = args[2];
    Value u_2043 = args[3];
    Value nx_2044 = args[4];
    Value ny_2045 = args[5];
    Value nz_2046 = args[6];
    const auto _values1 = Row{ctx.get(pair_2040, Value{"a"}), ctx.get(pair_2040, Value{"b"}), ctx.get(pair_2040, Value{"body"})};
    Value a_2047 = _values1[0];
    Value b_2048 = _values1[1];
    Value c_2049 = _values1[2];
    Value prev_2050 = ctx.get(ctx.get(p_2041, Value{"oldCols"}), ctx.get(pair_2040, Value{"collider"}));
    Value dx_2051 = Value{(((ctx.get(c_2049, Value{1.0})).number() - (ctx.get(prev_2050, Value{1.0})).number()) + ((u_2043).number() * ((ctx.get(c_2049, Value{4.0})).number() - (ctx.get(prev_2050, Value{4.0})).number())))};
    Value dy_2052 = Value{(((ctx.get(c_2049, Value{2.0})).number() - (ctx.get(prev_2050, Value{2.0})).number()) + ((u_2043).number() * ((ctx.get(c_2049, Value{5.0})).number() - (ctx.get(prev_2050, Value{5.0})).number())))};
    Value dz_2053 = Value{(((ctx.get(c_2049, Value{3.0})).number() - (ctx.get(prev_2050, Value{3.0})).number()) + ((u_2043).number() * ((ctx.get(c_2049, Value{6.0})).number() - (ctx.get(prev_2050, Value{6.0})).number())))};
    Value travel_2054 = Value{((((dx_2051).number() * (nx_2044).number()) + ((dy_2052).number() * (ny_2045).number())) + ((dz_2053).number() * (nz_2046).number()))};
    carryNormal_3037_124(ctx, Row{a_2047, b_2048, ctx.get(pair_2040, Value{"moveParent"}), t_2042, nx_2044, ny_2045, nz_2046, travel_2054}, min_24, max_23);
    return {};
}

// IAS reference, line 3068
Row tangentAxis_3068_126(Context& ctx, const Row& args, Cell* sqrt_22, Cell* max_23) {
    Value px_2056 = args[0];
    Value py_2057 = args[1];
    Value pz_2058 = args[2];
    Value nx_2059 = args[3];
    Value ny_2060 = args[4];
    Value nz_2061 = args[5];
    Value radius_2062 = args[6];
    Value length2_2063 = Value{((((px_2056).number() * (px_2056).number()) + ((py_2057).number() * (py_2057).number())) + ((pz_2058).number() * (pz_2058).number()))};
    if (((length2_2063 < Value{((radius_2062).number() * (radius_2062).number())}) || (length2_2063 < Value{1e-24}))) {
        return Row{};
    }
    Value along_2064 = Value{(((((px_2056).number() * (nx_2059).number()) + ((py_2057).number() * (ny_2060).number())) + ((pz_2058).number() * (nz_2061).number())) / (length2_2063).number())};
    const auto _values1 = Row{Value{((nx_2059).number() - ((along_2064).number() * (px_2056).number()))}, Value{((ny_2060).number() - ((along_2064).number() * (py_2057).number()))}, Value{((nz_2061).number() - ((along_2064).number() * (pz_2058).number()))}};
    Value tx_2065 = _values1[0];
    Value ty_2066 = _values1[1];
    Value tz_2067 = _values1[2];
    Value side2_2068 = Value{((((tx_2065).number() * (tx_2065).number()) + ((ty_2066).number() * (ty_2066).number())) + ((tz_2067).number() * (tz_2067).number()))};
    if ((side2_2068 < Value{1e-16})) {
        return Row{};
    }
    Value normal_2069 = Value{((radius_2062).number() / (length2_2063).number())};
    Value side_2070 = Value{std::sqrt((std::max(0.0, (1.0 - ((normal_2069).number() * (radius_2062).number()))) / (side2_2068).number()))};
    return Row{Value{(((normal_2069).number() * (px_2056).number()) + ((side_2070).number() * (tx_2065).number()))}, Value{(((normal_2069).number() * (py_2057).number()) + ((side_2070).number() * (ty_2066).number()))}, Value{(((normal_2069).number() * (pz_2058).number()) + ((side_2070).number() * (tz_2067).number()))}};
}

// IAS reference, line 3082
Row tangentPlane_3082_127(Context& ctx, const Row& args, Cell* max_23, Cell* sqrt_22) {
    Value a_2072 = args[0];
    Value c_2073 = args[1];
    Value r_2074 = args[2];
    Value nx_2075 = args[3];
    Value ny_2076 = args[4];
    Value nz_2077 = args[5];
    const auto _values1 = Row{Value{((ctx.get(a_2072, Value{1.0})).number() - (ctx.get(c_2073, Value{1.0})).number())}, Value{((ctx.get(a_2072, Value{2.0})).number() - (ctx.get(c_2073, Value{2.0})).number())}, Value{((ctx.get(a_2072, Value{3.0})).number() - (ctx.get(c_2073, Value{3.0})).number())}};
    Value px_2078 = _values1[0];
    Value py_2079 = _values1[1];
    Value pz_2080 = _values1[2];
    const auto _values2 = Row{ctx.get(c_2073, Value{4.0}), ctx.get(c_2073, Value{5.0}), ctx.get(c_2073, Value{6.0})};
    Value ux_2081 = _values2[0];
    Value uy_2082 = _values2[1];
    Value uz_2083 = _values2[2];
    Value sphere_2084 = ([&] { const Value _operand3 = Value{(ctx.get(c_2073, Value{9.0}) == Value{0.0})}; return !_operand3.truth() ? Value{(ctx.get(c_2073, Value{"axis2"}) < Value{1e-24})} : _operand3; }());
    Value dot_2085 = Value{((((px_2078).number() * (nx_2075).number()) + ((py_2079).number() * (ny_2076).number())) + ((pz_2080).number() * (nz_2077).number()))};
    Value delta_2086 = ([&] { const Value _operand4 = ([&] { const Value _operand5 = sphere_2084; return _operand5.truth() ? Value{0.0} : _operand5; }()); return !_operand4.truth() ? Value{((((ux_2081).number() * (nx_2075).number()) + ((uy_2082).number() * (ny_2076).number())) + ((uz_2083).number() * (nz_2077).number()))} : _operand4; }());
    Value clearance_2087 = Value{((dot_2085).number() - std::max(0.0, (delta_2086).number()))};
    if ((r_2074 <= clearance_2087)) {
        return Row{nx_2075, ny_2076, nz_2077, clearance_2087};
    }
    if ((dot_2085 < r_2074)) {
        const auto _values6 = tangentAxis_3068_126(ctx, Row{px_2078, py_2079, pz_2080, nx_2075, ny_2076, nz_2077, r_2074}, sqrt_22, max_23);
        Value x_2088 = _values6[0];
        Value y_2089 = _values6[1];
        Value z_2090 = _values6[2];
        if (((x_2088).truth() && ((sphere_2084).truth() || (Value{((((x_2088).number() * (ux_2081).number()) + ((y_2089).number() * (uy_2082).number())) + ((z_2090).number() * (uz_2083).number()))} <= Value{0.0})))) {
            return Row{x_2088, y_2089, z_2090, r_2074};
        }
    }
    if ((sphere_2084).truth()) {
        return Row{};
    }
    if ((Value{((dot_2085).number() - (delta_2086).number())} < r_2074)) {
        const auto _values7 = tangentAxis_3068_126(ctx, Row{Value{((px_2078).number() - (ux_2081).number())}, Value{((py_2079).number() - (uy_2082).number())}, Value{((pz_2080).number() - (uz_2083).number())}, nx_2075, ny_2076, nz_2077, r_2074}, sqrt_22, max_23);
        Value x_2091 = _values7[0];
        Value y_2092 = _values7[1];
        Value z_2093 = _values7[2];
        if (((x_2091).truth() && (Value{0.0} <= Value{((((x_2091).number() * (ux_2081).number()) + ((y_2092).number() * (uy_2082).number())) + ((z_2093).number() * (uz_2083).number()))}))) {
            return Row{x_2091, y_2092, z_2093, r_2074};
        }
    }
    Value v_2094 = Value{(((((px_2078).number() * (ux_2081).number()) + ((py_2079).number() * (uy_2082).number())) + ((pz_2080).number() * (uz_2083).number())) / (ctx.get(c_2073, Value{"axis2"})).number())};
    Value nd_2095 = Value{((delta_2086).number() / (ctx.get(c_2073, Value{"axis2"})).number())};
    const auto _values8 = tangentAxis_3068_126(ctx, Row{Value{((px_2078).number() - ((v_2094).number() * (ux_2081).number()))}, Value{((py_2079).number() - ((v_2094).number() * (uy_2082).number()))}, Value{((pz_2080).number() - ((v_2094).number() * (uz_2083).number()))}, Value{((nx_2075).number() - ((nd_2095).number() * (ux_2081).number()))}, Value{((ny_2076).number() - ((nd_2095).number() * (uy_2082).number()))}, Value{((nz_2077).number() - ((nd_2095).number() * (uz_2083).number()))}, r_2074}, sqrt_22, max_23);
    Value x_2096 = _values8[0];
    Value y_2097 = _values8[1];
    Value z_2098 = _values8[2];
    return Row{x_2096, y_2097, z_2098, r_2074};
}

// IAS reference, line 3109
Row fitContactCone_3109_128(Context& ctx, const Row& args, Cell* coneDirection_1620, Cell* sqrt_22, Cell* min_24, Cell* max_23) {
    Value ch_2100 = args[0];
    Value states_2101 = args[1];
    Value n_2102 = args[2];
    Value nx_2103 = args[3];
    Value ny_2104 = args[4];
    Value nz_2105 = args[5];
    const auto _values1 = Row{ctx.get(ctx.get(ch_2100, Value{"j"}), n_2102), ctx.get(states_2101, Value{((n_2102).number() - 1.0)}), ctx.get(states_2101, n_2102)};
    Value j_2106 = _values1[0];
    Value a_2107 = _values1[1];
    Value b_2108 = _values1[2];
    Value f_2109 = ([&] { const Value _operand2 = ctx.get(b_2108, Value{"animation"}); return !_operand2.truth() ? b_2108 : _operand2; }());
    Value length_2110 = ctx.get(f_2109, Value{"length"});
    if ((((ctx.get(j_2106, Value{4.0}) <= Value{(-1.0)}) || (ctx.get(f_2109, Value{"ax"})).truth()) || (length_2110 < Value{1e-7}))) {
        return Row{};
    }
    const auto _values3 = Row{ctx.get(f_2109, Value{"rx"}), ctx.get(f_2109, Value{"ry"}), ctx.get(f_2109, Value{"rz"})};
    Value dx_2111 = _values3[0];
    Value dy_2112 = _values3[1];
    Value dz_2113 = _values3[2];
    if (((ctx.get(ch_2100, Value{"bend"})).truth() && (Value{2.0} < n_2102))) {
        const auto _values4 = Row{ctx.get(states_2101, Value{((n_2102).number() - 2.0)}), ([&] { const Value _operand5 = ctx.get(a_2107, Value{"animation"}); return !_operand5.truth() ? a_2107 : _operand5; }())};
        Value g_2114 = _values4[0];
        Value parent_2115 = _values4[1];
        const auto _values6 = direction_551_30(ctx, Row{Value{((ctx.get(a_2107, Value{1.0})).number() - (ctx.get(g_2114, Value{1.0})).number())}, Value{((ctx.get(a_2107, Value{2.0})).number() - (ctx.get(g_2114, Value{2.0})).number())}, Value{((ctx.get(a_2107, Value{3.0})).number() - (ctx.get(g_2114, Value{3.0})).number())}, ctx.get(parent_2115, Value{"ux"}), ctx.get(parent_2115, Value{"uy"}), ctx.get(parent_2115, Value{"uz"})}, sqrt_22);
        Value px_2116 = _values6[0];
        Value py_2117 = _values6[1];
        Value pz_2118 = _values6[2];
        {
            const auto _values7 = bentReference_2609_114(ctx, Row{parent_2115, px_2116, py_2117, pz_2118, dx_2111, dy_2112, dz_2113}, sqrt_22);
            dz_2113 = _values7[2];
            dy_2112 = _values7[1];
            dx_2111 = _values7[0];
        }
    }
    const auto _values8 = Row{Value{(((ctx.get(b_2108, Value{1.0})).number() - (ctx.get(a_2107, Value{1.0})).number()) / (length_2110).number())}, Value{(((ctx.get(b_2108, Value{2.0})).number() - (ctx.get(a_2107, Value{2.0})).number()) / (length_2110).number())}, Value{(((ctx.get(b_2108, Value{3.0})).number() - (ctx.get(a_2107, Value{3.0})).number()) / (length_2110).number())}};
    Value x_2119 = _values8[0];
    Value y_2120 = _values8[1];
    Value z_2121 = _values8[2];
    Value dot_2122 = Value{((((x_2119).number() * (dx_2111).number()) + ((y_2120).number() * (dy_2112).number())) + ((z_2121).number() * (dz_2113).number()))};
    if ((ctx.get(j_2106, Value{4.0}) <= dot_2122)) {
        return Row{};
    }
    Value h_2123 = Value{((((x_2119).number() * (nx_2103).number()) + ((y_2120).number() * (ny_2104).number())) + ((z_2121).number() * (nz_2105).number()))};
    const auto _values9 = call(ctx, { coneDirection_1620->value, Row{dx_2111, dy_2112, dz_2113, x_2119, y_2120, z_2121, dot_2122, j_2106} });
    Value u_2124 = _values9[0];
    Value v_2125 = _values9[1];
    Value w_2126 = _values9[2];
    Value c_2127 = Value{((((dx_2111).number() * (nx_2103).number()) + ((dy_2112).number() * (ny_2104).number())) + ((dz_2113).number() * (nz_2105).number()))};
    if (((Value{((((u_2124).number() * (nx_2103).number()) + ((v_2125).number() * (ny_2104).number())) + ((w_2126).number() * (nz_2105).number()))} < h_2123) && (Value{1e-12} < Value{(1.0 - ((c_2127).number() * (c_2127).number()))}))) {
        Value perp_2128 = Value{(1.0 / std::sqrt((1.0 - ((c_2127).number() * (c_2127).number()))))};
        const auto _values10 = Row{Value{(((nx_2103).number() - ((c_2127).number() * (dx_2111).number())) * (perp_2128).number())}, Value{(((ny_2104).number() - ((c_2127).number() * (dy_2112).number())) * (perp_2128).number())}, Value{(((nz_2105).number() - ((c_2127).number() * (dz_2113).number())) * (perp_2128).number())}};
        Value bx_2129 = _values10[0];
        Value by_2130 = _values10[1];
        Value bz_2131 = _values10[2];
        Value along_2132 = Value{std::min((ctx.get(j_2106, Value{5.0})).number(), std::max((-(ctx.get(j_2106, Value{5.0})).number()), (((h_2123).number() - ((c_2127).number() * (ctx.get(j_2106, Value{4.0})).number())) * (perp_2128).number())))};
        Value side_2133 = Value{std::sqrt(std::max(0.0, (((ctx.get(j_2106, Value{5.0})).number() * (ctx.get(j_2106, Value{5.0})).number()) - ((along_2132).number() * (along_2132).number()))))};
        const auto _values11 = Row{Value{(((dy_2112).number() * (bz_2131).number()) - ((dz_2113).number() * (by_2130).number()))}, Value{(((dz_2113).number() * (bx_2129).number()) - ((dx_2111).number() * (bz_2131).number()))}, Value{(((dx_2111).number() * (by_2130).number()) - ((dy_2112).number() * (bx_2129).number()))}};
        Value tx_2134 = _values11[0];
        Value ty_2135 = _values11[1];
        Value tz_2136 = _values11[2];
        if ((Value{((((x_2119).number() * (tx_2134).number()) + ((y_2120).number() * (ty_2135).number())) + ((z_2121).number() * (tz_2136).number()))} < Value{0.0})) {
            side_2133 = Value{(-(side_2133).number())};
        }
        {
            const auto _values12 = Row{Value{((((ctx.get(j_2106, Value{4.0})).number() * (dx_2111).number()) + ((along_2132).number() * (bx_2129).number())) + ((side_2133).number() * (tx_2134).number()))}, Value{((((ctx.get(j_2106, Value{4.0})).number() * (dy_2112).number()) + ((along_2132).number() * (by_2130).number())) + ((side_2133).number() * (ty_2135).number()))}, Value{((((ctx.get(j_2106, Value{4.0})).number() * (dz_2113).number()) + ((along_2132).number() * (bz_2131).number())) + ((side_2133).number() * (tz_2136).number()))}};
            w_2126 = _values12[2];
            v_2125 = _values12[1];
            u_2124 = _values12[0];
        }
    }
    {
        const Value _table13 = b_2108;
        const Value _key14 = Value{1.0};
        const Value _table15 = b_2108;
        const Value _key16 = Value{2.0};
        const Value _table17 = b_2108;
        const Value _key18 = Value{3.0};
        const auto _values19 = Row{Value{((ctx.get(a_2107, Value{1.0})).number() + ((length_2110).number() * (u_2124).number()))}, Value{((ctx.get(a_2107, Value{2.0})).number() + ((length_2110).number() * (v_2125).number()))}, Value{((ctx.get(a_2107, Value{3.0})).number() + ((length_2110).number() * (w_2126).number()))}};
        ctx.set(_table17, _key18, _values19[2]);
        ctx.set(_table15, _key16, _values19[1]);
        ctx.set(_table13, _key14, _values19[0]);
    }
    return {};
}

// IAS reference, line 3141
Row separateEdge_3141_129(Context& ctx, const Row& args, Cell* pushEdge_518, Cell* max_23, Cell* min_24, Cell* fitContactCone_2099, Cell* Contacts_431, Cell* abs_25, Cell* sqrt_22) {
    Value ch_2138 = args[0];
    Value states_2139 = args[1];
    Value pair_2140 = args[2];
    Value terminal_2141 = args[3];
    const auto _values1 = Row{ctx.get(pair_2140, Value{"s"}), ctx.get(pair_2140, Value{"x"}), ctx.get(pair_2140, Value{"y"}), ctx.get(pair_2140, Value{"z"}), Value{(-(ctx.get(pair_2140, Value{"gap"})).number())}};
    Value t_2142 = _values1[0];
    Value nx_2143 = _values1[1];
    Value ny_2144 = _values1[2];
    Value nz_2145 = _values1[3];
    Value depth_2146 = _values1[4];
    if ((depth_2146 <= Value{1e-7})) {
        return Row{Value{0.0}};
    }
    const auto _values2 = Row{ctx.get(pair_2140, Value{"a"}), ctx.get(pair_2140, Value{"b"}), ctx.get(pair_2140, Value{"body"})};
    Value a_2147 = _values2[0];
    Value b_2148 = _values2[1];
    Value c_2149 = _values2[2];
    if (!((terminal_2141).truth())) {
        return call(ctx, { pushEdge_518->value, Row{a_2147, b_2148, t_2142, nx_2143, ny_2144, nz_2145, depth_2146, ctx.get(pair_2140, Value{"moveParent"})} });
    }
    const auto _values3 = Row{ctx.get(a_2147, Value{1.0}), ctx.get(a_2147, Value{2.0}), ctx.get(a_2147, Value{3.0})};
    Value ax_2150 = _values3[0];
    Value ay_2151 = _values3[1];
    Value az_2152 = _values3[2];
    const auto _values4 = Row{ctx.get(b_2148, Value{1.0}), ctx.get(b_2148, Value{2.0}), ctx.get(b_2148, Value{3.0})};
    Value bx_2153 = _values4[0];
    Value by_2154 = _values4[1];
    Value bz_2155 = _values4[2];
    if ((ctx.get(pair_2140, Value{"moveParent"})).truth()) {
        const auto _values5 = Row{ctx.get(states_2139, Value{((ctx.get(pair_2140, Value{"node"})).number() - 2.0)}), ([&] { const Value _operand6 = ctx.get(a_2147, Value{"animation"}); return !_operand6.truth() ? a_2147 : _operand6; }())};
        Value g_2156 = _values5[0];
        Value f_2157 = _values5[1];
        Value wa_2158 = Value{(1.0 - (t_2142).number())};
        Value turn_2159 = Value{((((((ax_2150).number() - (ctx.get(g_2156, Value{1.0})).number()) * (nx_2143).number()) + (((ay_2151).number() - (ctx.get(g_2156, Value{2.0})).number()) * (ny_2144).number())) + (((az_2152).number() - (ctx.get(g_2156, Value{3.0})).number()) * (nz_2145).number())) / std::max(1e-8, (ctx.get(f_2157, Value{"length"})).number()))};
        Value mass_2160 = Value{(((wa_2158).number() * (wa_2158).number()) + ((t_2142).number() * (t_2142).number()))};
        Value movable_2161 = Value{((mass_2160).number() - (((wa_2158).number() * (wa_2158).number()) * std::min(1.0, ((turn_2159).number() * (turn_2159).number()))))};
        call(ctx, { pushEdge_518->value, Row{a_2147, b_2148, t_2142, nx_2143, ny_2144, nz_2145, Value{((depth_2146).number() * std::min(2.0, ((mass_2160).number() / std::max(1e-8, (movable_2161).number()))))}, Value{true}} });
        const auto _values7 = direction_551_30(ctx, Row{Value{((ctx.get(a_2147, Value{1.0})).number() - (ctx.get(g_2156, Value{1.0})).number())}, Value{((ctx.get(a_2147, Value{2.0})).number() - (ctx.get(g_2156, Value{2.0})).number())}, Value{((ctx.get(a_2147, Value{3.0})).number() - (ctx.get(g_2156, Value{3.0})).number())}, ctx.get(f_2157, Value{"ux"}), ctx.get(f_2157, Value{"uy"}), ctx.get(f_2157, Value{"uz"})}, sqrt_22);
        Value x_2162 = _values7[0];
        Value y_2163 = _values7[1];
        Value z_2164 = _values7[2];
        {
            const Value _table8 = a_2147;
            const Value _key9 = Value{1.0};
            const Value _table10 = a_2147;
            const Value _key11 = Value{2.0};
            const Value _table12 = a_2147;
            const Value _key13 = Value{3.0};
            const auto _values14 = Row{Value{((ctx.get(g_2156, Value{1.0})).number() + ((x_2162).number() * (ctx.get(f_2157, Value{"length"})).number()))}, Value{((ctx.get(g_2156, Value{2.0})).number() + ((y_2163).number() * (ctx.get(f_2157, Value{"length"})).number()))}, Value{((ctx.get(g_2156, Value{3.0})).number() + ((z_2164).number() * (ctx.get(f_2157, Value{"length"})).number()))}};
            ctx.set(_table12, _key13, _values14[2]);
            ctx.set(_table10, _key11, _values14[1]);
            ctx.set(_table8, _key9, _values14[0]);
        }
        call(ctx, { fitContactCone_2099->value, Row{ch_2138, states_2139, Value{((ctx.get(pair_2140, Value{"node"})).number() - 1.0)}, nx_2143, ny_2144, nz_2145} });
    }
    Value r_2165 = Value{((ctx.get(c_2149, Value{8.0})).number() + (ctx.get(pair_2140, Value{"rA"})).number())};
    const auto _values15 = tangentPlane_3082_127(ctx, Row{a_2147, c_2149, r_2165, nx_2143, ny_2144, nz_2145}, max_23, sqrt_22);
    Value x_2166 = _values15[0];
    Value y_2167 = _values15[1];
    Value z_2168 = _values15[2];
    Value d_2169 = _values15[3];
    if ((!((x_2166).truth()) && (ctx.get(pair_2140, Value{"moveParent"})).truth())) {
        const auto _values16 = call(ctx, { ctx.get(Contacts_431->value, Value{"closest"}), Row{a_2147, a_2147, c_2149, ctx.get(pair_2140, Value{"rA"}), ctx.get(pair_2140, Value{"rA"})} });
        Value __2170 = _values16[0];
        Value __2171 = _values16[1];
        Value ux_2172 = _values16[2];
        Value uy_2173 = _values16[3];
        Value uz_2174 = _values16[4];
        Value gap_2175 = _values16[5];
        if ((gap_2175 < Value{0.0})) {
            call(ctx, { pushEdge_518->value, Row{ctx.get(states_2139, Value{((ctx.get(pair_2140, Value{"node"})).number() - 2.0)}), a_2147, Value{1.0}, ux_2172, uy_2173, uz_2174, Value{((-(gap_2175).number()) + 1e-9)}, Value{false}} });
            {
                const auto _values17 = tangentPlane_3082_127(ctx, Row{a_2147, c_2149, r_2165, nx_2143, ny_2144, nz_2145}, max_23, sqrt_22);
                d_2169 = _values17[3];
                z_2168 = _values17[2];
                y_2167 = _values17[1];
                x_2166 = _values17[0];
            }
        }
    }
    if ((x_2166).truth()) {
        Value f_2176 = ([&] { const Value _operand18 = ctx.get(b_2148, Value{"animation"}); return !_operand18.truth() ? b_2148 : _operand18; }());
        const auto _values19 = direction_551_30(ctx, Row{Value{((ctx.get(b_2148, Value{1.0})).number() - (ctx.get(a_2147, Value{1.0})).number())}, Value{((ctx.get(b_2148, Value{2.0})).number() - (ctx.get(a_2147, Value{2.0})).number())}, Value{((ctx.get(b_2148, Value{3.0})).number() - (ctx.get(a_2147, Value{3.0})).number())}, ctx.get(f_2176, Value{"ux"}), ctx.get(f_2176, Value{"uy"}), ctx.get(f_2176, Value{"uz"})}, sqrt_22);
        Value dx_2177 = _values19[0];
        Value dy_2178 = _values19[1];
        Value dz_2179 = _values19[2];
        {
            const auto _values20 = Row{Value{((dx_2177).number() * (ctx.get(f_2176, Value{"length"})).number())}, Value{((dy_2178).number() * (ctx.get(f_2176, Value{"length"})).number())}, Value{((dz_2179).number() * (ctx.get(f_2176, Value{"length"})).number())}};
            dz_2179 = _values20[2];
            dy_2178 = _values20[1];
            dx_2177 = _values20[0];
        }
        {
            const Value _table21 = b_2148;
            const Value _key22 = Value{1.0};
            const Value _table23 = b_2148;
            const Value _key24 = Value{2.0};
            const Value _table25 = b_2148;
            const Value _key26 = Value{3.0};
            const auto _values27 = Row{Value{((ctx.get(a_2147, Value{1.0})).number() + (dx_2177).number())}, Value{((ctx.get(a_2147, Value{2.0})).number() + (dy_2178).number())}, Value{((ctx.get(a_2147, Value{3.0})).number() + (dz_2179).number())}};
            ctx.set(_table25, _key26, _values27[2]);
            ctx.set(_table23, _key24, _values27[1]);
            ctx.set(_table21, _key22, _values27[0]);
        }
        Value shift_2180 = Value{((((ctx.get(c_2149, Value{8.0})).number() + (ctx.get(pair_2140, Value{"rB"})).number()) - (d_2169).number()) - ((((dx_2177).number() * (x_2166).number()) + ((dy_2178).number() * (y_2167).number())) + ((dz_2179).number() * (z_2168).number())))};
        if ((Value{0.0} < shift_2180)) {
            call(ctx, { pushEdge_518->value, Row{a_2147, b_2148, Value{1.0}, x_2166, y_2167, z_2168, shift_2180, Value{false}} });
        }
        call(ctx, { fitContactCone_2099->value, Row{ch_2138, states_2139, ctx.get(pair_2140, Value{"node"}), x_2166, y_2167, z_2168} });
    }
    else if (!((ctx.get(pair_2140, Value{"moveParent"})).truth())) {
        return call(ctx, { pushEdge_518->value, Row{a_2147, b_2148, t_2142, nx_2143, ny_2144, nz_2145, depth_2146, Value{false}} });
    }
    return call(ctx, { max_23->value, join({ Row{Value{std::abs(((ctx.get(a_2147, Value{1.0})).number() - (ax_2150).number()))}, Value{std::abs(((ctx.get(a_2147, Value{2.0})).number() - (ay_2151).number()))}, Value{std::abs(((ctx.get(a_2147, Value{3.0})).number() - (az_2152).number()))}, Value{std::abs(((ctx.get(b_2148, Value{1.0})).number() - (bx_2153).number()))}, Value{std::abs(((ctx.get(b_2148, Value{2.0})).number() - (by_2154).number()))}}, Row{Value{std::abs(((ctx.get(b_2148, Value{3.0})).number() - (bz_2155).number()))}} }) });
}

// IAS reference, line 3188
Row displacePoint_3188_130(Context& ctx, const Row& args, Cell* sqrt_22, Cell* pushEdge_518, Cell* Contacts_431) {
    Value a_2182 = args[0];
    Value b_2183 = args[1];
    Value c_2184 = args[2];
    Value r_2185 = args[3];
    const auto _values1 = Row{Value{((ctx.get(b_2183, Value{1.0})).number() - (ctx.get(c_2184, Value{1.0})).number())}, Value{((ctx.get(b_2183, Value{2.0})).number() - (ctx.get(c_2184, Value{2.0})).number())}, Value{((ctx.get(b_2183, Value{3.0})).number() - (ctx.get(c_2184, Value{3.0})).number())}};
    Value x_2186 = _values1[0];
    Value y_2187 = _values1[1];
    Value z_2188 = _values1[2];
    if (((ctx.get(c_2184, Value{9.0}) == Value{1.0}) && (Value{1e-24} < ctx.get(c_2184, Value{"axis2"})))) {
        const auto _values2 = Row{ctx.get(c_2184, Value{4.0}), ctx.get(c_2184, Value{5.0}), ctx.get(c_2184, Value{6.0})};
        Value ux_2189 = _values2[0];
        Value uy_2190 = _values2[1];
        Value uz_2191 = _values2[2];
        Value along_2192 = Value{((((ux_2189).number() * (x_2186).number()) + ((uy_2190).number() * (y_2187).number())) + ((uz_2191).number() * (z_2188).number()))};
        if ((Value{0.0} < along_2192)) {
            Value v_2193 = ([&] { const Value _operand3 = ([&] { const Value _operand4 = Value{(along_2192 < ctx.get(c_2184, Value{"axis2"}))}; return _operand4.truth() ? Value{((along_2192).number() / (ctx.get(c_2184, Value{"axis2"})).number())} : _operand4; }()); return !_operand3.truth() ? Value{1.0} : _operand3; }());
            {
                const auto _values5 = Row{Value{((x_2186).number() - ((v_2193).number() * (ux_2189).number()))}, Value{((y_2187).number() - ((v_2193).number() * (uy_2190).number()))}, Value{((z_2188).number() - ((v_2193).number() * (uz_2191).number()))}};
                z_2188 = _values5[2];
                y_2187 = _values5[1];
                x_2186 = _values5[0];
            }
        }
    }
    Value d2_2194 = Value{((((x_2186).number() * (x_2186).number()) + ((y_2187).number() * (y_2187).number())) + ((z_2188).number() * (z_2188).number()))};
    Value radius_2195 = Value{((r_2185).number() + (ctx.get(c_2184, Value{8.0})).number())};
    if ((Value{((radius_2195).number() * (radius_2195).number())} <= d2_2194)) {
        return Row{Value{0.0}};
    }
    Value d_2196 = Value{std::sqrt((d2_2194).number())};
    Value depth_2197 = Value{(-(((d_2196).number() - (r_2185).number()) - (ctx.get(c_2184, Value{8.0})).number()))};
    if ((depth_2197 <= Value{1e-7})) {
        return Row{Value{0.0}};
    }
    if ((Value{1e-12} < d_2196)) {
        return call(ctx, { pushEdge_518->value, Row{a_2182, b_2183, Value{1.0}, Value{((x_2186).number() / (d_2196).number())}, Value{((y_2187).number() / (d_2196).number())}, Value{((z_2188).number() / (d_2196).number())}, depth_2197, Value{false}} });
    }
    const auto _values6 = call(ctx, { ctx.get(Contacts_431->value, Value{"closest"}), Row{b_2183, b_2183, c_2184, r_2185, r_2185} });
    Value __2198 = _values6[0];
    Value __2199 = _values6[1];
    Value dx_2200 = _values6[2];
    Value dy_2201 = _values6[3];
    Value dz_2202 = _values6[4];
    return call(ctx, { pushEdge_518->value, Row{a_2182, b_2183, Value{1.0}, dx_2200, dy_2201, dz_2202, depth_2197, Value{false}} });
}

// IAS reference, line 3209
Row projectPoint_3209_131(Context& ctx, const Row& args, Cell* max_23, Cell* min_24, Cell* sqrt_22, Cell* pushEdge_518, Cell* projectImpact_1851, Cell* displacePoint_2181) {
    Value pair_2204 = args[0];
    Value c_2205 = args[1];
    const auto _values1 = Row{ctx.get(pair_2204, Value{"a"}), ctx.get(pair_2204, Value{"b"}), ctx.get(pair_2204, Value{"rB"})};
    Value a_2206 = _values1[0];
    Value b_2207 = _values1[1];
    Value r_2208 = _values1[2];
    if ((ctx.get(c_2205, Value{"inside"})).truth()) {
        const auto _values2 = Row{Value{((ctx.get(b_2207, Value{1.0})).number() - (ctx.get(c_2205, Value{1.0})).number())}, Value{((ctx.get(b_2207, Value{2.0})).number() - (ctx.get(c_2205, Value{2.0})).number())}, Value{((ctx.get(b_2207, Value{3.0})).number() - (ctx.get(c_2205, Value{3.0})).number())}};
        Value x_2209 = _values2[0];
        Value y_2210 = _values2[1];
        Value z_2211 = _values2[2];
        Value t_2212 = Value{std::max(0.0, std::min(1.0, (((((x_2209).number() * (ctx.get(c_2205, Value{4.0})).number()) + ((y_2210).number() * (ctx.get(c_2205, Value{5.0})).number())) + ((z_2211).number() * (ctx.get(c_2205, Value{6.0})).number())) * (ctx.get(c_2205, Value{7.0})).number())))};
        {
            const auto _values3 = Row{Value{((x_2209).number() - ((t_2212).number() * (ctx.get(c_2205, Value{4.0})).number()))}, Value{((y_2210).number() - ((t_2212).number() * (ctx.get(c_2205, Value{5.0})).number()))}, Value{((z_2211).number() - ((t_2212).number() * (ctx.get(c_2205, Value{6.0})).number()))}};
            z_2211 = _values3[2];
            y_2210 = _values3[1];
            x_2209 = _values3[0];
        }
        Value d_2213 = Value{std::sqrt(((((x_2209).number() * (x_2209).number()) + ((y_2210).number() * (y_2210).number())) + ((z_2211).number() * (z_2211).number())))};
        Value depth_2214 = Value{((d_2213).number() - std::max(0.0, ((ctx.get(c_2205, Value{8.0})).number() - (r_2208).number())))};
        if ((Value{1e-7} < depth_2214)) {
            return call(ctx, { pushEdge_518->value, Row{a_2206, b_2207, Value{1.0}, Value{((-(x_2209).number()) / (d_2213).number())}, Value{((-(y_2210).number()) / (d_2213).number())}, Value{((-(z_2211).number()) / (d_2213).number())}, depth_2214, Value{false}} });
        }
        return Row{Value{0.0}};
    }
    if ((ctx.get(c_2205, Value{9.0}) == Value{2.0})) {
        Value depth_2215 = Value{(((((r_2208).number() + (ctx.get(c_2205, Value{8.0})).number()) - (((ctx.get(b_2207, Value{1.0})).number() - (ctx.get(c_2205, Value{1.0})).number()) * (ctx.get(c_2205, Value{4.0})).number())) - (((ctx.get(b_2207, Value{2.0})).number() - (ctx.get(c_2205, Value{2.0})).number()) * (ctx.get(c_2205, Value{5.0})).number())) - (((ctx.get(b_2207, Value{3.0})).number() - (ctx.get(c_2205, Value{3.0})).number()) * (ctx.get(c_2205, Value{6.0})).number()))};
        return call(ctx, { pushEdge_518->value, Row{a_2206, b_2207, Value{1.0}, ctx.get(c_2205, Value{4.0}), ctx.get(c_2205, Value{5.0}), ctx.get(c_2205, Value{6.0}), depth_2215, Value{false}} });
    }
    Value peak_2216 = Value{0.0};
    if ((ctx.get(pair_2204, Value{"pointV"})).truth()) {
        peak_2216 = call(ctx, { projectImpact_1851->value, Row{a_2206, b_2207, c_2205, Value{1.0}, ctx.get(pair_2204, Value{"pointV"}), ctx.get(pair_2204, Value{"px"}), ctx.get(pair_2204, Value{"py"}), ctx.get(pair_2204, Value{"pz"}), r_2208, r_2208, Value{false}} })[0];
    }
    if (((peak_2216 == Value{0.0}) && (ctx.get(pair_2204, Value{"tipRevision"}) == ctx.get(b_2207, Value{"revision"})))) {
        if ((ctx.get(pair_2204, Value{"tipGap"}) < Value{(-1e-7)})) {
            return call(ctx, { pushEdge_518->value, Row{a_2206, b_2207, Value{1.0}, ctx.get(pair_2204, Value{"tipNX"}), ctx.get(pair_2204, Value{"tipNY"}), ctx.get(pair_2204, Value{"tipNZ"}), Value{(-(ctx.get(pair_2204, Value{"tipGap"})).number())}, Value{false}} });
        }
        return Row{Value{0.0}};
    }
    Value correction_2217 = call(ctx, { displacePoint_2181->value, Row{a_2206, b_2207, c_2205, r_2208} })[0];
    if ((peak_2216 < correction_2217)) {
        return Row{correction_2217};
    }
    return Row{peak_2216};
}

// IAS reference, line 3239
Row pointPass_3239_132(Context& ctx, const Row& args, Cell* projectPoint_2203) {
    Value contacts_2219 = args[0];
    Value start_2220 = args[1];
    Value last_2221 = args[2];
    const auto _values1 = Row{Value{((last_2221).number() + 1.0)}, Value{((last_2221).number() + 1.0)}};
    Value first_2222 = _values1[0];
    Value dirty_2223 = _values1[1];
    {
        double _index2 = 1.0;
        const double _limit3 = static_cast<double>(ctx.length(contacts_2219));
        for (; _index2 <= _limit3; ++_index2) {
            Value i_2224 = Value{_index2};
            Value pair_2225 = ctx.get(contacts_2219, i_2224);
            Value n_2226 = ctx.get(pair_2225, Value{"node"});
            if ((start_2220 <= n_2226)) {
                Value peak_2227 = call(ctx, { projectPoint_2203->value, Row{pair_2225, ctx.get(pair_2225, Value{"body"})} })[0];
                if ((Value{0.0} < peak_2227)) {
                    Value b_2228 = ctx.get(pair_2225, Value{"b"});
                    put(ctx, { b_2228, Value{"revision"}, Value{((ctx.get(b_2228, Value{"revision"})).number() + 1.0)} });
                    if ((n_2226 < dirty_2223)) {
                        dirty_2223 = n_2226;
                    }
                    if (((Value{1e-7} < peak_2227) && (n_2226 < first_2222))) {
                        first_2222 = n_2226;
                    }
                }
            }
        }
    }
    return Row{first_2222, dirty_2223};
}

// IAS reference, line 3262
Row solvePoints_3262_133(Context& ctx, const Row& args, Cell* sweptImpact_1882, Cell* pointPass_2218, Cell* fitChain_1770, Cell* displacePoint_2181, Cell* activeContacts_1918) {
    Value ch_2230 = args[0];
    Value states_2231 = args[1];
    Value p_2232 = args[2];
    Value contacts_2233 = args[3];
    Value reset_2234 = args[4];
    const auto _values1 = Row{ctx.get(states_2231, Value{"tick"}), Value{static_cast<double>(ctx.length(states_2231))}};
    Value tick_2235 = _values1[0];
    Value last_2236 = _values1[1];
    Value direct_2237 = Value{(Value{static_cast<double>(ctx.length(ctx.get(states_2231, Value{"groups"})))} == Value{1.0})};
    {
        double _index2 = 1.0;
        const double _limit3 = static_cast<double>(ctx.length(contacts_2233));
        for (; _index2 <= _limit3; ++_index2) {
            Value i_2238 = Value{_index2};
            Value pair_2239 = ctx.get(contacts_2233, i_2238);
            Value c_2240 = ctx.get(ctx.get(p_2232, Value{"cols"}), ctx.get(pair_2239, Value{"collider"}));
            {
                const Value _table5 = pair_2239;
                const Value _key6 = Value{"tick"};
                const Value _table7 = pair_2239;
                const Value _key8 = Value{"body"};
                const auto _values9 = Row{tick_2235, c_2240};
                ctx.set(_table7, _key8, _values9[1]);
                ctx.set(_table5, _key6, _values9[0]);
            }
            {
                const Value _table10 = pair_2239;
                const Value _key11 = Value{"pointV"};
                const Value _table12 = pair_2239;
                const Value _key13 = Value{"tipRevision"};
                const auto _values14 = Row{Value{}, Value{}};
                ctx.set(_table12, _key13, _values14[1]);
                ctx.set(_table10, _key11, _values14[0]);
            }
            if (((ctx.get(c_2240, Value{"inside"})).truth() || (ctx.get(c_2240, Value{9.0}) == Value{2.0}))) {
                direct_2237 = Value{false};
            }
            else if (!((reset_2234).truth())) {
                const auto _values15 = Row{ctx.get(pair_2239, Value{"b"}), ctx.get(pair_2239, Value{"rB"})};
                Value b_2241 = _values15[0];
                Value r_2242 = _values15[1];
                const auto _values16 = Row{ctx.get(b_2241, Value{"before"}), ctx.get(c_2240, Value{"bounds"})};
                Value old_2243 = _values16[0];
                Value box_2244 = _values16[1];
                Value hit_2245 = Value{};
                Value v_2246 = Value{};
                Value x_2247 = Value{};
                Value y_2248 = Value{};
                Value z_2249 = Value{};
                if ((((((((ctx.get(box_2244, Value{1.0}) <= Value{((ctx.get(b_2241, Value{1.0})).number() + (r_2242).number())}) || (ctx.get(box_2244, Value{1.0}) <= Value{((ctx.get(old_2243, Value{1.0})).number() + (r_2242).number())})) && ((Value{((ctx.get(b_2241, Value{1.0})).number() - (r_2242).number())} <= ctx.get(box_2244, Value{4.0})) || (Value{((ctx.get(old_2243, Value{1.0})).number() - (r_2242).number())} <= ctx.get(box_2244, Value{4.0})))) && ((ctx.get(box_2244, Value{2.0}) <= Value{((ctx.get(b_2241, Value{2.0})).number() + (r_2242).number())}) || (ctx.get(box_2244, Value{2.0}) <= Value{((ctx.get(old_2243, Value{2.0})).number() + (r_2242).number())}))) && ((Value{((ctx.get(b_2241, Value{2.0})).number() - (r_2242).number())} <= ctx.get(box_2244, Value{5.0})) || (Value{((ctx.get(old_2243, Value{2.0})).number() - (r_2242).number())} <= ctx.get(box_2244, Value{5.0})))) && ((ctx.get(box_2244, Value{3.0}) <= Value{((ctx.get(b_2241, Value{3.0})).number() + (r_2242).number())}) || (ctx.get(box_2244, Value{3.0}) <= Value{((ctx.get(old_2243, Value{3.0})).number() + (r_2242).number())}))) && ((Value{((ctx.get(b_2241, Value{3.0})).number() - (r_2242).number())} <= ctx.get(box_2244, Value{6.0})) || (Value{((ctx.get(old_2243, Value{3.0})).number() - (r_2242).number())} <= ctx.get(box_2244, Value{6.0}))))) {
                    {
                        const auto _values17 = call(ctx, { sweptImpact_1882->value, Row{old_2243, old_2243, b_2241, b_2241, ctx.get(ctx.get(p_2232, Value{"oldCols"}), ctx.get(pair_2239, Value{"collider"})), c_2240, r_2242, r_2242, Value{}, pair_2239} });
                        z_2249 = _values17[4];
                        y_2248 = _values17[3];
                        x_2247 = _values17[2];
                        v_2246 = _values17[1];
                        hit_2245 = _values17[0];
                    }
                }
                else {
                    {
                        const Value _table18 = pair_2239;
                        const Value _key19 = Value{"tipRevision"};
                        const Value _table20 = pair_2239;
                        const Value _key21 = Value{"tipGap"};
                        const auto _values22 = Row{ctx.get(b_2241, Value{"revision"}), Value{0.0}};
                        ctx.set(_table20, _key21, _values22[1]);
                        ctx.set(_table18, _key19, _values22[0]);
                    }
                }
                if ((hit_2245).truth()) {
                    {
                        const Value _table23 = pair_2239;
                        const Value _key24 = Value{"pointV"};
                        const Value _table25 = pair_2239;
                        const Value _key26 = Value{"px"};
                        const Value _table27 = pair_2239;
                        const Value _key28 = Value{"py"};
                        const Value _table29 = pair_2239;
                        const Value _key30 = Value{"pz"};
                        const auto _values31 = Row{v_2246, x_2247, y_2248, z_2249};
                        ctx.set(_table29, _key30, _values31[3]);
                        ctx.set(_table27, _key28, _values31[2]);
                        ctx.set(_table25, _key26, _values31[1]);
                        ctx.set(_table23, _key24, _values31[0]);
                    }
                    put(ctx, { ctx.get(states_2231, Value{"hits"}), ctx.get(pair_2239, Value{"group"}), tick_2235 });
                    direct_2237 = Value{false};
                }
            }
        }
    }
    const auto _values32 = call(ctx, { pointPass_2218->value, Row{contacts_2233, Value{2.0}, last_2236} });
    Value first_2250 = _values32[0];
    Value dirty_2251 = _values32[1];
    if ((last_2236 < first_2250)) {
        put(ctx, { states_2231, Value{"unchecked"}, Value{(dirty_2251 <= last_2236)} });
        return Row{};
    }
    Value group_2252 = ctx.get(ctx.get(states_2231, Value{"groups"}), Value{1.0});
    Value body_2253 = ctx.get(ctx.get(p_2232, Value{"cols"}), ctx.get(group_2252, Value{"collider"}));
    Value start_2254 = Value{1.0};
    put(ctx, { states_2231, Value{"unchecked"}, Value{true} });
    if (!((call(ctx, { fitChain_1770->value, Row{ch_2230, states_2231, first_2250, Value{true}} })[0]).truth())) {
        return Row{};
    }
    {
        double _index33 = 1.0;
        const double _limit34 = 15.0;
        for (; _index33 <= _limit34; ++_index33) {
            Value correction_2255 = Value{_index33};
            if ((direct_2237).truth()) {
                while (((start_2254 <= Value{static_cast<double>(ctx.length(group_2252))}) && (Value{(-(ctx.get(group_2252, start_2254)).number())} < dirty_2251))) {
                    start_2254 = Value{((start_2254).number() + 1.0)};
                }
                {
                    const auto _values36 = Row{Value{((last_2236).number() + 1.0)}, Value{((last_2236).number() + 1.0)}};
                    dirty_2251 = _values36[1];
                    first_2250 = _values36[0];
                }
                {
                    double _index37 = (start_2254).number();
                    const double _limit38 = static_cast<double>(ctx.length(group_2252));
                    for (; _index37 <= _limit38; ++_index37) {
                        Value i_2256 = Value{_index37};
                        Value n_2257 = Value{(-(ctx.get(group_2252, i_2256)).number())};
                        Value b_2258 = ctx.get(states_2231, n_2257);
                        Value peak_2259 = call(ctx, { displacePoint_2181->value, Row{ctx.get(states_2231, Value{((n_2257).number() - 1.0)}), b_2258, body_2253, ctx.get(b_2258, Value{"r"})} })[0];
                        if ((Value{0.0} < peak_2259)) {
                            put(ctx, { b_2258, Value{"revision"}, Value{((ctx.get(b_2258, Value{"revision"})).number() + 1.0)} });
                            if ((n_2257 < dirty_2251)) {
                                dirty_2251 = n_2257;
                            }
                            if (((Value{1e-7} < peak_2259) && (n_2257 < first_2250))) {
                                first_2250 = n_2257;
                            }
                        }
                    }
                }
            }
            else {
                Value __2260 = Value{};
                Value changed_2261 = Value{};
                if (!((ctx.get(states_2231, Value{"singlePoints"})).truth())) {
                    {
                        const auto _values40 = call(ctx, { activeContacts_1918->value, Row{states_2231, p_2232, dirty_2251} });
                        changed_2261 = _values40[1];
                        __2260 = _values40[0];
                    }
                }
                if ((changed_2261).truth()) {
                    {
                        double _index41 = 1.0;
                        const double _limit42 = static_cast<double>(ctx.length(contacts_2233));
                        for (; _index41 <= _limit42; ++_index41) {
                            Value i_2262 = Value{_index41};
                            Value pair_2263 = ctx.get(contacts_2233, i_2262);
                            if ((ctx.get(pair_2263, Value{"tick"}) != tick_2235)) {
                                {
                                    const Value _table44 = pair_2263;
                                    const Value _key45 = Value{"tick"};
                                    const Value _table46 = pair_2263;
                                    const Value _key47 = Value{"body"};
                                    const auto _values48 = Row{tick_2235, ctx.get(ctx.get(p_2232, Value{"cols"}), ctx.get(pair_2263, Value{"collider"}))};
                                    ctx.set(_table46, _key47, _values48[1]);
                                    ctx.set(_table44, _key45, _values48[0]);
                                }
                                {
                                    const Value _table49 = pair_2263;
                                    const Value _key50 = Value{"tipRevision"};
                                    const Value _table51 = pair_2263;
                                    const Value _key52 = Value{"pointV"};
                                    const auto _values53 = Row{Value{}, Value{}};
                                    ctx.set(_table51, _key52, _values53[1]);
                                    ctx.set(_table49, _key50, _values53[0]);
                                }
                            }
                        }
                    }
                }
                {
                    const auto _values54 = call(ctx, { pointPass_2218->value, Row{contacts_2233, dirty_2251, last_2236} });
                    dirty_2251 = _values54[1];
                    first_2250 = _values54[0];
                }
            }
            if (((last_2236 < first_2250) || !((call(ctx, { fitChain_1770->value, Row{ch_2230, states_2231, first_2250, Value{true}} })[0]).truth()))) {
                break;
            }
        }
    }
    put(ctx, { states_2231, Value{"unchecked"}, Value{true} });
    return {};
}

// IAS reference, line 3337
Row resolveEdges_3337_134(Context& ctx, const Row& args, Cell* activeContacts_1918, Cell* refreshEdge_2009, Cell* separateEdge_2137, Cell* projectPoint_2203, Cell* projectImpact_1851, Cell* max_23, Cell* pushEdge_518, Cell* Contacts_431, Cell* carryImpact_2039, Cell* fitChain_1770, Cell* sweptImpact_1882, Cell* pointPass_2218, Cell* displacePoint_2181, Cell* sqrt_22, Cell* min_24) {
    Value ch_2265 = args[0];
    Value states_2266 = args[1];
    Value p_2267 = args[2];
    Value reset_2268 = args[3];
    Value revisit_2269 = args[4];
    Value carry_2270 = args[5];
    if (!((revisit_2269).truth())) {
        put(ctx, { states_2266, Value{"tick"}, Value{((ctx.get(states_2266, Value{"tick"})).number() + 1.0)} });
    }
    if ((Value{static_cast<double>(ctx.length(ctx.get(states_2266, Value{"groups"})))} == Value{0.0})) {
        return Row{};
    }
    if ((ctx.get(p_2267, Value{"pointOnly"}) == Value{})) {
        Value points_2271 = Value{!((((ctx.get(p_2267, Value{"coupled"})).truth() || (ctx.get(p_2267, Value{"linkSchedule"})).truth()) || (ctx.get(ctx.get(p_2267, Value{"def"}), Value{"contactSubset"})).truth()))};
        if ((points_2271).truth()) {
            {
                const Value _table2 = ctx.get(ctx.get(p_2267, Value{"def"}), Value{"chains"});
                for (int _index3 = 1;; ++_index3) {
                    const Value _entry1 = ctx.get(_table2, Value{_index3});
                    if (_entry1.isNil()) break;
                    Value __2272 = Value{_index3};
                    Value chain_2273 = _entry1;
                    if ((Value{0.0} < ([&] { const Value _operand4 = ctx.get(chain_2273, Value{"segment_count"}); return !_operand4.truth() ? Value{0.0} : _operand4; }()))) {
                        points_2271 = Value{false};
                        break;
                    }
                }
            }
        }
        put(ctx, { p_2267, Value{"pointOnly"}, points_2271 });
    }
    if (((ctx.get(p_2267, Value{"pointOnly"})).truth() && (Value{static_cast<double>(ctx.length(ctx.get(states_2266, Value{"groups"})))} == Value{1.0}))) {
        Value group_2274 = ctx.get(ctx.get(states_2266, Value{"groups"}), Value{1.0});
        Value id_2275 = ctx.get(group_2274, Value{"collider"});
        if (((Value{static_cast<double>(ctx.length(group_2274))} <= Value{16.0}) && !(((ctx.get(p_2267, Value{"clockGuard"})).truth() && (ctx.get(ctx.get(p_2267, Value{"clockGuard"}), id_2275)).truth())))) {
            Value mask_2276 = ctx.get(states_2266, Value{"singlePoints"});
            if (!((mask_2276).truth())) {
                mask_2276 = ctx.table();
                {
                    double _index5 = 1.0;
                    const double _limit6 = static_cast<double>(ctx.length(group_2274));
                    for (; _index5 <= _limit6; ++_index5) {
                        Value i_2277 = Value{_index5};
                        Value n_2278 = Value{(-(ctx.get(group_2274, i_2277)).number())};
                        Value b_2279 = ctx.get(states_2266, n_2278);
                        put(ctx, { mask_2276, i_2277, ([&] { auto _table8 = ctx.table(); put(ctx, { _table8, Value{"node"}, n_2278 }); put(ctx, { _table8, Value{"collider"}, id_2275 }); put(ctx, { _table8, Value{"group"}, group_2274 }); put(ctx, { _table8, Value{"a"}, ctx.get(states_2266, Value{((n_2278).number() - 1.0)}) }); put(ctx, { _table8, Value{"b"}, b_2279 }); put(ctx, { _table8, Value{"rB"}, ctx.get(b_2279, Value{"r"}) }); return _table8; }()) });
                    }
                }
                put(ctx, { states_2266, Value{"singlePoints"}, mask_2276 });
            }
            return solvePoints_3262_133(ctx, Row{ch_2265, states_2266, p_2267, mask_2276, reset_2268}, sweptImpact_1882, pointPass_2218, fitChain_1770, displacePoint_2181, activeContacts_1918);
        }
    }
    Value contacts_2280 = call(ctx, { activeContacts_1918->value, Row{states_2266, p_2267} })[0];
    if ((Value{static_cast<double>(ctx.length(contacts_2280))} == Value{0.0})) {
        return Row{};
    }
    if ((ctx.get(p_2267, Value{"pointOnly"})).truth()) {
        return solvePoints_3262_133(ctx, Row{ch_2265, states_2266, p_2267, contacts_2280, reset_2268}, sweptImpact_1882, pointPass_2218, fitChain_1770, displacePoint_2181, activeContacts_1918);
    }
    Value iterations_2281 = Value{2.0};
    Value root_2282 = ctx.get(states_2266, Value{1.0});
    if (((revisit_2269).truth() && (((ctx.get(states_2266, Value{"contactX"}) != ctx.get(root_2282, Value{1.0})) || (ctx.get(states_2266, Value{"contactY"}) != ctx.get(root_2282, Value{2.0}))) || (ctx.get(states_2266, Value{"contactZ"}) != ctx.get(root_2282, Value{3.0}))))) {
        put(ctx, { root_2282, Value{"revision"}, Value{((ctx.get(root_2282, Value{"revision"})).number() + 1.0)} });
    }
    {
        const Value _table9 = states_2266;
        const Value _key10 = Value{"contactX"};
        const Value _table11 = states_2266;
        const Value _key12 = Value{"contactY"};
        const Value _table13 = states_2266;
        const Value _key14 = Value{"contactZ"};
        const auto _values15 = Row{ctx.get(root_2282, Value{1.0}), ctx.get(root_2282, Value{2.0}), ctx.get(root_2282, Value{3.0})};
        ctx.set(_table13, _key14, _values15[2]);
        ctx.set(_table11, _key12, _values15[1]);
        ctx.set(_table9, _key10, _values15[0]);
    }
    Value pending_2283 = Value{!((revisit_2269).truth())};
    {
        double _index16 = 1.0;
        const double _limit17 = static_cast<double>(ctx.length(contacts_2280));
        for (; _index16 <= _limit17; ++_index16) {
            Value i_2284 = Value{_index16};
            Value pair_2285 = ctx.get(contacts_2280, i_2284);
            if ((!((revisit_2269).truth()) || (ctx.get(pair_2285, Value{"tick"}) != ctx.get(states_2266, Value{"tick"})))) {
                preparePair_2959_122(ctx, Row{pair_2285, states_2266, p_2267, ([&] { const Value _operand19 = reset_2268; return !_operand19.truth() ? revisit_2269 : _operand19; }())}, sqrt_22, min_24, sweptImpact_1882);
                pending_2283 = Value{true};
            }
            else if (((ctx.get(pair_2285, Value{"testA"}) != ctx.get(ctx.get(pair_2285, Value{"a"}), Value{"revision"})) || (ctx.get(pair_2285, Value{"testB"}) != ctx.get(ctx.get(pair_2285, Value{"b"}), Value{"revision"})))) {
                pending_2283 = Value{true};
            }
        }
    }
    if (!((pending_2283).truth())) {
        return Row{};
    }
    {
        double _index20 = 1.0;
        const double _limit21 = (iterations_2281).number();
        for (; _index20 <= _limit21; ++_index20) {
            Value iteration_2286 = Value{_index20};
            const auto _values23 = Row{Value{(static_cast<double>(ctx.length(states_2266)) + 1.0)}, Value{(static_cast<double>(ctx.length(states_2266)) + 1.0)}};
            Value first_2287 = _values23[0];
            Value dirty_2288 = _values23[1];
            {
                double _index24 = 1.0;
                const double _limit25 = static_cast<double>(ctx.length(contacts_2280));
                for (; _index24 <= _limit25; ++_index24) {
                    Value j_2289 = Value{_index24};
                    Value pair_2290 = ctx.get(contacts_2280, j_2289);
                    const auto _values27 = Row{ctx.get(pair_2290, Value{"a"}), ctx.get(pair_2290, Value{"b"})};
                    Value a_2291 = _values27[0];
                    Value b_2292 = _values27[1];
                    if (((ctx.get(pair_2290, Value{"testA"}) != ctx.get(a_2291, Value{"revision"})) || (ctx.get(pair_2290, Value{"testB"}) != ctx.get(b_2292, Value{"revision"})))) {
                        {
                            const Value _table28 = pair_2290;
                            const Value _key29 = Value{"testA"};
                            const Value _table30 = pair_2290;
                            const Value _key31 = Value{"testB"};
                            const auto _values32 = Row{ctx.get(a_2291, Value{"revision"}), ctx.get(b_2292, Value{"revision"})};
                            ctx.set(_table30, _key31, _values32[1]);
                            ctx.set(_table28, _key29, _values32[0]);
                        }
                        const auto _values33 = Row{ctx.get(pair_2290, Value{"rA"}), ctx.get(pair_2290, Value{"rB"}), ctx.get(pair_2290, Value{"body"})};
                        Value ra_2293 = _values33[0];
                        Value rb_2294 = _values33[1];
                        Value c_2295 = _values33[2];
                        Value peak_2296 = Value{0.0};
                        Value impactT_2297 = Value{};
                        Value impactU_2298 = Value{};
                        Value nx_2299 = Value{};
                        Value ny_2300 = Value{};
                        Value nz_2301 = Value{};
                        if ((ctx.get(pair_2290, Value{"simple"})).truth()) {
                            if (((ctx.get(pair_2290, Value{"revA"}) != ctx.get(a_2291, Value{"revision"})) || (ctx.get(pair_2290, Value{"revB"}) != ctx.get(b_2292, Value{"revision"})))) {
                                {
                                    const Value _table34 = pair_2290;
                                    const Value _key35 = Value{"revA"};
                                    const Value _table36 = pair_2290;
                                    const Value _key37 = Value{"revB"};
                                    const Value _table38 = pair_2290;
                                    const Value _key39 = Value{"gap"};
                                    const auto _values40 = Row{ctx.get(a_2291, Value{"revision"}), ctx.get(b_2292, Value{"revision"}), Value{}};
                                    ctx.set(_table38, _key39, _values40[2]);
                                    ctx.set(_table36, _key37, _values40[1]);
                                    ctx.set(_table34, _key35, _values40[0]);
                                }
                                Value plane_2302 = ctx.get(pair_2290, Value{"plane"});
                                const auto _values41 = Row{ctx.get(pair_2290, Value{"sepX"}), ctx.get(pair_2290, Value{"sepY"}), ctx.get(pair_2290, Value{"sepZ"})};
                                Value x_2303 = _values41[0];
                                Value y_2304 = _values41[1];
                                Value z_2305 = _values41[2];
                                if (((!((plane_2302).truth()) || (Value{((((ctx.get(a_2291, Value{1.0})).number() * (x_2303).number()) + ((ctx.get(a_2291, Value{2.0})).number() * (y_2304).number())) + ((ctx.get(a_2291, Value{3.0})).number() * (z_2305).number()))} <= Value{((plane_2302).number() + (ra_2293).number())})) || (Value{((((ctx.get(b_2292, Value{1.0})).number() * (x_2303).number()) + ((ctx.get(b_2292, Value{2.0})).number() * (y_2304).number())) + ((ctx.get(b_2292, Value{3.0})).number() * (z_2305).number()))} <= Value{((plane_2302).number() + (rb_2294).number())}))) {
                                    call(ctx, { refreshEdge_2009->value, Row{pair_2290, a_2291, b_2292, c_2295, ra_2293, rb_2294} });
                                }
                            }
                            Value gap_2306 = ctx.get(pair_2290, Value{"gap"});
                            if (((gap_2306).truth() && (gap_2306 < Value{0.0}))) {
                                peak_2296 = call(ctx, { separateEdge_2137->value, Row{ch_2265, states_2266, pair_2290, Value{(iteration_2286 == iterations_2281)}} })[0];
                                if ((Value{0.0} < peak_2296)) {
                                    {
                                        const auto _values42 = Row{ctx.get(pair_2290, Value{"s"}), ctx.get(pair_2290, Value{"u"}), ctx.get(pair_2290, Value{"x"}), ctx.get(pair_2290, Value{"y"}), ctx.get(pair_2290, Value{"z"})};
                                        nz_2301 = _values42[4];
                                        ny_2300 = _values42[3];
                                        nx_2299 = _values42[2];
                                        impactU_2298 = _values42[1];
                                        impactT_2297 = _values42[0];
                                    }
                                }
                            }
                        }
                        else if (((ctx.get(c_2295, Value{"inside"})).truth() || (ctx.get(c_2295, Value{9.0}) == Value{2.0}))) {
                            peak_2296 = call(ctx, { projectPoint_2203->value, Row{pair_2290, c_2295} })[0];
                        }
                        else {
                            if ((ctx.get(pair_2290, Value{"t"})).truth()) {
                                peak_2296 = call(ctx, { projectImpact_1851->value, Row{a_2291, b_2292, c_2295, ctx.get(pair_2290, Value{"t"}), ctx.get(pair_2290, Value{"v"}), ctx.get(pair_2290, Value{"nx"}), ctx.get(pair_2290, Value{"ny"}), ctx.get(pair_2290, Value{"nz"}), ra_2293, rb_2294, ctx.get(pair_2290, Value{"moveParent"})} })[0];
                                if ((Value{0.0} < peak_2296)) {
                                    {
                                        const auto _values43 = Row{ctx.get(pair_2290, Value{"t"}), ctx.get(pair_2290, Value{"v"}), ctx.get(pair_2290, Value{"nx"}), ctx.get(pair_2290, Value{"ny"}), ctx.get(pair_2290, Value{"nz"})};
                                        nz_2301 = _values43[4];
                                        ny_2300 = _values43[3];
                                        nx_2299 = _values43[2];
                                        impactU_2298 = _values43[1];
                                        impactT_2297 = _values43[0];
                                    }
                                }
                            }
                            Value clear_2307 = Value{false};
                            if ((ctx.get(pair_2290, Value{"edgeActive"})).truth()) {
                                if ((((Value{0.0} < peak_2296) || (ctx.get(pair_2290, Value{"revA"}) != ctx.get(a_2291, Value{"revision"}))) || (ctx.get(pair_2290, Value{"revB"}) != ctx.get(b_2292, Value{"revision"})))) {
                                    {
                                        const Value _table44 = pair_2290;
                                        const Value _key45 = Value{"revA"};
                                        const Value _table46 = pair_2290;
                                        const Value _key47 = Value{"revB"};
                                        const auto _values48 = Row{ctx.get(a_2291, Value{"revision"}), ctx.get(b_2292, Value{"revision"})};
                                        ctx.set(_table46, _key47, _values48[1]);
                                        ctx.set(_table44, _key45, _values48[0]);
                                    }
                                    put(ctx, { pair_2290, Value{"gap"}, Value{} });
                                    Value plane_2308 = ctx.get(pair_2290, Value{"plane"});
                                    if ((plane_2308).truth()) {
                                        const auto _values49 = Row{ctx.get(pair_2290, Value{"sepX"}), ctx.get(pair_2290, Value{"sepY"}), ctx.get(pair_2290, Value{"sepZ"})};
                                        Value x_2309 = _values49[0];
                                        Value y_2310 = _values49[1];
                                        Value z_2311 = _values49[2];
                                        clear_2307 = ([&] { const Value _operand50 = Value{(Value{((plane_2308).number() + (ra_2293).number())} < Value{((((ctx.get(a_2291, Value{1.0})).number() * (x_2309).number()) + ((ctx.get(a_2291, Value{2.0})).number() * (y_2310).number())) + ((ctx.get(a_2291, Value{3.0})).number() * (z_2311).number()))})}; return _operand50.truth() ? Value{(Value{((plane_2308).number() + (rb_2294).number())} < Value{((((ctx.get(b_2292, Value{1.0})).number() * (x_2309).number()) + ((ctx.get(b_2292, Value{2.0})).number() * (y_2310).number())) + ((ctx.get(b_2292, Value{3.0})).number() * (z_2311).number()))})} : _operand50; }());
                                    }
                                    if (!((clear_2307).truth())) {
                                        call(ctx, { refreshEdge_2009->value, Row{pair_2290, a_2291, b_2292, c_2295, ra_2293, rb_2294} });
                                    }
                                }
                                Value gap_2312 = ctx.get(pair_2290, Value{"gap"});
                                if (((gap_2312).truth() && (gap_2312 < Value{0.0}))) {
                                    Value push_2313 = call(ctx, { separateEdge_2137->value, Row{ch_2265, states_2266, pair_2290, Value{(iteration_2286 == iterations_2281)}} })[0];
                                    if ((peak_2296 < push_2313)) {
                                        peak_2296 = push_2313;
                                        {
                                            const auto _values51 = Row{ctx.get(pair_2290, Value{"s"}), ctx.get(pair_2290, Value{"u"}), ctx.get(pair_2290, Value{"x"}), ctx.get(pair_2290, Value{"y"}), ctx.get(pair_2290, Value{"z"})};
                                            nz_2301 = _values51[4];
                                            ny_2300 = _values51[3];
                                            nx_2299 = _values51[2];
                                            impactU_2298 = _values51[1];
                                            impactT_2297 = _values51[0];
                                        }
                                    }
                                }
                                else {
                                    clear_2307 = Value{true};
                                }
                            }
                            if (!((ctx.get(pair_2290, Value{"moveParent"})).truth())) {
                                if ((ctx.get(pair_2290, Value{"pointV"})).truth()) {
                                    peak_2296 = call(ctx, { max_23->value, join({ Row{peak_2296}, call(ctx, { projectImpact_1851->value, Row{a_2291, b_2292, c_2295, Value{1.0}, ctx.get(pair_2290, Value{"pointV"}), ctx.get(pair_2290, Value{"px"}), ctx.get(pair_2290, Value{"py"}), ctx.get(pair_2290, Value{"pz"}), rb_2294, rb_2294, Value{false}} }) }) })[0];
                                }
                                if ((!((clear_2307).truth()) || (ctx.get(pair_2290, Value{"pointV"})).truth())) {
                                    const auto _values52 = Row{ctx.get(b_2292, Value{1.0}), ctx.get(b_2292, Value{2.0}), ctx.get(b_2292, Value{3.0})};
                                    Value x_2314 = _values52[0];
                                    Value y_2315 = _values52[1];
                                    Value z_2316 = _values52[2];
                                    Value box_2317 = ctx.get(c_2295, Value{"box"});
                                    if (((peak_2296 == Value{0.0}) && (ctx.get(pair_2290, Value{"tipRevision"}) == ctx.get(b_2292, Value{"revision"})))) {
                                        Value gap_2318 = ctx.get(pair_2290, Value{"tipGap"});
                                        if ((gap_2318 < Value{(-1e-7)})) {
                                            peak_2296 = call(ctx, { pushEdge_518->value, Row{a_2291, b_2292, Value{1.0}, ctx.get(pair_2290, Value{"tipNX"}), ctx.get(pair_2290, Value{"tipNY"}), ctx.get(pair_2290, Value{"tipNZ"}), Value{(-(gap_2318).number())}, Value{false}} })[0];
                                        }
                                    }
                                    else if (((((((ctx.get(box_2317, Value{1.0}) <= Value{((x_2314).number() + (rb_2294).number())}) && (Value{((x_2314).number() - (rb_2294).number())} <= ctx.get(box_2317, Value{4.0}))) && (ctx.get(box_2317, Value{2.0}) <= Value{((y_2315).number() + (rb_2294).number())})) && (Value{((y_2315).number() - (rb_2294).number())} <= ctx.get(box_2317, Value{5.0}))) && (ctx.get(box_2317, Value{3.0}) <= Value{((z_2316).number() + (rb_2294).number())})) && (Value{((z_2316).number() - (rb_2294).number())} <= ctx.get(box_2317, Value{6.0})))) {
                                        const auto _values53 = call(ctx, { ctx.get(Contacts_431->value, Value{"closest"}), Row{b_2292, b_2292, c_2295, rb_2294, rb_2294} });
                                        Value __2319 = _values53[0];
                                        Value __2320 = _values53[1];
                                        Value nx_2321 = _values53[2];
                                        Value ny_2322 = _values53[3];
                                        Value nz_2323 = _values53[4];
                                        Value gap_2324 = _values53[5];
                                        if ((gap_2324 < Value{(-1e-7)})) {
                                            peak_2296 = call(ctx, { max_23->value, join({ Row{peak_2296}, call(ctx, { pushEdge_518->value, Row{a_2291, b_2292, Value{1.0}, nx_2321, ny_2322, nz_2323, Value{(-(gap_2324).number())}, Value{false}} }) }) })[0];
                                        }
                                    }
                                }
                            }
                        }
                        if ((Value{0.0} < peak_2296)) {
                            if ((((carry_2270).truth() && (impactT_2297).truth()) && (ctx.get(pair_2290, Value{"impulseTick"}) != ctx.get(states_2266, Value{"tick"})))) {
                                call(ctx, { carryImpact_2039->value, Row{pair_2290, p_2267, impactT_2297, impactU_2298, nx_2299, ny_2300, nz_2301} });
                                put(ctx, { pair_2290, Value{"impulseTick"}, ctx.get(states_2266, Value{"tick"}) });
                            }
                            put(ctx, { b_2292, Value{"revision"}, Value{((ctx.get(b_2292, Value{"revision"})).number() + 1.0)} });
                            if ((ctx.get(pair_2290, Value{"moveParent"})).truth()) {
                                put(ctx, { a_2291, Value{"revision"}, Value{((ctx.get(a_2291, Value{"revision"})).number() + 1.0)} });
                            }
                            Value n_2325 = ctx.get(pair_2290, Value{"node"});
                            Value moved_2326 = ([&] { const Value _operand54 = ([&] { const Value _operand55 = ctx.get(pair_2290, Value{"moveParent"}); return _operand55.truth() ? Value{((n_2325).number() - 1.0)} : _operand55; }()); return !_operand54.truth() ? n_2325 : _operand54; }());
                            if ((moved_2326 < dirty_2288)) {
                                dirty_2288 = moved_2326;
                            }
                            if (((Value{1e-7} < peak_2296) && (moved_2326 < first_2287))) {
                                first_2287 = moved_2326;
                            }
                        }
                    }
                }
            }
            if ((Value{static_cast<double>(ctx.length(states_2266))} < first_2287)) {
                put(ctx, { states_2266, Value{"unchecked"}, Value{(dirty_2288 <= Value{static_cast<double>(ctx.length(states_2266))})} });
                break;
            }
            if ((!((call(ctx, { fitChain_1770->value, Row{ch_2265, states_2266, first_2287, Value{true}} })[0]).truth()) || (iteration_2286 == iterations_2281))) {
                put(ctx, { states_2266, Value{"unchecked"}, Value{true} });
                if ((ctx.get(p_2267, Value{"coupled"})).truth()) {
                    {
                        double _index56 = 1.0;
                        const double _limit57 = static_cast<double>(ctx.length(contacts_2280));
                        for (; _index56 <= _limit57; ++_index56) {
                            Value i_2327 = Value{_index56};
                            Value pair_2328 = ctx.get(contacts_2280, i_2327);
                            {
                                const Value _table59 = pair_2328;
                                const Value _key60 = Value{"testA"};
                                const Value _table61 = pair_2328;
                                const Value _key62 = Value{"testB"};
                                const auto _values63 = Row{ctx.get(ctx.get(pair_2328, Value{"a"}), Value{"revision"}), ctx.get(ctx.get(pair_2328, Value{"b"}), Value{"revision"})};
                                ctx.set(_table61, _key62, _values63[1]);
                                ctx.set(_table59, _key60, _values63[0]);
                            }
                        }
                    }
                }
                break;
            }
            const auto _values64 = call(ctx, { activeContacts_1918->value, Row{states_2266, p_2267, dirty_2288} });
            Value __2329 = _values64[0];
            Value changed_2330 = _values64[1];
            if ((changed_2330).truth()) {
                {
                    double _index65 = 1.0;
                    const double _limit66 = static_cast<double>(ctx.length(contacts_2280));
                    for (; _index65 <= _limit66; ++_index65) {
                        Value i_2331 = Value{_index65};
                        Value pair_2332 = ctx.get(contacts_2280, i_2331);
                        if ((ctx.get(pair_2332, Value{"tick"}) != ctx.get(states_2266, Value{"tick"}))) {
                            preparePair_2959_122(ctx, Row{pair_2332, states_2266, p_2267, Value{true}}, sqrt_22, min_24, sweptImpact_1882);
                        }
                    }
                }
            }
        }
    }
    return {};
}

// IAS reference, line 3508
Row integrate_3508_135(Context& ctx, const Row& args, Cell* edgeFrame_1721, Cell* sqrt_22, Cell* coneDirection_1620, Cell* max_23, Cell* min_24, Cell* atan2_2) {
    Value ch_2334 = args[0];
    Value states_2335 = args[1];
    Value poses_2336 = args[2];
    Value overrides_2337 = args[3];
    Value reset_2338 = args[4];
    Value garment_2339 = args[5];
    Value joints_2340 = ctx.get(ch_2334, Value{"j"});
    Value root_2341 = ctx.get(states_2335, Value{1.0});
    Value rootId_2342 = ctx.get(root_2341, Value{"node"});
    Value prevTarget_2343 = ([&] { const Value _operand1 = ([&] { const Value _operand2 = garment_2339; return _operand2.truth() ? call(ctx, { ctx.get(garment_2339, Value{"joint"}), Row{rootId_2342, Value{true}} })[0] : _operand2; }()); return !_operand1.truth() ? ctx.get(poses_2336, rootId_2342) : _operand1; }());
    const auto _values3 = Row{ctx.get(prevTarget_2343, Value{1.0}), ctx.get(prevTarget_2343, Value{2.0}), ctx.get(prevTarget_2343, Value{3.0})};
    Value rx_2344 = _values3[0];
    Value ry_2345 = _values3[1];
    Value rz_2346 = _values3[2];
    Value anchored_2347 = ([&] { const Value _operand4 = ([&] { const Value _operand5 = Value{!((reset_2338).truth())}; return _operand5.truth() ? Value{!((ctx.get(ch_2334, Value{"root_swing"})).truth())} : _operand5; }()); return _operand4.truth() ? ctx.get(overrides_2337, rootId_2342) : _operand4; }());
    const auto _values6 = Row{ctx.get(root_2341, Value{1.0}), ctx.get(root_2341, Value{2.0}), ctx.get(root_2341, Value{3.0})};
    Value rootOldX_2348 = _values6[0];
    Value rootOldY_2349 = _values6[1];
    Value rootOldZ_2350 = _values6[2];
    Value before_2351 = ctx.get(root_2341, Value{"before"});
    {
        const Value _table7 = before_2351;
        const Value _key8 = Value{1.0};
        const Value _table9 = before_2351;
        const Value _key10 = Value{2.0};
        const Value _table11 = before_2351;
        const Value _key12 = Value{3.0};
        const auto _values13 = Row{rootOldX_2348, rootOldY_2349, rootOldZ_2350};
        ctx.set(_table11, _key12, _values13[2]);
        ctx.set(_table9, _key10, _values13[1]);
        ctx.set(_table7, _key8, _values13[0]);
    }
    {
        const Value _table14 = root_2341;
        const Value _key15 = Value{7.0};
        const Value _table16 = root_2341;
        const Value _key17 = Value{8.0};
        const Value _table18 = root_2341;
        const Value _key19 = Value{9.0};
        const auto _values20 = Row{rx_2344, ry_2345, rz_2346};
        ctx.set(_table18, _key19, _values20[2]);
        ctx.set(_table16, _key17, _values20[1]);
        ctx.set(_table14, _key15, _values20[0]);
    }
    if (((anchored_2347).truth() && (ctx.get(anchored_2347, Value{1.0})).truth())) {
        {
            const auto _values21 = Row{ctx.get(anchored_2347, Value{1.0}), ctx.get(anchored_2347, Value{2.0}), ctx.get(anchored_2347, Value{3.0})};
            rz_2346 = _values21[2];
            ry_2345 = _values21[1];
            rx_2344 = _values21[0];
        }
    }
    {
        const Value _table22 = root_2341;
        const Value _key23 = Value{1.0};
        const Value _table24 = root_2341;
        const Value _key25 = Value{2.0};
        const Value _table26 = root_2341;
        const Value _key27 = Value{3.0};
        const Value _table28 = root_2341;
        const Value _key29 = Value{"fitX"};
        const Value _table30 = root_2341;
        const Value _key31 = Value{"fitY"};
        const Value _table32 = root_2341;
        const Value _key33 = Value{"fitZ"};
        const auto _values34 = Row{rx_2344, ry_2345, rz_2346, rx_2344, ry_2345, rz_2346};
        ctx.set(_table32, _key33, _values34[5]);
        ctx.set(_table30, _key31, _values34[4]);
        ctx.set(_table28, _key29, _values34[3]);
        ctx.set(_table26, _key27, _values34[2]);
        ctx.set(_table24, _key25, _values34[1]);
        ctx.set(_table22, _key23, _values34[0]);
    }
    {
        const Value _table35 = root_2341;
        const Value _key36 = Value{"vx"};
        const Value _table37 = root_2341;
        const Value _key38 = Value{"vy"};
        const Value _table39 = root_2341;
        const Value _key40 = Value{"vz"};
        const auto _values41 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
        ctx.set(_table39, _key40, _values41[2]);
        ctx.set(_table37, _key38, _values41[1]);
        ctx.set(_table35, _key36, _values41[0]);
    }
    const auto _values42 = Row{rx_2344, ry_2345, rz_2346};
    Value px_2352 = _values42[0];
    Value py_2353 = _values42[1];
    Value pz_2354 = _values42[2];
    const auto _values43 = Row{rootOldX_2348, rootOldY_2349, rootOldZ_2350};
    Value oldPx_2355 = _values43[0];
    Value oldPy_2356 = _values43[1];
    Value oldPz_2357 = _values43[2];
    Value force_2358 = ctx.get(ch_2334, Value{"force"});
    const auto _values44 = Row{ctx.get(force_2358, Value{1.0}), ctx.get(force_2358, Value{2.0}), ctx.get(force_2358, Value{3.0})};
    Value fx_2359 = _values44[0];
    Value fy_2360 = _values44[1];
    Value fz_2361 = _values44[2];
    const auto _values45 = Row{ctx.get(ch_2334, Value{"bend"}), Value{static_cast<double>(ctx.length(joints_2340))}};
    Value bend_2362 = _values45[0];
    Value last_2363 = _values45[1];
    Value ratio_2364 = ctx.get(states_2335, Value{"timeRatio"});
    if ((ratio_2364).truth()) {
        Value square_2365 = Value{((ratio_2364).number() * (ratio_2364).number())};
        {
            const auto _values46 = Row{Value{((fx_2359).number() * (square_2365).number())}, Value{((fy_2360).number() * (square_2365).number())}, Value{((fz_2361).number() * (square_2365).number())}};
            fz_2361 = _values46[2];
            fy_2360 = _values46[1];
            fx_2359 = _values46[0];
        }
    }
    const auto _values47 = Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{1.0}};
    Value qi_2366 = _values47[0];
    Value qj_2367 = _values47[1];
    Value qk_2368 = _values47[2];
    Value qw_2369 = _values47[3];
    {
        double _index48 = 2.0;
        const double _limit49 = (last_2363).number();
        for (; _index48 <= _limit49; ++_index48) {
            Value n_2370 = Value{_index48};
            const auto _values51 = Row{ctx.get(states_2335, n_2370), ctx.get(joints_2340, n_2370)};
            Value k_2371 = _values51[0];
            Value j_2372 = _values51[1];
            if (((garment_2339).truth() && (Value{2.0} < n_2370))) {
                prevTarget_2343 = call(ctx, { ctx.get(garment_2339, Value{"joint"}), Row{ctx.get(ctx.get(states_2335, Value{((n_2370).number() - 1.0)}), Value{"node"}), Value{true}} })[0];
            }
            Value target_2373 = ([&] { const Value _operand52 = ([&] { const Value _operand53 = garment_2339; return _operand53.truth() ? call(ctx, { ctx.get(garment_2339, Value{"joint"}), Row{ctx.get(k_2371, Value{"node"}), Value{false}} })[0] : _operand53; }()); return !_operand52.truth() ? ctx.get(poses_2336, ctx.get(k_2371, Value{"node"})) : _operand52; }());
            call(ctx, { edgeFrame_1721->value, Row{k_2371, j_2372, prevTarget_2343, target_2373} });
            const auto _values54 = Row{ctx.get(target_2373, Value{1.0}), ctx.get(target_2373, Value{2.0}), ctx.get(target_2373, Value{3.0})};
            Value x_2374 = _values54[0];
            Value y_2375 = _values54[1];
            Value z_2376 = _values54[2];
            const auto _values55 = Row{ctx.get(k_2371, Value{1.0}), ctx.get(k_2371, Value{2.0}), ctx.get(k_2371, Value{3.0})};
            Value oldX_2377 = _values55[0];
            Value oldY_2378 = _values55[1];
            Value oldZ_2379 = _values55[2];
            before_2351 = ctx.get(k_2371, Value{"before"});
            {
                const Value _table56 = before_2351;
                const Value _key57 = Value{1.0};
                const Value _table58 = before_2351;
                const Value _key59 = Value{2.0};
                const Value _table60 = before_2351;
                const Value _key61 = Value{3.0};
                const auto _values62 = Row{oldX_2377, oldY_2378, oldZ_2379};
                ctx.set(_table60, _key61, _values62[2]);
                ctx.set(_table58, _key59, _values62[1]);
                ctx.set(_table56, _key57, _values62[0]);
            }
            if ((reset_2338).truth()) {
                {
                    const auto _values63 = Row{x_2374, y_2375, z_2376};
                    pz_2354 = _values63[2];
                    py_2353 = _values63[1];
                    px_2352 = _values63[0];
                }
                {
                    const Value _table64 = k_2371;
                    const Value _key65 = Value{"vx"};
                    const Value _table66 = k_2371;
                    const Value _key67 = Value{"vy"};
                    const Value _table68 = k_2371;
                    const Value _key69 = Value{"vz"};
                    const auto _values70 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
                    ctx.set(_table68, _key69, _values70[2]);
                    ctx.set(_table66, _key67, _values70[1]);
                    ctx.set(_table64, _key65, _values70[0]);
                }
            }
            else {
                Value length_2380 = ctx.get(k_2371, Value{"length"});
                const auto _values71 = Row{ctx.get(k_2371, Value{"ux"}), ctx.get(k_2371, Value{"uy"}), ctx.get(k_2371, Value{"uz"})};
                Value ux_2381 = _values71[0];
                Value uy_2382 = _values71[1];
                Value uz_2383 = _values71[2];
                const auto _values72 = Row{ux_2381, uy_2382, uz_2383};
                Value dx_2384 = _values72[0];
                Value dy_2385 = _values72[1];
                Value dz_2386 = _values72[2];
                const auto _values73 = Row{ctx.get(j_2372, Value{2.0}), ctx.get(j_2372, Value{3.0})};
                Value spring_2387 = _values73[0];
                Value damping_2388 = _values73[1];
                Value retain_2389 = Value{(1.0 - (damping_2388).number())};
                if ((ratio_2364).truth()) {
                    retain_2389 = Value{std::pow((clamp_679_44(ctx, Row{retain_2389, Value{0.0}, Value{1.0}}, max_23, min_24)[0]).number(), (ratio_2364).number())};
                    damping_2388 = Value{(1.0 - (retain_2389).number())};
                    retain_2389 = Value{((retain_2389).number() * (ratio_2364).number())};
                    spring_2387 = Value{(1.0 - std::pow((clamp_679_44(ctx, Row{Value{(1.0 - (spring_2387).number())}, Value{0.0}, Value{1.0}}, max_23, min_24)[0]).number(), ((ratio_2364).number() * (ratio_2364).number())))};
                }
                Value cx_2390 = Value{((((oldX_2377).number() + ((ctx.get(k_2371, Value{"vx"})).number() * (retain_2389).number())) + (((x_2374).number() - (ctx.get(k_2371, Value{7.0})).number()) * (damping_2388).number())) + (fx_2359).number())};
                Value cy_2391 = Value{((((oldY_2378).number() + ((ctx.get(k_2371, Value{"vy"})).number() * (retain_2389).number())) + (((y_2375).number() - (ctx.get(k_2371, Value{8.0})).number()) * (damping_2388).number())) + (fy_2360).number())};
                Value cz_2392 = Value{((((oldZ_2379).number() + ((ctx.get(k_2371, Value{"vz"})).number() * (retain_2389).number())) + (((z_2376).number() - (ctx.get(k_2371, Value{9.0})).number()) * (damping_2388).number())) + (fz_2361).number())};
                const auto _values74 = Row{x_2374, y_2375, z_2376};
                Value gx_2393 = _values74[0];
                Value gy_2394 = _values74[1];
                Value gz_2395 = _values74[2];
                Value turned_2396 = ([&] { const Value _operand75 = bend_2362; return _operand75.truth() ? Value{(Value{2.0} < n_2370)} : _operand75; }());
                if ((bend_2362).truth()) {
                    if ((turned_2396).truth()) {
                        {
                            const auto _values76 = rotateBy_540_27(ctx, Row{qi_2366, qj_2367, qk_2368, qw_2369, ux_2381, uy_2382, uz_2383});
                            dz_2386 = _values76[2];
                            dy_2385 = _values76[1];
                            dx_2384 = _values76[0];
                        }
                    }
                    gx_2393 = Value{((((oldPx_2355).number() + (rx_2344).number()) - (rootOldX_2348).number()) + ((dx_2384).number() * (length_2380).number()))};
                    gy_2394 = Value{((((oldPy_2356).number() + (ry_2345).number()) - (rootOldY_2349).number()) + ((dy_2385).number() * (length_2380).number()))};
                    gz_2395 = Value{((((oldPz_2357).number() + (rz_2346).number()) - (rootOldZ_2350).number()) + ((dz_2386).number() * (length_2380).number()))};
                }
                const auto _values77 = Row{Value{(((cx_2390).number() + (((gx_2393).number() - (cx_2390).number()) * (spring_2387).number())) - (px_2352).number())}, Value{(((cy_2391).number() + (((gy_2394).number() - (cy_2391).number()) * (spring_2387).number())) - (py_2353).number())}, Value{(((cz_2392).number() + (((gz_2395).number() - (cz_2392).number()) * (spring_2387).number())) - (pz_2354).number())}};
                Value sx_2397 = _values77[0];
                Value sy_2398 = _values77[1];
                Value sz_2399 = _values77[2];
                Value norm_2400 = Value{((((sx_2397).number() * (sx_2397).number()) + ((sy_2398).number() * (sy_2398).number())) + ((sz_2399).number() * (sz_2399).number()))};
                if ((Value{1e-14} <= norm_2400)) {
                    Value scale_2401 = Value{(1.0 / std::sqrt((norm_2400).number()))};
                    {
                        const auto _values78 = Row{Value{((sx_2397).number() * (scale_2401).number())}, Value{((sy_2398).number() * (scale_2401).number())}, Value{((sz_2399).number() * (scale_2401).number())}};
                        sz_2399 = _values78[2];
                        sy_2398 = _values78[1];
                        sx_2397 = _values78[0];
                    }
                }
                Value inside_2402 = ([&] { const Value _operand79 = ([&] { const Value _operand80 = Value{(Value{1e-14} <= norm_2400)}; return _operand80.truth() ? ctx.get(k_2371, Value{"freeDot"}) : _operand80; }()); return _operand79.truth() ? Value{(ctx.get(k_2371, Value{"freeDot"}) < Value{((((dx_2384).number() * (sx_2397).number()) + ((dy_2385).number() * (sy_2398).number())) + ((dz_2386).number() * (sz_2399).number()))})} : _operand79; }());
                if ((!((inside_2402).truth()) && (((norm_2400 < Value{1e-14}) || (ctx.get(k_2371, Value{"ax"})).truth()) || (Value{(-1.0)} < ctx.get(j_2372, Value{4.0}))))) {
                    if ((ctx.get(j_2372, Value{8.0})).truth()) {
                        {
                            const auto _values81 = Row{ctx.get(k_2371, Value{"rx"}), ctx.get(k_2371, Value{"ry"}), ctx.get(k_2371, Value{"rz"})};
                            dz_2386 = _values81[2];
                            dy_2385 = _values81[1];
                            dx_2384 = _values81[0];
                        }
                        if ((turned_2396).truth()) {
                            {
                                const auto _values82 = rotateBy_540_27(ctx, Row{qi_2366, qj_2367, qk_2368, qw_2369, dx_2384, dy_2385, dz_2386});
                                dz_2386 = _values82[2];
                                dy_2385 = _values82[1];
                                dx_2384 = _values82[0];
                            }
                        }
                    }
                    if ((norm_2400 < Value{1e-14})) {
                        {
                            const auto _values83 = Row{dx_2384, dy_2385, dz_2386};
                            sz_2399 = _values83[2];
                            sy_2398 = _values83[1];
                            sx_2397 = _values83[0];
                        }
                    }
                    if ((ctx.get(k_2371, Value{"ax"})).truth()) {
                        Value v_2403 = orientedLimit_680_45(ctx, Row{ctx.table(Row{dx_2384, dy_2385, dz_2386}), ctx.table(Row{sx_2397, sy_2398, sz_2399}), jointAxis_2598_113(ctx, Row{k_2371, k_2371, turned_2396, qi_2366, qj_2367, qk_2368, qw_2369})[0], j_2372}, atan2_2, min_24, sqrt_22, max_23)[0];
                        {
                            const auto _values84 = Row{ctx.get(v_2403, Value{1.0}), ctx.get(v_2403, Value{2.0}), ctx.get(v_2403, Value{3.0})};
                            sz_2399 = _values84[2];
                            sy_2398 = _values84[1];
                            sx_2397 = _values84[0];
                        }
                    }
                    else {
                        Value dot_2404 = Value{((((dx_2384).number() * (sx_2397).number()) + ((dy_2385).number() * (sy_2398).number())) + ((dz_2386).number() * (sz_2399).number()))};
                        if (((dot_2404 < ctx.get(j_2372, Value{4.0})) && (Value{(-1.0)} < ctx.get(j_2372, Value{4.0})))) {
                            {
                                const auto _values85 = call(ctx, { coneDirection_1620->value, Row{dx_2384, dy_2385, dz_2386, sx_2397, sy_2398, sz_2399, dot_2404, j_2372} });
                                sz_2399 = _values85[2];
                                sy_2398 = _values85[1];
                                sx_2397 = _values85[0];
                            }
                        }
                    }
                }
                {
                    const auto _values86 = Row{Value{((px_2352).number() + ((sx_2397).number() * (length_2380).number()))}, Value{((py_2353).number() + ((sy_2398).number() * (length_2380).number()))}, Value{((pz_2354).number() + ((sz_2399).number() * (length_2380).number()))}};
                    pz_2354 = _values86[2];
                    py_2353 = _values86[1];
                    px_2352 = _values86[0];
                }
                {
                    const Value _table87 = k_2371;
                    const Value _key88 = Value{"vx"};
                    const Value _table89 = k_2371;
                    const Value _key90 = Value{"vy"};
                    const Value _table91 = k_2371;
                    const Value _key92 = Value{"vz"};
                    const auto _values93 = Row{Value{((px_2352).number() - (oldX_2377).number())}, Value{((py_2353).number() - (oldY_2378).number())}, Value{((pz_2354).number() - (oldZ_2379).number())}};
                    ctx.set(_table91, _key92, _values93[2]);
                    ctx.set(_table89, _key90, _values93[1]);
                    ctx.set(_table87, _key88, _values93[0]);
                }
                if ((ratio_2364).truth()) {
                    {
                        const Value _table94 = k_2371;
                        const Value _key95 = Value{"vx"};
                        const Value _table96 = k_2371;
                        const Value _key97 = Value{"vy"};
                        const Value _table98 = k_2371;
                        const Value _key99 = Value{"vz"};
                        const auto _values100 = Row{Value{((ctx.get(k_2371, Value{"vx"})).number() / (ratio_2364).number())}, Value{((ctx.get(k_2371, Value{"vy"})).number() / (ratio_2364).number())}, Value{((ctx.get(k_2371, Value{"vz"})).number() / (ratio_2364).number())}};
                        ctx.set(_table98, _key99, _values100[2]);
                        ctx.set(_table96, _key97, _values100[1]);
                        ctx.set(_table94, _key95, _values100[0]);
                    }
                }
                if (((bend_2362).truth() && (n_2370 < last_2363))) {
                    if ((length_2380 < Value{1e-7})) {
                        {
                            const auto _values101 = Row{ux_2381, uy_2382, uz_2383};
                            sz_2399 = _values101[2];
                            sy_2398 = _values101[1];
                            sx_2397 = _values101[0];
                        }
                    }
                    {
                        const auto _values102 = swing_557_31(ctx, Row{ux_2381, uy_2382, uz_2383, sx_2397, sy_2398, sz_2399}, sqrt_22);
                        qw_2369 = _values102[3];
                        qk_2368 = _values102[2];
                        qj_2367 = _values102[1];
                        qi_2366 = _values102[0];
                    }
                }
            }
            {
                const Value _table103 = k_2371;
                const Value _key104 = Value{1.0};
                const Value _table105 = k_2371;
                const Value _key106 = Value{2.0};
                const Value _table107 = k_2371;
                const Value _key108 = Value{3.0};
                const Value _table109 = k_2371;
                const Value _key110 = Value{"fitX"};
                const Value _table111 = k_2371;
                const Value _key112 = Value{"fitY"};
                const Value _table113 = k_2371;
                const Value _key114 = Value{"fitZ"};
                const auto _values115 = Row{px_2352, py_2353, pz_2354, px_2352, py_2353, pz_2354};
                ctx.set(_table113, _key114, _values115[5]);
                ctx.set(_table111, _key112, _values115[4]);
                ctx.set(_table109, _key110, _values115[3]);
                ctx.set(_table107, _key108, _values115[2]);
                ctx.set(_table105, _key106, _values115[1]);
                ctx.set(_table103, _key104, _values115[0]);
            }
            {
                const Value _table116 = k_2371;
                const Value _key117 = Value{7.0};
                const Value _table118 = k_2371;
                const Value _key119 = Value{8.0};
                const Value _table120 = k_2371;
                const Value _key121 = Value{9.0};
                const auto _values122 = Row{x_2374, y_2375, z_2376};
                ctx.set(_table120, _key121, _values122[2]);
                ctx.set(_table118, _key119, _values122[1]);
                ctx.set(_table116, _key117, _values122[0]);
            }
            {
                const auto _values123 = Row{oldX_2377, oldY_2378, oldZ_2379};
                oldPz_2357 = _values123[2];
                oldPy_2356 = _values123[1];
                oldPx_2355 = _values123[0];
            }
            if (((garment_2339).truth() && ((Value{2.0} < n_2370) || (ctx.get(ch_2334, Value{"root_swing"})).truth()))) {
                Value parent_2405 = ctx.get(states_2335, Value{((n_2370).number() - 1.0)});
                Value actual_2406 = ([&] { const Value _operand124 = ctx.get(parent_2405, Value{"provisional"}); return !_operand124.truth() ? ctx.table() : _operand124; }());
                put(ctx, { parent_2405, Value{"provisional"}, actual_2406 });
                {
                    const Value _table125 = actual_2406;
                    const Value _key126 = Value{1.0};
                    const Value _table127 = actual_2406;
                    const Value _key128 = Value{2.0};
                    const Value _table129 = actual_2406;
                    const Value _key130 = Value{3.0};
                    const auto _values131 = Row{ctx.get(parent_2405, Value{1.0}), ctx.get(parent_2405, Value{2.0}), ctx.get(parent_2405, Value{3.0})};
                    ctx.set(_table129, _key130, _values131[2]);
                    ctx.set(_table127, _key128, _values131[1]);
                    ctx.set(_table125, _key126, _values131[0]);
                }
                const auto _values132 = Row{ctx.get(k_2371, Value{"ux"}), ctx.get(k_2371, Value{"uy"}), ctx.get(k_2371, Value{"uz"})};
                Value ax_2407 = _values132[0];
                Value ay_2408 = _values132[1];
                Value az_2409 = _values132[2];
                const auto _values133 = direction_551_30(ctx, Row{Value{((px_2352).number() - (ctx.get(parent_2405, Value{1.0})).number())}, Value{((py_2353).number() - (ctx.get(parent_2405, Value{2.0})).number())}, Value{((pz_2354).number() - (ctx.get(parent_2405, Value{3.0})).number())}, ax_2407, ay_2408, az_2409}, sqrt_22);
                Value bx_2410 = _values133[0];
                Value by_2411 = _values133[1];
                Value bz_2412 = _values133[2];
                const auto _values134 = swing_557_31(ctx, Row{ax_2407, ay_2408, az_2409, bx_2410, by_2411, bz_2412}, sqrt_22);
                Value i_2413 = _values134[0];
                Value jj_2414 = _values134[1];
                Value l_2415 = _values134[2];
                Value w_2416 = _values134[3];
                multiply_568_32(ctx, Row{actual_2406, i_2413, jj_2414, l_2415, w_2416, prevTarget_2343});
                call(ctx, { ctx.get(garment_2339, Value{"publish"}), Row{ctx.get(parent_2405, Value{"node"}), actual_2406} });
            }
            prevTarget_2343 = target_2373;
        }
    }
    if ((garment_2339).truth()) {
        call(ctx, { ctx.get(garment_2339, Value{"joint"}), Row{ctx.get(ctx.get(states_2335, last_2363), Value{"node"}), Value{true}} });
    }
    return {};
}

// IAS reference, line 3625
Row writeOverrides_3625_136(Context& ctx, const Row& args, Cell* sqrt_22) {
    Value ch_2418 = args[0];
    Value states_2419 = args[1];
    Value poses_2420 = args[2];
    Value overrides_2421 = args[3];
    Value positionsOnly_2422 = args[4];
    Value published_2423 = args[5];
    if (((positionsOnly_2422).truth() && (ctx.get(states_2419, Value{"directSnapshot"})).truth())) {
        return Row{};
    }
    Value first_2424 = ([&] { const Value _operand1 = ([&] { const Value _operand2 = ctx.get(ch_2418, Value{"root_swing"}); return _operand2.truth() ? Value{1.0} : _operand2; }()); return !_operand1.truth() ? Value{2.0} : _operand1; }());
    Value last_2425 = Value{static_cast<double>(ctx.length(states_2419))};
    if (((positionsOnly_2422).truth() && !((ctx.get(states_2419, Value{"fullPose"})).truth()))) {
        {
            double _index3 = (first_2424).number();
            const double _limit4 = (last_2425).number();
            for (; _index3 <= _limit4; ++_index3) {
                Value n_2426 = Value{_index3};
                Value k_2427 = ctx.get(states_2419, n_2426);
                Value out_2428 = ctx.get(overrides_2421, ctx.get(k_2427, Value{"node"}));
                {
                    const Value _table6 = out_2428;
                    const Value _key7 = Value{1.0};
                    const Value _table8 = out_2428;
                    const Value _key9 = Value{2.0};
                    const Value _table10 = out_2428;
                    const Value _key11 = Value{3.0};
                    const Value _table12 = out_2428;
                    const Value _key13 = Value{4.0};
                    const auto _values14 = Row{ctx.get(k_2427, Value{1.0}), ctx.get(k_2427, Value{2.0}), ctx.get(k_2427, Value{3.0}), Value{}};
                    ctx.set(_table12, _key13, _values14[3]);
                    ctx.set(_table10, _key11, _values14[2]);
                    ctx.set(_table8, _key9, _values14[1]);
                    ctx.set(_table6, _key7, _values14[0]);
                }
            }
        }
        return Row{};
    }
    poses_2420 = ([&] { const Value _operand15 = ([&] { const Value _operand16 = ctx.get(states_2419, Value{"garmentFrames"}); return !_operand16.truth() ? ctx.get(states_2419, Value{"branch"}) : _operand16; }()); return !_operand15.truth() ? poses_2420 : _operand15; }());
    Value i_2429 = Value{};
    Value j_2430 = Value{};
    Value l_2431 = Value{};
    Value w_2432 = Value{};
    {
        double _index17 = (first_2424).number();
        const double _limit18 = ((last_2425).number() - 1.0);
        for (; _index17 <= _limit18; ++_index17) {
            Value n_2433 = Value{_index17};
            const auto _values20 = Row{ctx.get(states_2419, n_2433), ctx.get(states_2419, Value{((n_2433).number() + 1.0)})};
            Value parent_2434 = _values20[0];
            Value child_2435 = _values20[1];
            Value out_2436 = ctx.get(overrides_2421, ctx.get(parent_2434, Value{"node"}));
            const auto _values21 = Row{ctx.get(parent_2434, Value{1.0}), ctx.get(parent_2434, Value{2.0}), ctx.get(parent_2434, Value{3.0})};
            Value x_2437 = _values21[0];
            Value y_2438 = _values21[1];
            Value z_2439 = _values21[2];
            {
                const Value _table22 = out_2436;
                const Value _key23 = Value{1.0};
                const Value _table24 = out_2436;
                const Value _key25 = Value{2.0};
                const Value _table26 = out_2436;
                const Value _key27 = Value{3.0};
                const auto _values28 = Row{x_2437, y_2438, z_2439};
                ctx.set(_table26, _key27, _values28[2]);
                ctx.set(_table24, _key25, _values28[1]);
                ctx.set(_table22, _key23, _values28[0]);
            }
            Value missing_2440 = ([&] { const Value _operand29 = Value{!((published_2423).truth())}; return !_operand29.truth() ? Value{!((ctx.get(published_2423, n_2433)).truth())} : _operand29; }());
            if (((missing_2440).truth() || (((n_2433 == Value{((last_2425).number() - 1.0)}) && (ctx.get(ch_2418, Value{"root_swing"})).truth()) && !((ctx.get(published_2423, last_2425)).truth())))) {
                Value f_2441 = ([&] { const Value _operand30 = ctx.get(child_2435, Value{"animation"}); return !_operand30.truth() ? child_2435 : _operand30; }());
                const auto _values31 = Row{ctx.get(f_2441, Value{"ux"}), ctx.get(f_2441, Value{"uy"}), ctx.get(f_2441, Value{"uz"})};
                Value ax_2442 = _values31[0];
                Value ay_2443 = _values31[1];
                Value az_2444 = _values31[2];
                const auto _values32 = direction_551_30(ctx, Row{Value{((ctx.get(child_2435, Value{1.0})).number() - (x_2437).number())}, Value{((ctx.get(child_2435, Value{2.0})).number() - (y_2438).number())}, Value{((ctx.get(child_2435, Value{3.0})).number() - (z_2439).number())}, ax_2442, ay_2443, az_2444}, sqrt_22);
                Value bx_2445 = _values32[0];
                Value by_2446 = _values32[1];
                Value bz_2447 = _values32[2];
                {
                    const auto _values33 = swing_557_31(ctx, Row{ax_2442, ay_2443, az_2444, bx_2445, by_2446, bz_2447}, sqrt_22);
                    w_2432 = _values33[3];
                    l_2431 = _values33[2];
                    j_2430 = _values33[1];
                    i_2429 = _values33[0];
                }
                if ((missing_2440).truth()) {
                    multiply_568_32(ctx, Row{out_2436, i_2429, j_2430, l_2431, w_2432, ctx.get(poses_2420, ctx.get(parent_2434, Value{"node"}))});
                }
            }
        }
    }
    Value tip_2448 = ctx.get(states_2419, last_2425);
    const auto _values34 = Row{ctx.get(overrides_2421, ctx.get(tip_2448, Value{"node"})), ctx.get(poses_2420, ctx.get(tip_2448, Value{"node"}))};
    Value out_2449 = _values34[0];
    Value src_2450 = _values34[1];
    {
        const Value _table35 = out_2449;
        const Value _key36 = Value{1.0};
        const Value _table37 = out_2449;
        const Value _key38 = Value{2.0};
        const Value _table39 = out_2449;
        const Value _key40 = Value{3.0};
        const auto _values41 = Row{ctx.get(tip_2448, Value{1.0}), ctx.get(tip_2448, Value{2.0}), ctx.get(tip_2448, Value{3.0})};
        ctx.set(_table39, _key40, _values41[2]);
        ctx.set(_table37, _key38, _values41[1]);
        ctx.set(_table35, _key36, _values41[0]);
    }
    if ((ctx.get(states_2419, Value{"garmentFrames"})).truth()) {
        if (((first_2424 == last_2425) || ((published_2423).truth() && (ctx.get(published_2423, Value{((last_2425).number() - 1.0)})).truth()))) {
            Value parent_2451 = ctx.get(states_2419, Value{((last_2425).number() - 1.0)});
            Value axis_2452 = ([&] { const Value _operand42 = ctx.get(tip_2448, Value{"animation"}); return !_operand42.truth() ? tip_2448 : _operand42; }());
            const auto _values43 = Row{ctx.get(axis_2452, Value{"ux"}), ctx.get(axis_2452, Value{"uy"}), ctx.get(axis_2452, Value{"uz"})};
            Value ax_2453 = _values43[0];
            Value ay_2454 = _values43[1];
            Value az_2455 = _values43[2];
            const auto _values44 = direction_551_30(ctx, Row{Value{((ctx.get(tip_2448, Value{1.0})).number() - (ctx.get(parent_2451, Value{1.0})).number())}, Value{((ctx.get(tip_2448, Value{2.0})).number() - (ctx.get(parent_2451, Value{2.0})).number())}, Value{((ctx.get(tip_2448, Value{3.0})).number() - (ctx.get(parent_2451, Value{3.0})).number())}, ax_2453, ay_2454, az_2455}, sqrt_22);
            Value bx_2456 = _values44[0];
            Value by_2457 = _values44[1];
            Value bz_2458 = _values44[2];
            {
                const auto _values45 = swing_557_31(ctx, Row{ax_2453, ay_2454, az_2455, bx_2456, by_2457, bz_2458}, sqrt_22);
                w_2432 = _values45[3];
                l_2431 = _values45[2];
                j_2430 = _values45[1];
                i_2429 = _values45[0];
            }
        }
        multiply_568_32(ctx, Row{out_2449, i_2429, j_2430, l_2431, w_2432, src_2450});
    }
    else if ((ctx.get(ch_2418, Value{"root_swing"})).truth()) {
        if ((!((published_2423).truth()) || !((ctx.get(published_2423, last_2425)).truth()))) {
            multiply_568_32(ctx, Row{out_2449, i_2429, j_2430, l_2431, w_2432, src_2450});
        }
    }
    else {
        {
            const Value _table46 = out_2449;
            const Value _key47 = Value{4.0};
            const Value _table48 = out_2449;
            const Value _key49 = Value{5.0};
            const Value _table50 = out_2449;
            const Value _key51 = Value{6.0};
            const Value _table52 = out_2449;
            const Value _key53 = Value{7.0};
            const auto _values54 = Row{ctx.get(src_2450, Value{4.0}), ctx.get(src_2450, Value{5.0}), ctx.get(src_2450, Value{6.0}), ctx.get(src_2450, Value{7.0})};
            ctx.set(_table52, _key53, _values54[3]);
            ctx.set(_table50, _key51, _values54[2]);
            ctx.set(_table48, _key49, _values54[1]);
            ctx.set(_table46, _key47, _values54[0]);
        }
    }
    return {};
}

// IAS reference, line 3673
Row tailSetup_3673_137(Context& ctx, const Row& args, Cell* abs_25) {
    Value p_2459 = args[0];
    Value selection_2460 = args[1];
    auto* movable_2461 = ctx.cell(ctx.table());
    {
        const Value _table2 = ctx.get(p_2459, Value{"activeDynamic"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __2467 = Value{_index3};
            Value bar_2468 = _entry1;
            markOwner_3677_138(ctx, Row{ctx.get(bar_2468, Value{"ownerA"}), bar_2468}, movable_2461);
            markOwner_3677_138(ctx, Row{ctx.get(bar_2468, Value{"ownerB"}), bar_2468}, movable_2461);
            {
                const Value _table5 = ctx.get(bar_2468, Value{"hits"});
                for (int _index6 = 1;; ++_index6) {
                    const Value _entry4 = ctx.get(_table5, Value{_index6});
                    if (_entry4.isNil()) break;
                    Value __2469 = Value{_index6};
                    Value node_2470 = _entry4;
                    Value chain_2471 = ctx.get(ctx.get(node_2470, Value{"state"}), Value{"dynamicChain"});
                    if ((Value{(static_cast<double>(ctx.length(chain_2471)) - 2.0)} <= ctx.get(ctx.get(node_2470, Value{"state"}), Value{"dynamicIndex"}))) {
                        put(ctx, { movable_2461->value, chain_2471, Value{true} });
                    }
                }
            }
        }
    }
    Value sites_2472 = ctx.table();
    Value selected_2473 = ctx.table();
    Value affected_2474 = ctx.table();
    Value attachment_2475 = ctx.table();
    {
        const Value _table8 = ctx.get(p_2459, Value{"order"});
        for (int _index9 = 1;; ++_index9) {
            const Value _entry7 = ctx.get(_table8, Value{_index9});
            if (_entry7.isNil()) break;
            Value __2476 = Value{_index9};
            Value ch_2477 = _entry7;
            if ((ctx.get(ch_2477, Value{"attach"})).truth()) {
                put(ctx, { attachment_2475, ctx.get(ch_2477, Value{"attach"}), Value{true} });
            }
        }
    }
    {
        const Value _table11 = selection_2460;
        for (int _index12 = 1;; ++_index12) {
            const Value _entry10 = ctx.get(_table11, Value{_index12});
            if (_entry10.isNil()) break;
            Value __2478 = Value{_index12};
            Value index_2479 = _entry10;
            const auto _values13 = Row{ctx.get(ctx.get(ctx.get(p_2459, Value{"def"}), Value{"chains"}), index_2479), ctx.get(ctx.get(p_2459, Value{"authoredChains"}), index_2479)};
            Value ch_2480 = _values13[0];
            Value ss_2481 = _values13[1];
            if ((((ctx.get(movable_2461->value, ss_2481)).truth() && !((ctx.get(selected_2473, ss_2481)).truth())) && (Value{3.0} <= Value{static_cast<double>(ctx.length(ss_2481))}))) {
                Value n_2482 = Value{static_cast<double>(ctx.length(ss_2481))};
                if ((((((((ctx.get(ctx.get(ctx.get(ch_2480, Value{"j"}), n_2482), Value{4.0}) <= Value{(-1.0)}) && (ctx.get(ctx.get(ctx.get(ch_2480, Value{"j"}), Value{((n_2482).number() - 1.0)}), Value{4.0}) <= Value{(-1.0)})) && !((ctx.get(ctx.get(ctx.get(ch_2480, Value{"j"}), n_2482), Value{11.0})).truth())) && !((ctx.get(ctx.get(ctx.get(ch_2480, Value{"j"}), Value{((n_2482).number() - 1.0)}), Value{11.0})).truth())) && !((ctx.get(attachment_2475, ctx.get(ctx.get(ss_2481, n_2482), Value{"node"}))).truth())) && !((ctx.get(attachment_2475, ctx.get(ctx.get(ss_2481, Value{((n_2482).number() - 1.0)}), Value{"node"}))).truth())) && !((ctx.get(attachment_2475, ctx.get(ctx.get(ss_2481, Value{((n_2482).number() - 2.0)}), Value{"node"}))).truth()))) {
                    Value site_2483 = ([&] { auto _table14 = ctx.table(); put(ctx, { _table14, Value{"states"}, ss_2481 }); put(ctx, { _table14, Value{"ch"}, ch_2480 }); put(ctx, { _table14, Value{"a"}, ctx.get(ss_2481, Value{((n_2482).number() - 2.0)}) }); put(ctx, { _table14, Value{"b"}, ctx.get(ss_2481, Value{((n_2482).number() - 1.0)}) }); put(ctx, { _table14, Value{"c"}, ctx.get(ss_2481, n_2482) }); put(ctx, { _table14, Value{"oldB"}, ctx.table() }); put(ctx, { _table14, Value{"oldC"}, ctx.table() }); return _table14; }());
                    put(ctx, { sites_2472, Value{(static_cast<double>(ctx.length(sites_2472)) + 1.0)}, site_2483 });
                    put(ctx, { selected_2473, ss_2481, site_2483 });
                    {
                        const Value _table15 = affected_2474;
                        const Value _key16 = ctx.get(site_2483, Value{"a"});
                        const Value _table17 = affected_2474;
                        const Value _key18 = ctx.get(site_2483, Value{"b"});
                        const Value _table19 = affected_2474;
                        const Value _key20 = ctx.get(site_2483, Value{"c"});
                        const auto _values21 = Row{Value{true}, Value{true}, Value{true}};
                        ctx.set(_table19, _key20, _values21[2]);
                        ctx.set(_table17, _key18, _values21[1]);
                        ctx.set(_table15, _key16, _values21[0]);
                    }
                }
            }
        }
    }
    if ((Value{static_cast<double>(ctx.length(sites_2472))} == Value{0.0})) {
        return Row{};
    }
    Value checks_2484 = ctx.table();
    {
        const Value _table23 = sites_2472;
        for (int _index24 = 1;; ++_index24) {
            const Value _entry22 = ctx.get(_table23, Value{_index24});
            if (_entry22.isNil()) break;
            Value __2485 = Value{_index24};
            Value site_2486 = _entry22;
            Value masks_2487 = ctx.table();
            {
                const Value _table26 = ctx.get(ctx.get(site_2486, Value{"states"}), Value{"groups"});
                for (int _index27 = 1;; ++_index27) {
                    const Value _entry25 = ctx.get(_table26, Value{_index27});
                    if (_entry25.isNil()) break;
                    Value __2488 = Value{_index27};
                    Value group_2489 = _entry25;
                    {
                        const Value _table29 = group_2489;
                        for (int _index30 = 1;; ++_index30) {
                            const Value _entry28 = ctx.get(_table29, Value{_index30});
                            if (_entry28.isNil()) break;
                            Value __2490 = Value{_index30};
                            Value signed_2491 = _entry28;
                            Value i_2492 = Value{std::abs((signed_2491).number())};
                            if ((Value{(static_cast<double>(ctx.length(ctx.get(site_2486, Value{"states"}))) - 1.0)} <= i_2492)) {
                                Value bodies_2493 = ctx.get(masks_2487, signed_2491);
                                if (!((bodies_2493).truth())) {
                                    bodies_2493 = ctx.table();
                                    put(ctx, { masks_2487, signed_2491, bodies_2493 });
                                    const auto _values31 = Row{ctx.get(ctx.get(site_2486, Value{"states"}), ([&] { const Value _operand32 = ([&] { const Value _operand33 = Value{(Value{0.0} < signed_2491)}; return _operand33.truth() ? Value{((i_2492).number() - 1.0)} : _operand33; }()); return !_operand32.truth() ? i_2492 : _operand32; }())), ctx.get(ctx.get(site_2486, Value{"states"}), i_2492)};
                                    Value a_2494 = _values31[0];
                                    Value b_2495 = _values31[1];
                                    put(ctx, { checks_2484, Value{(static_cast<double>(ctx.length(checks_2484)) + 1.0)}, ([&] { auto _table34 = ctx.table(); put(ctx, { _table34, Value{"newA"}, a_2494 }); put(ctx, { _table34, Value{"newB"}, b_2495 }); put(ctx, { _table34, Value{"bodies"}, bodies_2493 }); put(ctx, { _table34, Value{"ra"}, ctx.get(a_2494, Value{"r"}) }); put(ctx, { _table34, Value{"rb"}, ctx.get(b_2495, Value{"r"}) }); put(ctx, { _table34, Value{"oldA"}, ctx.table() }); put(ctx, { _table34, Value{"oldB"}, ctx.table() }); put(ctx, { _table34, Value{"gaps"}, ctx.table() }); return _table34; }()) });
                                }
                                put(ctx, { bodies_2493, Value{(static_cast<double>(ctx.length(bodies_2493)) + 1.0)}, ctx.get(group_2489, Value{"collider"}) });
                            }
                        }
                    }
                }
            }
        }
    }
    const auto _values35 = Row{ctx.table(), ctx.table()};
    Value particles_2496 = _values35[0];
    Value moving_2497 = _values35[1];
    {
        const Value _table37 = ctx.get(p_2459, Value{"dynamic"});
        for (int _index38 = 1;; ++_index38) {
            const Value _entry36 = ctx.get(_table37, Value{_index38});
            if (_entry36.isNil()) break;
            Value __2498 = Value{_index38};
            Value bar_2499 = _entry36;
            Value attached_2500 = ([&] { const Value _operand39 = ctx.get(affected_2474, ctx.get(bar_2499, Value{"ownerA"})); return !_operand39.truth() ? ctx.get(affected_2474, ctx.get(bar_2499, Value{"ownerB"})) : _operand39; }());
            Value pair_2501 = Value{};
            if (((attached_2500).truth() && ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(bar_2499, Value{"bodies"})))}) || (Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(bar_2499, Value{"hits"})))})))) {
                if (((ctx.get(ctx.get(bar_2499, Value{"shape"}), Value{10.0}) == Value{2.0}) || (ctx.get(ctx.get(bar_2499, Value{"shape"}), Value{11.0})).truth())) {
                    return Row{};
                }
                pair_2501 = ([&] { auto _table40 = ctx.table(); put(ctx, { _table40, Value{"bar"}, bar_2499 }); put(ctx, { _table40, Value{"oldA"}, ctx.get(bar_2499, Value{"lastA"}) }); put(ctx, { _table40, Value{"oldB"}, ctx.get(bar_2499, Value{"lastB"}) }); put(ctx, { _table40, Value{"newA"}, ctx.table() }); put(ctx, { _table40, Value{"newB"}, ctx.table() }); return _table40; }());
                put(ctx, { moving_2497, Value{(static_cast<double>(ctx.length(moving_2497)) + 1.0)}, pair_2501 });
                if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(bar_2499, Value{"bodies"})))})) {
                    {
                        const Value _table41 = pair_2501;
                        const Value _key42 = Value{"bodies"};
                        const Value _table43 = pair_2501;
                        const Value _key44 = Value{"ra"};
                        const Value _table45 = pair_2501;
                        const Value _key46 = Value{"rb"};
                        const Value _table47 = pair_2501;
                        const Value _key48 = Value{"gaps"};
                        const auto _values49 = Row{ctx.get(bar_2499, Value{"bodies"}), ctx.get(ctx.get(bar_2499, Value{"shape"}), Value{9.0}), ctx.get(ctx.get(bar_2499, Value{"shape"}), Value{9.0}), ctx.table()};
                        ctx.set(_table47, _key48, _values49[3]);
                        ctx.set(_table45, _key46, _values49[2]);
                        ctx.set(_table43, _key44, _values49[1]);
                        ctx.set(_table41, _key42, _values49[0]);
                    }
                    put(ctx, { checks_2484, Value{(static_cast<double>(ctx.length(checks_2484)) + 1.0)}, pair_2501 });
                }
            }
            Value needsFrame_2502 = ([&] { const Value _operand50 = attached_2500; return _operand50.truth() ? Value{(Value{static_cast<double>(ctx.length(ctx.get(bar_2499, Value{"bodies"})))} == Value{0.0})} : _operand50; }());
            {
                const Value _table52 = ctx.get(bar_2499, Value{"hits"});
                for (int _index53 = 1;; ++_index53) {
                    const Value _entry51 = ctx.get(_table52, Value{_index53});
                    if (_entry51.isNil()) break;
                    Value __2503 = Value{_index53};
                    Value node_2504 = _entry51;
                    if (((attached_2500).truth() || (ctx.get(affected_2474, ctx.get(node_2504, Value{"state"}))).truth())) {
                        if (((ctx.get(ctx.get(bar_2499, Value{"shape"}), Value{10.0}) == Value{2.0}) || (ctx.get(ctx.get(bar_2499, Value{"shape"}), Value{11.0})).truth())) {
                            return Row{};
                        }
                        const auto _values54 = Row{ctx.get(bar_2499, Value{"lastA"}), ctx.get(bar_2499, Value{"lastB"})};
                        Value a_2505 = _values54[0];
                        Value b_2506 = _values54[1];
                        if ((pair_2501).truth()) {
                            {
                                const auto _values55 = Row{ctx.get(pair_2501, Value{"newA"}), ctx.get(pair_2501, Value{"newB"})};
                                b_2506 = _values55[1];
                                a_2505 = _values55[0];
                            }
                        }
                        put(ctx, { particles_2496, Value{(static_cast<double>(ctx.length(particles_2496)) + 1.0)}, ([&] { auto _table56 = ctx.table(); put(ctx, { _table56, Value{"bar"}, bar_2499 }); put(ctx, { _table56, Value{"target"}, ctx.get(node_2504, Value{"state"}) }); put(ctx, { _table56, Value{"radius"}, Value{((ctx.get(ctx.get(bar_2499, Value{"shape"}), Value{9.0})).number() + (ctx.get(node_2504, Value{"radius"})).number())} }); put(ctx, { _table56, Value{"oldA"}, ctx.get(bar_2499, Value{"lastA"}) }); put(ctx, { _table56, Value{"oldB"}, ctx.get(bar_2499, Value{"lastB"}) }); put(ctx, { _table56, Value{"oldTarget"}, ctx.table() }); put(ctx, { _table56, Value{"newA"}, a_2505 }); put(ctx, { _table56, Value{"newB"}, b_2506 }); put(ctx, { _table56, Value{"needsFrame"}, needsFrame_2502 }); return _table56; }()) });
                        needsFrame_2502 = Value{false};
                    }
                }
            }
        }
    }
    {
        const Value _table58 = checks_2484;
        for (int _index59 = 1;; ++_index59) {
            const Value _entry57 = ctx.get(_table58, Value{_index59});
            if (_entry57.isNil()) break;
            Value __2507 = Value{_index59};
            Value item_2508 = _entry57;
            {
                const Value _table61 = ctx.get(item_2508, Value{"bodies"});
                for (int _index62 = 1;; ++_index62) {
                    const Value _entry60 = ctx.get(_table61, Value{_index62});
                    if (_entry60.isNil()) break;
                    Value __2509 = Value{_index62};
                    Value id_2510 = _entry60;
                    Value shape_2511 = ctx.get(ctx.get(ctx.get(p_2459, Value{"def"}), Value{"cols"}), id_2510);
                    if (((ctx.get(shape_2511, Value{10.0}) == Value{2.0}) || (ctx.get(shape_2511, Value{11.0})).truth())) {
                        return Row{};
                    }
                }
            }
        }
    }
    {
        const Value _table64 = sites_2472;
        for (int _index65 = 1;; ++_index65) {
            const Value _entry63 = ctx.get(_table64, Value{_index65});
            if (_entry63.isNil()) break;
            Value __2512 = Value{_index65};
            Value site_2513 = _entry63;
            put(ctx, { ctx.get(site_2513, Value{"states"}), Value{"tailSite"}, site_2513 });
        }
    }
    if ((ctx.get(p_2459, Value{"dynamicOnly"})).truth()) {
        {
            const Value _table67 = ctx.get(p_2459, Value{"dynamic"});
            for (int _index68 = 1;; ++_index68) {
                const Value _entry66 = ctx.get(_table67, Value{_index68});
                if (_entry66.isNil()) break;
                Value __2514 = Value{_index68};
                Value bar_2515 = _entry66;
                Value target_2516 = ([&] { const Value _operand69 = Value{(Value{static_cast<double>(ctx.length(ctx.get(bar_2515, Value{"bodies"})))} == Value{1.0})}; return _operand69.truth() ? ctx.get(ctx.get(ctx.get(p_2459, Value{"def"}), Value{"cols"}), ctx.get(ctx.get(bar_2515, Value{"bodies"}), Value{1.0})) : _operand69; }());
                Value owner_2517 = ([&] { const Value _operand70 = ctx.get(selected_2473, ctx.get(ctx.get(bar_2515, Value{"ownerA"}), Value{"dynamicChain"})); return !_operand70.truth() ? ctx.get(selected_2473, ctx.get(ctx.get(bar_2515, Value{"ownerB"}), Value{"dynamicChain"})) : _operand70; }());
                put(ctx, { bar_2515, Value{"relax"}, ([&] { const Value _operand71 = ([&] { const Value _operand72 = ([&] { const Value _operand73 = ([&] { const Value _operand74 = ([&] { const Value _operand75 = ([&] { const Value _operand76 = ([&] { const Value _operand77 = owner_2517; return _operand77.truth() ? Value{(ctx.get(ctx.get(bar_2515, Value{"shape"}), Value{10.0}) == Value{1.0})} : _operand77; }()); return _operand76.truth() ? Value{!((ctx.get(bar_2515, Value{"atJoints"})).truth())} : _operand76; }()); return _operand75.truth() ? Value{(ctx.get(bar_2515, Value{"ownerA"}) != ctx.get(bar_2515, Value{"ownerB"}))} : _operand75; }()); return _operand74.truth() ? Value{(Value{static_cast<double>(ctx.length(ctx.get(bar_2515, Value{"hits"})))} == Value{0.0})} : _operand74; }()); return _operand73.truth() ? target_2516 : _operand73; }()); return _operand72.truth() ? Value{(ctx.get(target_2516, Value{10.0}) != Value{2.0})} : _operand72; }()); return _operand71.truth() ? Value{!((ctx.get(target_2516, Value{11.0})).truth())} : _operand71; }()) });
            }
        }
    }
    return Row{([&] { auto _table78 = ctx.table(); put(ctx, { _table78, Value{"sites"}, sites_2472 }); put(ctx, { _table78, Value{"checks"}, checks_2484 }); put(ctx, { _table78, Value{"particles"}, particles_2496 }); put(ctx, { _table78, Value{"moving"}, moving_2497 }); return _table78; }())};
}

// IAS reference, line 3677
Row markOwner_3677_138(Context& ctx, const Row& args, Cell* movable_2461) {
    Value state_2463 = args[0];
    Value bar_2464 = args[1];
    if ((ctx.get(state_2463, Value{"pinned"})).truth()) {
        return Row{};
    }
    Value chain_2465 = ctx.get(state_2463, Value{"dynamicChain"});
    Value crosses_2466 = Value{(ctx.get(ctx.get(bar_2464, Value{"ownerA"}), Value{"dynamicChain"}) != ctx.get(ctx.get(bar_2464, Value{"ownerB"}), Value{"dynamicChain"}))};
    if (((Value{(static_cast<double>(ctx.length(chain_2465)) - 2.0)} <= ctx.get(state_2463, Value{"dynamicIndex"})) || ((crosses_2466).truth() && ((Value{0.0} < ([&] { const Value _operand1 = ctx.get(chain_2465, Value{"dynamicFollow"}); return !_operand1.truth() ? Value{0.0} : _operand1; }())) || ((ctx.get(bar_2464, Value{"atJoints"})).truth() && (Value{2.0} < ctx.get(state_2463, Value{"dynamicIndex"}))))))) {
        put(ctx, { movable_2461->value, chain_2465, Value{true} });
    }
    return {};
}

// IAS reference, line 3778
Row tailCopy_3778_139(Context& ctx, const Row& args) {
    Value out_2519 = args[0];
    Value v_2520 = args[1];
    {
        const Value _table1 = out_2519;
        const Value _key2 = Value{1.0};
        const Value _table3 = out_2519;
        const Value _key4 = Value{2.0};
        const Value _table5 = out_2519;
        const Value _key6 = Value{3.0};
        const auto _values7 = Row{ctx.get(v_2520, Value{1.0}), ctx.get(v_2520, Value{2.0}), ctx.get(v_2520, Value{3.0})};
        ctx.set(_table5, _key6, _values7[2]);
        ctx.set(_table3, _key4, _values7[1]);
        ctx.set(_table1, _key2, _values7[0]);
    }
    return {};
}

// IAS reference, line 3781
Row tailTrial_3781_140(Context& ctx, const Row& args, Cell* sqrt_22, Cell* max_23, Cell* abs_25, Cell* min_24) {
    Value site_2522 = args[0];
    Value goal_2523 = args[1];
    Value f_2524 = args[2];
    const auto _values1 = Row{ctx.get(site_2522, Value{"a"}), ctx.get(site_2522, Value{"b"}), ctx.get(site_2522, Value{"c"})};
    Value a_2525 = _values1[0];
    Value b_2526 = _values1[1];
    Value c_2527 = _values1[2];
    const auto _values2 = Row{ctx.get(site_2522, Value{"oldB"}), ctx.get(site_2522, Value{"oldC"})};
    Value ob_2528 = _values2[0];
    Value oc_2529 = _values2[1];
    const auto _values3 = Row{ctx.get(([&] { const Value _operand4 = ctx.get(b_2526, Value{"animation"}); return !_operand4.truth() ? b_2526 : _operand4; }()), Value{"length"}), ctx.get(([&] { const Value _operand5 = ctx.get(c_2527, Value{"animation"}); return !_operand5.truth() ? c_2527 : _operand5; }()), Value{"length"})};
    Value l1_2530 = _values3[0];
    Value l2_2531 = _values3[1];
    if ((!((l1_2530).truth()) || !((l2_2531).truth()))) {
        return Row{Value{false}};
    }
    const auto _values6 = Row{Value{(((ctx.get(oc_2529, Value{1.0})).number() + (((ctx.get(goal_2523, Value{1.0})).number() - (ctx.get(oc_2529, Value{1.0})).number()) * (f_2524).number())) - (ctx.get(a_2525, Value{1.0})).number())}, Value{(((ctx.get(oc_2529, Value{2.0})).number() + (((ctx.get(goal_2523, Value{2.0})).number() - (ctx.get(oc_2529, Value{2.0})).number()) * (f_2524).number())) - (ctx.get(a_2525, Value{2.0})).number())}, Value{(((ctx.get(oc_2529, Value{3.0})).number() + (((ctx.get(goal_2523, Value{3.0})).number() - (ctx.get(oc_2529, Value{3.0})).number()) * (f_2524).number())) - (ctx.get(a_2525, Value{3.0})).number())}};
    Value dx_2532 = _values6[0];
    Value dy_2533 = _values6[1];
    Value dz_2534 = _values6[2];
    Value d_2535 = Value{std::sqrt(((((dx_2532).number() * (dx_2532).number()) + ((dy_2533).number() * (dy_2533).number())) + ((dz_2534).number() * (dz_2534).number())))};
    if ((((d_2535 < Value{1e-7}) || (l1_2530 < Value{1e-7})) || (l2_2531 < Value{1e-7}))) {
        return Row{Value{false}};
    }
    {
        const auto _values7 = Row{Value{((dx_2532).number() / (d_2535).number())}, Value{((dy_2533).number() / (d_2535).number())}, Value{((dz_2534).number() / (d_2535).number())}};
        dz_2534 = _values7[2];
        dy_2533 = _values7[1];
        dx_2532 = _values7[0];
    }
    d_2535 = Value{std::max(1e-7, std::max(std::abs(((l1_2530).number() - (l2_2531).number())), std::min(((l1_2530).number() + (l2_2531).number()), (d_2535).number())))};
    Value h_2536 = Value{std::min((l1_2530).number(), std::max((-(l1_2530).number()), (((((l1_2530).number() * (l1_2530).number()) - ((l2_2531).number() * (l2_2531).number())) + ((d_2535).number() * (d_2535).number())) / (2.0 * (d_2535).number()))))};
    Value radius_2537 = Value{std::sqrt(std::max(0.0, (((l1_2530).number() * (l1_2530).number()) - ((h_2536).number() * (h_2536).number()))))};
    const auto _values8 = Row{Value{((ctx.get(ob_2528, Value{1.0})).number() - (ctx.get(a_2525, Value{1.0})).number())}, Value{((ctx.get(ob_2528, Value{2.0})).number() - (ctx.get(a_2525, Value{2.0})).number())}, Value{((ctx.get(ob_2528, Value{3.0})).number() - (ctx.get(a_2525, Value{3.0})).number())}};
    Value x_2538 = _values8[0];
    Value y_2539 = _values8[1];
    Value z_2540 = _values8[2];
    Value along_2541 = Value{((((x_2538).number() * (dx_2532).number()) + ((y_2539).number() * (dy_2533).number())) + ((z_2540).number() * (dz_2534).number()))};
    {
        const auto _values9 = Row{Value{((x_2538).number() - ((along_2541).number() * (dx_2532).number()))}, Value{((y_2539).number() - ((along_2541).number() * (dy_2533).number()))}, Value{((z_2540).number() - ((along_2541).number() * (dz_2534).number()))}};
        z_2540 = _values9[2];
        y_2539 = _values9[1];
        x_2538 = _values9[0];
    }
    Value norm_2542 = Value{std::sqrt(((((x_2538).number() * (x_2538).number()) + ((y_2539).number() * (y_2539).number())) + ((z_2540).number() * (z_2540).number())))};
    if ((norm_2542 < Value{1e-9})) {
        if ((Value{std::abs((dx_2532).number())} < Value{.8})) {
            {
                const auto _values10 = Row{Value{0.0}, dz_2534, Value{(-(dy_2533).number())}};
                z_2540 = _values10[2];
                y_2539 = _values10[1];
                x_2538 = _values10[0];
            }
        }
        else {
            {
                const auto _values11 = Row{Value{(-(dz_2534).number())}, Value{0.0}, dx_2532};
                z_2540 = _values11[2];
                y_2539 = _values11[1];
                x_2538 = _values11[0];
            }
        }
        norm_2542 = Value{std::sqrt(((((x_2538).number() * (x_2538).number()) + ((y_2539).number() * (y_2539).number())) + ((z_2540).number() * (z_2540).number())))};
    }
    Value k_2543 = Value{((radius_2537).number() / (norm_2542).number())};
    {
        const Value _table12 = b_2526;
        const Value _key13 = Value{1.0};
        const Value _table14 = b_2526;
        const Value _key15 = Value{2.0};
        const Value _table16 = b_2526;
        const Value _key17 = Value{3.0};
        const auto _values18 = Row{Value{(((ctx.get(a_2525, Value{1.0})).number() + ((h_2536).number() * (dx_2532).number())) + ((k_2543).number() * (x_2538).number()))}, Value{(((ctx.get(a_2525, Value{2.0})).number() + ((h_2536).number() * (dy_2533).number())) + ((k_2543).number() * (y_2539).number()))}, Value{(((ctx.get(a_2525, Value{3.0})).number() + ((h_2536).number() * (dz_2534).number())) + ((k_2543).number() * (z_2540).number()))}};
        ctx.set(_table16, _key17, _values18[2]);
        ctx.set(_table14, _key15, _values18[1]);
        ctx.set(_table12, _key13, _values18[0]);
    }
    {
        const Value _table19 = c_2527;
        const Value _key20 = Value{1.0};
        const Value _table21 = c_2527;
        const Value _key22 = Value{2.0};
        const Value _table23 = c_2527;
        const Value _key24 = Value{3.0};
        const auto _values25 = Row{Value{((ctx.get(a_2525, Value{1.0})).number() + ((d_2535).number() * (dx_2532).number()))}, Value{((ctx.get(a_2525, Value{2.0})).number() + ((d_2535).number() * (dy_2533).number()))}, Value{((ctx.get(a_2525, Value{3.0})).number() + ((d_2535).number() * (dz_2534).number()))}};
        ctx.set(_table23, _key24, _values25[2]);
        ctx.set(_table21, _key22, _values25[1]);
        ctx.set(_table19, _key20, _values25[0]);
    }
    return Row{Value{true}};
}

// IAS reference, line 3806
Row validTail_3806_141(Context& ctx, const Row& args, Cell* dynamicEndpoints_1040, Cell* max_23, Cell* min_24, Cell* Contacts_431) {
    Value p_2545 = args[0];
    Value items_2546 = args[1];
    Value over_2547 = args[2];
    Value pad_2548 = args[3];
    {
        const Value _table2 = items_2546;
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value index_2549 = Value{_index3};
            Value v_2550 = _entry1;
            const auto _values4 = Row{ctx.get(v_2550, Value{"newA"}), ctx.get(v_2550, Value{"newB"})};
            Value a_2551 = _values4[0];
            Value b_2552 = _values4[1];
            if ((ctx.get(v_2550, Value{"bar"})).truth()) {
                call(ctx, { dynamicEndpoints_1040->value, Row{ctx.get(v_2550, Value{"bar"}), over_2547, a_2551, b_2552} });
            }
            const auto _values5 = Row{ctx.get(ctx.get(v_2550, Value{"oldA"}), Value{1.0}), ctx.get(ctx.get(v_2550, Value{"oldA"}), Value{2.0}), ctx.get(ctx.get(v_2550, Value{"oldA"}), Value{3.0})};
            Value ax_2553 = _values5[0];
            Value ay_2554 = _values5[1];
            Value az_2555 = _values5[2];
            const auto _values6 = Row{ctx.get(ctx.get(v_2550, Value{"oldB"}), Value{1.0}), ctx.get(ctx.get(v_2550, Value{"oldB"}), Value{2.0}), ctx.get(ctx.get(v_2550, Value{"oldB"}), Value{3.0})};
            Value bx_2556 = _values6[0];
            Value by_2557 = _values6[1];
            Value bz_2558 = _values6[2];
            Value r_2559 = Value{(std::max((ctx.get(v_2550, Value{"ra"})).number(), (ctx.get(v_2550, Value{"rb"})).number()) + (pad_2548).number())};
            const auto _values7 = Row{Value{((call(ctx, { min_24->value, Row{az_2555, bz_2558, ctx.get(a_2551, Value{3.0}), ctx.get(b_2552, Value{3.0})} })[0]).number() - (r_2559).number())}, Value{((call(ctx, { max_23->value, Row{az_2555, bz_2558, ctx.get(a_2551, Value{3.0}), ctx.get(b_2552, Value{3.0})} })[0]).number() + (r_2559).number())}};
            Value lz_2560 = _values7[0];
            Value hz_2561 = _values7[1];
            const auto _values8 = Row{Value{((call(ctx, { min_24->value, Row{ax_2553, bx_2556, ctx.get(a_2551, Value{1.0}), ctx.get(b_2552, Value{1.0})} })[0]).number() - (r_2559).number())}, Value{((call(ctx, { max_23->value, Row{ax_2553, bx_2556, ctx.get(a_2551, Value{1.0}), ctx.get(b_2552, Value{1.0})} })[0]).number() + (r_2559).number())}};
            Value lx_2562 = _values8[0];
            Value hx_2563 = _values8[1];
            const auto _values9 = Row{Value{((call(ctx, { min_24->value, Row{ay_2554, by_2557, ctx.get(a_2551, Value{2.0}), ctx.get(b_2552, Value{2.0})} })[0]).number() - (r_2559).number())}, Value{((call(ctx, { max_23->value, Row{ay_2554, by_2557, ctx.get(a_2551, Value{2.0}), ctx.get(b_2552, Value{2.0})} })[0]).number() + (r_2559).number())}};
            Value ly_2564 = _values9[0];
            Value hy_2565 = _values9[1];
            {
                const Value _table11 = ctx.get(v_2550, Value{"bodies"});
                for (int _index12 = 1;; ++_index12) {
                    const Value _entry10 = ctx.get(_table11, Value{_index12});
                    if (_entry10.isNil()) break;
                    Value __2566 = Value{_index12};
                    Value id_2567 = _entry10;
                    Value col_2568 = ctx.get(ctx.get(p_2545, Value{"cols"}), id_2567);
                    Value box_2569 = ctx.get(col_2568, Value{"box"});
                    if (((((((lz_2560 <= ctx.get(box_2569, Value{6.0})) && (ctx.get(box_2569, Value{3.0}) <= hz_2561)) && (lx_2562 <= ctx.get(box_2569, Value{4.0}))) && (ctx.get(box_2569, Value{1.0}) <= hx_2563)) && (ly_2564 <= ctx.get(box_2569, Value{5.0}))) && (ctx.get(box_2569, Value{2.0}) <= hy_2565))) {
                        Value old_2570 = ctx.get(ctx.get(v_2550, Value{"gaps"}), id_2567);
                        if (!((old_2570).truth())) {
                            const auto _values13 = call(ctx, { ctx.get(Contacts_431->value, Value{"closest"}), Row{ctx.get(v_2550, Value{"oldA"}), ctx.get(v_2550, Value{"oldB"}), col_2568, ctx.get(v_2550, Value{"ra"}), ctx.get(v_2550, Value{"rb"})} });
                            Value __2571 = _values13[0];
                            Value __2572 = _values13[1];
                            Value __2573 = _values13[2];
                            Value __2574 = _values13[3];
                            Value __2575 = _values13[4];
                            Value gap_2576 = _values13[5];
                            old_2570 = Value{std::min((pad_2548).number(), (gap_2576).number())};
                            put(ctx, { ctx.get(v_2550, Value{"gaps"}), id_2567, old_2570 });
                        }
                        const auto _values14 = call(ctx, { ctx.get(Contacts_431->value, Value{"closest"}), Row{a_2551, b_2552, col_2568, ctx.get(v_2550, Value{"ra"}), ctx.get(v_2550, Value{"rb"})} });
                        Value __2577 = _values14[0];
                        Value __2578 = _values14[1];
                        Value x_2579 = _values14[2];
                        Value y_2580 = _values14[3];
                        Value z_2581 = _values14[4];
                        Value gap_2582 = _values14[5];
                        if (((gap_2582 < Value{((old_2570).number() - 1e-7)}) || (call(ctx, { ctx.get(Contacts_431->value, Value{"support"}), Row{ctx.get(v_2550, Value{"oldA"}), ctx.get(v_2550, Value{"oldB"}), col_2568, ctx.get(v_2550, Value{"ra"}), ctx.get(v_2550, Value{"rb"}), x_2579, y_2580, z_2581} })[0] < Value{((old_2570).number() - 1e-7)}))) {
                            {
                                const Value _table15 = items_2546;
                                const Value _key16 = Value{1.0};
                                const Value _table17 = items_2546;
                                const Value _key18 = index_2549;
                                const auto _values19 = Row{v_2550, ctx.get(items_2546, Value{1.0})};
                                ctx.set(_table17, _key18, _values19[1]);
                                ctx.set(_table15, _key16, _values19[0]);
                            }
                            return Row{Value{false}};
                        }
                    }
                }
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 3838
Row tailParticleGap_3838_142(Context& ctx, const Row& args, Cell* min_24, Cell* max_23, Cell* sqrt_22) {
    Value a_2584 = args[0];
    Value b_2585 = args[1];
    Value s_2586 = args[2];
    Value r_2587 = args[3];
    const auto _values1 = Row{Value{((ctx.get(b_2585, Value{1.0})).number() - (ctx.get(a_2584, Value{1.0})).number())}, Value{((ctx.get(b_2585, Value{2.0})).number() - (ctx.get(a_2584, Value{2.0})).number())}, Value{((ctx.get(b_2585, Value{3.0})).number() - (ctx.get(a_2584, Value{3.0})).number())}};
    Value dx_2588 = _values1[0];
    Value dy_2589 = _values1[1];
    Value dz_2590 = _values1[2];
    const auto _values2 = Row{Value{((ctx.get(s_2586, Value{1.0})).number() - (ctx.get(a_2584, Value{1.0})).number())}, Value{((ctx.get(s_2586, Value{2.0})).number() - (ctx.get(a_2584, Value{2.0})).number())}, Value{((ctx.get(s_2586, Value{3.0})).number() - (ctx.get(a_2584, Value{3.0})).number())}};
    Value x_2591 = _values2[0];
    Value y_2592 = _values2[1];
    Value z_2593 = _values2[2];
    Value length_2594 = Value{((((dx_2588).number() * (dx_2588).number()) + ((dy_2589).number() * (dy_2589).number())) + ((dz_2590).number() * (dz_2590).number()))};
    Value t_2595 = ([&] { const Value _operand3 = ([&] { const Value _operand4 = Value{(Value{1e-14} < length_2594)}; return _operand4.truth() ? Value{std::min(1.0, std::max(0.0, (((((x_2591).number() * (dx_2588).number()) + ((y_2592).number() * (dy_2589).number())) + ((z_2593).number() * (dz_2590).number())) / (length_2594).number())))} : _operand4; }()); return !_operand3.truth() ? Value{0.0} : _operand3; }());
    {
        const auto _values5 = Row{Value{((x_2591).number() - ((t_2595).number() * (dx_2588).number()))}, Value{((y_2592).number() - ((t_2595).number() * (dy_2589).number()))}, Value{((z_2593).number() - ((t_2595).number() * (dz_2590).number()))}};
        z_2593 = _values5[2];
        y_2592 = _values5[1];
        x_2591 = _values5[0];
    }
    Value d_2596 = Value{std::sqrt(((((x_2591).number() * (x_2591).number()) + ((y_2592).number() * (y_2592).number())) + ((z_2593).number() * (z_2593).number())))};
    if ((d_2596 < Value{1e-10})) {
        return Row{Value{(-(r_2587).number())}, Value{0.0}, Value{0.0}, Value{0.0}};
    }
    return Row{Value{((d_2596).number() - (r_2587).number())}, Value{((x_2591).number() / (d_2596).number())}, Value{((y_2592).number() / (d_2596).number())}, Value{((z_2593).number() / (d_2596).number())}};
}

// IAS reference, line 3848
Row validTailParticles_3848_143(Context& ctx, const Row& args, Cell* dynamicEndpoints_1040, Cell* min_24, Cell* max_23, Cell* sqrt_22) {
    Value items_2598 = args[0];
    Value over_2599 = args[1];
    Value pad_2600 = args[2];
    {
        const Value _table2 = items_2598;
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __2601 = Value{_index3};
            Value v_2602 = _entry1;
            const auto _values4 = Row{ctx.get(v_2602, Value{"newA"}), ctx.get(v_2602, Value{"newB"}), ctx.get(v_2602, Value{"target"})};
            Value a_2603 = _values4[0];
            Value b_2604 = _values4[1];
            Value s_2605 = _values4[2];
            if ((ctx.get(v_2602, Value{"needsFrame"})).truth()) {
                call(ctx, { dynamicEndpoints_1040->value, Row{ctx.get(v_2602, Value{"bar"}), over_2599, a_2603, b_2604} });
            }
            const auto _values5 = Row{ctx.get(v_2602, Value{"oldA"}), ctx.get(v_2602, Value{"oldB"}), ctx.get(v_2602, Value{"oldTarget"})};
            Value oa_2606 = _values5[0];
            Value ob_2607 = _values5[1];
            Value os_2608 = _values5[2];
            Value nearby_2609 = Value{true};
            {
                double _index6 = 1.0;
                const double _limit7 = 3.0;
                for (; _index6 <= _limit7; ++_index6) {
                    Value axis_2610 = Value{_index6};
                    Value lo_2611 = Value{(((call(ctx, { min_24->value, Row{ctx.get(oa_2606, axis_2610), ctx.get(ob_2607, axis_2610), ctx.get(a_2603, axis_2610), ctx.get(b_2604, axis_2610)} })[0]).number() - (ctx.get(v_2602, Value{"radius"})).number()) - (pad_2600).number())};
                    Value hi_2612 = Value{(((call(ctx, { max_23->value, Row{ctx.get(oa_2606, axis_2610), ctx.get(ob_2607, axis_2610), ctx.get(a_2603, axis_2610), ctx.get(b_2604, axis_2610)} })[0]).number() + (ctx.get(v_2602, Value{"radius"})).number()) + (pad_2600).number())};
                    if (((hi_2612 < Value{std::min((ctx.get(s_2605, axis_2610)).number(), (ctx.get(os_2608, axis_2610)).number())}) || (Value{std::max((ctx.get(s_2605, axis_2610)).number(), (ctx.get(os_2608, axis_2610)).number())} < lo_2611))) {
                        nearby_2609 = Value{false};
                        break;
                    }
                }
            }
            if ((nearby_2609).truth()) {
                Value old_2613 = ctx.get(v_2602, Value{"gap"});
                if (!((old_2613).truth())) {
                    Value clearance_2614 = tailParticleGap_3838_142(ctx, Row{oa_2606, ob_2607, os_2608, ctx.get(v_2602, Value{"radius"})}, min_24, max_23, sqrt_22)[0];
                    old_2613 = Value{std::min((pad_2600).number(), (clearance_2614).number())};
                    put(ctx, { v_2602, Value{"gap"}, old_2613 });
                }
                const auto _values9 = tailParticleGap_3838_142(ctx, Row{a_2603, b_2604, s_2605, ctx.get(v_2602, Value{"radius"})}, min_24, max_23, sqrt_22);
                Value gap_2615 = _values9[0];
                Value x_2616 = _values9[1];
                Value y_2617 = _values9[2];
                Value z_2618 = _values9[3];
                if ((gap_2615 < Value{((old_2613).number() - 1e-7)})) {
                    return Row{Value{false}};
                }
                Value sa_2619 = Value{(((((ctx.get(os_2608, Value{1.0})).number() - (ctx.get(oa_2606, Value{1.0})).number()) * (x_2616).number()) + (((ctx.get(os_2608, Value{2.0})).number() - (ctx.get(oa_2606, Value{2.0})).number()) * (y_2617).number())) + (((ctx.get(os_2608, Value{3.0})).number() - (ctx.get(oa_2606, Value{3.0})).number()) * (z_2618).number()))};
                Value sb_2620 = Value{(((((ctx.get(os_2608, Value{1.0})).number() - (ctx.get(ob_2607, Value{1.0})).number()) * (x_2616).number()) + (((ctx.get(os_2608, Value{2.0})).number() - (ctx.get(ob_2607, Value{2.0})).number()) * (y_2617).number())) + (((ctx.get(os_2608, Value{3.0})).number() - (ctx.get(ob_2607, Value{3.0})).number()) * (z_2618).number()))};
                if ((Value{(std::min((sa_2619).number(), (sb_2620).number()) - (ctx.get(v_2602, Value{"radius"})).number())} < Value{((old_2613).number() - 1e-7)})) {
                    return Row{Value{false}};
                }
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 3877
Row validTailParticles_3877_144(Context& ctx, const Row& args, Cell* dynamicEndpoints_1040) {
    Value items_2621 = args[0];
    Value over_2622 = args[1];
    Value pad_2623 = args[2];
    return call(ctx, { ctx.get(ctx.global("IASPalTailKernels"), Value{"validTailParticles"}), Row{items_2621, over_2622, pad_2623, dynamicEndpoints_1040->value} });
}

// IAS reference, line 3883
Row publishOffsetFrames_3883_145(Context& ctx, const Row& args, Cell* max_23, Cell* sqrt_22) {
    Value ch_2625 = args[0];
    Value states_2626 = args[1];
    Value poses_2627 = args[2];
    Value over_2628 = args[3];
    Value first_2629 = args[4];
    Value trial_2630 = args[5];
    Value frames_2631 = ctx.get(states_2626, Value{"groupFrames"});
    if (!((frames_2631).truth())) {
        return Row{};
    }
    Value last_2632 = Value{static_cast<double>(ctx.length(states_2626))};
    Value tipFrame_2633 = ([&] { const Value _operand1 = ctx.get(frames_2631, last_2632); return _operand1.truth() ? ([&] { const Value _operand2 = ctx.get(ch_2625, Value{"root_swing"}); return !_operand2.truth() ? ([&] { const Value _operand3 = trial_2630; return _operand3.truth() ? ctx.get(states_2626, Value{"garmentFrames"}) : _operand3; }()) : _operand2; }()) : _operand1; }());
    {
        double _index4 = std::max(((first_2629).number() - 1.0), (([&] { const Value _operand7 = ([&] { const Value _operand8 = ctx.get(ch_2625, Value{"root_swing"}); return _operand8.truth() ? Value{1.0} : _operand8; }()); return !_operand7.truth() ? Value{2.0} : _operand7; }())).number());
        const double _limit5 = ((last_2632).number() - 1.0);
        for (; _index4 <= _limit5; ++_index4) {
            Value n_2634 = Value{_index4};
            if (((ctx.get(frames_2631, n_2634)).truth() || ((n_2634 == Value{((last_2632).number() - 1.0)}) && (tipFrame_2633).truth()))) {
                const auto _values9 = Row{ctx.get(states_2626, n_2634), ctx.get(states_2626, Value{((n_2634).number() + 1.0)})};
                Value parent_2635 = _values9[0];
                Value child_2636 = _values9[1];
                Value f_2637 = ([&] { const Value _operand10 = ctx.get(child_2636, Value{"animation"}); return !_operand10.truth() ? child_2636 : _operand10; }());
                const auto _values11 = Row{ctx.get(f_2637, Value{"ux"}), ctx.get(f_2637, Value{"uy"}), ctx.get(f_2637, Value{"uz"})};
                Value ax_2638 = _values11[0];
                Value ay_2639 = _values11[1];
                Value az_2640 = _values11[2];
                const auto _values12 = direction_551_30(ctx, Row{Value{((ctx.get(child_2636, Value{1.0})).number() - (ctx.get(parent_2635, Value{1.0})).number())}, Value{((ctx.get(child_2636, Value{2.0})).number() - (ctx.get(parent_2635, Value{2.0})).number())}, Value{((ctx.get(child_2636, Value{3.0})).number() - (ctx.get(parent_2635, Value{3.0})).number())}, ax_2638, ay_2639, az_2640}, sqrt_22);
                Value x_2641 = _values12[0];
                Value y_2642 = _values12[1];
                Value z_2643 = _values12[2];
                const auto _values13 = swing_557_31(ctx, Row{ax_2638, ay_2639, az_2640, x_2641, y_2642, z_2643}, sqrt_22);
                Value i_2644 = _values13[0];
                Value j_2645 = _values13[1];
                Value k_2646 = _values13[2];
                Value w_2647 = _values13[3];
                if ((ctx.get(frames_2631, n_2634)).truth()) {
                    multiply_568_32(ctx, Row{ctx.get(over_2628, ctx.get(parent_2635, Value{"node"})), i_2644, j_2645, k_2646, w_2647, ctx.get(poses_2627, ctx.get(parent_2635, Value{"node"}))});
                }
                if (((n_2634 == Value{((last_2632).number() - 1.0)}) && (tipFrame_2633).truth())) {
                    multiply_568_32(ctx, Row{ctx.get(over_2628, ctx.get(child_2636, Value{"node"})), i_2644, j_2645, k_2646, w_2647, ctx.get(poses_2627, ctx.get(child_2636, Value{"node"}))});
                }
            }
        }
    }
    return {};
}

// IAS reference, line 3902
Row recoverTails_3902_146(Context& ctx, const Row& args, Cell* min_24, Cell* validTail_2544, Cell* validTailParticles_2597, Cell* sqrt_22, Cell* max_23, Cell* abs_25) {
    Value p_2649 = args[0];
    Value poses_2650 = args[1];
    Value over_2651 = args[2];
    Value dt_2652 = args[3];
    Value data_2653 = ctx.get(p_2649, Value{"tails"});
    if (!((data_2653).truth())) {
        return Row{};
    }
    Value active_2654 = Value{false};
    {
        const Value _table2 = ctx.get(data_2653, Value{"sites"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __2655 = Value{_index3};
            Value site_2656 = _entry1;
            Value states_2657 = ctx.get(site_2656, Value{"states"});
            Value touched_2658 = ctx.get(states_2657, Value{"lastTailContact"});
            put(ctx, { site_2656, Value{"try"}, Value{false} });
            if ((touched_2658).truth()) {
                Value goal_2659 = ctx.get(([&] { const Value _operand4 = ([&] { const Value _operand5 = ctx.get(states_2657, Value{"garmentFrames"}); return !_operand5.truth() ? ctx.get(states_2657, Value{"branch"}) : _operand5; }()); return !_operand4.truth() ? poses_2650 : _operand4; }()), ctx.get(ctx.get(site_2656, Value{"c"}), Value{"node"}));
                Value c_2660 = ctx.get(site_2656, Value{"c"});
                const auto _values6 = Row{Value{((ctx.get(c_2660, Value{1.0})).number() - (ctx.get(goal_2659, Value{1.0})).number())}, Value{((ctx.get(c_2660, Value{2.0})).number() - (ctx.get(goal_2659, Value{2.0})).number())}, Value{((ctx.get(c_2660, Value{3.0})).number() - (ctx.get(goal_2659, Value{3.0})).number())}};
                Value dx_2661 = _values6[0];
                Value dy_2662 = _values6[1];
                Value dz_2663 = _values6[2];
                if ((Value{1e-6} < Value{((((dx_2661).number() * (dx_2661).number()) + ((dy_2662).number() * (dy_2662).number())) + ((dz_2663).number() * (dz_2663).number()))})) {
                    put(ctx, { site_2656, Value{"try"}, Value{true} });
                    tailCopy_3778_139(ctx, Row{ctx.get(site_2656, Value{"oldB"}), ctx.get(site_2656, Value{"b"})});
                    tailCopy_3778_139(ctx, Row{ctx.get(site_2656, Value{"oldC"}), c_2660});
                    active_2654 = Value{true};
                }
            }
        }
    }
    if (!((active_2654).truth())) {
        put(ctx, { data_2653, Value{"applied"}, Value{} });
        return Row{};
    }
    {
        const Value _table8 = ctx.get(data_2653, Value{"checks"});
        for (int _index9 = 1;; ++_index9) {
            const Value _entry7 = ctx.get(_table8, Value{_index9});
            if (_entry7.isNil()) break;
            Value __2664 = Value{_index9};
            Value v_2665 = _entry7;
            if (!((ctx.get(v_2665, Value{"bar"})).truth())) {
                tailCopy_3778_139(ctx, Row{ctx.get(v_2665, Value{"oldA"}), ctx.get(v_2665, Value{"newA"})});
                tailCopy_3778_139(ctx, Row{ctx.get(v_2665, Value{"oldB"}), ctx.get(v_2665, Value{"newB"})});
            }
            {
                const Value _table11 = ctx.get(v_2665, Value{"bodies"});
                for (int _index12 = 1;; ++_index12) {
                    const Value _entry10 = ctx.get(_table11, Value{_index12});
                    if (_entry10.isNil()) break;
                    Value __2666 = Value{_index12};
                    Value id_2667 = _entry10;
                    put(ctx, { ctx.get(v_2665, Value{"gaps"}), id_2667, Value{} });
                }
            }
        }
    }
    {
        const Value _table14 = ctx.get(data_2653, Value{"particles"});
        for (int _index15 = 1;; ++_index15) {
            const Value _entry13 = ctx.get(_table14, Value{_index15});
            if (_entry13.isNil()) break;
            Value __2668 = Value{_index15};
            Value v_2669 = _entry13;
            tailCopy_3778_139(ctx, Row{ctx.get(v_2669, Value{"oldTarget"}), ctx.get(v_2669, Value{"target"})});
            put(ctx, { v_2669, Value{"gap"}, Value{} });
        }
    }
    Value accepted_2670 = Value{false};
    Value fraction_2671 = Value{std::min(1.0, ((([&] { const Value _operand16 = ctx.get(data_2653, Value{"applied"}); return !_operand16.truth() ? Value{0.0} : _operand16; }())).number() + (2.5 * (dt_2652).number())))};
    {
        double _index17 = 1.0;
        const double _limit18 = 7.0;
        for (; _index17 <= _limit18; ++_index17) {
            Value attempt_2672 = Value{_index17};
            {
                const Value _table21 = ctx.get(data_2653, Value{"sites"});
                for (int _index22 = 1;; ++_index22) {
                    const Value _entry20 = ctx.get(_table21, Value{_index22});
                    if (_entry20.isNil()) break;
                    Value __2673 = Value{_index22};
                    Value site_2674 = _entry20;
                    if ((ctx.get(site_2674, Value{"try"})).truth()) {
                        Value target_2675 = ([&] { const Value _operand23 = ([&] { const Value _operand24 = ctx.get(ctx.get(site_2674, Value{"states"}), Value{"garmentFrames"}); return !_operand24.truth() ? ctx.get(ctx.get(site_2674, Value{"states"}), Value{"branch"}) : _operand24; }()); return !_operand23.truth() ? poses_2650 : _operand23; }());
                        if (!((tailTrial_3781_140(ctx, Row{site_2674, ctx.get(target_2675, ctx.get(ctx.get(site_2674, Value{"c"}), Value{"node"})), Value{((fraction_2671).number() * (ctx.get(site_2674, Value{"fade"})).number())}}, sqrt_22, max_23, abs_25, min_24)[0]).truth())) {
                            tailCopy_3778_139(ctx, Row{ctx.get(site_2674, Value{"b"}), ctx.get(site_2674, Value{"oldB"})});
                            tailCopy_3778_139(ctx, Row{ctx.get(site_2674, Value{"c"}), ctx.get(site_2674, Value{"oldC"})});
                        }
                        publishOffsetFrames_3883_145(ctx, Row{ctx.get(site_2674, Value{"ch"}), ctx.get(site_2674, Value{"states"}), target_2675, over_2651, Value{(static_cast<double>(ctx.length(ctx.get(site_2674, Value{"states"}))) - 1.0)}, Value{true}}, max_23, sqrt_22);
                    }
                }
            }
            if (((call(ctx, { validTail_2544->value, Row{p_2649, ctx.get(data_2653, Value{"checks"}), over_2651, Value{.01}} })[0]).truth() && (call(ctx, { validTailParticles_2597->value, Row{ctx.get(data_2653, Value{"particles"}), over_2651, Value{.01}} })[0]).truth())) {
                accepted_2670 = Value{true};
                break;
            }
            fraction_2671 = Value{((fraction_2671).number() * .5)};
        }
    }
    {
        const Value _table26 = ctx.get(data_2653, Value{"sites"});
        for (int _index27 = 1;; ++_index27) {
            const Value _entry25 = ctx.get(_table26, Value{_index27});
            if (_entry25.isNil()) break;
            Value __2676 = Value{_index27};
            Value site_2677 = _entry25;
            if ((ctx.get(site_2677, Value{"try"})).truth()) {
                if (!((accepted_2670).truth())) {
                    tailCopy_3778_139(ctx, Row{ctx.get(site_2677, Value{"b"}), ctx.get(site_2677, Value{"oldB"})});
                    tailCopy_3778_139(ctx, Row{ctx.get(site_2677, Value{"c"}), ctx.get(site_2677, Value{"oldC"})});
                }
                else {
                    put(ctx, { ctx.get(site_2677, Value{"b"}), Value{"revision"}, Value{((ctx.get(ctx.get(site_2677, Value{"b"}), Value{"revision"})).number() + 1.0)} });
                    put(ctx, { ctx.get(site_2677, Value{"c"}), Value{"revision"}, Value{((ctx.get(ctx.get(site_2677, Value{"c"}), Value{"revision"})).number() + 1.0)} });
                }
                if (((accepted_2670).truth() || (ctx.get(ctx.get(site_2677, Value{"states"}), Value{"groupFrames"})).truth())) {
                    writeOverrides_3625_136(ctx, Row{ctx.get(site_2677, Value{"ch"}), ctx.get(site_2677, Value{"states"}), poses_2650, over_2651}, sqrt_22);
                }
            }
        }
    }
    put(ctx, { data_2653, Value{"applied"}, ([&] { const Value _operand28 = ([&] { const Value _operand29 = accepted_2670; return _operand29.truth() ? fraction_2671 : _operand29; }()); return !_operand28.truth() ? Value{0.0} : _operand28; }()) });
    if ((accepted_2670).truth()) {
        {
            const Value _table31 = ctx.get(data_2653, Value{"moving"});
            for (int _index32 = 1;; ++_index32) {
                const Value _entry30 = ctx.get(_table31, Value{_index32});
                if (_entry30.isNil()) break;
                Value __2678 = Value{_index32};
                Value item_2679 = _entry30;
                tailCopy_3778_139(ctx, Row{ctx.get(ctx.get(item_2679, Value{"bar"}), Value{"lastA"}), ctx.get(item_2679, Value{"newA"})});
                tailCopy_3778_139(ctx, Row{ctx.get(ctx.get(item_2679, Value{"bar"}), Value{"lastB"}), ctx.get(item_2679, Value{"newB"})});
            }
        }
    }
    return {};
}

// IAS reference, line 3975
Row tailWeight_3975_147(Context& ctx, const Row& args, Cell* abs_25, Cell* max_23, Cell* min_24) {
    Value p_2681 = args[0];
    Value states_2682 = args[1];
    Value ch_2683 = args[2];
    Value target_2684 = args[3];
    Value dt_2685 = args[4];
    Value reset_2686 = args[5];
    Value tailBias_2687 = Value{0.0};
    if (((((ctx.get(p_2681, Value{"tails"})).truth() && (ctx.get(p_2681, Value{"tailClock"})).truth()) && (ctx.get(states_2682, Value{"lastTailContact"})).truth()) && !((reset_2686).truth()))) {
        Value elapsed_2688 = ([&] { const Value _operand1 = dt_2685; return !_operand1.truth() ? Value{(1.0 / 60.0)} : _operand1; }());
        Value remaining_2689 = Value{(1.0 - (((ctx.get(p_2681, Value{"tailClock"})).number() - (ctx.get(states_2682, Value{"lastTailContact"})).number()) * 6.0))};
        if ((remaining_2689 <= Value{0.0})) {
            put(ctx, { states_2682, Value{"lastTailContact"}, Value{} });
            return Row{Value{0.0}};
        }
        put(ctx, { ctx.get(states_2682, Value{"tailSite"}), Value{"fade"}, remaining_2689 });
        Value node_2690 = ctx.get(ctx.get(ctx.get(ctx.get(ch_2683, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0});
        Value last_2691 = ([&] { const Value _operand2 = ctx.get(p_2681, Value{"sweepStart"}); return _operand2.truth() ? ctx.get(ctx.get(p_2681, Value{"sweepStart"}), node_2690) : _operand2; }());
        if ((last_2691).truth()) {
            Value now_2692 = ctx.get(target_2684, node_2690);
            Value cosine_2693 = Value{std::abs((((((ctx.get(now_2692, Value{4.0})).number() * (ctx.get(last_2691, Value{4.0})).number()) + ((ctx.get(now_2692, Value{5.0})).number() * (ctx.get(last_2691, Value{5.0})).number())) + ((ctx.get(now_2692, Value{6.0})).number() * (ctx.get(last_2691, Value{6.0})).number())) + ((ctx.get(now_2692, Value{7.0})).number() * (ctx.get(last_2691, Value{7.0})).number())))};
            Value speedSquared_2694 = Value{((8.0 * std::max(0.0, (1.0 - std::min(1.0, (cosine_2693).number())))) / std::max(1e-8, square((elapsed_2688).number())))};
            remaining_2689 = Value{((remaining_2689).number() / (1.0 + ((speedSquared_2694).number() / 16.0)))};
        }
        tailBias_2687 = Value{(((remaining_2689).number() * std::min(1.0, ((elapsed_2688).number() * 21.0))) / (static_cast<double>(ctx.length(ctx.get(ch_2683, Value{"j"}))) - 1.0))};
    }
    return Row{tailBias_2687};
}

// IAS reference, line 4005
Row fitPoints_4005_148(Context& ctx, const Row& args, Cell* sqrt_22, Cell* coneDirection_1620) {
    Value states_2696 = args[0];
    Value over_2697 = args[1];
    Value prev_2698 = ctx.get(states_2696, Value{1.0});
    const auto _values1 = Row{ctx.get(prev_2698, Value{1.0}), ctx.get(prev_2698, Value{2.0}), ctx.get(prev_2698, Value{3.0})};
    Value px_2699 = _values1[0];
    Value py_2700 = _values1[1];
    Value pz_2701 = _values1[2];
    Value inside_2702 = ([&] { const Value _operand2 = ([&] { const Value _operand3 = ([&] { const Value _operand4 = ([&] { const Value _operand5 = ([&] { const Value _operand6 = ([&] { const Value _operand7 = ([&] { const Value _operand8 = ([&] { const Value _operand9 = Value{!((ctx.get(states_2696, Value{"pointList"})).truth())}; return _operand9.truth() ? Value{(Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(states_2696, Value{"groups"})))})} : _operand9; }()); return _operand8.truth() ? Value{!((ctx.get(states_2696, Value{"unchecked"})).truth())} : _operand8; }()); return _operand7.truth() ? Value{(ctx.get(prev_2698, Value{"minX"}) <= px_2699)} : _operand7; }()); return _operand6.truth() ? Value{(px_2699 <= ctx.get(prev_2698, Value{"maxX"}))} : _operand6; }()); return _operand5.truth() ? Value{(ctx.get(prev_2698, Value{"minY"}) <= py_2700)} : _operand5; }()); return _operand4.truth() ? Value{(py_2700 <= ctx.get(prev_2698, Value{"maxY"}))} : _operand4; }()); return _operand3.truth() ? Value{(ctx.get(prev_2698, Value{"minZ"}) <= pz_2701)} : _operand3; }()); return _operand2.truth() ? Value{(pz_2701 <= ctx.get(prev_2698, Value{"maxZ"}))} : _operand2; }());
    if (((over_2697).truth() && (ctx.get(ctx.get(states_2696, Value{"chain"}), Value{"root_swing"})).truth())) {
        Value out_2703 = ctx.get(over_2697, ctx.get(prev_2698, Value{"node"}));
        {
            const Value _table10 = out_2703;
            const Value _key11 = Value{1.0};
            const Value _table12 = out_2703;
            const Value _key13 = Value{2.0};
            const Value _table14 = out_2703;
            const Value _key15 = Value{3.0};
            const auto _values16 = Row{px_2699, py_2700, pz_2701};
            ctx.set(_table14, _key15, _values16[2]);
            ctx.set(_table12, _key13, _values16[1]);
            ctx.set(_table10, _key11, _values16[0]);
        }
    }
    Value previousFrame_2704 = Value{};
    Value previousX_2705 = Value{};
    Value previousY_2706 = Value{};
    Value previousZ_2707 = Value{};
    Value changed_2708 = Value{false};
    Value ch_2709 = ctx.get(states_2696, Value{"chain"});
    Value joints_2710 = ctx.get(ch_2709, Value{"j"});
    {
        double _index17 = 2.0;
        const double _limit18 = static_cast<double>(ctx.length(states_2696));
        for (; _index17 <= _limit18; ++_index17) {
            Value n_2711 = Value{_index17};
            Value b_2712 = ctx.get(states_2696, n_2711);
            const auto _values20 = Row{ctx.get(b_2712, Value{1.0}), ctx.get(b_2712, Value{2.0}), ctx.get(b_2712, Value{3.0})};
            Value x_2713 = _values20[0];
            Value y_2714 = _values20[1];
            Value z_2715 = _values20[2];
            const auto _values21 = Row{Value{((x_2713).number() - (px_2699).number())}, Value{((y_2714).number() - (py_2700).number())}, Value{((z_2715).number() - (pz_2701).number())}};
            Value sx_2716 = _values21[0];
            Value sy_2717 = _values21[1];
            Value sz_2718 = _values21[2];
            Value norm_2719 = Value{((((sx_2716).number() * (sx_2716).number()) + ((sy_2717).number() * (sy_2717).number())) + ((sz_2718).number() * (sz_2718).number()))};
            Value f_2720 = ([&] { const Value _operand22 = ctx.get(b_2712, Value{"animation"}); return !_operand22.truth() ? b_2712 : _operand22; }());
            if ((Value{1e-14} <= norm_2719)) {
                Value scale_2721 = Value{(1.0 / std::sqrt((norm_2719).number()))};
                {
                    const auto _values23 = Row{Value{((sx_2716).number() * (scale_2721).number())}, Value{((sy_2717).number() * (scale_2721).number())}, Value{((sz_2718).number() * (scale_2721).number())}};
                    sz_2718 = _values23[2];
                    sy_2717 = _values23[1];
                    sx_2716 = _values23[0];
                }
            }
            Value j_2722 = ctx.get(joints_2710, n_2711);
            if (((norm_2719 < Value{1e-14}) || (Value{(-1.0)} < ctx.get(j_2722, Value{4.0})))) {
                const auto _values24 = Row{ctx.get(f_2720, Value{"rx"}), ctx.get(f_2720, Value{"ry"}), ctx.get(f_2720, Value{"rz"})};
                Value dx_2723 = _values24[0];
                Value dy_2724 = _values24[1];
                Value dz_2725 = _values24[2];
                if (((ctx.get(ch_2709, Value{"bend"})).truth() && (Value{2.0} < n_2711))) {
                    {
                        const auto _values25 = bentReference_2609_114(ctx, Row{previousFrame_2704, previousX_2705, previousY_2706, previousZ_2707, dx_2723, dy_2724, dz_2725}, sqrt_22);
                        dz_2725 = _values25[2];
                        dy_2724 = _values25[1];
                        dx_2723 = _values25[0];
                    }
                }
                if ((norm_2719 < Value{1e-14})) {
                    {
                        const auto _values26 = Row{dx_2723, dy_2724, dz_2725};
                        sz_2718 = _values26[2];
                        sy_2717 = _values26[1];
                        sx_2716 = _values26[0];
                    }
                }
                Value dot_2726 = Value{((((dx_2723).number() * (sx_2716).number()) + ((dy_2724).number() * (sy_2717).number())) + ((dz_2725).number() * (sz_2718).number()))};
                if (((dot_2726 < ctx.get(j_2722, Value{4.0})) && (Value{(-1.0)} < ctx.get(j_2722, Value{4.0})))) {
                    {
                        const auto _values27 = call(ctx, { coneDirection_1620->value, Row{dx_2723, dy_2724, dz_2725, sx_2716, sy_2717, sz_2718, dot_2726, j_2722} });
                        sz_2718 = _values27[2];
                        sy_2717 = _values27[1];
                        sx_2716 = _values27[0];
                    }
                }
            }
            Value length_2727 = ctx.get(f_2720, Value{"length"});
            {
                const auto _values28 = Row{Value{((px_2699).number() + ((sx_2716).number() * (length_2727).number()))}, Value{((py_2700).number() + ((sy_2717).number() * (length_2727).number()))}, Value{((pz_2701).number() + ((sz_2718).number() * (length_2727).number()))}};
                pz_2701 = _values28[2];
                py_2700 = _values28[1];
                px_2699 = _values28[0];
            }
            if ((((x_2713 != px_2699) || (y_2714 != py_2700)) || (z_2715 != pz_2701))) {
                put(ctx, { b_2712, Value{"revision"}, Value{((ctx.get(b_2712, Value{"revision"})).number() + 1.0)} });
                changed_2708 = Value{true};
            }
            {
                const Value _table29 = b_2712;
                const Value _key30 = Value{1.0};
                const Value _table31 = b_2712;
                const Value _key32 = Value{2.0};
                const Value _table33 = b_2712;
                const Value _key34 = Value{3.0};
                const auto _values35 = Row{px_2699, py_2700, pz_2701};
                ctx.set(_table33, _key34, _values35[2]);
                ctx.set(_table31, _key32, _values35[1]);
                ctx.set(_table29, _key30, _values35[0]);
            }
            {
                const Value _table36 = b_2712;
                const Value _key37 = Value{"fitX"};
                const Value _table38 = b_2712;
                const Value _key39 = Value{"fitY"};
                const Value _table40 = b_2712;
                const Value _key41 = Value{"fitZ"};
                const auto _values42 = Row{px_2699, py_2700, pz_2701};
                ctx.set(_table40, _key41, _values42[2]);
                ctx.set(_table38, _key39, _values42[1]);
                ctx.set(_table36, _key37, _values42[0]);
            }
            if ((over_2697).truth()) {
                Value out_2728 = ctx.get(over_2697, ctx.get(b_2712, Value{"node"}));
                {
                    const Value _table43 = out_2728;
                    const Value _key44 = Value{1.0};
                    const Value _table45 = out_2728;
                    const Value _key46 = Value{2.0};
                    const Value _table47 = out_2728;
                    const Value _key48 = Value{3.0};
                    const auto _values49 = Row{px_2699, py_2700, pz_2701};
                    ctx.set(_table47, _key48, _values49[2]);
                    ctx.set(_table45, _key46, _values49[1]);
                    ctx.set(_table43, _key44, _values49[0]);
                }
            }
            if (((inside_2702).truth() && ((((((px_2699 < ctx.get(b_2712, Value{"minX"})) || (ctx.get(b_2712, Value{"maxX"}) < px_2699)) || (py_2700 < ctx.get(b_2712, Value{"minY"}))) || (ctx.get(b_2712, Value{"maxY"}) < py_2700)) || (pz_2701 < ctx.get(b_2712, Value{"minZ"}))) || (ctx.get(b_2712, Value{"maxZ"}) < pz_2701)))) {
                inside_2702 = Value{false};
            }
            previousFrame_2704 = f_2720;
            if ((length_2727 < Value{1e-7})) {
                {
                    const auto _values50 = Row{ctx.get(f_2720, Value{"ux"}), ctx.get(f_2720, Value{"uy"}), ctx.get(f_2720, Value{"uz"})};
                    previousZ_2707 = _values50[2];
                    previousY_2706 = _values50[1];
                    previousX_2705 = _values50[0];
                }
            }
            else {
                {
                    const auto _values51 = Row{sx_2716, sy_2717, sz_2718};
                    previousZ_2707 = _values51[2];
                    previousY_2706 = _values51[1];
                    previousX_2705 = _values51[0];
                }
            }
        }
    }
    return Row{changed_2708, inside_2702};
}

// IAS reference, line 4064
Row revisitPoints_4064_149(Context& ctx, const Row& args, Cell* activeContacts_1918, Cell* projectImpact_1851, Cell* pushEdge_518, Cell* Contacts_431, Cell* max_23, Cell* fitChain_1770, Cell* sqrt_22, Cell* min_24, Cell* sweptImpact_1882) {
    Value ch_2730 = args[0];
    Value states_2731 = args[1];
    Value p_2732 = args[2];
    Value inside_2733 = args[3];
    Value start_2734 = args[4];
    Value points_2735 = ctx.get(states_2731, Value{"pointList"});
    Value contacts_2736 = ([&] { const Value _operand1 = points_2735; return !_operand1.truth() ? ([&] { const Value _operand2 = ([&] { const Value _operand3 = inside_2733; return _operand3.truth() ? ctx.get(states_2731, Value{"active"}) : _operand3; }()); return !_operand2.truth() ? call(ctx, { activeContacts_1918->value, Row{states_2731, p_2732} })[0] : _operand2; }()) : _operand1; }());
    if (((((start_2734).truth() && (Value{2.0} < start_2734)) && (points_2735).truth()) && (ctx.get(points_2735, Value{"clear"})).truth())) {
        contacts_2736 = ctx.get(ctx.get(points_2735, Value{"suffix"}), start_2734);
    }
    const auto _values4 = Row{Value{false}, Value{false}};
    Value pushed_2737 = _values4[0];
    Value clear_2738 = _values4[1];
    {
        double _index5 = 1.0;
        const double _limit6 = 2.0;
        for (; _index5 <= _limit6; ++_index5) {
            Value iteration_2739 = Value{_index5};
            Value touched_2740 = Value{(static_cast<double>(ctx.length(states_2731)) + 1.0)};
            const auto _values8 = Row{Value{(static_cast<double>(ctx.length(states_2731)) + 1.0)}, Value{(static_cast<double>(ctx.length(states_2731)) + 1.0)}};
            Value first_2741 = _values8[0];
            Value dirty_2742 = _values8[1];
            {
                double _index9 = 1.0;
                const double _limit10 = static_cast<double>(ctx.length(contacts_2736));
                for (; _index9 <= _limit10; ++_index9) {
                    Value i_2743 = Value{_index9};
                    Value pair_2744 = ctx.get(contacts_2736, i_2743);
                    if ((ctx.get(pair_2744, Value{"tick"}) != ctx.get(states_2731, Value{"tick"}))) {
                        preparePair_2959_122(ctx, Row{pair_2744, states_2731, p_2732, Value{true}}, sqrt_22, min_24, sweptImpact_1882);
                    }
                    const auto _values12 = Row{ctx.get(pair_2744, Value{"a"}), ctx.get(pair_2744, Value{"b"})};
                    Value a_2745 = _values12[0];
                    Value b_2746 = _values12[1];
                    const auto _values13 = Row{ctx.get(pair_2744, Value{"body"}), ctx.get(pair_2744, Value{"rB"})};
                    Value c_2747 = _values13[0];
                    Value rb_2748 = _values13[1];
                    const auto _values14 = Row{ctx.get(b_2746, Value{1.0}), ctx.get(b_2746, Value{2.0}), ctx.get(b_2746, Value{3.0})};
                    Value x_2749 = _values14[0];
                    Value y_2750 = _values14[1];
                    Value z_2751 = _values14[2];
                    Value box_2752 = ctx.get(c_2747, Value{"box"});
                    if ((((ctx.get(pair_2744, Value{"pointV"})).truth() || ((((((ctx.get(box_2752, Value{1.0}) <= Value{((x_2749).number() + (rb_2748).number())}) && (Value{((x_2749).number() - (rb_2748).number())} <= ctx.get(box_2752, Value{4.0}))) && (ctx.get(box_2752, Value{3.0}) <= Value{((z_2751).number() + (rb_2748).number())})) && (Value{((z_2751).number() - (rb_2748).number())} <= ctx.get(box_2752, Value{6.0}))) && (ctx.get(box_2752, Value{2.0}) <= Value{((y_2750).number() + (rb_2748).number())})) && (Value{((y_2750).number() - (rb_2748).number())} <= ctx.get(box_2752, Value{5.0})))) && (((iteration_2739 == Value{1.0}) || (ctx.get(pair_2744, Value{"testA"}) != ctx.get(a_2745, Value{"revision"}))) || (ctx.get(pair_2744, Value{"testB"}) != ctx.get(b_2746, Value{"revision"}))))) {
                        {
                            const Value _table15 = pair_2744;
                            const Value _key16 = Value{"testA"};
                            const Value _table17 = pair_2744;
                            const Value _key18 = Value{"testB"};
                            const auto _values19 = Row{ctx.get(a_2745, Value{"revision"}), ctx.get(b_2746, Value{"revision"})};
                            ctx.set(_table17, _key18, _values19[1]);
                            ctx.set(_table15, _key16, _values19[0]);
                        }
                        Value peak_2753 = Value{0.0};
                        if ((ctx.get(pair_2744, Value{"pointV"})).truth()) {
                            if ((ctx.get(pair_2744, Value{"node"}) < touched_2740)) {
                                touched_2740 = ctx.get(pair_2744, Value{"node"});
                            }
                            pushed_2737 = Value{true};
                            peak_2753 = call(ctx, { projectImpact_1851->value, Row{a_2745, b_2746, c_2747, Value{1.0}, ctx.get(pair_2744, Value{"pointV"}), ctx.get(pair_2744, Value{"px"}), ctx.get(pair_2744, Value{"py"}), ctx.get(pair_2744, Value{"pz"}), rb_2748, rb_2748, Value{false}} })[0];
                            {
                                const auto _values20 = Row{ctx.get(b_2746, Value{1.0}), ctx.get(b_2746, Value{2.0}), ctx.get(b_2746, Value{3.0})};
                                z_2751 = _values20[2];
                                y_2750 = _values20[1];
                                x_2749 = _values20[0];
                            }
                        }
                        if (((peak_2753 == Value{0.0}) && (ctx.get(pair_2744, Value{"tipRevision"}) == ctx.get(b_2746, Value{"revision"})))) {
                            if ((ctx.get(pair_2744, Value{"tipGap"}) < Value{(-1e-7)})) {
                                pushed_2737 = Value{true};
                                peak_2753 = call(ctx, { pushEdge_518->value, Row{a_2745, b_2746, Value{1.0}, ctx.get(pair_2744, Value{"tipNX"}), ctx.get(pair_2744, Value{"tipNY"}), ctx.get(pair_2744, Value{"tipNZ"}), Value{(-(ctx.get(pair_2744, Value{"tipGap"})).number())}, Value{false}} })[0];
                            }
                        }
                        else if ((!((ctx.get(pair_2744, Value{"plane"})).truth()) || (Value{((((x_2749).number() * (ctx.get(pair_2744, Value{"sepX"})).number()) + ((y_2750).number() * (ctx.get(pair_2744, Value{"sepY"})).number())) + ((z_2751).number() * (ctx.get(pair_2744, Value{"sepZ"})).number()))} <= ctx.get(pair_2744, Value{"plane"})))) {
                            if ((!((ctx.get(pair_2744, Value{"pointV"})).truth()) || ((((((ctx.get(box_2752, Value{1.0}) <= Value{((x_2749).number() + (rb_2748).number())}) && (Value{((x_2749).number() - (rb_2748).number())} <= ctx.get(box_2752, Value{4.0}))) && (ctx.get(box_2752, Value{2.0}) <= Value{((y_2750).number() + (rb_2748).number())})) && (Value{((y_2750).number() - (rb_2748).number())} <= ctx.get(box_2752, Value{5.0}))) && (ctx.get(box_2752, Value{3.0}) <= Value{((z_2751).number() + (rb_2748).number())})) && (Value{((z_2751).number() - (rb_2748).number())} <= ctx.get(box_2752, Value{6.0}))))) {
                                const auto _values21 = call(ctx, { ctx.get(Contacts_431->value, Value{"closest"}), Row{b_2746, b_2746, c_2747, rb_2748, rb_2748} });
                                Value __2754 = _values21[0];
                                Value __2755 = _values21[1];
                                Value nx_2756 = _values21[2];
                                Value ny_2757 = _values21[3];
                                Value nz_2758 = _values21[4];
                                Value gap_2759 = _values21[5];
                                if ((gap_2759 < Value{(-1e-7)})) {
                                    pushed_2737 = Value{true};
                                    peak_2753 = call(ctx, { max_23->value, join({ Row{peak_2753}, call(ctx, { pushEdge_518->value, Row{a_2745, b_2746, Value{1.0}, nx_2756, ny_2757, nz_2758, Value{(-(gap_2759).number())}, Value{false}} }) }) })[0];
                                }
                                else if ((Value{1e-6} < gap_2759)) {
                                    {
                                        const Value _table22 = pair_2744;
                                        const Value _key23 = Value{"sepX"};
                                        const Value _table24 = pair_2744;
                                        const Value _key25 = Value{"sepY"};
                                        const Value _table26 = pair_2744;
                                        const Value _key27 = Value{"sepZ"};
                                        const auto _values28 = Row{nx_2756, ny_2757, nz_2758};
                                        ctx.set(_table26, _key27, _values28[2]);
                                        ctx.set(_table24, _key25, _values28[1]);
                                        ctx.set(_table22, _key23, _values28[0]);
                                    }
                                    put(ctx, { pair_2744, Value{"plane"}, Value{((supportPlane_2772_118(ctx, Row{c_2747, nx_2756, ny_2757, nz_2758}, max_23)[0]).number() + (rb_2748).number())} });
                                }
                            }
                        }
                        if ((Value{0.0} < peak_2753)) {
                            if ((ctx.get(pair_2744, Value{"node"}) < touched_2740)) {
                                touched_2740 = ctx.get(pair_2744, Value{"node"});
                            }
                            put(ctx, { b_2746, Value{"revision"}, Value{((ctx.get(b_2746, Value{"revision"})).number() + 1.0)} });
                            if ((ctx.get(pair_2744, Value{"node"}) < dirty_2742)) {
                                dirty_2742 = ctx.get(pair_2744, Value{"node"});
                            }
                            if (((Value{1e-7} < peak_2753) && (ctx.get(pair_2744, Value{"node"}) < first_2741))) {
                                first_2741 = ctx.get(pair_2744, Value{"node"});
                            }
                        }
                    }
                }
            }
            if ((Value{static_cast<double>(ctx.length(states_2731))} < first_2741)) {
                put(ctx, { states_2731, Value{"unchecked"}, Value{(dirty_2742 <= Value{static_cast<double>(ctx.length(states_2731))})} });
                clear_2738 = Value{(Value{static_cast<double>(ctx.length(states_2731))} < touched_2740)};
                break;
            }
            if ((!((call(ctx, { fitChain_1770->value, Row{ch_2730, states_2731, first_2741, Value{true}} })[0]).truth()) || (iteration_2739 == Value{2.0}))) {
                put(ctx, { states_2731, Value{"unchecked"}, Value{true} });
                break;
            }
            if (!((points_2735).truth())) {
                call(ctx, { activeContacts_1918->value, Row{states_2731, p_2732, dirty_2742} });
            }
            else if ((Value{2.0} < touched_2740)) {
                contacts_2736 = ctx.get(ctx.get(points_2735, Value{"suffix"}), touched_2740);
            }
        }
    }
    if ((points_2735).truth()) {
        put(ctx, { points_2735, Value{"clear"}, clear_2738 });
    }
    return Row{pushed_2737};
}

// IAS reference, line 4136
Row offsetStripRows_4136_150(Context& ctx, const Row& args) {
    Value p_2761 = args[0];
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value required_2762 = _values1[0];
    Value rows_2763 = _values1[1];
    {
        const Value _table3 = ctx.get(p_2761, Value{"dynamic"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __2764 = Value{_index4};
            Value bar_2765 = _entry2;
            if (!((ctx.get(bar_2765, Value{"atJoints"})).truth())) {
                Value c_2766 = ctx.get(bar_2765, Value{"shape"});
                if ((ctx.get(bar_2765, Value{"rotateA"})).truth()) {
                    put(ctx, { required_2762, ctx.get(c_2766, Value{1.0}), Value{true} });
                }
                if ((ctx.get(bar_2765, Value{"rotateB"})).truth()) {
                    put(ctx, { required_2762, ctx.get(c_2766, Value{2.0}), Value{true} });
                }
            }
        }
    }
    {
        const Value _table6 = ctx.get(p_2761, Value{"stripRows"});
        for (int _index7 = 1;; ++_index7) {
            const Value _entry5 = ctx.get(_table6, Value{_index7});
            if (_entry5.isNil()) break;
            Value __2767 = Value{_index7};
            Value row_2768 = _entry5;
            if ((ctx.get(required_2762, ctx.get(row_2768, Value{5.0}))).truth()) {
                put(ctx, { rows_2763, Value{(static_cast<double>(ctx.length(rows_2763)) + 1.0)}, row_2768 });
                put(ctx, { required_2762, ctx.get(row_2768, Value{5.0}), Value{} });
            }
        }
    }
    if ((call(ctx, { ctx.global("next"), Row{required_2762} })[0]).truth()) {
        put(ctx, { rows_2763, Value{"owners"}, ctx.table() });
        {
            const Value _table9 = ctx.get(p_2761, Value{"order"});
            for (int _index10 = 1;; ++_index10) {
                const Value _entry8 = ctx.get(_table9, Value{_index10});
                if (_entry8.isNil()) break;
                Value n_2769 = Value{_index10};
                Value ch_2770 = _entry8;
                Value publish_2771 = Value{false};
                {
                    double _index11 = (([&] { const Value _operand14 = ([&] { const Value _operand15 = ctx.get(ch_2770, Value{"root_swing"}); return _operand15.truth() ? Value{1.0} : _operand15; }()); return !_operand14.truth() ? Value{2.0} : _operand14; }())).number();
                    const double _limit12 = static_cast<double>(ctx.length(ctx.get(ch_2770, Value{"j"})));
                    for (; _index11 <= _limit12; ++_index11) {
                        Value j_2772 = Value{_index11};
                        Value node_2773 = ctx.get(ctx.get(ctx.get(ctx.get(ch_2770, Value{"j"}), j_2772), Value{1.0}), Value{1.0});
                        if ((ctx.get(required_2762, node_2773)).truth()) {
                            put(ctx, { required_2762, node_2773, Value{} });
                            publish_2771 = Value{true};
                        }
                    }
                }
                if ((publish_2771).truth()) {
                    put(ctx, { ctx.get(rows_2763, Value{"owners"}), Value{(static_cast<double>(ctx.length(ctx.get(rows_2763, Value{"owners"}))) + 1.0)}, n_2769 });
                }
            }
        }
    }
    if (!((call(ctx, { ctx.global("next"), Row{required_2762} })[0]).truth())) {
        return Row{rows_2763};
    }
    return {};
}

// IAS reference, line 4174
Row bindLinkSchedule_4174_151(Context& ctx, const Row& args) {
    Value p_2775 = args[0];
    Value over_2776 = args[1];
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value driven_2777 = _values1[0];
    Value required_2778 = _values1[1];
    Value ordered_2779 = ctx.get(ctx.get(p_2775, Value{"def"}), Value{"nested"});
    {
        const Value _table3 = ctx.get(p_2775, Value{"order"});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value __2780 = Value{_index4};
            Value ch_2781 = _entry2;
            if ((ctx.get(ch_2781, Value{"attach"})).truth()) {
                ordered_2779 = Value{true};
                put(ctx, { required_2778, ctx.get(ch_2781, Value{"attach"}), Value{true} });
            }
            {
                double _index5 = (([&] { const Value _operand8 = ([&] { const Value _operand9 = ctx.get(ch_2781, Value{"root_swing"}); return _operand9.truth() ? Value{1.0} : _operand9; }()); return !_operand8.truth() ? Value{2.0} : _operand8; }())).number();
                const double _limit6 = static_cast<double>(ctx.length(ctx.get(ch_2781, Value{"j"})));
                for (; _index5 <= _limit6; ++_index5) {
                    Value i_2782 = Value{_index5};
                    Value node_2783 = ctx.get(ctx.get(ctx.get(ctx.get(ch_2781, Value{"j"}), i_2782), Value{1.0}), Value{1.0});
                    if ((ctx.get(driven_2777, node_2783)).truth()) {
                        ordered_2779 = Value{true};
                        put(ctx, { required_2778, node_2783, Value{true} });
                    }
                    put(ctx, { driven_2777, node_2783, Value{true} });
                }
            }
        }
    }
    {
        const Value _table11 = ctx.get(p_2775, Value{"order"});
        for (int _index12 = 1;; ++_index12) {
            const Value _entry10 = ctx.get(_table11, Value{_index12});
            if (_entry10.isNil()) break;
            Value __2784 = Value{_index12};
            Value ch_2785 = _entry10;
            Value root_2786 = ctx.get(ctx.get(ctx.get(ctx.get(ch_2785, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0});
            if ((!((ctx.get(ch_2785, Value{"root_swing"})).truth()) && ((ctx.get(driven_2777, root_2786)).truth() || (ctx.get(over_2776, root_2786)).truth()))) {
                ordered_2779 = Value{true};
            }
        }
    }
    if ((!((ordered_2779).truth()) && (ctx.get(p_2775, Value{"dynamicRotation"})).truth())) {
        put(ctx, { p_2775, Value{"offsetRows"}, offsetStripRows_4136_150(ctx, Row{p_2775})[0] });
        ordered_2779 = Value{!((ctx.get(p_2775, Value{"offsetRows"})).truth())};
    }
    if (!((ordered_2779).truth())) {
        return Row{Value{"islands"}};
    }
    {
        const Value _table14 = ([&] { const Value _operand16 = ctx.get(p_2775, Value{"dynamic"}); return !_operand16.truth() ? ctx.table() : _operand16; }());
        for (int _index15 = 1;; ++_index15) {
            const Value _entry13 = ctx.get(_table14, Value{_index15});
            if (_entry13.isNil()) break;
            Value __2787 = Value{_index15};
            Value bar_2788 = _entry13;
            if (!((ctx.get(bar_2788, Value{"atJoints"})).truth())) {
                if ((ctx.get(bar_2788, Value{"rotateA"})).truth()) {
                    put(ctx, { required_2778, ctx.get(ctx.get(bar_2788, Value{"shape"}), Value{1.0}), Value{true} });
                }
                if ((ctx.get(bar_2788, Value{"rotateB"})).truth()) {
                    put(ctx, { required_2778, ctx.get(ctx.get(bar_2788, Value{"shape"}), Value{2.0}), Value{true} });
                }
            }
        }
    }
    put(ctx, { p_2775, Value{"deferred"}, ctx.table() });
    {
        const Value _table18 = ctx.get(p_2775, Value{"order"});
        for (int _index19 = 1;; ++_index19) {
            const Value _entry17 = ctx.get(_table18, Value{_index19});
            if (_entry17.isNil()) break;
            Value n_2789 = Value{_index19};
            Value ch_2790 = _entry17;
            Value states_2791 = ctx.get(ctx.get(p_2775, Value{"chains"}), n_2789);
            {
                double _index20 = (([&] { const Value _operand23 = ([&] { const Value _operand24 = ctx.get(ch_2790, Value{"root_swing"}); return _operand24.truth() ? Value{1.0} : _operand24; }()); return !_operand23.truth() ? Value{2.0} : _operand23; }())).number();
                const double _limit21 = static_cast<double>(ctx.length(states_2791));
                for (; _index20 <= _limit21; ++_index20) {
                    Value i_2792 = Value{_index20};
                    if ((ctx.get(required_2778, ctx.get(ctx.get(states_2791, i_2792), Value{"node"}))).truth()) {
                        put(ctx, { states_2791, Value{"publishFrames"}, Value{true} });
                    }
                }
            }
            if (!((ctx.get(states_2791, Value{"publishFrames"})).truth())) {
                put(ctx, { ctx.get(p_2775, Value{"deferred"}), Value{(static_cast<double>(ctx.length(ctx.get(p_2775, Value{"deferred"}))) + 1.0)}, n_2789 });
            }
        }
    }
    return Row{Value{"ordered"}};
}

// IAS reference, line 4222
Row finishOrdered_4222_152(Context& ctx, const Row& args, Cell* sqrt_22) {
    Value p_2794 = args[0];
    Value poses_2795 = args[1];
    Value over_2796 = args[2];
    {
        const Value _table2 = ctx.get(p_2794, Value{"deferred"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value __2797 = Value{_index3};
            Value n_2798 = _entry1;
            const auto _values4 = Row{ctx.get(ctx.get(p_2794, Value{"order"}), n_2798), ctx.get(ctx.get(p_2794, Value{"chains"}), n_2798)};
            Value ch_2799 = _values4[0];
            Value states_2800 = _values4[1];
            {
                double _index5 = 1.0;
                const double _limit6 = static_cast<double>(ctx.length(states_2800));
                for (; _index5 <= _limit6; ++_index5) {
                    Value i_2801 = Value{_index5};
                    Value k_2802 = ctx.get(states_2800, i_2801);
                    {
                        const Value _table8 = k_2802;
                        const Value _key9 = Value{"savedX"};
                        const Value _table10 = k_2802;
                        const Value _key11 = Value{"savedY"};
                        const Value _table12 = k_2802;
                        const Value _key13 = Value{"savedZ"};
                        const auto _values14 = Row{ctx.get(k_2802, Value{1.0}), ctx.get(k_2802, Value{2.0}), ctx.get(k_2802, Value{3.0})};
                        ctx.set(_table12, _key13, _values14[2]);
                        ctx.set(_table10, _key11, _values14[1]);
                        ctx.set(_table8, _key9, _values14[0]);
                    }
                    {
                        const Value _table15 = k_2802;
                        const Value _key16 = Value{1.0};
                        const Value _table17 = k_2802;
                        const Value _key18 = Value{2.0};
                        const Value _table19 = k_2802;
                        const Value _key20 = Value{3.0};
                        const auto _values21 = Row{ctx.get(k_2802, Value{"completeX"}), ctx.get(k_2802, Value{"completeY"}), ctx.get(k_2802, Value{"completeZ"})};
                        ctx.set(_table19, _key20, _values21[2]);
                        ctx.set(_table17, _key18, _values21[1]);
                        ctx.set(_table15, _key16, _values21[0]);
                    }
                }
            }
            writeOverrides_3625_136(ctx, Row{ch_2799, states_2800, poses_2795, over_2796}, sqrt_22);
        }
    }
    {
        const Value _table23 = ctx.get(p_2794, Value{"deferred"});
        for (int _index24 = 1;; ++_index24) {
            const Value _entry22 = ctx.get(_table23, Value{_index24});
            if (_entry22.isNil()) break;
            Value __2803 = Value{_index24};
            Value n_2804 = _entry22;
            {
                const Value _table26 = ctx.get(ctx.get(p_2794, Value{"chains"}), n_2804);
                for (int _index27 = 1;; ++_index27) {
                    const Value _entry25 = ctx.get(_table26, Value{_index27});
                    if (_entry25.isNil()) break;
                    Value __2805 = Value{_index27};
                    Value k_2806 = _entry25;
                    {
                        const Value _table28 = k_2806;
                        const Value _key29 = Value{1.0};
                        const Value _table30 = k_2806;
                        const Value _key31 = Value{2.0};
                        const Value _table32 = k_2806;
                        const Value _key33 = Value{3.0};
                        const auto _values34 = Row{ctx.get(k_2806, Value{"savedX"}), ctx.get(k_2806, Value{"savedY"}), ctx.get(k_2806, Value{"savedZ"})};
                        ctx.set(_table32, _key33, _values34[2]);
                        ctx.set(_table30, _key31, _values34[1]);
                        ctx.set(_table28, _key29, _values34[0]);
                    }
                }
            }
        }
    }
    return {};
}

// IAS reference, line 4242
Row bindIslands_4242_153(Context& ctx, const Row& args) {
    Value p_2808 = args[0];
    Value owner_2809 = ctx.table();
    auto* parent_2810 = ctx.cell(ctx.table());
    {
        const Value _table2 = ctx.get(p_2808, Value{"chains"});
        for (int _index3 = 1;; ++_index3) {
            const Value _entry1 = ctx.get(_table2, Value{_index3});
            if (_entry1.isNil()) break;
            Value i_2816 = Value{_index3};
            Value states_2817 = _entry1;
            put(ctx, { parent_2810->value, i_2816, i_2816 });
            put(ctx, { owner_2809, states_2817, i_2816 });
            {
                const Value _table5 = states_2817;
                for (int _index6 = 1;; ++_index6) {
                    const Value _entry4 = ctx.get(_table5, Value{_index6});
                    if (_entry4.isNil()) break;
                    Value __2818 = Value{_index6};
                    Value k_2819 = _entry4;
                    put(ctx, { owner_2809, k_2819, i_2816 });
                }
            }
        }
    }
    {
        const Value _table8 = ctx.get(p_2808, Value{"links"});
        for (int _index9 = 1;; ++_index9) {
            const Value _entry7 = ctx.get(_table8, Value{_index9});
            if (_entry7.isNil()) break;
            Value __2820 = Value{_index9};
            Value row_2821 = _entry7;
            Value a_2822 = ctx.get(owner_2809, ctx.get(row_2821, Value{"a"}));
            join_4249_155(ctx, Row{a_2822, ctx.get(owner_2809, ctx.get(row_2821, Value{"b"}))}, parent_2810);
            {
                const Value _table11 = ctx.get(ctx.get(row_2821, Value{"source"}), Value{6.0});
                for (int _index12 = 1;; ++_index12) {
                    const Value _entry10 = ctx.get(_table11, Value{_index12});
                    if (_entry10.isNil()) break;
                    Value __2823 = Value{_index12};
                    Value cap_2824 = _entry10;
                    {
                        const Value _table14 = ctx.get(cap_2824, Value{3.0});
                        for (int _index15 = 1;; ++_index15) {
                            const Value _entry13 = ctx.get(_table14, Value{_index15});
                            if (_entry13.isNil()) break;
                            Value __2825 = Value{_index15};
                            Value id_2826 = _entry13;
                            join_4249_155(ctx, Row{a_2822, ctx.get(owner_2809, ctx.get(ctx.get(ctx.get(p_2808, Value{"nodes"}), id_2826), Value{"state"}))}, parent_2810);
                        }
                    }
                }
            }
        }
    }
    {
        const Value _table17 = ([&] { const Value _operand19 = ctx.get(p_2808, Value{"activeDynamic"}); return !_operand19.truth() ? ctx.table() : _operand19; }());
        for (int _index18 = 1;; ++_index18) {
            const Value _entry16 = ctx.get(_table17, Value{_index18});
            if (_entry16.isNil()) break;
            Value __2827 = Value{_index18};
            Value bar_2828 = _entry16;
            Value a_2829 = ctx.get(owner_2809, ctx.get(bar_2828, Value{"ownerA"}));
            join_4249_155(ctx, Row{a_2829, ctx.get(owner_2809, ctx.get(bar_2828, Value{"ownerB"}))}, parent_2810);
            {
                const Value _table21 = ctx.get(bar_2828, Value{"hits"});
                for (int _index22 = 1;; ++_index22) {
                    const Value _entry20 = ctx.get(_table21, Value{_index22});
                    if (_entry20.isNil()) break;
                    Value __2830 = Value{_index22};
                    Value point_2831 = _entry20;
                    join_4249_155(ctx, Row{a_2829, ctx.get(owner_2809, ctx.get(point_2831, Value{"state"}))}, parent_2810);
                }
            }
        }
    }
    const auto _values23 = Row{ctx.table(), ctx.table()};
    Value groups_2832 = _values23[0];
    Value byRoot_2833 = _values23[1];
    {
        const Value _table25 = ctx.get(p_2808, Value{"chains"});
        for (int _index26 = 1;; ++_index26) {
            const Value _entry24 = ctx.get(_table25, Value{_index26});
            if (_entry24.isNil()) break;
            Value i_2834 = Value{_index26};
            Value states_2835 = _entry24;
            Value index_2836 = root_4245_154(ctx, Row{i_2834}, parent_2810)[0];
            Value group_2837 = ctx.get(byRoot_2833, index_2836);
            if (!((group_2837).truth())) {
                group_2837 = ([&] { auto _table27 = ctx.table(); put(ctx, { _table27, Value{"chains"}, ctx.table() }); put(ctx, { _table27, Value{"links"}, ctx.table() }); return _table27; }());
                put(ctx, { groups_2832, Value{(static_cast<double>(ctx.length(groups_2832)) + 1.0)}, group_2837 });
                put(ctx, { byRoot_2833, index_2836, group_2837 });
            }
            put(ctx, { ctx.get(group_2837, Value{"chains"}), Value{(static_cast<double>(ctx.length(ctx.get(group_2837, Value{"chains"}))) + 1.0)}, states_2835 });
            put(ctx, { states_2835, Value{"chain"}, ctx.get(ctx.get(p_2808, Value{"order"}), i_2834) });
            put(ctx, { states_2835, Value{"pointContacts"}, ([&] { const Value _operand28 = Value{!((ctx.get(ctx.get(states_2835, Value{"chain"}), Value{"segment_count"})).truth())}; return !_operand28.truth() ? Value{(ctx.get(ctx.get(states_2835, Value{"chain"}), Value{"segment_count"}) == Value{0.0})} : _operand28; }()) });
            {
                const Value _table30 = ctx.get(states_2835, Value{"groups"});
                for (int _index31 = 1;; ++_index31) {
                    const Value _entry29 = ctx.get(_table30, Value{_index31});
                    if (_entry29.isNil()) break;
                    Value __2838 = Value{_index31};
                    Value mask_2839 = _entry29;
                    Value col_2840 = ctx.get(ctx.get(ctx.get(p_2808, Value{"def"}), Value{"cols"}), ctx.get(mask_2839, Value{"collider"}));
                    if (((ctx.get(col_2840, Value{10.0}) == Value{2.0}) || (ctx.get(col_2840, Value{11.0})).truth())) {
                        put(ctx, { states_2835, Value{"pointContacts"}, Value{false} });
                    }
                }
            }
            {
                const Value _table33 = ctx.get(ctx.get(states_2835, Value{"chain"}), Value{"j"});
                for (int _index34 = 1;; ++_index34) {
                    const Value _entry32 = ctx.get(_table33, Value{_index34});
                    if (_entry32.isNil()) break;
                    Value __2841 = Value{_index34};
                    Value joint_2842 = _entry32;
                    if ((ctx.get(joint_2842, Value{11.0})).truth()) {
                        put(ctx, { states_2835, Value{"pointContacts"}, Value{false} });
                    }
                }
            }
            if (!((ctx.get(states_2835, Value{"pointContacts"})).truth())) {
                put(ctx, { group_2837, Value{"feedback"}, Value{true} });
            }
        }
    }
    {
        const Value _table36 = ctx.get(p_2808, Value{"links"});
        for (int _index37 = 1;; ++_index37) {
            const Value _entry35 = ctx.get(_table36, Value{_index37});
            if (_entry35.isNil()) break;
            Value __2843 = Value{_index37};
            Value row_2844 = _entry35;
            Value group_2845 = ctx.get(byRoot_2833, root_4245_154(ctx, Row{ctx.get(owner_2809, ctx.get(row_2844, Value{"a"}))}, parent_2810)[0]);
            put(ctx, { ctx.get(group_2845, Value{"links"}), Value{(static_cast<double>(ctx.length(ctx.get(group_2845, Value{"links"}))) + 1.0)}, row_2844 });
            if ((ctx.get(row_2844, Value{"edges"})).truth()) {
                {
                    const Value _table38 = ctx.get(row_2844, Value{"a"});
                    const Value _key39 = Value{"stripOutput"};
                    const Value _table40 = ctx.get(row_2844, Value{"b"});
                    const Value _key41 = Value{"stripOutput"};
                    const auto _values42 = Row{Value{true}, Value{true}};
                    ctx.set(_table40, _key41, _values42[1]);
                    ctx.set(_table38, _key39, _values42[0]);
                }
            }
        }
    }
    {
        const Value _table44 = ([&] { const Value _operand46 = ctx.get(p_2808, Value{"activeDynamic"}); return !_operand46.truth() ? ctx.table() : _operand46; }());
        for (int _index45 = 1;; ++_index45) {
            const Value _entry43 = ctx.get(_table44, Value{_index45});
            if (_entry43.isNil()) break;
            Value __2846 = Value{_index45};
            Value bar_2847 = _entry43;
            Value group_2848 = ctx.get(byRoot_2833, root_4245_154(ctx, Row{ctx.get(owner_2809, ctx.get(bar_2847, Value{"ownerA"}))}, parent_2810)[0]);
            {
                const Value _table47 = group_2848;
                const Value _key48 = Value{"feedback"};
                const Value _table49 = group_2848;
                const Value _key50 = Value{"hasCapsules"};
                const auto _values51 = Row{Value{true}, Value{true}};
                ctx.set(_table49, _key50, _values51[1]);
                ctx.set(_table47, _key48, _values51[0]);
            }
        }
    }
    put(ctx, { p_2808, Value{"islands"}, groups_2832 });
    return {};
}

// IAS reference, line 4245
Row root_4245_154(Context& ctx, const Row& args, Cell* parent_2810) {
    Value i_2812 = args[0];
    while ((ctx.get(parent_2810->value, i_2812) != i_2812)) {
        i_2812 = ctx.get(parent_2810->value, i_2812);
    }
    return Row{i_2812};
}

// IAS reference, line 4249
Row join_4249_155(Context& ctx, const Row& args, Cell* parent_2810) {
    Value a_2814 = args[0];
    Value b_2815 = args[1];
    put(ctx, { parent_2810->value, root_4245_154(ctx, Row{b_2815}, parent_2810)[0], root_4245_154(ctx, Row{a_2814}, parent_2810)[0] });
    return {};
}

// IAS reference, line 4306
Row spansChains_4306_156(Context& ctx, const Row& args) {
    Value bar_2850 = args[0];
    const auto _values1 = Row{ctx.get(ctx.get(bar_2850, Value{"ownerA"}), Value{"dynamicChain"}), ctx.get(ctx.get(bar_2850, Value{"ownerB"}), Value{"dynamicChain"})};
    Value a_2851 = _values1[0];
    Value b_2852 = _values1[1];
    {
        double _index2 = 1.0;
        const double _limit3 = static_cast<double>(ctx.length(ctx.get(bar_2850, Value{"hits"})));
        for (; _index2 <= _limit3; ++_index2) {
            Value i_2853 = Value{_index2};
            Value chain_2854 = ctx.get(ctx.get(ctx.get(ctx.get(bar_2850, Value{"hits"}), i_2853), Value{"state"}), Value{"dynamicChain"});
            if (((chain_2854 != a_2851) && (chain_2854 != b_2852))) {
                if ((b_2852 != a_2851)) {
                    return Row{Value{true}};
                }
                b_2852 = chain_2854;
            }
        }
    }
    return Row{Value{false}};
}

} // namespace ias::game::secondary::compiled
