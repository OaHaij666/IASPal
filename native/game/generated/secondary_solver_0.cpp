// IAS secondary motion compiled by tools/native-port/emit.py.
#include "secondary_solver.hpp"

namespace ias::game::secondary::compiled {
// IAS reference, line 5
Row has_node_5_1(Context& ctx, const Row& args) {
    Value u_4 = args[0];
    Value name_5 = args[1];
    return Row{Value{(ctx.get(ctx.get(u_4, Value{"names"}), name_5) != Value{})}};
}

// IAS reference, line 6
Row node_6_2(Context& ctx, const Row& args) {
    Value u_6 = args[0];
    Value name_7 = args[1];
    return Row{ctx.get(ctx.get(u_6, Value{"names"}), name_7)};
}

// IAS reference, line 7
Row scene_graph_parent_7_3(Context& ctx, const Row& args) {
    Value u_8 = args[0];
    Value n_9 = args[1];
    return Row{([&] { const Value _operand1 = ctx.get(u_8, Value{"parents"}); return _operand1.truth() ? ctx.get(ctx.get(u_8, Value{"parents"}), n_9) : _operand1; }())};
}

// IAS reference, line 8
Row set_local_position_8_4(Context& ctx, const Row& args) {
    Value u_10 = args[0];
    Value n_11 = args[1];
    Value p_12 = args[2];
    put(ctx, { ctx.get(u_10, Value{"positions"}), n_11, p_12 });
    return {};
}

// IAS reference, line 9
Row set_local_rotation_9_5(Context& ctx, const Row& args) {
    Value u_13 = args[0];
    Value n_14 = args[1];
    Value q_15 = args[2];
    put(ctx, { ctx.get(u_13, Value{"rotations"}), n_14, q_15 });
    return {};
}

// IAS reference, line 10
Row vector3_10_6(Context& ctx, const Row& args) {
    Value x_17 = args[0];
    Value y_18 = args[1];
    Value z_19 = args[2];
    return Row{ctx.table(Row{x_17, y_18, z_19})};
}

// IAS reference, line 11
Row contacts_11_7(Context& ctx, const Row& args, Cell* atan2_2, Cell* U_3, Cell* unpack_1, Cell* vector3_16) {
    auto* Solver_3569 = ctx.cell(call(ctx, { ctx.function([atan2_2, U_3](Context& host, const Row& args) { return closure_12_8(host, args, atan2_2, U_3); }, {atan2_2, U_3}), Row{} })[0]);
    auto* curve_3637 = ctx.cell(ctx.function([](Context& host, const Row& args) { return curve_6048_205(host, args); }, {}));
    auto* garmentCurve_3644 = ctx.cell(ctx.function([unpack_1](Context& host, const Row& args) { return garmentCurve_6061_206(host, args, unpack_1); }, {unpack_1}));
    auto* garmentKernels_3661 = ctx.cell(ctx.global("IASPalGarmentKernels"));
    Value ruleRotation_3706 = ctx.function([garmentKernels_3661, garmentCurve_3644, unpack_1, atan2_2](Context& host, const Row& args) { return ruleRotation_6154_209(host, args, garmentKernels_3661, garmentCurve_3644, unpack_1, atan2_2); }, {garmentKernels_3661, garmentCurve_3644, unpack_1, atan2_2});
    Value reserveSubsteps_3737 = ctx.function([](Context& host, const Row& args) { return reserveSubsteps_6215_213(host, args); }, {});
    Value sharedSources_3743 = ctx.function([](Context& host, const Row& args) { return sharedSources_6229_214(host, args); }, {});
    auto* sample_3760 = ctx.cell(ctx.function([unpack_1, garmentKernels_3661, garmentCurve_3644, atan2_2](Context& host, const Row& args) { return sample_6260_216(host, args, unpack_1, garmentKernels_3661, garmentCurve_3644, atan2_2); }, {unpack_1, garmentKernels_3661, garmentCurve_3644, atan2_2}));
    if ((ctx.global("IASPalBindSampleKernel")).truth()) {
        sample_3760->value = call(ctx, { ctx.global("IASPalBindSampleKernel"), Row{sharedSources_3743, ruleRotation_3706} })[0];
    }
    auto* blendPose_3801 = ctx.cell(ctx.function([](Context& host, const Row& args) { return blendPose_6368_217(host, args); }, {}));
    auto* interpolateInput_3815 = ctx.cell(ctx.function([blendPose_3801](Context& host, const Row& args) { return interpolateInput_6380_218(host, args, blendPose_3801); }, {blendPose_3801}));
    if ((ctx.global("IASPalInterpolationKernels")).truth()) {
        blendPose_3801->value = ctx.get(ctx.global("IASPalInterpolationKernels"), Value{"blendPose"});
        interpolateInput_3815->value = ctx.get(ctx.global("IASPalInterpolationKernels"), Value{"interpolateInput"});
    }
    auto* writePose_3829 = ctx.cell(ctx.function([U_3, vector3_16](Context& host, const Row& args) { return writePose_6400_219(host, args, U_3, vector3_16); }, {U_3, vector3_16}));
    if ((ctx.global("IASPalWritePose")).truth()) {
        writePose_3829->value = ctx.global("IASPalWritePose");
    }
    auto* anchorLocal_3904 = ctx.cell(ctx.function([Solver_3569](Context& host, const Row& args) { return anchorLocal_6499_223(host, args, Solver_3569); }, {Solver_3569}));
    auto* anchorWorld_3934 = ctx.cell(ctx.function([blendPose_3801, Solver_3569](Context& host, const Row& args) { return anchorWorld_6524_224(host, args, blendPose_3801, Solver_3569); }, {blendPose_3801, Solver_3569}));
    if ((ctx.global("IASPalAnchorKernels")).truth()) {
        {
            const auto _values1 = Row{ctx.get(ctx.global("IASPalAnchorKernels"), Value{"anchorLocal"}), ctx.get(ctx.global("IASPalAnchorKernels"), Value{"anchorWorld"})};
            anchorWorld_3934->value = _values1[1];
            anchorLocal_3904->value = _values1[0];
        }
    }
    auto* stepViews_4001 = ctx.cell(ctx.function([](Context& host, const Row& args) { return stepViews_6615_226(host, args); }, {}));
    if ((ctx.global("IASPalHostKernels")).truth()) {
        stepViews_4001->value = ctx.get(ctx.global("IASPalHostKernels"), Value{"views"});
    }
    Value writeDisplay_4231 = ctx.function([writePose_3829](Context& host, const Row& args) { return writeDisplay_7046_250(host, args, writePose_3829); }, {writePose_3829});
    auto* nativeContactStep_4251 = ctx.cell(([&] { const Value _operand2 = ctx.global("IASPalBindContactClock"); return _operand2.truth() ? call(ctx, { ctx.global("IASPalBindContactClock"), Row{([&] { auto _table3 = ctx.table(); put(ctx, { _table3, Value{"reserve"}, reserveSubsteps_3737 }); put(ctx, { _table3, Value{"interpolate"}, interpolateInput_3815->value }); put(ctx, { _table3, Value{"write"}, writeDisplay_4231 }); put(ctx, { _table3, Value{"tick"}, ctx.get(Solver_3569->value, Value{"componentTick"}) }); put(ctx, { _table3, Value{"step"}, ctx.get(Solver_3569->value, Value{"step"}) }); put(ctx, { _table3, Value{"display"}, ctx.get(Solver_3569->value, Value{"display"}) }); put(ctx, { _table3, Value{"follow"}, ctx.get(Solver_3569->value, Value{"followView"}) }); put(ctx, { _table3, Value{"localize"}, anchorLocal_3904->value }); put(ctx, { _table3, Value{"world"}, anchorWorld_3934->value }); return _table3; }())} })[0] : _operand2; }()));
    auto* step_4252 = ctx.cell(ctx.function([sample_3760, nativeContactStep_4251, Solver_3569, anchorLocal_3904, interpolateInput_3815, anchorWorld_3934, writePose_3829](Context& host, const Row& args) { return step_7092_252(host, args, sample_3760, nativeContactStep_4251, Solver_3569, anchorLocal_3904, interpolateInput_3815, anchorWorld_3934, writePose_3829); }, {sample_3760, nativeContactStep_4251, Solver_3569, anchorLocal_3904, interpolateInput_3815, anchorWorld_3934, writePose_3829}));
    return Row{ctx.function([U_3, Solver_3569, step_4252, stepViews_4001, unpack_1, garmentCurve_3644, curve_3637, garmentKernels_3661, atan2_2](Context& host, const Row& args) { return closure_7208_253(host, args, U_3, Solver_3569, step_4252, stepViews_4001, unpack_1, garmentCurve_3644, curve_3637, garmentKernels_3661, atan2_2); }, {U_3, Solver_3569, step_4252, stepViews_4001, unpack_1, garmentCurve_3644, curve_3637, garmentKernels_3661, atan2_2})};
}

// IAS reference, line 12
Row closure_12_8(Context& ctx, const Row& args, Cell* atan2_2, Cell* U_3) {
    auto* M_21 = ctx.cell(ctx.table());
    const auto _values1 = Row{ctx.get(ctx.global("math"), Value{"sqrt"}), ctx.get(ctx.global("math"), Value{"max"}), ctx.get(ctx.global("math"), Value{"min"}), ctx.get(ctx.global("math"), Value{"abs"})};
    auto* sqrt_22 = ctx.cell(_values1[0]);
    auto* max_23 = ctx.cell(_values1[1]);
    auto* min_24 = ctx.cell(_values1[2]);
    auto* abs_25 = ctx.cell(_values1[3]);
    auto* Contacts_431 = ctx.cell(call(ctx, { ctx.function([](Context& host, const Row& args) { return closure_16_9(host, args); }, {}), Row{} })[0]);
    auto* updateColliderBounds_487 = ctx.cell(ctx.function([](Context& host, const Row& args) { return updateColliderBounds_572_33(host, args); }, {}));
    if ((ctx.global("IASPalBroadphaseKernels")).truth()) {
        updateColliderBounds_487->value = ctx.get(ctx.global("IASPalBroadphaseKernels"), Value{"updateColliderBounds"});
    }
    Value collider_points_494 = ctx.function([updateColliderBounds_487, Contacts_431, abs_25, sqrt_22](Context& host, const Row& args) { return collider_points_586_34(host, args, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22); }, {updateColliderBounds_487, Contacts_431, abs_25, sqrt_22});
    auto* pushEdge_518 = ctx.cell(Value{});
    auto* linkProjection_669 = ctx.cell(ctx.function([sqrt_22, min_24](Context& host, const Row& args) { return linkProjection_870_55(host, args, sqrt_22, min_24); }, {sqrt_22, min_24}));
    linkProjection_669->value = ([&] { const Value _operand2 = ctx.global("IASPalLinkProjection"); return !_operand2.truth() ? linkProjection_669->value : _operand2; }());
    auto* stripFrames_765 = ctx.cell(ctx.function([atan2_2, sqrt_22](Context& host, const Row& args) { return stripFrames_1001_61(host, args, atan2_2, sqrt_22); }, {atan2_2, sqrt_22}));
    if ((ctx.global("IASPalStripFrameKernels")).truth()) {
        stripFrames_765->value = ctx.get(ctx.global("IASPalStripFrameKernels"), Value{"stripFrames"});
    }
    auto* dynamicEndpoints_1040 = ctx.cell(ctx.function([](Context& host, const Row& args) { return dynamicEndpoints_1505_76(host, args); }, {}));
    if ((ctx.global("IASPalContactKernels")).truth()) {
        dynamicEndpoints_1040->value = ctx.get(ctx.global("IASPalContactKernels"), Value{"dynamicEndpoints"});
    }
    Value translateNode_1092 = ctx.function([min_24, abs_25](Context& host, const Row& args) { return translateNode_1606_79(host, args, min_24, abs_25); }, {min_24, abs_25});
    Value pushDynamic_1166 = ctx.function([min_24, pushEdge_518, abs_25, max_23](Context& host, const Row& args) { return pushDynamic_1697_83(host, args, min_24, pushEdge_518, abs_25, max_23); }, {min_24, pushEdge_518, abs_25, max_23});
    Value dynamicParticles_1350 = ctx.function([sqrt_22, max_23, min_24, pushEdge_518, abs_25](Context& host, const Row& args) { return dynamicParticles_1952_90(host, args, sqrt_22, max_23, min_24, pushEdge_518, abs_25); }, {sqrt_22, max_23, min_24, pushEdge_518, abs_25});
    Value pushDynamicBody_1378 = ctx.function([min_24, abs_25, max_23, pushEdge_518](Context& host, const Row& args) { return pushDynamicBody_2010_91(host, args, min_24, abs_25, max_23, pushEdge_518); }, {min_24, abs_25, max_23, pushEdge_518});
    Value rememberDynamic_1482 = ctx.function([dynamicEndpoints_1040, sqrt_22, atan2_2, min_24, max_23, abs_25](Context& host, const Row& args) { return rememberDynamic_2163_94(host, args, dynamicEndpoints_1040, sqrt_22, atan2_2, min_24, max_23, abs_25); }, {dynamicEndpoints_1040, sqrt_22, atan2_2, min_24, max_23, abs_25});
    auto* projectDynamic_1545 = ctx.cell(ctx.function([sqrt_22, abs_25, max_23, dynamicEndpoints_1040, min_24, Contacts_431, pushEdge_518](Context& host, const Row& args) { return projectDynamic_2285_100(host, args, sqrt_22, abs_25, max_23, dynamicEndpoints_1040, min_24, Contacts_431, pushEdge_518); }, {sqrt_22, abs_25, max_23, dynamicEndpoints_1040, min_24, Contacts_431, pushEdge_518}));
    if ((ctx.global("IASPalContactKernels")).truth()) {
        projectDynamic_1545->value = call(ctx, { ctx.get(ctx.global("IASPalContactKernels"), Value{"bindProjectDynamic"}), Row{pushDynamic_1166, pushDynamicBody_1378, dynamicParticles_1350, translateNode_1092} })[0];
    }
    put(ctx, { M_21->value, Value{"attachedPose"}, ctx.function([](Context& host, const Row& args) { return attachedPose_2371_104(host, args); }, {}) });
    auto* coneDirection_1620 = ctx.cell(ctx.function([sqrt_22](Context& host, const Row& args) { return coneDirection_2385_106(host, args, sqrt_22); }, {sqrt_22}));
    if ((ctx.global("IASPalStripFrameKernels")).truth()) {
        coneDirection_1620->value = ctx.get(ctx.global("IASPalStripFrameKernels"), Value{"coneDirection"});
    }
    auto* masks_1636 = ctx.cell(call(ctx, { ctx.global("setmetatable"), Row{ctx.table(), ([&] { auto _table3 = ctx.table(); put(ctx, { _table3, Value{"__mode"}, Value{"k"} }); return _table3; }())} })[0]);
    auto* tailSetup_1650 = ctx.cell(Value{});
    put(ctx, { M_21->value, Value{"new"}, ctx.function([tailSetup_1650, masks_1636, max_23](Context& host, const Row& args) { return new_2422_108(host, args, tailSetup_1650, masks_1636, max_23); }, {tailSetup_1650, masks_1636, max_23}) });
    put(ctx, { M_21->value, Value{"reset"}, ctx.function([](Context& host, const Row& args) { return reset_2520_109(host, args); }, {}) });
    put(ctx, { M_21->value, Value{"prepareSnapshots"}, ctx.function([](Context& host, const Row& args) { return prepareSnapshots_2546_110(host, args); }, {}) });
    auto* edgeFrame_1721 = ctx.cell(ctx.function([sqrt_22, abs_25](Context& host, const Row& args) { return edgeFrame_2573_112(host, args, sqrt_22, abs_25); }, {sqrt_22, abs_25}));
    if ((ctx.global("IASPalBroadphaseKernels")).truth()) {
        edgeFrame_1721->value = ctx.get(ctx.global("IASPalBroadphaseKernels"), Value{"edgeFrame"});
    }
    auto* fitChain_1770 = ctx.cell(ctx.function([sqrt_22, abs_25, coneDirection_1620, atan2_2, min_24, max_23](Context& host, const Row& args) { return fitChain_2623_115(host, args, sqrt_22, abs_25, coneDirection_1620, atan2_2, min_24, max_23); }, {sqrt_22, abs_25, coneDirection_1620, atan2_2, min_24, max_23}));
    if ((ctx.global("IASPalChainKernels")).truth()) {
        fitChain_1770->value = ctx.get(ctx.global("IASPalChainKernels"), Value{"fitChain"});
    }
    pushEdge_518->value = ctx.function([min_24, max_23, sqrt_22, abs_25](Context& host, const Row& args) { return pushEdge_2716_116(host, args, min_24, max_23, sqrt_22, abs_25); }, {min_24, max_23, sqrt_22, abs_25});
    if ((ctx.global("IASPalTailKernels")).truth()) {
        pushEdge_518->value = ctx.get(ctx.global("IASPalTailKernels"), Value{"pushEdge"});
    }
    auto* projectImpact_1851 = ctx.cell(ctx.function([pushEdge_518](Context& host, const Row& args) { return projectImpact_2759_117(host, args, pushEdge_518); }, {pushEdge_518}));
    if ((ctx.global("IASPalContactKernels")).truth()) {
        projectImpact_1851->value = ctx.get(ctx.global("IASPalContactKernels"), Value{"projectImpact"});
    }
    auto* sweptImpact_1882 = ctx.cell(ctx.function([Contacts_431, max_23](Context& host, const Row& args) { return sweptImpact_2781_120(host, args, Contacts_431, max_23); }, {Contacts_431, max_23}));
    if ((ctx.global("IASPalContactKernels")).truth()) {
        sweptImpact_1882->value = ctx.get(ctx.global("IASPalContactKernels"), Value{"sweptImpact"});
    }
    auto* activeContacts_1918 = ctx.cell(ctx.function([](Context& host, const Row& args) { return activeContacts_2851_121(host, args); }, {}));
    if ((ctx.global("IASPalBroadphaseKernels")).truth()) {
        activeContacts_1918->value = ctx.get(ctx.global("IASPalBroadphaseKernels"), Value{"activeContacts"});
    }
    auto* refreshEdge_2009 = ctx.cell(ctx.function([Contacts_431, max_23](Context& host, const Row& args) { return refreshEdge_3019_123(host, args, Contacts_431, max_23); }, {Contacts_431, max_23}));
    if ((ctx.global("IASPalContactKernels")).truth()) {
        refreshEdge_2009->value = ctx.get(ctx.global("IASPalContactKernels"), Value{"refreshEdge"});
    }
    auto* carryImpact_2039 = ctx.cell(ctx.function([min_24, max_23](Context& host, const Row& args) { return carryImpact_3055_125(host, args, min_24, max_23); }, {min_24, max_23}));
    if ((ctx.global("IASPalContactKernels")).truth()) {
        carryImpact_2039->value = ctx.get(ctx.global("IASPalContactKernels"), Value{"carryImpact"});
    }
    auto* fitContactCone_2099 = ctx.cell(ctx.function([coneDirection_1620, sqrt_22, min_24, max_23](Context& host, const Row& args) { return fitContactCone_3109_128(host, args, coneDirection_1620, sqrt_22, min_24, max_23); }, {coneDirection_1620, sqrt_22, min_24, max_23}));
    if ((ctx.global("IASPalChainKernels")).truth()) {
        fitContactCone_2099->value = ctx.get(ctx.global("IASPalChainKernels"), Value{"fitContactCone"});
    }
    auto* separateEdge_2137 = ctx.cell(ctx.function([pushEdge_518, max_23, min_24, fitContactCone_2099, Contacts_431, abs_25, sqrt_22](Context& host, const Row& args) { return separateEdge_3141_129(host, args, pushEdge_518, max_23, min_24, fitContactCone_2099, Contacts_431, abs_25, sqrt_22); }, {pushEdge_518, max_23, min_24, fitContactCone_2099, Contacts_431, abs_25, sqrt_22}));
    if ((ctx.global("IASPalContactKernels")).truth()) {
        separateEdge_2137->value = call(ctx, { ctx.get(ctx.global("IASPalContactKernels"), Value{"bindSeparateEdge"}), Row{fitContactCone_2099->value} })[0];
    }
    auto* displacePoint_2181 = ctx.cell(ctx.function([sqrt_22, pushEdge_518, Contacts_431](Context& host, const Row& args) { return displacePoint_3188_130(host, args, sqrt_22, pushEdge_518, Contacts_431); }, {sqrt_22, pushEdge_518, Contacts_431}));
    auto* projectPoint_2203 = ctx.cell(ctx.function([max_23, min_24, sqrt_22, pushEdge_518, projectImpact_1851, displacePoint_2181](Context& host, const Row& args) { return projectPoint_3209_131(host, args, max_23, min_24, sqrt_22, pushEdge_518, projectImpact_1851, displacePoint_2181); }, {max_23, min_24, sqrt_22, pushEdge_518, projectImpact_1851, displacePoint_2181}));
    auto* pointPass_2218 = ctx.cell(ctx.function([projectPoint_2203](Context& host, const Row& args) { return pointPass_3239_132(host, args, projectPoint_2203); }, {projectPoint_2203}));
    if ((ctx.global("IASPalContactKernels")).truth()) {
        displacePoint_2181->value = ctx.get(ctx.global("IASPalContactKernels"), Value{"displacePoint"});
        projectPoint_2203->value = ctx.get(ctx.global("IASPalContactKernels"), Value{"projectPoint"});
        pointPass_2218->value = ctx.get(ctx.global("IASPalContactKernels"), Value{"pointPass"});
    }
    auto* integrate_2333 = ctx.cell(ctx.function([edgeFrame_1721, sqrt_22, coneDirection_1620, max_23, min_24, atan2_2](Context& host, const Row& args) { return integrate_3508_135(host, args, edgeFrame_1721, sqrt_22, coneDirection_1620, max_23, min_24, atan2_2); }, {edgeFrame_1721, sqrt_22, coneDirection_1620, max_23, min_24, atan2_2}));
    if ((ctx.global("IASPalChainKernels")).truth()) {
        integrate_2333->value = ctx.get(ctx.global("IASPalChainKernels"), Value{"integrateContact"});
    }
    Value writeOverrides_2417 = ctx.function([sqrt_22](Context& host, const Row& args) { return writeOverrides_3625_136(host, args, sqrt_22); }, {sqrt_22});
    tailSetup_1650->value = ctx.function([abs_25](Context& host, const Row& args) { return tailSetup_3673_137(host, args, abs_25); }, {abs_25});
    auto* validTail_2544 = ctx.cell(ctx.function([dynamicEndpoints_1040, max_23, min_24, Contacts_431](Context& host, const Row& args) { return validTail_3806_141(host, args, dynamicEndpoints_1040, max_23, min_24, Contacts_431); }, {dynamicEndpoints_1040, max_23, min_24, Contacts_431}));
    if ((ctx.global("IASPalContactKernels")).truth()) {
        validTail_2544->value = ctx.get(ctx.global("IASPalContactKernels"), Value{"validTail"});
    }
    auto* validTailParticles_2597 = ctx.cell(ctx.function([dynamicEndpoints_1040, min_24, max_23, sqrt_22](Context& host, const Row& args) { return validTailParticles_3848_143(host, args, dynamicEndpoints_1040, min_24, max_23, sqrt_22); }, {dynamicEndpoints_1040, min_24, max_23, sqrt_22}));
    if ((ctx.global("IASPalTailKernels")).truth()) {
        validTailParticles_2597->value = ctx.function([dynamicEndpoints_1040](Context& host, const Row& args) { return validTailParticles_3877_144(host, args, dynamicEndpoints_1040); }, {dynamicEndpoints_1040});
    }
    Value publishOffsetFrames_2624 = ctx.function([max_23, sqrt_22](Context& host, const Row& args) { return publishOffsetFrames_3883_145(host, args, max_23, sqrt_22); }, {max_23, sqrt_22});
    auto* recoverTails_2648 = ctx.cell(ctx.function([min_24, validTail_2544, validTailParticles_2597, sqrt_22, max_23, abs_25](Context& host, const Row& args) { return recoverTails_3902_146(host, args, min_24, validTail_2544, validTailParticles_2597, sqrt_22, max_23, abs_25); }, {min_24, validTail_2544, validTailParticles_2597, sqrt_22, max_23, abs_25}));
    if ((ctx.global("IASPalTailKernels")).truth()) {
        recoverTails_2648->value = call(ctx, { ctx.get(ctx.global("IASPalTailKernels"), Value{"bindRecovery"}), Row{validTail_2544->value, validTailParticles_2597->value, publishOffsetFrames_2624, writeOverrides_2417} })[0];
    }
    Value tailWeight_2680 = ctx.function([abs_25, max_23, min_24](Context& host, const Row& args) { return tailWeight_3975_147(host, args, abs_25, max_23, min_24); }, {abs_25, max_23, min_24});
    Value solveIslands_2861 = ctx.function([linkProjection_669, max_23, projectDynamic_1545, sweptImpact_1882, fitChain_1770, stripFrames_765, sqrt_22, min_24, coneDirection_1620, activeContacts_1918, projectImpact_1851, pushEdge_518, Contacts_431, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, dynamicEndpoints_1040, atan2_2, abs_25](Context& host, const Row& args) { return solveIslands_4336_158(host, args, linkProjection_669, max_23, projectDynamic_1545, sweptImpact_1882, fitChain_1770, stripFrames_765, sqrt_22, min_24, coneDirection_1620, activeContacts_1918, projectImpact_1851, pushEdge_518, Contacts_431, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, dynamicEndpoints_1040, atan2_2, abs_25); }, {linkProjection_669, max_23, projectDynamic_1545, sweptImpact_1882, fitChain_1770, stripFrames_765, sqrt_22, min_24, coneDirection_1620, activeContacts_1918, projectImpact_1851, pushEdge_518, Contacts_431, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, dynamicEndpoints_1040, atan2_2, abs_25});
    auto* generation_3014 = ctx.cell(Value{0.0});
    Value borrowComponents_3015 = ctx.function([generation_3014](Context& host, const Row& args) { return borrowComponents_4665_167(host, args, generation_3014); }, {generation_3014});
    Value saveComponent_3039 = ctx.function([](Context& host, const Row& args) { return saveComponent_4728_168(host, args); }, {});
    put(ctx, { M_21->value, Value{"followView"}, ctx.function([](Context& host, const Row& args) { return followView_4771_169(host, args); }, {}) });
    put(ctx, { M_21->value, Value{"componentTick"}, ctx.function([](Context& host, const Row& args) { return componentTick_4814_170(host, args); }, {}) });
    put(ctx, { M_21->value, Value{"canSampleStrips"}, ctx.function([](Context& host, const Row& args) { return canSampleStrips_4939_176(host, args); }, {}) });
    put(ctx, { M_21->value, Value{"contactViews"}, ctx.function([U_3, M_21](Context& host, const Row& args) { return contactViews_5003_178(host, args, U_3, M_21); }, {U_3, M_21}) });
    Value solveStrips_3211 = ctx.function([min_24, linkProjection_669, sweptImpact_1882, projectDynamic_1545, max_23, fitChain_1770, stripFrames_765, sqrt_22, dynamicEndpoints_1040, pushEdge_518, abs_25, Contacts_431, coneDirection_1620, activeContacts_1918, projectImpact_1851, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, atan2_2](Context& host, const Row& args) { return solveStrips_5071_180(host, args, min_24, linkProjection_669, sweptImpact_1882, projectDynamic_1545, max_23, fitChain_1770, stripFrames_765, sqrt_22, dynamicEndpoints_1040, pushEdge_518, abs_25, Contacts_431, coneDirection_1620, activeContacts_1918, projectImpact_1851, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, atan2_2); }, {min_24, linkProjection_669, sweptImpact_1882, projectDynamic_1545, max_23, fitChain_1770, stripFrames_765, sqrt_22, dynamicEndpoints_1040, pushEdge_518, abs_25, Contacts_431, coneDirection_1620, activeContacts_1918, projectImpact_1851, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, atan2_2});
    Value prepareGuidedLinks_3243 = ctx.function([sqrt_22, max_23](Context& host, const Row& args) { return prepareGuidedLinks_5181_181(host, args, sqrt_22, max_23); }, {sqrt_22, max_23});
    Value resolveStripPoints_3256 = ctx.function([sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, pointPass_2218, displacePoint_2181, sqrt_22, min_24](Context& host, const Row& args) { return resolveStripPoints_5217_182(host, args, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, pointPass_2218, displacePoint_2181, sqrt_22, min_24); }, {sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, Contacts_431, carryImpact_2039, fitChain_1770, pointPass_2218, displacePoint_2181, sqrt_22, min_24});
    auto* directStep_3285 = ctx.cell(ctx.function([integrate_2333, generation_3014, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, carryImpact_2039, fitChain_1770, pointPass_2218, displacePoint_2181, min_24, linkProjection_669, projectDynamic_1545, stripFrames_765, coneDirection_1620, dynamicEndpoints_1040, atan2_2](Context& host, const Row& args) { return directStep_5284_183(host, args, integrate_2333, generation_3014, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, carryImpact_2039, fitChain_1770, pointPass_2218, displacePoint_2181, min_24, linkProjection_669, projectDynamic_1545, stripFrames_765, coneDirection_1620, dynamicEndpoints_1040, atan2_2); }, {integrate_2333, generation_3014, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, carryImpact_2039, fitChain_1770, pointPass_2218, displacePoint_2181, min_24, linkProjection_669, projectDynamic_1545, stripFrames_765, coneDirection_1620, dynamicEndpoints_1040, atan2_2}));
    auto* directDisplay_3297 = ctx.cell(ctx.function([edgeFrame_1721, fitChain_1770, recoverTails_2648, generation_3014, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, max_23, min_24, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, pushEdge_518, carryImpact_2039, pointPass_2218, displacePoint_2181, linkProjection_669, projectDynamic_1545, stripFrames_765, dynamicEndpoints_1040, coneDirection_1620, atan2_2](Context& host, const Row& args) { return directDisplay_5312_184(host, args, edgeFrame_1721, fitChain_1770, recoverTails_2648, generation_3014, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, max_23, min_24, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, pushEdge_518, carryImpact_2039, pointPass_2218, displacePoint_2181, linkProjection_669, projectDynamic_1545, stripFrames_765, dynamicEndpoints_1040, coneDirection_1620, atan2_2); }, {edgeFrame_1721, fitChain_1770, recoverTails_2648, generation_3014, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, max_23, min_24, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, pushEdge_518, carryImpact_2039, pointPass_2218, displacePoint_2181, linkProjection_669, projectDynamic_1545, stripFrames_765, dynamicEndpoints_1040, coneDirection_1620, atan2_2}));
    if ((ctx.global("IASPalBindDirectHost")).truth()) {
        {
            const auto _values4 = call(ctx, { ctx.global("IASPalBindDirectHost"), Row{borrowComponents_3015, collider_points_494, integrate_2333->value, resolveStripPoints_3256, writeOverrides_2417, prepareGuidedLinks_3243, solveIslands_2861, solveStrips_3211, saveComponent_3039, tailWeight_2680, edgeFrame_1721->value, fitChain_1770->value, recoverTails_2648->value, rememberDynamic_1482} });
            directDisplay_3297->value = _values4[1];
            directStep_3285->value = _values4[0];
        }
    }
    put(ctx, { M_21->value, Value{"bindIndependent"}, ctx.function([max_23](Context& host, const Row& args) { return bindIndependent_5427_186(host, args, max_23); }, {max_23}) });
    put(ctx, { M_21->value, Value{"bindLive"}, ctx.function([](Context& host, const Row& args) { return bindLive_5626_188(host, args); }, {}) });
    auto* solveOrdered_3443 = ctx.cell(ctx.function([sweptImpact_1882, edgeFrame_1721, fitChain_1770, stripFrames_765, max_23, linkProjection_669, projectDynamic_1545, sqrt_22, min_24, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, pushEdge_518, Contacts_431, carryImpact_2039, pointPass_2218, displacePoint_2181, dynamicEndpoints_1040, atan2_2, abs_25](Context& host, const Row& args) { return solveOrdered_5674_190(host, args, sweptImpact_1882, edgeFrame_1721, fitChain_1770, stripFrames_765, max_23, linkProjection_669, projectDynamic_1545, sqrt_22, min_24, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, pushEdge_518, Contacts_431, carryImpact_2039, pointPass_2218, displacePoint_2181, dynamicEndpoints_1040, atan2_2, abs_25); }, {sweptImpact_1882, edgeFrame_1721, fitChain_1770, stripFrames_765, max_23, linkProjection_669, projectDynamic_1545, sqrt_22, min_24, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, pushEdge_518, Contacts_431, carryImpact_2039, pointPass_2218, displacePoint_2181, dynamicEndpoints_1040, atan2_2, abs_25}));
    auto* fitGroups_3461 = ctx.cell(ctx.function([solveOrdered_3443, sweptImpact_1882, fitChain_1770, max_23, abs_25, sqrt_22, min_24, linkProjection_669, projectDynamic_1545, stripFrames_765, dynamicEndpoints_1040, pushEdge_518, Contacts_431, coneDirection_1620, activeContacts_1918, projectImpact_1851, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, atan2_2, edgeFrame_1721](Context& host, const Row& args) { return fitGroups_5718_191(host, args, solveOrdered_3443, sweptImpact_1882, fitChain_1770, max_23, abs_25, sqrt_22, min_24, linkProjection_669, projectDynamic_1545, stripFrames_765, dynamicEndpoints_1040, pushEdge_518, Contacts_431, coneDirection_1620, activeContacts_1918, projectImpact_1851, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, atan2_2, edgeFrame_1721); }, {solveOrdered_3443, sweptImpact_1882, fitChain_1770, max_23, abs_25, sqrt_22, min_24, linkProjection_669, projectDynamic_1545, stripFrames_765, dynamicEndpoints_1040, pushEdge_518, Contacts_431, coneDirection_1620, activeContacts_1918, projectImpact_1851, refreshEdge_2009, separateEdge_2137, projectPoint_2203, carryImpact_2039, pointPass_2218, displacePoint_2181, atan2_2, edgeFrame_1721}));
    put(ctx, { M_21->value, Value{"prepareSwing"}, ctx.function([projectDynamic_1545, sweptImpact_1882, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, dynamicEndpoints_1040, atan2_2, min_24, max_23](Context& host, const Row& args) { return prepareSwing_5792_193(host, args, projectDynamic_1545, sweptImpact_1882, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, dynamicEndpoints_1040, atan2_2, min_24, max_23); }, {projectDynamic_1545, sweptImpact_1882, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, dynamicEndpoints_1040, atan2_2, min_24, max_23}) });
    put(ctx, { M_21->value, Value{"step"}, ctx.function([directStep_3285, fitGroups_3461, integrate_2333, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, generation_3014, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, carryImpact_2039, fitChain_1770, pointPass_2218, displacePoint_2181, min_24, solveOrdered_3443, linkProjection_669, projectDynamic_1545, stripFrames_765, dynamicEndpoints_1040, coneDirection_1620, atan2_2, edgeFrame_1721](Context& host, const Row& args) { return step_5822_196(host, args, directStep_3285, fitGroups_3461, integrate_2333, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, generation_3014, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, carryImpact_2039, fitChain_1770, pointPass_2218, displacePoint_2181, min_24, solveOrdered_3443, linkProjection_669, projectDynamic_1545, stripFrames_765, dynamicEndpoints_1040, coneDirection_1620, atan2_2, edgeFrame_1721); }, {directStep_3285, fitGroups_3461, integrate_2333, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, generation_3014, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, max_23, pushEdge_518, carryImpact_2039, fitChain_1770, pointPass_2218, displacePoint_2181, min_24, solveOrdered_3443, linkProjection_669, projectDynamic_1545, stripFrames_765, dynamicEndpoints_1040, coneDirection_1620, atan2_2, edgeFrame_1721}) });
    put(ctx, { M_21->value, Value{"display"}, ctx.function([directDisplay_3297, edgeFrame_1721, fitChain_1770, recoverTails_2648, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, generation_3014, max_23, min_24, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, pushEdge_518, carryImpact_2039, pointPass_2218, displacePoint_2181, solveOrdered_3443, linkProjection_669, projectDynamic_1545, stripFrames_765, dynamicEndpoints_1040, coneDirection_1620, atan2_2](Context& host, const Row& args) { return display_5872_197(host, args, directDisplay_3297, edgeFrame_1721, fitChain_1770, recoverTails_2648, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, generation_3014, max_23, min_24, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, pushEdge_518, carryImpact_2039, pointPass_2218, displacePoint_2181, solveOrdered_3443, linkProjection_669, projectDynamic_1545, stripFrames_765, dynamicEndpoints_1040, coneDirection_1620, atan2_2); }, {directDisplay_3297, edgeFrame_1721, fitChain_1770, recoverTails_2648, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22, generation_3014, max_23, min_24, sweptImpact_1882, activeContacts_1918, refreshEdge_2009, separateEdge_2137, projectPoint_2203, projectImpact_1851, pushEdge_518, carryImpact_2039, pointPass_2218, displacePoint_2181, solveOrdered_3443, linkProjection_669, projectDynamic_1545, stripFrames_765, dynamicEndpoints_1040, coneDirection_1620, atan2_2}) });
    return Row{M_21->value};
}

// IAS reference, line 16
Row closure_16_9(Context& ctx, const Row& args) {
    auto* M_26 = ctx.cell(ctx.table());
    const auto _values1 = Row{ctx.get(ctx.global("math"), Value{"sqrt"}), ctx.get(ctx.global("math"), Value{"abs"}), ctx.get(ctx.global("math"), Value{"min"}), ctx.get(ctx.global("math"), Value{"max"})};
    auto* sqrt_27 = ctx.cell(_values1[0]);
    auto* abs_28 = ctx.cell(_values1[1]);
    auto* min_29 = ctx.cell(_values1[2]);
    auto* max_30 = ctx.cell(_values1[3]);
    auto* tiny2_31 = ctx.cell(Value{1e-24});
    auto* contact_slop_32 = ctx.cell(Value{1e-7});
    put(ctx, { M_26->value, Value{"closest"}, ctx.function([tiny2_31, sqrt_27, max_30, abs_28, min_29](Context& host, const Row& args) { return closest_115_15(host, args, tiny2_31, sqrt_27, max_30, abs_28, min_29); }, {tiny2_31, sqrt_27, max_30, abs_28, min_29}) });
    put(ctx, { M_26->value, Value{"near"}, ctx.function([](Context& host, const Row& args) { return near_194_16(host, args); }, {}) });
    put(ctx, { M_26->value, Value{"prepare"}, ctx.function([contact_slop_32, max_30, min_29, sqrt_27, abs_28, tiny2_31](Context& host, const Row& args) { return prepare_253_20(host, args, contact_slop_32, max_30, min_29, sqrt_27, abs_28, tiny2_31); }, {contact_slop_32, max_30, min_29, sqrt_27, abs_28, tiny2_31}) });
    const auto _values2 = Row{ctx.table(), ctx.table(), ctx.table()};
    auto* edge_a_286 = ctx.cell(_values2[0]);
    auto* edge_b_287 = ctx.cell(_values2[1]);
    auto* body_288 = ctx.cell(_values2[2]);
    Value final_support_300 = ctx.function([](Context& host, const Row& args) { return final_support_374_24(host, args); }, {});
    put(ctx, { M_26->value, Value{"support"}, final_support_300 });
    auto* bodyBox_394 = ctx.cell(ctx.table());
    const auto _values3 = Row{ctx.table(Row{ctx.table(), ctx.table()}), ctx.table(Row{ctx.table(), ctx.table()})};
    auto* cloth_a_395 = ctx.cell(_values3[0]);
    auto* cloth_b_396 = ctx.cell(_values3[1]);
    put(ctx, { M_26->value, Value{"find"}, ctx.function([bodyBox_394, cloth_a_395, cloth_b_396, min_29, contact_slop_32, max_30, M_26, body_288, abs_28, edge_a_286, edge_b_287, tiny2_31, sqrt_27](Context& host, const Row& args) { return find_485_26(host, args, bodyBox_394, cloth_a_395, cloth_b_396, min_29, contact_slop_32, max_30, M_26, body_288, abs_28, edge_a_286, edge_b_287, tiny2_31, sqrt_27); }, {bodyBox_394, cloth_a_395, cloth_b_396, min_29, contact_slop_32, max_30, M_26, body_288, abs_28, edge_a_286, edge_b_287, tiny2_31, sqrt_27}) });
    if ((ctx.global("IASPalContactKernels")).truth()) {
        put(ctx, { M_26->value, Value{"closest"}, ctx.get(ctx.global("IASPalContactKernels"), Value{"closest"}) });
        put(ctx, { M_26->value, Value{"prepare"}, ctx.get(ctx.global("IASPalContactKernels"), Value{"prepare"}) });
        put(ctx, { M_26->value, Value{"find"}, ctx.get(ctx.global("IASPalContactKernels"), Value{"find"}) });
    }
    return Row{M_26->value};
}

// IAS reference, line 23
Row clamp_23_10(Context& ctx, const Row& args, Cell* max_30, Cell* min_29) {
    Value x_34 = args[0];
    Value lo_35 = args[1];
    Value hi_36 = args[2];
    return Row{Value{std::max((lo_35).number(), std::min((hi_36).number(), (x_34).number()))}};
}

// IAS reference, line 28
Row best_parameter_28_11(Context& ctx, const Row& args, Cell* tiny2_31, Cell* sqrt_27, Cell* max_30, Cell* min_29) {
    Value px_38 = args[0];
    Value py_39 = args[1];
    Value pz_40 = args[2];
    Value vx_41 = args[3];
    Value vy_42 = args[4];
    Value vz_43 = args[5];
    Value dr_44 = args[6];
    Value lo_45 = args[7];
    Value hi_46 = args[8];
    Value speed2_47 = Value{((((vx_41).number() * (vx_41).number()) + ((vy_42).number() * (vy_42).number())) + ((vz_43).number() * (vz_43).number()))};
    if ((speed2_47 <= tiny2_31->value)) {
        return Row{([&] { const Value _operand1 = ([&] { const Value _operand2 = Value{(Value{0.0} < dr_44)}; return _operand2.truth() ? hi_46 : _operand2; }()); return !_operand1.truth() ? lo_45 : _operand1; }())};
    }
    Value center_48 = Value{((-((((px_38).number() * (vx_41).number()) + ((py_39).number() * (vy_42).number())) + ((pz_40).number() * (vz_43).number()))) / (speed2_47).number())};
    if ((dr_44 == Value{0.0})) {
        return clamp_23_10(ctx, Row{center_48, lo_45, hi_46}, max_30, min_29);
    }
    if ((speed2_47 <= Value{((dr_44).number() * (dr_44).number())})) {
        return Row{([&] { const Value _operand3 = ([&] { const Value _operand4 = Value{(Value{0.0} < dr_44)}; return _operand4.truth() ? hi_46 : _operand4; }()); return !_operand3.truth() ? lo_45 : _operand3; }())};
    }
    const auto _values5 = Row{Value{((px_38).number() + ((center_48).number() * (vx_41).number()))}, Value{((py_39).number() + ((center_48).number() * (vy_42).number()))}, Value{((pz_40).number() + ((center_48).number() * (vz_43).number()))}};
    Value x_49 = _values5[0];
    Value y_50 = _values5[1];
    Value z_51 = _values5[2];
    Value shift_52 = Value{((dr_44).number() * std::sqrt((((((x_49).number() * (x_49).number()) + ((y_50).number() * (y_50).number())) + ((z_51).number() * (z_51).number())) / ((speed2_47).number() * ((speed2_47).number() - ((dr_44).number() * (dr_44).number()))))))};
    return clamp_23_10(ctx, Row{Value{((center_48).number() + (shift_52).number())}, lo_45, hi_46}, max_30, min_29);
}

// IAS reference, line 39
Row degenerate_normal_39_12(Context& ctx, const Row& args, Cell* max_30, Cell* tiny2_31, Cell* abs_28, Cell* min_29, Cell* sqrt_27) {
    Value dx_54 = args[0];
    Value dy_55 = args[1];
    Value dz_56 = args[2];
    Value ux_57 = args[3];
    Value uy_58 = args[4];
    Value uz_59 = args[5];
    const auto _values1 = Row{Value{(((dy_55).number() * (uz_59).number()) - ((dz_56).number() * (uy_58).number()))}, Value{(((dz_56).number() * (ux_57).number()) - ((dx_54).number() * (uz_59).number()))}, Value{(((dx_54).number() * (uy_58).number()) - ((dy_55).number() * (ux_57).number()))}};
    Value x_60 = _values1[0];
    Value y_61 = _values1[1];
    Value z_62 = _values1[2];
    Value d2_63 = Value{((((dx_54).number() * (dx_54).number()) + ((dy_55).number() * (dy_55).number())) + ((dz_56).number() * (dz_56).number()))};
    Value u2_64 = Value{((((ux_57).number() * (ux_57).number()) + ((uy_58).number() * (uy_58).number())) + ((uz_59).number() * (uz_59).number()))};
    Value n2_65 = Value{((((x_60).number() * (x_60).number()) + ((y_61).number() * (y_61).number())) + ((z_62).number() * (z_62).number()))};
    if ((n2_65 <= Value{((1e-14 * (d2_63).number()) * (u2_64).number())})) {
        if ((d2_63 < u2_64)) {
            {
                const auto _values2 = Row{ux_57, uy_58, uz_59};
                dz_56 = _values2[2];
                dy_55 = _values2[1];
                dx_54 = _values2[0];
            }
        }
        if ((Value{std::max((d2_63).number(), (u2_64).number())} <= tiny2_31->value)) {
            return Row{Value{1.0}, Value{0.0}, Value{0.0}};
        }
        if ((Value{std::abs((dx_54).number())} <= Value{std::min(std::abs((dy_55).number()), std::abs((dz_56).number()))})) {
            {
                const auto _values3 = Row{Value{0.0}, dz_56, Value{(-(dy_55).number())}};
                z_62 = _values3[2];
                y_61 = _values3[1];
                x_60 = _values3[0];
            }
        }
        else if ((Value{std::abs((dy_55).number())} <= Value{std::abs((dz_56).number())})) {
            {
                const auto _values4 = Row{Value{(-(dz_56).number())}, Value{0.0}, dx_54};
                z_62 = _values4[2];
                y_61 = _values4[1];
                x_60 = _values4[0];
            }
        }
        else {
            {
                const auto _values5 = Row{dy_55, Value{(-(dx_54).number())}, Value{0.0}};
                z_62 = _values5[2];
                y_61 = _values5[1];
                x_60 = _values5[0];
            }
        }
        n2_65 = Value{((((x_60).number() * (x_60).number()) + ((y_61).number() * (y_61).number())) + ((z_62).number() * (z_62).number()))};
    }
    Value inv_66 = Value{(1.0 / std::sqrt((n2_65).number()))};
    return Row{Value{((x_60).number() * (inv_66).number())}, Value{((y_61).number() * (inv_66).number())}, Value{((z_62).number() * (inv_66).number())}};
}

// IAS reference, line 58
Row closestUniformSegment_58_13(Context& ctx, const Row& args, Cell* tiny2_31, Cell* sqrt_27, Cell* max_30, Cell* abs_28, Cell* min_29) {
    Value px_68 = args[0];
    Value py_69 = args[1];
    Value pz_70 = args[2];
    Value dx_71 = args[3];
    Value dy_72 = args[4];
    Value dz_73 = args[5];
    Value ux_74 = args[6];
    Value uy_75 = args[7];
    Value uz_76 = args[8];
    Value u2_77 = args[9];
    Value ra_78 = args[10];
    Value radius_79 = args[11];
    Value d2_80 = Value{((((dx_71).number() * (dx_71).number()) + ((dy_72).number() * (dy_72).number())) + ((dz_73).number() * (dz_73).number()))};
    Value du_81 = Value{((((dx_71).number() * (ux_74).number()) + ((dy_72).number() * (uy_75).number())) + ((dz_73).number() * (uz_76).number()))};
    Value dp_82 = Value{((((dx_71).number() * (px_68).number()) + ((dy_72).number() * (py_69).number())) + ((dz_73).number() * (pz_70).number()))};
    Value up_83 = Value{((((ux_74).number() * (px_68).number()) + ((uy_75).number() * (py_69).number())) + ((uz_76).number() * (pz_70).number()))};
    const auto _values1 = Row{Value{0.0}, Value{0.0}};
    Value t_84 = _values1[0];
    Value v_85 = _values1[1];
    Value capProjection_86 = Value{};
    if (((u2_77 <= tiny2_31->value) || (((up_83 < Value{0.0}) && (Value{((up_83).number() + (du_81).number())} < Value{0.0})) && (tiny2_31->value < d2_80)))) {
        capProjection_86 = Value{(-(dp_82).number())};
    }
    else if ((((u2_77 < up_83) && (u2_77 < Value{((up_83).number() + (du_81).number())})) && (tiny2_31->value < d2_80))) {
        v_85 = Value{1.0};
        capProjection_86 = Value{((du_81).number() - (dp_82).number())};
    }
    else {
        Value projected_87 = Value{(((du_81).number() * (up_83).number()) - ((u2_77).number() * (dp_82).number()))};
        if ((Value{0.0} < projected_87)) {
            Value det_88 = Value{(((d2_80).number() * (u2_77).number()) - ((du_81).number() * (du_81).number()))};
            if ((Value{((1e-14 * (d2_80).number()) * (u2_77).number())} < det_88)) {
                t_84 = ([&] { const Value _operand2 = ([&] { const Value _operand3 = Value{(projected_87 < det_88)}; return _operand3.truth() ? Value{((projected_87).number() / (det_88).number())} : _operand3; }()); return !_operand2.truth() ? Value{1.0} : _operand2; }());
            }
        }
        Value along_89 = Value{((up_83).number() + ((du_81).number() * (t_84).number()))};
        if ((along_89 < Value{0.0})) {
            capProjection_86 = Value{(-(dp_82).number())};
        }
        else if ((u2_77 < along_89)) {
            v_85 = Value{1.0};
            capProjection_86 = Value{((du_81).number() - (dp_82).number())};
        }
        else {
            v_85 = Value{((along_89).number() / (u2_77).number())};
        }
    }
    if (((capProjection_86).truth() && (tiny2_31->value < d2_80))) {
        if ((capProjection_86 <= Value{0.0})) {
            t_84 = Value{0.0};
        }
        else if ((capProjection_86 < d2_80)) {
            t_84 = Value{((capProjection_86).number() / (d2_80).number())};
        }
        else {
            t_84 = Value{1.0};
        }
    }
    const auto _values4 = Row{Value{(((px_68).number() + ((t_84).number() * (dx_71).number())) - ((v_85).number() * (ux_74).number()))}, Value{(((py_69).number() + ((t_84).number() * (dy_72).number())) - ((v_85).number() * (uy_75).number()))}, Value{(((pz_70).number() + ((t_84).number() * (dz_73).number())) - ((v_85).number() * (uz_76).number()))}};
    Value x_90 = _values4[0];
    Value y_91 = _values4[1];
    Value z_92 = _values4[2];
    Value dist_93 = Value{std::sqrt(((((x_90).number() * (x_90).number()) + ((y_91).number() * (y_91).number())) + ((z_92).number() * (z_92).number())))};
    Value gap_94 = Value{(((dist_93).number() - (ra_78).number()) - (radius_79).number())};
    if ((Value{1e-12} < dist_93)) {
        return Row{t_84, v_85, Value{((x_90).number() / (dist_93).number())}, Value{((y_91).number() / (dist_93).number())}, Value{((z_92).number() / (dist_93).number())}, gap_94};
    }
    {
        const auto _values5 = degenerate_normal_39_12(ctx, Row{dx_71, dy_72, dz_73, ux_74, uy_75, uz_76}, max_30, tiny2_31, abs_28, min_29, sqrt_27);
        z_92 = _values5[2];
        y_91 = _values5[1];
        x_90 = _values5[0];
    }
    return Row{t_84, v_85, x_90, y_91, z_92, gap_94};
}

// IAS reference, line 99
Row closestPoint_99_14(Context& ctx, const Row& args, Cell* tiny2_31, Cell* sqrt_27, Cell* max_30, Cell* abs_28, Cell* min_29) {
    Value px_96 = args[0];
    Value py_97 = args[1];
    Value pz_98 = args[2];
    Value ux_99 = args[3];
    Value uy_100 = args[4];
    Value uz_101 = args[5];
    Value u2_102 = args[6];
    Value ra_103 = args[7];
    Value radius_104 = args[8];
    const auto _values1 = Row{Value{0.0}, px_96, py_97, pz_98};
    Value v_105 = _values1[0];
    Value x_106 = _values1[1];
    Value y_107 = _values1[2];
    Value z_108 = _values1[3];
    if ((tiny2_31->value < u2_102)) {
        Value along_109 = Value{((((ux_99).number() * (px_96).number()) + ((uy_100).number() * (py_97).number())) + ((uz_101).number() * (pz_98).number()))};
        if ((Value{0.0} < along_109)) {
            v_105 = ([&] { const Value _operand2 = ([&] { const Value _operand3 = Value{(along_109 < u2_102)}; return _operand3.truth() ? Value{((along_109).number() / (u2_102).number())} : _operand3; }()); return !_operand2.truth() ? Value{1.0} : _operand2; }());
            {
                const auto _values4 = Row{Value{((px_96).number() - ((v_105).number() * (ux_99).number()))}, Value{((py_97).number() - ((v_105).number() * (uy_100).number()))}, Value{((pz_98).number() - ((v_105).number() * (uz_101).number()))}};
                z_108 = _values4[2];
                y_107 = _values4[1];
                x_106 = _values4[0];
            }
        }
    }
    Value dist_110 = Value{std::sqrt(((((x_106).number() * (x_106).number()) + ((y_107).number() * (y_107).number())) + ((z_108).number() * (z_108).number())))};
    Value gap_111 = Value{(((dist_110).number() - (ra_103).number()) - (radius_104).number())};
    if ((Value{1e-12} < dist_110)) {
        return Row{Value{0.0}, v_105, Value{((x_106).number() / (dist_110).number())}, Value{((y_107).number() / (dist_110).number())}, Value{((z_108).number() / (dist_110).number())}, gap_111};
    }
    {
        const auto _values5 = degenerate_normal_39_12(ctx, Row{Value{0.0}, Value{0.0}, Value{0.0}, ux_99, uy_100, uz_101}, max_30, tiny2_31, abs_28, min_29, sqrt_27);
        z_108 = _values5[2];
        y_107 = _values5[1];
        x_106 = _values5[0];
    }
    return Row{Value{0.0}, v_105, x_106, y_107, z_108, gap_111};
}

// IAS reference, line 115
Row closest_115_15(Context& ctx, const Row& args, Cell* tiny2_31, Cell* sqrt_27, Cell* max_30, Cell* abs_28, Cell* min_29) {
    Value a_112 = args[0];
    Value b_113 = args[1];
    Value col_114 = args[2];
    Value ra_115 = args[3];
    Value rb_116 = args[4];
    const auto _values1 = Row{Value{((ctx.get(a_112, Value{1.0})).number() - (ctx.get(col_114, Value{1.0})).number())}, Value{((ctx.get(a_112, Value{2.0})).number() - (ctx.get(col_114, Value{2.0})).number())}, Value{((ctx.get(a_112, Value{3.0})).number() - (ctx.get(col_114, Value{3.0})).number())}};
    Value px_117 = _values1[0];
    Value py_118 = _values1[1];
    Value pz_119 = _values1[2];
    Value ux_120 = Value{};
    Value uy_121 = Value{};
    Value uz_122 = Value{};
    if ((ctx.get(col_114, Value{9.0}) == Value{0.0})) {
        if ((ra_115 == rb_116)) {
            const auto _values2 = Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}};
            Value t_123 = _values2[0];
            Value dx_124 = _values2[1];
            Value dy_125 = _values2[2];
            Value dz_126 = _values2[3];
            if ((a_112 != b_113)) {
                {
                    const auto _values3 = Row{Value{((ctx.get(b_113, Value{1.0})).number() - (ctx.get(a_112, Value{1.0})).number())}, Value{((ctx.get(b_113, Value{2.0})).number() - (ctx.get(a_112, Value{2.0})).number())}, Value{((ctx.get(b_113, Value{3.0})).number() - (ctx.get(a_112, Value{3.0})).number())}};
                    dz_126 = _values3[2];
                    dy_125 = _values3[1];
                    dx_124 = _values3[0];
                }
                Value projected_127 = Value{(-((((dx_124).number() * (px_117).number()) + ((dy_125).number() * (py_118).number())) + ((dz_126).number() * (pz_119).number())))};
                if ((Value{0.0} < projected_127)) {
                    Value d2_128 = Value{((((dx_124).number() * (dx_124).number()) + ((dy_125).number() * (dy_125).number())) + ((dz_126).number() * (dz_126).number()))};
                    if ((tiny2_31->value < d2_128)) {
                        t_123 = ([&] { const Value _operand4 = ([&] { const Value _operand5 = Value{(projected_127 < d2_128)}; return _operand5.truth() ? Value{((projected_127).number() / (d2_128).number())} : _operand5; }()); return !_operand4.truth() ? Value{1.0} : _operand4; }());
                        {
                            const auto _values6 = Row{Value{((px_117).number() + ((t_123).number() * (dx_124).number()))}, Value{((py_118).number() + ((t_123).number() * (dy_125).number()))}, Value{((pz_119).number() + ((t_123).number() * (dz_126).number()))}};
                            pz_119 = _values6[2];
                            py_118 = _values6[1];
                            px_117 = _values6[0];
                        }
                    }
                }
            }
            Value dist_129 = Value{std::sqrt(((((px_117).number() * (px_117).number()) + ((py_118).number() * (py_118).number())) + ((pz_119).number() * (pz_119).number())))};
            Value gap_130 = Value{(((dist_129).number() - (ra_115).number()) - (ctx.get(col_114, Value{8.0})).number())};
            if ((Value{1e-12} < dist_129)) {
                return Row{t_123, Value{0.0}, Value{((px_117).number() / (dist_129).number())}, Value{((py_118).number() / (dist_129).number())}, Value{((pz_119).number() / (dist_129).number())}, gap_130};
            }
            {
                const auto _values7 = degenerate_normal_39_12(ctx, Row{dx_124, dy_125, dz_126, Value{0.0}, Value{0.0}, Value{0.0}}, max_30, tiny2_31, abs_28, min_29, sqrt_27);
                pz_119 = _values7[2];
                py_118 = _values7[1];
                px_117 = _values7[0];
            }
            return Row{t_123, Value{0.0}, px_117, py_118, pz_119, gap_130};
        }
        {
            const auto _values8 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
            uz_122 = _values8[2];
            uy_121 = _values8[1];
            ux_120 = _values8[0];
        }
    }
    else {
        {
            const auto _values9 = Row{ctx.get(col_114, Value{4.0}), ctx.get(col_114, Value{5.0}), ctx.get(col_114, Value{6.0})};
            uz_122 = _values9[2];
            uy_121 = _values9[1];
            ux_120 = _values9[0];
        }
    }
    Value u2_131 = ([&] { const Value _operand10 = ctx.get(col_114, Value{"axis2"}); return !_operand10.truth() ? Value{((((ux_120).number() * (ux_120).number()) + ((uy_121).number() * (uy_121).number())) + ((uz_122).number() * (uz_122).number()))} : _operand10; }());
    if (((a_112 == b_113) && (ra_115 == rb_116))) {
        return closestPoint_99_14(ctx, Row{px_117, py_118, pz_119, ux_120, uy_121, uz_122, u2_131, ra_115, ctx.get(col_114, Value{8.0})}, tiny2_31, sqrt_27, max_30, abs_28, min_29);
    }
    const auto _values11 = Row{Value{((ctx.get(b_113, Value{1.0})).number() - (ctx.get(a_112, Value{1.0})).number())}, Value{((ctx.get(b_113, Value{2.0})).number() - (ctx.get(a_112, Value{2.0})).number())}, Value{((ctx.get(b_113, Value{3.0})).number() - (ctx.get(a_112, Value{3.0})).number())}};
    Value dx_132 = _values11[0];
    Value dy_133 = _values11[1];
    Value dz_134 = _values11[2];
    if ((ra_115 == rb_116)) {
        return closestUniformSegment_58_13(ctx, Row{px_117, py_118, pz_119, dx_132, dy_133, dz_134, ux_120, uy_121, uz_122, u2_131, ra_115, ctx.get(col_114, Value{8.0})}, tiny2_31, sqrt_27, max_30, abs_28, min_29);
    }
    const auto _values12 = Row{Value{0.0}, Value{0.0}};
    Value v0_135 = _values12[0];
    Value vd_136 = _values12[1];
    const auto _values13 = Row{Value{1.0}, Value{1.0}};
    Value cut1_137 = _values13[0];
    Value cut2_138 = _values13[1];
    if ((tiny2_31->value < u2_131)) {
        v0_135 = Value{(((((px_117).number() * (ux_120).number()) + ((py_118).number() * (uy_121).number())) + ((pz_119).number() * (uz_122).number())) / (u2_131).number())};
        vd_136 = Value{(((((dx_132).number() * (ux_120).number()) + ((dy_133).number() * (uy_121).number())) + ((dz_134).number() * (uz_122).number())) / (u2_131).number())};
        Value v1_139 = Value{((v0_135).number() + (vd_136).number())};
        if ((((((v0_135 < Value{0.0}) && (Value{0.0} < v1_139)) || ((v1_139 < Value{0.0}) && (Value{0.0} < v0_135))) || ((v0_135 < Value{1.0}) && (Value{1.0} < v1_139))) || ((v1_139 < Value{1.0}) && (Value{1.0} < v0_135)))) {
            {
                const auto _values14 = join({ Row{clamp_23_10(ctx, Row{Value{((-(v0_135).number()) / (vd_136).number())}, Value{0.0}, Value{1.0}}, max_30, min_29)[0]}, clamp_23_10(ctx, Row{Value{((1.0 - (v0_135).number()) / (vd_136).number())}, Value{0.0}, Value{1.0}}, max_30, min_29) });
                cut2_138 = _values14[1];
                cut1_137 = _values14[0];
            }
            if ((cut2_138 < cut1_137)) {
                {
                    const auto _values15 = Row{cut2_138, cut1_137};
                    cut2_138 = _values15[1];
                    cut1_137 = _values15[0];
                }
            }
        }
    }
    const auto _values16 = Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}, Value{std::numeric_limits<double>::infinity()}, Value{0.0}};
    Value t_140 = _values16[0];
    Value v_141 = _values16[1];
    Value nx_142 = _values16[2];
    Value ny_143 = _values16[3];
    Value nz_144 = _values16[4];
    Value gap_145 = _values16[5];
    Value distance_146 = _values16[6];
    const auto _values17 = Row{Value{((rb_116).number() - (ra_115).number())}, Value{0.0}};
    Value dr_147 = _values17[0];
    Value lo_148 = _values17[1];
    {
        double _index18 = 1.0;
        const double _limit19 = 3.0;
        for (; _index18 <= _limit19; ++_index18) {
            Value part_149 = Value{_index18};
            Value hi_150 = ([&] { const Value _operand21 = ([&] { const Value _operand22 = Value{(part_149 == Value{1.0})}; return _operand22.truth() ? cut1_137 : _operand22; }()); return !_operand21.truth() ? ([&] { const Value _operand23 = ([&] { const Value _operand24 = Value{(part_149 == Value{2.0})}; return _operand24.truth() ? cut2_138 : _operand24; }()); return !_operand23.truth() ? Value{1.0} : _operand23; }()) : _operand21; }());
            if ((lo_148 < hi_150)) {
                Value middle_151 = Value{((v0_135).number() + (((vd_136).number() * ((lo_148).number() + (hi_150).number())) * 0.5))};
                const auto _values25 = Row{Value{0.0}, Value{0.0}};
                Value off_152 = _values25[0];
                Value slope_153 = _values25[1];
                if ((Value{1.0} <= middle_151)) {
                    off_152 = Value{1.0};
                }
                else if ((Value{0.0} < middle_151)) {
                    {
                        const auto _values26 = Row{v0_135, vd_136};
                        slope_153 = _values26[1];
                        off_152 = _values26[0];
                    }
                }
                Value s_154 = best_parameter_28_11(ctx, Row{Value{((px_117).number() - ((off_152).number() * (ux_120).number()))}, Value{((py_118).number() - ((off_152).number() * (uy_121).number()))}, Value{((pz_119).number() - ((off_152).number() * (uz_122).number()))}, Value{((dx_132).number() - ((slope_153).number() * (ux_120).number()))}, Value{((dy_133).number() - ((slope_153).number() * (uy_121).number()))}, Value{((dz_134).number() - ((slope_153).number() * (uz_122).number()))}, dr_147, lo_148, hi_150}, tiny2_31, sqrt_27, max_30, min_29)[0];
                Value body_155 = clamp_23_10(ctx, Row{Value{((v0_135).number() + ((vd_136).number() * (s_154).number()))}, Value{0.0}, Value{1.0}}, max_30, min_29)[0];
                const auto _values27 = Row{Value{(((px_117).number() + ((s_154).number() * (dx_132).number())) - ((body_155).number() * (ux_120).number()))}, Value{(((py_118).number() + ((s_154).number() * (dy_133).number())) - ((body_155).number() * (uy_121).number()))}, Value{(((pz_119).number() + ((s_154).number() * (dz_134).number())) - ((body_155).number() * (uz_122).number()))}};
                Value x_156 = _values27[0];
                Value y_157 = _values27[1];
                Value z_158 = _values27[2];
                Value dist_159 = Value{std::sqrt(((((x_156).number() * (x_156).number()) + ((y_157).number() * (y_157).number())) + ((z_158).number() * (z_158).number())))};
                Value g_160 = Value{(((dist_159).number() - ((ra_115).number() + ((dr_147).number() * (s_154).number()))) - (ctx.get(col_114, Value{8.0})).number())};
                if ((g_160 < gap_145)) {
                    {
                        const auto _values28 = Row{s_154, body_155, x_156, y_157, z_158, g_160, dist_159};
                        distance_146 = _values28[6];
                        gap_145 = _values28[5];
                        nz_144 = _values28[4];
                        ny_143 = _values28[3];
                        nx_142 = _values28[2];
                        v_141 = _values28[1];
                        t_140 = _values28[0];
                    }
                }
            }
            if ((hi_150 == Value{1.0})) {
                break;
            }
            lo_148 = hi_150;
        }
    }
    if ((Value{1e-12} < distance_146)) {
        Value inv_161 = Value{(1.0 / (distance_146).number())};
        return Row{t_140, v_141, Value{((nx_142).number() * (inv_161).number())}, Value{((ny_143).number() * (inv_161).number())}, Value{((nz_144).number() * (inv_161).number())}, gap_145};
    }
    {
        const auto _values29 = degenerate_normal_39_12(ctx, Row{dx_132, dy_133, dz_134, ux_120, uy_121, uz_122}, max_30, tiny2_31, abs_28, min_29, sqrt_27);
        nz_144 = _values29[2];
        ny_143 = _values29[1];
        nx_142 = _values29[0];
    }
    return Row{t_140, v_141, nx_142, ny_143, nz_144, gap_145};
}

// IAS reference, line 194
Row near_194_16(Context& ctx, const Row& args) {
    Value a_162 = args[0];
    Value b_163 = args[1];
    Value c_164 = args[2];
    Value ra_165 = args[3];
    Value rb_166 = args[4];
    Value box_167 = ctx.get(c_164, Value{"box"});
    const auto _values1 = Row{ctx.get(a_162, Value{1.0}), ctx.get(box_167, Value{1.0}), ctx.get(box_167, Value{4.0})};
    Value x_168 = _values1[0];
    Value lo_169 = _values1[1];
    Value hi_170 = _values1[2];
    if (((Value{((x_168).number() + (ra_165).number())} < lo_169) && (Value{((ctx.get(b_163, Value{1.0})).number() + (rb_166).number())} < lo_169))) {
        return Row{Value{false}, Value{(-1.0)}};
    }
    if (((hi_170 < Value{((x_168).number() - (ra_165).number())}) && (hi_170 < Value{((ctx.get(b_163, Value{1.0})).number() - (rb_166).number())}))) {
        return Row{Value{false}, Value{1.0}};
    }
    Value y_171 = ctx.get(a_162, Value{2.0});
    {
        const auto _values2 = Row{ctx.get(box_167, Value{2.0}), ctx.get(box_167, Value{5.0})};
        hi_170 = _values2[1];
        lo_169 = _values2[0];
    }
    if (((Value{((y_171).number() + (ra_165).number())} < lo_169) && (Value{((ctx.get(b_163, Value{2.0})).number() + (rb_166).number())} < lo_169))) {
        return Row{Value{false}, Value{(-2.0)}};
    }
    if (((hi_170 < Value{((y_171).number() - (ra_165).number())}) && (hi_170 < Value{((ctx.get(b_163, Value{2.0})).number() - (rb_166).number())}))) {
        return Row{Value{false}, Value{2.0}};
    }
    Value z_172 = ctx.get(a_162, Value{3.0});
    {
        const auto _values3 = Row{ctx.get(box_167, Value{3.0}), ctx.get(box_167, Value{6.0})};
        hi_170 = _values3[1];
        lo_169 = _values3[0];
    }
    if (((Value{((z_172).number() + (ra_165).number())} < lo_169) && (Value{((ctx.get(b_163, Value{3.0})).number() + (rb_166).number())} < lo_169))) {
        return Row{Value{false}, Value{(-3.0)}};
    }
    if (((hi_170 < Value{((z_172).number() - (ra_165).number())}) && (hi_170 < Value{((ctx.get(b_163, Value{3.0})).number() - (rb_166).number())}))) {
        return Row{Value{false}, Value{3.0}};
    }
    return Row{Value{true}};
}

// IAS reference, line 211
Row arc_motion_211_17(Context& ctx, const Row& args, Cell* min_29, Cell* abs_28, Cell* tiny2_31, Cell* sqrt_27) {
    Value p_174 = args[0];
    Value q_175 = args[1];
    Value row_176 = args[2];
    Value i_177 = args[3];
    const auto _values1 = Row{ctx.get(row_176, i_177), ctx.get(row_176, Value{((i_177).number() + 1.0)}), ctx.get(row_176, Value{((i_177).number() + 2.0)})};
    Value x_178 = _values1[0];
    Value y_179 = _values1[1];
    Value z_180 = _values1[2];
    if ((((x_178 == Value{0.0}) && (y_179 == Value{0.0})) && (z_180 == Value{0.0}))) {
        return Row{Value{0.0}, Value{0.0}, Value{1.0}};
    }
    if (((((ctx.get(p_174, Value{4.0}) == ctx.get(q_175, Value{4.0})) && (ctx.get(p_174, Value{5.0}) == ctx.get(q_175, Value{5.0}))) && (ctx.get(p_174, Value{6.0}) == ctx.get(q_175, Value{6.0}))) && (ctx.get(p_174, Value{7.0}) == ctx.get(q_175, Value{7.0})))) {
        return Row{Value{0.0}, Value{0.0}, Value{1.0}};
    }
    Value dot_181 = Value{(((((ctx.get(p_174, Value{4.0})).number() * (ctx.get(q_175, Value{4.0})).number()) + ((ctx.get(p_174, Value{5.0})).number() * (ctx.get(q_175, Value{5.0})).number())) + ((ctx.get(p_174, Value{6.0})).number() * (ctx.get(q_175, Value{6.0})).number())) + ((ctx.get(p_174, Value{7.0})).number() * (ctx.get(q_175, Value{7.0})).number()))};
    Value sign_182 = ([&] { const Value _operand2 = ([&] { const Value _operand3 = Value{(dot_181 < Value{0.0})}; return _operand3.truth() ? Value{(-1.0)} : _operand3; }()); return !_operand2.truth() ? Value{1.0} : _operand2; }());
    Value half_183 = Value{std::acos(std::min(1.0, std::abs((dot_181).number())))};
    if ((half_183 < Value{1e-8})) {
        return Row{Value{0.0}, Value{0.0}, sign_182};
    }
    Value ax_184 = Value{(((((ctx.get(p_174, Value{7.0})).number() * (ctx.get(q_175, Value{4.0})).number()) - ((ctx.get(p_174, Value{4.0})).number() * (ctx.get(q_175, Value{7.0})).number())) - ((ctx.get(p_174, Value{5.0})).number() * (ctx.get(q_175, Value{6.0})).number())) + ((ctx.get(p_174, Value{6.0})).number() * (ctx.get(q_175, Value{5.0})).number()))};
    Value ay_185 = Value{(((((ctx.get(p_174, Value{7.0})).number() * (ctx.get(q_175, Value{5.0})).number()) + ((ctx.get(p_174, Value{4.0})).number() * (ctx.get(q_175, Value{6.0})).number())) - ((ctx.get(p_174, Value{5.0})).number() * (ctx.get(q_175, Value{7.0})).number())) - ((ctx.get(p_174, Value{6.0})).number() * (ctx.get(q_175, Value{4.0})).number()))};
    Value az_186 = Value{(((((ctx.get(p_174, Value{7.0})).number() * (ctx.get(q_175, Value{6.0})).number()) - ((ctx.get(p_174, Value{4.0})).number() * (ctx.get(q_175, Value{5.0})).number())) + ((ctx.get(p_174, Value{5.0})).number() * (ctx.get(q_175, Value{4.0})).number())) - ((ctx.get(p_174, Value{6.0})).number() * (ctx.get(q_175, Value{7.0})).number()))};
    Value axis2_187 = Value{((((ax_184).number() * (ax_184).number()) + ((ay_185).number() * (ay_185).number())) + ((az_186).number() * (az_186).number()))};
    if ((axis2_187 <= tiny2_31->value)) {
        return Row{Value{0.0}, Value{0.0}, sign_182};
    }
    const auto _values4 = Row{Value{(((y_179).number() * (az_186).number()) - ((z_180).number() * (ay_185).number()))}, Value{(((z_180).number() * (ax_184).number()) - ((x_178).number() * (az_186).number()))}, Value{(((x_178).number() * (ay_185).number()) - ((y_179).number() * (ax_184).number()))}};
    Value cx_188 = _values4[0];
    Value cy_189 = _values4[1];
    Value cz_190 = _values4[2];
    Value lever_191 = Value{std::sqrt((((((cx_188).number() * (cx_188).number()) + ((cy_189).number() * (cy_189).number())) + ((cz_190).number() * (cz_190).number())) / (axis2_187).number()))};
    return Row{Value{(((0.5 * (lever_191).number()) * (half_183).number()) * (half_183).number())}, half_183, sign_182};
}

// IAS reference, line 230
Row bone_point_230_18(Context& ctx, const Row& args) {
    Value p_193 = args[0];
    Value q_194 = args[1];
    Value row_195 = args[2];
    Value i_196 = args[3];
    Value t_197 = args[4];
    Value half_198 = args[5];
    Value sign_199 = args[6];
    Value inv_sin_200 = args[7];
    const auto _values1 = Row{Value{(1.0 - (t_197).number())}, Value{((t_197).number() * (sign_199).number())}};
    Value l_201 = _values1[0];
    Value r_202 = _values1[1];
    if ((half_198 != Value{0.0})) {
        {
            const auto _values2 = Row{Value{(std::sin(((1.0 - (t_197).number()) * (half_198).number())) * (inv_sin_200).number())}, Value{((std::sin(((t_197).number() * (half_198).number())) * (inv_sin_200).number()) * (sign_199).number())}};
            r_202 = _values2[1];
            l_201 = _values2[0];
        }
    }
    const auto _values3 = Row{Value{(((l_201).number() * (ctx.get(p_193, Value{4.0})).number()) + ((r_202).number() * (ctx.get(q_194, Value{4.0})).number()))}, Value{(((l_201).number() * (ctx.get(p_193, Value{5.0})).number()) + ((r_202).number() * (ctx.get(q_194, Value{5.0})).number()))}, Value{(((l_201).number() * (ctx.get(p_193, Value{6.0})).number()) + ((r_202).number() * (ctx.get(q_194, Value{6.0})).number()))}, Value{(((l_201).number() * (ctx.get(p_193, Value{7.0})).number()) + ((r_202).number() * (ctx.get(q_194, Value{7.0})).number()))}};
    Value x_203 = _values3[0];
    Value y_204 = _values3[1];
    Value z_205 = _values3[2];
    Value w_206 = _values3[3];
    const auto _values4 = Row{ctx.get(row_195, i_196), ctx.get(row_195, Value{((i_196).number() + 1.0)}), ctx.get(row_195, Value{((i_196).number() + 2.0)})};
    Value vx_207 = _values4[0];
    Value vy_208 = _values4[1];
    Value vz_209 = _values4[2];
    const auto _values5 = Row{Value{(2.0 * (((y_204).number() * (vz_209).number()) - ((z_205).number() * (vy_208).number())))}, Value{(2.0 * (((z_205).number() * (vx_207).number()) - ((x_203).number() * (vz_209).number())))}, Value{(2.0 * (((x_203).number() * (vy_208).number()) - ((y_204).number() * (vx_207).number())))}};
    Value ax_210 = _values5[0];
    Value ay_211 = _values5[1];
    Value az_212 = _values5[2];
    return Row{Value{((((((ctx.get(p_193, Value{1.0})).number() + ((t_197).number() * ((ctx.get(q_194, Value{1.0})).number() - (ctx.get(p_193, Value{1.0})).number()))) + (vx_207).number()) + ((w_206).number() * (ax_210).number())) + ((y_204).number() * (az_212).number())) - ((z_205).number() * (ay_211).number()))}, Value{((((((ctx.get(p_193, Value{2.0})).number() + ((t_197).number() * ((ctx.get(q_194, Value{2.0})).number() - (ctx.get(p_193, Value{2.0})).number()))) + (vy_208).number()) + ((w_206).number() * (ay_211).number())) + ((z_205).number() * (ax_210).number())) - ((x_203).number() * (az_212).number()))}, Value{((((((ctx.get(p_193, Value{3.0})).number() + ((t_197).number() * ((ctx.get(q_194, Value{3.0})).number() - (ctx.get(p_193, Value{3.0})).number()))) + (vz_209).number()) + ((w_206).number() * (az_212).number())) + ((x_203).number() * (ay_211).number())) - ((y_204).number() * (ax_210).number()))}};
}

// IAS reference, line 243
Row include_body_243_19(Context& ctx, const Row& args, Cell* contact_slop_32, Cell* min_29, Cell* max_30) {
    Value bounds_214 = args[0];
    Value c_215 = args[1];
    Value pad_216 = args[2];
    Value first_217 = args[3];
    Value radius_218 = Value{(((ctx.get(c_215, Value{8.0})).number() + (pad_216).number()) + (contact_slop_32->value).number())};
    {
        double _index1 = 1.0;
        const double _limit2 = 3.0;
        for (; _index1 <= _limit2; ++_index1) {
            Value i_219 = Value{_index1};
            Value endp_220 = Value{((ctx.get(c_215, i_219)).number() + (([&] { const Value _operand4 = ([&] { const Value _operand5 = Value{(ctx.get(c_215, Value{9.0}) == Value{1.0})}; return _operand5.truth() ? ctx.get(c_215, Value{((i_219).number() + 3.0)}) : _operand5; }()); return !_operand4.truth() ? Value{0.0} : _operand4; }())).number())};
            const auto _values6 = Row{Value{(std::min((ctx.get(c_215, i_219)).number(), (endp_220).number()) - (radius_218).number())}, Value{(std::max((ctx.get(c_215, i_219)).number(), (endp_220).number()) + (radius_218).number())}};
            Value lo_221 = _values6[0];
            Value hi_222 = _values6[1];
            put(ctx, { bounds_214, i_219, ([&] { const Value _operand7 = ([&] { const Value _operand8 = first_217; return _operand8.truth() ? lo_221 : _operand8; }()); return !_operand7.truth() ? Value{std::min((ctx.get(bounds_214, i_219)).number(), (lo_221).number())} : _operand7; }()) });
            put(ctx, { bounds_214, Value{((i_219).number() + 3.0)}, ([&] { const Value _operand9 = ([&] { const Value _operand10 = first_217; return _operand10.truth() ? hi_222 : _operand10; }()); return !_operand9.truth() ? Value{std::max((ctx.get(bounds_214, Value{((i_219).number() + 3.0)})).number(), (hi_222).number())} : _operand9; }()) });
        }
    }
    return {};
}

// IAS reference, line 253
Row prepare_253_20(Context& ctx, const Row& args, Cell* contact_slop_32, Cell* max_30, Cell* min_29, Cell* sqrt_27, Cell* abs_28, Cell* tiny2_31) {
    Value old_poses_223 = args[0];
    Value poses_224 = args[1];
    Value row_225 = args[2];
    Value old_226 = args[3];
    Value col_227 = args[4];
    if ((ctx.get(col_227, Value{9.0}) == Value{2.0})) {
        {
            const Value _table1 = col_227;
            const Value _key2 = Value{"bounds"};
            const Value _table3 = col_227;
            const Value _key4 = Value{"arcSamples"};
            const Value _table5 = col_227;
            const Value _key6 = Value{"sweepPadding"};
            const auto _values7 = Row{Value{}, Value{}, Value{0.0}};
            ctx.set(_table5, _key6, _values7[2]);
            ctx.set(_table3, _key4, _values7[1]);
            ctx.set(_table1, _key2, _values7[0]);
        }
        return Row{};
    }
    put(ctx, { col_227, Value{"chordsReady"}, Value{false} });
    Value bounds_228 = ([&] { const Value _operand8 = ctx.get(col_227, Value{"bounds"}); return !_operand8.truth() ? ctx.table() : _operand8; }());
    put(ctx, { col_227, Value{"bounds"}, bounds_228 });
    put(ctx, { col_227, Value{"axis2"}, ([&] { const Value _operand9 = ([&] { const Value _operand10 = Value{(ctx.get(col_227, Value{9.0}) == Value{0.0})}; return _operand10.truth() ? Value{0.0} : _operand10; }()); return !_operand9.truth() ? Value{((((ctx.get(col_227, Value{4.0})).number() * (ctx.get(col_227, Value{4.0})).number()) + ((ctx.get(col_227, Value{5.0})).number() * (ctx.get(col_227, Value{5.0})).number())) + ((ctx.get(col_227, Value{6.0})).number() * (ctx.get(col_227, Value{6.0})).number()))} : _operand9; }()) });
    put(ctx, { col_227, Value{"box"}, ([&] { const Value _operand11 = ctx.get(col_227, Value{"box"}); return !_operand11.truth() ? ctx.table() : _operand11; }()) });
    const auto _values12 = Row{ctx.get(col_227, Value{"box"}), Value{((ctx.get(col_227, Value{8.0})).number() + (contact_slop_32->value).number())}};
    Value box_229 = _values12[0];
    Value r_230 = _values12[1];
    {
        double _index13 = 1.0;
        const double _limit14 = 3.0;
        for (; _index13 <= _limit14; ++_index13) {
            Value i_231 = Value{_index13};
            const auto _values16 = Row{ctx.get(col_227, i_231), ([&] { const Value _operand17 = ([&] { const Value _operand18 = Value{(ctx.get(col_227, Value{9.0}) == Value{1.0})}; return _operand18.truth() ? ctx.get(col_227, Value{((i_231).number() + 3.0)}) : _operand18; }()); return !_operand17.truth() ? Value{0.0} : _operand17; }())};
            Value start_232 = _values16[0];
            Value delta_233 = _values16[1];
            if ((delta_233 < Value{0.0})) {
                {
                    const Value _table19 = box_229;
                    const Value _key20 = i_231;
                    const Value _table21 = box_229;
                    const Value _key22 = Value{((i_231).number() + 3.0)};
                    const auto _values23 = Row{Value{(((start_232).number() + (delta_233).number()) - (r_230).number())}, Value{((start_232).number() + (r_230).number())}};
                    ctx.set(_table21, _key22, _values23[1]);
                    ctx.set(_table19, _key20, _values23[0]);
                }
            }
            else {
                {
                    const Value _table24 = box_229;
                    const Value _key25 = i_231;
                    const Value _table26 = box_229;
                    const Value _key27 = Value{((i_231).number() + 3.0)};
                    const auto _values28 = Row{Value{((start_232).number() - (r_230).number())}, Value{(((start_232).number() + (delta_233).number()) + (r_230).number())}};
                    ctx.set(_table26, _key27, _values28[1]);
                    ctx.set(_table24, _key25, _values28[0]);
                }
            }
        }
    }
    put(ctx, { col_227, Value{"supportRoundoff"}, Value{(1e-12 * ((std::max((-(ctx.get(box_229, Value{1.0})).number()), (ctx.get(box_229, Value{4.0})).number()) + std::max((-(ctx.get(box_229, Value{2.0})).number()), (ctx.get(box_229, Value{5.0})).number())) + std::max((-(ctx.get(box_229, Value{3.0})).number()), (ctx.get(box_229, Value{6.0})).number())))} });
    if (!((old_poses_223).truth())) {
        {
            const Value _table29 = col_227;
            const Value _key30 = Value{"arcSamples"};
            const Value _table31 = col_227;
            const Value _key32 = Value{"sweepPadding"};
            const auto _values33 = Row{Value{}, Value{0.0}};
            ctx.set(_table31, _key32, _values33[1]);
            ctx.set(_table29, _key30, _values33[0]);
        }
        {
            double _index34 = 1.0;
            const double _limit35 = 6.0;
            for (; _index34 <= _limit35; ++_index34) {
                Value i_234 = Value{_index34};
                put(ctx, { bounds_228, i_234, ctx.get(ctx.get(col_227, Value{"box"}), i_234) });
            }
        }
        return Row{bounds_228};
    }
    const auto _values37 = Row{ctx.get(old_poses_223, ctx.get(row_225, Value{1.0})), ctx.get(poses_224, ctx.get(row_225, Value{1.0}))};
    Value pa_235 = _values37[0];
    Value qa_236 = _values37[1];
    const auto _values38 = arc_motion_211_17(ctx, Row{pa_235, qa_236, row_225, Value{3.0}}, min_29, abs_28, tiny2_31, sqrt_27);
    Value ea_237 = _values38[0];
    Value ha_238 = _values38[1];
    Value sa_239 = _values38[2];
    Value pb_240 = Value{};
    Value qb_241 = Value{};
    Value eb_242 = Value{};
    Value hb_243 = Value{};
    Value sb_244 = Value{};
    if ((ctx.get(col_227, Value{9.0}) == Value{1.0})) {
        {
            const auto _values39 = Row{ctx.get(old_poses_223, ctx.get(row_225, Value{2.0})), ctx.get(poses_224, ctx.get(row_225, Value{2.0}))};
            qb_241 = _values39[1];
            pb_240 = _values39[0];
        }
        {
            const auto _values40 = arc_motion_211_17(ctx, Row{pb_240, qb_241, row_225, Value{6.0}}, min_29, abs_28, tiny2_31, sqrt_27);
            sb_244 = _values40[2];
            hb_243 = _values40[1];
            eb_242 = _values40[0];
        }
    }
    Value error_bound_245 = Value{std::max((ea_237).number(), (([&] { const Value _operand41 = eb_242; return !_operand41.truth() ? Value{0.0} : _operand41; }())).number())};
    Value tolerance_246 = clamp_23_10(ctx, Row{Value{((ctx.get(col_227, Value{8.0})).number() * .02)}, Value{1e-5}, Value{.0005}}, max_30, min_29)[0];
    Value steps_247 = Value{1.0};
    if ((tolerance_246 < error_bound_245)) {
        steps_247 = Value{std::min(std::ceil(std::sqrt(((error_bound_245).number() / (tolerance_246).number()))), 32.0)};
    }
    Value pad_248 = Value{((error_bound_245).number() / ((steps_247).number() * (steps_247).number()))};
    put(ctx, { col_227, Value{"sweepPadding"}, pad_248 });
    if (!((ctx.get(old_226, Value{"box"})).truth())) {
        put(ctx, { old_226, Value{"box"}, ctx.table() });
        include_body_243_19(ctx, Row{ctx.get(old_226, Value{"box"}), old_226, Value{0.0}, Value{true}}, contact_slop_32, min_29, max_30);
    }
    {
        double _index42 = 1.0;
        const double _limit43 = 3.0;
        for (; _index42 <= _limit43; ++_index42) {
            Value i_249 = Value{_index42};
            put(ctx, { bounds_228, i_249, Value{(std::min((ctx.get(ctx.get(old_226, Value{"box"}), i_249)).number(), (ctx.get(ctx.get(col_227, Value{"box"}), i_249)).number()) - (pad_248).number())} });
            put(ctx, { bounds_228, Value{((i_249).number() + 3.0)}, Value{(std::max((ctx.get(ctx.get(old_226, Value{"box"}), Value{((i_249).number() + 3.0)})).number(), (ctx.get(ctx.get(col_227, Value{"box"}), Value{((i_249).number() + 3.0)})).number()) + (pad_248).number())} });
        }
    }
    if ((steps_247 == Value{1.0})) {
        put(ctx, { col_227, Value{"arcSamples"}, Value{} });
        return Row{bounds_228};
    }
    Value ia_250 = ([&] { const Value _operand45 = ([&] { const Value _operand46 = Value{(ha_238 != Value{0.0})}; return _operand46.truth() ? Value{(1.0 / std::sin((ha_238).number()))} : _operand46; }()); return !_operand45.truth() ? Value{0.0} : _operand45; }());
    Value ib_251 = ([&] { const Value _operand47 = ([&] { const Value _operand48 = ([&] { const Value _operand49 = hb_243; return _operand49.truth() ? Value{(hb_243 != Value{0.0})} : _operand49; }()); return _operand48.truth() ? Value{(1.0 / std::sin((hb_243).number()))} : _operand48; }()); return !_operand47.truth() ? Value{0.0} : _operand47; }());
    Value samples_252 = ([&] { const Value _operand50 = ctx.get(col_227, Value{"arcCache"}); return !_operand50.truth() ? ctx.table() : _operand50; }());
    {
        const Value _table51 = col_227;
        const Value _key52 = Value{"arcCache"};
        const Value _table53 = col_227;
        const Value _key54 = Value{"arcSamples"};
        const auto _values55 = Row{samples_252, samples_252};
        ctx.set(_table53, _key54, _values55[1]);
        ctx.set(_table51, _key52, _values55[0]);
    }
    {
        double _index56 = 1.0;
        const double _limit57 = ((steps_247).number() - 1.0);
        for (; _index56 <= _limit57; ++_index56) {
            Value k_253 = Value{_index56};
            Value t_254 = Value{((k_253).number() / (steps_247).number())};
            Value c_255 = ([&] { const Value _operand59 = ctx.get(samples_252, k_253); return !_operand59.truth() ? ctx.table() : _operand59; }());
            put(ctx, { samples_252, k_253, c_255 });
            {
                const Value _table60 = c_255;
                const Value _key61 = Value{1.0};
                const Value _table62 = c_255;
                const Value _key63 = Value{2.0};
                const Value _table64 = c_255;
                const Value _key65 = Value{3.0};
                const auto _values66 = bone_point_230_18(ctx, Row{pa_235, qa_236, row_225, Value{3.0}, t_254, ha_238, sa_239, ia_250});
                ctx.set(_table64, _key65, _values66[2]);
                ctx.set(_table62, _key63, _values66[1]);
                ctx.set(_table60, _key61, _values66[0]);
            }
            {
                const Value _table67 = c_255;
                const Value _key68 = Value{4.0};
                const Value _table69 = c_255;
                const Value _key70 = Value{5.0};
                const Value _table71 = c_255;
                const Value _key72 = Value{6.0};
                const auto _values73 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
                ctx.set(_table71, _key72, _values73[2]);
                ctx.set(_table69, _key70, _values73[1]);
                ctx.set(_table67, _key68, _values73[0]);
            }
            if ((ctx.get(col_227, Value{9.0}) == Value{1.0})) {
                const auto _values74 = bone_point_230_18(ctx, Row{pb_240, qb_241, row_225, Value{6.0}, t_254, hb_243, sb_244, ib_251});
                Value x_256 = _values74[0];
                Value y_257 = _values74[1];
                Value z_258 = _values74[2];
                {
                    const Value _table75 = c_255;
                    const Value _key76 = Value{4.0};
                    const Value _table77 = c_255;
                    const Value _key78 = Value{5.0};
                    const Value _table79 = c_255;
                    const Value _key80 = Value{6.0};
                    const auto _values81 = Row{Value{((x_256).number() - (ctx.get(c_255, Value{1.0})).number())}, Value{((y_257).number() - (ctx.get(c_255, Value{2.0})).number())}, Value{((z_258).number() - (ctx.get(c_255, Value{3.0})).number())}};
                    ctx.set(_table79, _key80, _values81[2]);
                    ctx.set(_table77, _key78, _values81[1]);
                    ctx.set(_table75, _key76, _values81[0]);
                }
            }
            {
                const Value _table82 = c_255;
                const Value _key83 = Value{8.0};
                const Value _table84 = c_255;
                const Value _key85 = Value{9.0};
                const auto _values86 = Row{Value{((ctx.get(old_226, Value{8.0})).number() + (((ctx.get(col_227, Value{8.0})).number() - (ctx.get(old_226, Value{8.0})).number()) * (t_254).number()))}, ctx.get(col_227, Value{9.0})};
                ctx.set(_table84, _key85, _values86[1]);
                ctx.set(_table82, _key83, _values86[0]);
            }
            include_body_243_19(ctx, Row{bounds_228, c_255, pad_248, Value{false}}, contact_slop_32, min_29, max_30);
        }
    }
    {
        double _index87 = static_cast<double>(ctx.length(samples_252));
        const double _limit88 = (steps_247).number();
        const double _stride89 = (-1.0);
        if (_stride89 == 0) throw std::runtime_error("zero loop stride");
        for (; _stride89 > 0 ? _index87 <= _limit88 : _index87 >= _limit88; _index87 += _stride89) {
            Value k_259 = Value{_index87};
            put(ctx, { samples_252, k_259, Value{} });
        }
    }
    return Row{bounds_228};
}

// IAS reference, line 327
Row chordBounds_327_21(Context& ctx, const Row& args, Cell* min_29, Cell* contact_slop_32, Cell* max_30) {
    Value c_261 = args[0];
    Value cn_262 = args[1];
    Value box_263 = args[2];
    {
        double _index1 = 1.0;
        const double _limit2 = 3.0;
        for (; _index1 <= _limit2; ++_index1) {
            Value i_264 = Value{_index1};
            const auto _values4 = Row{ctx.get(c_261, i_264), ctx.get(cn_262, i_264)};
            Value start_265 = _values4[0];
            Value finish_266 = _values4[1];
            Value tail_267 = Value{((start_265).number() + (([&] { const Value _operand5 = ([&] { const Value _operand6 = Value{(ctx.get(c_261, Value{9.0}) == Value{1.0})}; return _operand6.truth() ? ctx.get(c_261, Value{((i_264).number() + 3.0)}) : _operand6; }()); return !_operand5.truth() ? Value{0.0} : _operand5; }())).number())};
            Value endTail_268 = Value{((finish_266).number() + (([&] { const Value _operand7 = ([&] { const Value _operand8 = Value{(ctx.get(cn_262, Value{9.0}) == Value{1.0})}; return _operand8.truth() ? ctx.get(cn_262, Value{((i_264).number() + 3.0)}) : _operand8; }()); return !_operand7.truth() ? Value{0.0} : _operand7; }())).number())};
            put(ctx, { box_263, i_264, Value{(std::min((std::min((start_265).number(), (tail_267).number()) - (ctx.get(c_261, Value{8.0})).number()), (std::min((finish_266).number(), (endTail_268).number()) - (ctx.get(cn_262, Value{8.0})).number())) - (contact_slop_32->value).number())} });
            put(ctx, { box_263, Value{((i_264).number() + 3.0)}, Value{(std::max((std::max((start_265).number(), (tail_267).number()) + (ctx.get(c_261, Value{8.0})).number()), (std::max((finish_266).number(), (endTail_268).number()) + (ctx.get(cn_262, Value{8.0})).number())) + (contact_slop_32->value).number())} });
        }
    }
    return Row{box_263};
}

// IAS reference, line 338
Row withinSweep_338_22(Context& ctx, const Row& args) {
    Value a_270 = args[0];
    Value b_271 = args[1];
    Value an_272 = args[2];
    Value bn_273 = args[3];
    Value box_274 = args[4];
    Value ra_275 = args[5];
    Value rb_276 = args[6];
    if ((((a_270 == b_271) && (an_272 == bn_273)) && (ra_275 == rb_276))) {
        {
            double _index1 = 1.0;
            const double _limit2 = 3.0;
            for (; _index1 <= _limit2; ++_index1) {
                Value i_277 = Value{_index1};
                const auto _values4 = Row{ctx.get(a_270, i_277), ctx.get(an_272, i_277), ctx.get(box_274, i_277), ctx.get(box_274, Value{((i_277).number() + 3.0)})};
                Value x_278 = _values4[0];
                Value y_279 = _values4[1];
                Value lo_280 = _values4[2];
                Value hi_281 = _values4[3];
                if ((((Value{((x_278).number() + (ra_275).number())} < lo_280) && (Value{((y_279).number() + (ra_275).number())} < lo_280)) || ((hi_281 < Value{((x_278).number() - (ra_275).number())}) && (hi_281 < Value{((y_279).number() - (ra_275).number())})))) {
                    return Row{Value{false}};
                }
            }
        }
        return Row{Value{true}};
    }
    {
        double _index5 = 1.0;
        const double _limit6 = 3.0;
        for (; _index5 <= _limit6; ++_index5) {
            Value i_282 = Value{_index5};
            const auto _values8 = Row{ctx.get(a_270, i_282), ctx.get(box_274, i_282), ctx.get(box_274, Value{((i_282).number() + 3.0)})};
            Value x_283 = _values8[0];
            Value lo_284 = _values8[1];
            Value hi_285 = _values8[2];
            if ((Value{((x_283).number() + (ra_275).number())} < lo_284)) {
                if ((((Value{((ctx.get(b_271, i_282)).number() + (rb_276).number())} < lo_284) && (Value{((ctx.get(an_272, i_282)).number() + (ra_275).number())} < lo_284)) && (Value{((ctx.get(bn_273, i_282)).number() + (rb_276).number())} < lo_284))) {
                    return Row{Value{false}};
                }
            }
            else if (((((hi_285 < Value{((x_283).number() - (ra_275).number())}) && (hi_285 < Value{((ctx.get(b_271, i_282)).number() - (rb_276).number())})) && (hi_285 < Value{((ctx.get(an_272, i_282)).number() - (ra_275).number())})) && (hi_285 < Value{((ctx.get(bn_273, i_282)).number() - (rb_276).number())}))) {
                return Row{Value{false}};
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 359
Row closest_at_359_23(Context& ctx, const Row& args, Cell* edge_a_286, Cell* body_288, Cell* M_26, Cell* edge_b_287) {
    Value a_290 = args[0];
    Value b_291 = args[1];
    Value an_292 = args[2];
    Value bn_293 = args[3];
    Value c_294 = args[4];
    Value cn_295 = args[5];
    Value time_296 = args[6];
    Value ra_297 = args[7];
    Value rb_298 = args[8];
    {
        double _index1 = 1.0;
        const double _limit2 = 3.0;
        for (; _index1 <= _limit2; ++_index1) {
            Value i_299 = Value{_index1};
            put(ctx, { edge_a_286->value, i_299, Value{((ctx.get(a_290, i_299)).number() + (((ctx.get(an_292, i_299)).number() - (ctx.get(a_290, i_299)).number()) * (time_296).number()))} });
            put(ctx, { body_288->value, i_299, Value{((ctx.get(c_294, i_299)).number() + (((ctx.get(cn_295, i_299)).number() - (ctx.get(c_294, i_299)).number()) * (time_296).number()))} });
            put(ctx, { body_288->value, Value{((i_299).number() + 3.0)}, Value{((ctx.get(c_294, Value{((i_299).number() + 3.0)})).number() + (((ctx.get(cn_295, Value{((i_299).number() + 3.0)})).number() - (ctx.get(c_294, Value{((i_299).number() + 3.0)})).number()) * (time_296).number()))} });
        }
    }
    {
        const Value _table4 = body_288->value;
        const Value _key5 = Value{8.0};
        const Value _table6 = body_288->value;
        const Value _key7 = Value{9.0};
        const auto _values8 = Row{Value{((ctx.get(c_294, Value{8.0})).number() + (((ctx.get(cn_295, Value{8.0})).number() - (ctx.get(c_294, Value{8.0})).number()) * (time_296).number()))}, ctx.get(c_294, Value{9.0})};
        ctx.set(_table6, _key7, _values8[1]);
        ctx.set(_table4, _key5, _values8[0]);
    }
    if (((a_290 == b_291) && (an_292 == bn_293))) {
        return call(ctx, { ctx.get(M_26->value, Value{"closest"}), Row{edge_a_286->value, edge_a_286->value, body_288->value, ra_297, rb_298} });
    }
    put(ctx, { edge_b_287->value, Value{1.0}, Value{((ctx.get(b_291, Value{1.0})).number() + (((ctx.get(bn_293, Value{1.0})).number() - (ctx.get(b_291, Value{1.0})).number()) * (time_296).number()))} });
    put(ctx, { edge_b_287->value, Value{2.0}, Value{((ctx.get(b_291, Value{2.0})).number() + (((ctx.get(bn_293, Value{2.0})).number() - (ctx.get(b_291, Value{2.0})).number()) * (time_296).number()))} });
    put(ctx, { edge_b_287->value, Value{3.0}, Value{((ctx.get(b_291, Value{3.0})).number() + (((ctx.get(bn_293, Value{3.0})).number() - (ctx.get(b_291, Value{3.0})).number()) * (time_296).number()))} });
    return call(ctx, { ctx.get(M_26->value, Value{"closest"}), Row{edge_a_286->value, edge_b_287->value, body_288->value, ra_297, rb_298} });
}

// IAS reference, line 374
Row final_support_374_24(Context& ctx, const Row& args) {
    Value an_301 = args[0];
    Value bn_302 = args[1];
    Value cn_303 = args[2];
    Value ra_304 = args[3];
    Value rb_305 = args[4];
    Value nx_306 = args[5];
    Value ny_307 = args[6];
    Value nz_308 = args[7];
    const auto _values1 = Row{ctx.get(cn_303, Value{1.0}), ctx.get(cn_303, Value{2.0}), ctx.get(cn_303, Value{3.0})};
    Value cx_309 = _values1[0];
    Value cy_310 = _values1[1];
    Value cz_311 = _values1[2];
    Value start_312 = Value{((((((ctx.get(an_301, Value{1.0})).number() - (cx_309).number()) * (nx_306).number()) + (((ctx.get(an_301, Value{2.0})).number() - (cy_310).number()) * (ny_307).number())) + (((ctx.get(an_301, Value{3.0})).number() - (cz_311).number()) * (nz_308).number())) - (ra_304).number())};
    if (((an_301 != bn_302) || (ra_304 != rb_305))) {
        Value tail_313 = Value{((((((ctx.get(bn_302, Value{1.0})).number() - (cx_309).number()) * (nx_306).number()) + (((ctx.get(bn_302, Value{2.0})).number() - (cy_310).number()) * (ny_307).number())) + (((ctx.get(bn_302, Value{3.0})).number() - (cz_311).number()) * (nz_308).number())) - (rb_305).number())};
        if ((tail_313 < start_312)) {
            start_312 = tail_313;
        }
    }
    if ((ctx.get(cn_303, Value{9.0}) == Value{1.0})) {
        Value axis_314 = Value{((((ctx.get(cn_303, Value{4.0})).number() * (nx_306).number()) + ((ctx.get(cn_303, Value{5.0})).number() * (ny_307).number())) + ((ctx.get(cn_303, Value{6.0})).number() * (nz_308).number()))};
        if ((Value{0.0} < axis_314)) {
            start_312 = Value{((start_312).number() - (axis_314).number())};
        }
    }
    return Row{Value{((start_312).number() - (ctx.get(cn_303, Value{8.0})).number())}};
}

// IAS reference, line 389
Row find_linear_389_25(Context& ctx, const Row& args, Cell* M_26, Cell* contact_slop_32, Cell* body_288, Cell* abs_28, Cell* edge_a_286, Cell* edge_b_287, Cell* tiny2_31, Cell* sqrt_27, Cell* max_30, Cell* min_29) {
    Value a_316 = args[0];
    Value b_317 = args[1];
    Value an_318 = args[2];
    Value bn_319 = args[3];
    Value c_320 = args[4];
    Value cn_321 = args[5];
    Value ra_322 = args[6];
    Value rb_323 = args[7];
    Value time_324 = Value{0.0};
    const auto _values1 = call(ctx, { ctx.get(M_26->value, Value{"closest"}), Row{a_316, b_317, c_320, ra_322, rb_323} });
    Value s_325 = _values1[0];
    Value v_326 = _values1[1];
    Value nx_327 = _values1[2];
    Value ny_328 = _values1[3];
    Value nz_329 = _values1[4];
    Value gap_330 = _values1[5];
    if ((gap_330 <= contact_slop_32->value)) {
        Value inward_331 = Value{((ctx.get(cn_321, Value{8.0})).number() - (ctx.get(c_320, Value{8.0})).number())};
        {
            double _index2 = 1.0;
            const double _limit3 = 3.0;
            for (; _index2 <= _limit3; ++_index2) {
                Value i_332 = Value{_index2};
                Value normal_333 = ([&] { const Value _operand5 = ([&] { const Value _operand6 = Value{(i_332 == Value{1.0})}; return _operand6.truth() ? nx_327 : _operand6; }()); return !_operand5.truth() ? ([&] { const Value _operand7 = ([&] { const Value _operand8 = Value{(i_332 == Value{2.0})}; return _operand8.truth() ? ny_328 : _operand8; }()); return !_operand7.truth() ? nz_329 : _operand7; }()) : _operand5; }());
                Value cloth_delta_334 = Value{(((1.0 - (s_325).number()) * ((ctx.get(an_318, i_332)).number() - (ctx.get(a_316, i_332)).number())) + ((s_325).number() * ((ctx.get(bn_319, i_332)).number() - (ctx.get(b_317, i_332)).number())))};
                Value body_delta_335 = Value{(((ctx.get(cn_321, i_332)).number() - (ctx.get(c_320, i_332)).number()) + (([&] { const Value _operand9 = ([&] { const Value _operand10 = Value{(ctx.get(c_320, Value{9.0}) == Value{1.0})}; return _operand10.truth() ? Value{((v_326).number() * ((ctx.get(cn_321, Value{((i_332).number() + 3.0)})).number() - (ctx.get(c_320, Value{((i_332).number() + 3.0)})).number()))} : _operand10; }()); return !_operand9.truth() ? Value{0.0} : _operand9; }())).number())};
                inward_331 = Value{((inward_331).number() + (((body_delta_335).number() - (cloth_delta_334).number()) * (normal_333).number()))};
            }
        }
        if ((Value{1e-12} < inward_331)) {
            return Row{s_325, v_326, nx_327, ny_328, nz_329};
        }
        if (((gap_330 < Value{(-(contact_slop_32->value).number())}) || (Value{(-(contact_slop_32->value).number())} <= final_support_374_24(ctx, Row{an_318, bn_319, cn_321, ra_322, rb_323, nx_327, ny_328, nz_329})[0]))) {
            return Row{};
        }
        time_324 = Value{1e-6};
        {
            const auto _values11 = closest_at_359_23(ctx, Row{a_316, b_317, an_318, bn_319, c_320, cn_321, time_324, ra_322, rb_323}, edge_a_286, body_288, M_26, edge_b_287);
            gap_330 = _values11[5];
            nz_329 = _values11[4];
            ny_328 = _values11[3];
            nx_327 = _values11[2];
            v_326 = _values11[1];
            s_325 = _values11[0];
        }
    }
    const auto _values12 = Row{Value{((ctx.get(an_318, Value{1.0})).number() - (ctx.get(cn_321, Value{1.0})).number())}, Value{((ctx.get(an_318, Value{2.0})).number() - (ctx.get(cn_321, Value{2.0})).number())}, Value{((ctx.get(an_318, Value{3.0})).number() - (ctx.get(cn_321, Value{3.0})).number())}};
    Value ax_336 = _values12[0];
    Value ay_337 = _values12[1];
    Value az_338 = _values12[2];
    const auto _values13 = Row{Value{((ctx.get(bn_319, Value{1.0})).number() - (ctx.get(cn_321, Value{1.0})).number())}, Value{((ctx.get(bn_319, Value{2.0})).number() - (ctx.get(cn_321, Value{2.0})).number())}, Value{((ctx.get(bn_319, Value{3.0})).number() - (ctx.get(cn_321, Value{3.0})).number())}};
    Value bx_339 = _values13[0];
    Value by_340 = _values13[1];
    Value bz_341 = _values13[2];
    const auto _values14 = Row{ctx.get(cn_321, Value{4.0}), ctx.get(cn_321, Value{5.0}), ctx.get(cn_321, Value{6.0})};
    Value ux_342 = _values14[0];
    Value uy_343 = _values14[1];
    Value uz_344 = _values14[2];
    Value capsule_345 = Value{(ctx.get(cn_321, Value{9.0}) == Value{1.0})};
    Value edge_346 = ([&] { const Value _operand15 = Value{(an_318 != bn_319)}; return !_operand15.truth() ? Value{(ra_322 != rb_323)} : _operand15; }());
    Value radius_347 = ctx.get(cn_321, Value{8.0});
    Value uniform_348 = Value{(ra_322 == rb_323)};
    Value startAX_349 = Value{};
    Value startAY_350 = Value{};
    Value startAZ_351 = Value{};
    Value deltaAX_352 = Value{};
    Value deltaAY_353 = Value{};
    Value deltaAZ_354 = Value{};
    Value startBX_355 = Value{};
    Value startBY_356 = Value{};
    Value startBZ_357 = Value{};
    Value deltaBX_358 = Value{};
    Value deltaBY_359 = Value{};
    Value deltaBZ_360 = Value{};
    Value startBodyX_361 = Value{};
    Value startBodyY_362 = Value{};
    Value startBodyZ_363 = Value{};
    Value deltaBodyX_364 = Value{};
    Value deltaBodyY_365 = Value{};
    Value deltaBodyZ_366 = Value{};
    Value startAxisX_367 = Value{};
    Value startAxisY_368 = Value{};
    Value startAxisZ_369 = Value{};
    Value deltaAxisX_370 = Value{};
    Value deltaAxisY_371 = Value{};
    Value deltaAxisZ_372 = Value{};
    Value startRadius_373 = Value{};
    Value deltaRadius_374 = Value{};
    {
        double _index16 = 1.0;
        const double _limit17 = 32.0;
        for (; _index16 <= _limit17; ++_index16) {
            Value pass_375 = Value{_index16};
            Value finish_376 = Value{(((((ax_336).number() * (nx_327).number()) + ((ay_337).number() * (ny_328).number())) + ((az_338).number() * (nz_329).number())) - (ra_322).number())};
            if ((edge_346).truth()) {
                Value tail_377 = Value{(((((bx_339).number() * (nx_327).number()) + ((by_340).number() * (ny_328).number())) + ((bz_341).number() * (nz_329).number())) - (rb_323).number())};
                if ((tail_377 < finish_376)) {
                    finish_376 = tail_377;
                }
            }
            if ((capsule_345).truth()) {
                Value along_378 = Value{((((ux_342).number() * (nx_327).number()) + ((uy_343).number() * (ny_328).number())) + ((uz_344).number() * (nz_329).number()))};
                if ((Value{0.0} < along_378)) {
                    finish_376 = Value{((finish_376).number() - (along_378).number())};
                }
            }
            finish_376 = Value{((finish_376).number() - (radius_347).number())};
            if (((Value{0.0} <= finish_376) && (Value{0.0} <= gap_330))) {
                return Row{};
            }
            if (((gap_330 <= contact_slop_32->value) || (pass_375 == Value{32.0}))) {
                return Row{s_325, v_326, nx_327, ny_328, nz_329};
            }
            Value next_time_379 = Value{((time_324).number() + (((1.0 - (time_324).number()) * (gap_330).number()) / ((gap_330).number() - (finish_376).number())))};
            if ((next_time_379 <= time_324)) {
                return Row{s_325, v_326, nx_327, ny_328, nz_329};
            }
            time_324 = next_time_379;
            const auto _values19 = Row{nx_327, ny_328, nz_329};
            Value oldx_380 = _values19[0];
            Value oldy_381 = _values19[1];
            Value oldz_382 = _values19[2];
            Value sampleRadius_383 = Value{};
            if ((uniform_348).truth()) {
                if (!((startAX_349).truth())) {
                    {
                        const auto _values20 = Row{ctx.get(a_316, Value{1.0}), ctx.get(a_316, Value{2.0}), ctx.get(a_316, Value{3.0})};
                        startAZ_351 = _values20[2];
                        startAY_350 = _values20[1];
                        startAX_349 = _values20[0];
                    }
                    {
                        const auto _values21 = Row{Value{((ctx.get(an_318, Value{1.0})).number() - (startAX_349).number())}, Value{((ctx.get(an_318, Value{2.0})).number() - (startAY_350).number())}, Value{((ctx.get(an_318, Value{3.0})).number() - (startAZ_351).number())}};
                        deltaAZ_354 = _values21[2];
                        deltaAY_353 = _values21[1];
                        deltaAX_352 = _values21[0];
                    }
                    if (((a_316 != b_317) || (edge_346).truth())) {
                        {
                            const auto _values22 = Row{ctx.get(b_317, Value{1.0}), ctx.get(b_317, Value{2.0}), ctx.get(b_317, Value{3.0})};
                            startBZ_357 = _values22[2];
                            startBY_356 = _values22[1];
                            startBX_355 = _values22[0];
                        }
                        {
                            const auto _values23 = Row{Value{((ctx.get(bn_319, Value{1.0})).number() - (startBX_355).number())}, Value{((ctx.get(bn_319, Value{2.0})).number() - (startBY_356).number())}, Value{((ctx.get(bn_319, Value{3.0})).number() - (startBZ_357).number())}};
                            deltaBZ_360 = _values23[2];
                            deltaBY_359 = _values23[1];
                            deltaBX_358 = _values23[0];
                        }
                    }
                    {
                        const auto _values24 = Row{ctx.get(c_320, Value{1.0}), ctx.get(c_320, Value{2.0}), ctx.get(c_320, Value{3.0})};
                        startBodyZ_363 = _values24[2];
                        startBodyY_362 = _values24[1];
                        startBodyX_361 = _values24[0];
                    }
                    {
                        const auto _values25 = Row{Value{((ctx.get(cn_321, Value{1.0})).number() - (startBodyX_361).number())}, Value{((ctx.get(cn_321, Value{2.0})).number() - (startBodyY_362).number())}, Value{((ctx.get(cn_321, Value{3.0})).number() - (startBodyZ_363).number())}};
                        deltaBodyZ_366 = _values25[2];
                        deltaBodyY_365 = _values25[1];
                        deltaBodyX_364 = _values25[0];
                    }
                    if ((capsule_345).truth()) {
                        {
                            const auto _values26 = Row{ctx.get(c_320, Value{4.0}), ctx.get(c_320, Value{5.0}), ctx.get(c_320, Value{6.0})};
                            startAxisZ_369 = _values26[2];
                            startAxisY_368 = _values26[1];
                            startAxisX_367 = _values26[0];
                        }
                        {
                            const auto _values27 = Row{Value{((ux_342).number() - (startAxisX_367).number())}, Value{((uy_343).number() - (startAxisY_368).number())}, Value{((uz_344).number() - (startAxisZ_369).number())}};
                            deltaAxisZ_372 = _values27[2];
                            deltaAxisY_371 = _values27[1];
                            deltaAxisX_370 = _values27[0];
                        }
                    }
                    {
                        const auto _values28 = Row{ctx.get(c_320, Value{8.0}), Value{((radius_347).number() - (ctx.get(c_320, Value{8.0})).number())}};
                        deltaRadius_374 = _values28[1];
                        startRadius_373 = _values28[0];
                    }
                }
                const auto _values29 = Row{Value{((startAX_349).number() + ((deltaAX_352).number() * (time_324).number()))}, Value{((startAY_350).number() + ((deltaAY_353).number() * (time_324).number()))}, Value{((startAZ_351).number() + ((deltaAZ_354).number() * (time_324).number()))}};
                Value x_384 = _values29[0];
                Value y_385 = _values29[1];
                Value z_386 = _values29[2];
                const auto _values30 = Row{Value{((x_384).number() - ((startBodyX_361).number() + ((deltaBodyX_364).number() * (time_324).number())))}, Value{((y_385).number() - ((startBodyY_362).number() + ((deltaBodyY_365).number() * (time_324).number())))}, Value{((z_386).number() - ((startBodyZ_363).number() + ((deltaBodyZ_366).number() * (time_324).number())))}};
                Value px_387 = _values30[0];
                Value py_388 = _values30[1];
                Value pz_389 = _values30[2];
                const auto _values31 = Row{Value{0.0}, Value{0.0}, Value{0.0}, Value{0.0}};
                Value lx_390 = _values31[0];
                Value ly_391 = _values31[1];
                Value lz_392 = _values31[2];
                Value axis2_393 = _values31[3];
                if ((capsule_345).truth()) {
                    {
                        const auto _values32 = Row{Value{((startAxisX_367).number() + ((deltaAxisX_370).number() * (time_324).number()))}, Value{((startAxisY_368).number() + ((deltaAxisY_371).number() * (time_324).number()))}, Value{((startAxisZ_369).number() + ((deltaAxisZ_372).number() * (time_324).number()))}};
                        lz_392 = _values32[2];
                        ly_391 = _values32[1];
                        lx_390 = _values32[0];
                    }
                    axis2_393 = Value{((((lx_390).number() * (lx_390).number()) + ((ly_391).number() * (ly_391).number())) + ((lz_392).number() * (lz_392).number()))};
                }
                sampleRadius_383 = Value{((startRadius_373).number() + ((deltaRadius_374).number() * (time_324).number()))};
                if (((a_316 == b_317) && !((edge_346).truth()))) {
                    {
                        const auto _values33 = closestPoint_99_14(ctx, Row{px_387, py_388, pz_389, lx_390, ly_391, lz_392, axis2_393, ra_322, sampleRadius_383}, tiny2_31, sqrt_27, max_30, abs_28, min_29);
                        gap_330 = _values33[5];
                        nz_329 = _values33[4];
                        ny_328 = _values33[3];
                        nx_327 = _values33[2];
                        v_326 = _values33[1];
                        s_325 = _values33[0];
                    }
                }
                else {
                    {
                        const auto _values34 = closestUniformSegment_58_13(ctx, Row{px_387, py_388, pz_389, Value{(((startBX_355).number() + ((deltaBX_358).number() * (time_324).number())) - (x_384).number())}, Value{(((startBY_356).number() + ((deltaBY_359).number() * (time_324).number())) - (y_385).number())}, Value{(((startBZ_357).number() + ((deltaBZ_360).number() * (time_324).number())) - (z_386).number())}, lx_390, ly_391, lz_392, axis2_393, ra_322, sampleRadius_383}, tiny2_31, sqrt_27, max_30, abs_28, min_29);
                        gap_330 = _values34[5];
                        nz_329 = _values34[4];
                        ny_328 = _values34[3];
                        nx_327 = _values34[2];
                        v_326 = _values34[1];
                        s_325 = _values34[0];
                    }
                }
            }
            else {
                {
                    const auto _values35 = closest_at_359_23(ctx, Row{a_316, b_317, an_318, bn_319, c_320, cn_321, time_324, ra_322, rb_323}, edge_a_286, body_288, M_26, edge_b_287);
                    gap_330 = _values35[5];
                    nz_329 = _values35[4];
                    ny_328 = _values35[3];
                    nx_327 = _values35[2];
                    v_326 = _values35[1];
                    s_325 = _values35[0];
                }
                sampleRadius_383 = ctx.get(body_288->value, Value{8.0});
            }
            if (((Value{(((ra_322).number() + (((rb_323).number() - (ra_322).number()) * (s_325).number())) + (sampleRadius_383).number())} <= contact_slop_32->value) && (Value{std::abs((gap_330).number())} <= contact_slop_32->value))) {
                return Row{s_325, v_326, oldx_380, oldy_381, oldz_382};
            }
        }
    }
    return {};
}

// IAS reference, line 485
Row find_485_26(Context& ctx, const Row& args, Cell* bodyBox_394, Cell* cloth_a_395, Cell* cloth_b_396, Cell* min_29, Cell* contact_slop_32, Cell* max_30, Cell* M_26, Cell* body_288, Cell* abs_28, Cell* edge_a_286, Cell* edge_b_287, Cell* tiny2_31, Cell* sqrt_27) {
    Value a_397 = args[0];
    Value b_398 = args[1];
    Value an_399 = args[2];
    Value bn_400 = args[3];
    Value c_401 = args[4];
    Value cn_402 = args[5];
    Value ra_403 = args[6];
    Value rb_404 = args[7];
    Value terminalNear_405 = args[8];
    const auto _values1 = Row{ctx.get(cn_402, Value{"arcSamples"}), ([&] { const Value _operand2 = ctx.get(cn_402, Value{"sweepPadding"}); return !_operand2.truth() ? Value{0.0} : _operand2; }())};
    Value samples_406 = _values1[0];
    Value pad_407 = _values1[1];
    Value bounds_408 = ctx.get(cn_402, Value{"bounds"});
    if (!((bounds_408).truth())) {
        if ((withinSweep_338_22(ctx, Row{a_397, b_398, an_399, bn_400, chordBounds_327_21(ctx, Row{c_401, cn_402, bodyBox_394->value}, min_29, contact_slop_32, max_30)[0], ra_403, rb_404})[0]).truth()) {
            return find_linear_389_25(ctx, Row{a_397, b_398, an_399, bn_400, c_401, cn_402, ra_403, rb_404}, M_26, contact_slop_32, body_288, abs_28, edge_a_286, edge_b_287, tiny2_31, sqrt_27, max_30, min_29);
        }
        return Row{};
    }
    if ((!((terminalNear_405).truth()) && !((withinSweep_338_22(ctx, Row{a_397, b_398, an_399, bn_400, bounds_408, ra_403, rb_404})[0]).truth()))) {
        return Row{};
    }
    if (!((samples_406).truth())) {
        return find_linear_389_25(ctx, Row{a_397, b_398, an_399, bn_400, c_401, cn_402, Value{((ra_403).number() + (pad_407).number())}, Value{((rb_404).number() + (pad_407).number())}}, M_26, contact_slop_32, body_288, abs_28, edge_a_286, edge_b_287, tiny2_31, sqrt_27, max_30, min_29);
    }
    Value point_409 = ([&] { const Value _operand3 = ([&] { const Value _operand4 = Value{(a_397 == b_398)}; return _operand4.truth() ? Value{(an_399 == bn_400)} : _operand4; }()); return _operand3.truth() ? Value{(ra_403 == rb_404)} : _operand3; }());
    const auto _values5 = Row{a_397, b_398, c_401};
    Value a0_410 = _values5[0];
    Value b0_411 = _values5[1];
    Value c0_412 = _values5[2];
    Value steps_413 = Value{(static_cast<double>(ctx.length(samples_406)) + 1.0)};
    Value intervals_414 = ctx.get(cn_402, Value{"chords"});
    if (!((ctx.get(cn_402, Value{"chordsReady"})).truth())) {
        intervals_414 = ([&] { const Value _operand6 = intervals_414; return !_operand6.truth() ? ctx.table() : _operand6; }());
        put(ctx, { cn_402, Value{"chords"}, intervals_414 });
        Value previous_415 = c_401;
        {
            double _index7 = 1.0;
            const double _limit8 = (steps_413).number();
            for (; _index7 <= _limit8; ++_index7) {
                Value k_416 = Value{_index7};
                Value nextCol_417 = ([&] { const Value _operand10 = ctx.get(samples_406, k_416); return !_operand10.truth() ? cn_402 : _operand10; }());
                put(ctx, { intervals_414, k_416, chordBounds_327_21(ctx, Row{previous_415, nextCol_417, ([&] { const Value _operand11 = ctx.get(intervals_414, k_416); return !_operand11.truth() ? ctx.table() : _operand11; }())}, min_29, contact_slop_32, max_30)[0] });
                previous_415 = nextCol_417;
            }
        }
        put(ctx, { cn_402, Value{"chordsReady"}, Value{true} });
    }
    const auto _values12 = Row{Value{((ra_403).number() + (pad_407).number())}, Value{((rb_404).number() + (pad_407).number())}};
    Value rA_418 = _values12[0];
    Value rB_419 = _values12[1];
    {
        double _index13 = 1.0;
        const double _limit14 = (steps_413).number();
        for (; _index13 <= _limit14; ++_index13) {
            Value k_420 = Value{_index13};
            const auto _values16 = Row{an_399, bn_400, cn_402};
            Value a1_421 = _values16[0];
            Value b1_422 = _values16[1];
            Value c1_423 = _values16[2];
            if ((k_420 < steps_413)) {
                Value slot_424 = Value{(modulo((k_420).number(), 2.0) + 1.0)};
                {
                    const auto _values17 = Row{ctx.get(cloth_a_395->value, slot_424), ctx.get(cloth_b_396->value, slot_424), ctx.get(samples_406, k_420)};
                    c1_423 = _values17[2];
                    b1_422 = _values17[1];
                    a1_421 = _values17[0];
                }
                Value t_425 = Value{((k_420).number() / (steps_413).number())};
                {
                    const Value _table18 = a1_421;
                    const Value _key19 = Value{1.0};
                    const Value _table20 = a1_421;
                    const Value _key21 = Value{2.0};
                    const Value _table22 = a1_421;
                    const Value _key23 = Value{3.0};
                    const auto _values24 = Row{Value{((ctx.get(a_397, Value{1.0})).number() + ((t_425).number() * ((ctx.get(an_399, Value{1.0})).number() - (ctx.get(a_397, Value{1.0})).number())))}, Value{((ctx.get(a_397, Value{2.0})).number() + ((t_425).number() * ((ctx.get(an_399, Value{2.0})).number() - (ctx.get(a_397, Value{2.0})).number())))}, Value{((ctx.get(a_397, Value{3.0})).number() + ((t_425).number() * ((ctx.get(an_399, Value{3.0})).number() - (ctx.get(a_397, Value{3.0})).number())))}};
                    ctx.set(_table22, _key23, _values24[2]);
                    ctx.set(_table20, _key21, _values24[1]);
                    ctx.set(_table18, _key19, _values24[0]);
                }
                if ((point_409).truth()) {
                    b1_422 = a1_421;
                }
                else {
                    {
                        const Value _table25 = b1_422;
                        const Value _key26 = Value{1.0};
                        const Value _table27 = b1_422;
                        const Value _key28 = Value{2.0};
                        const Value _table29 = b1_422;
                        const Value _key30 = Value{3.0};
                        const auto _values31 = Row{Value{((ctx.get(b_398, Value{1.0})).number() + ((t_425).number() * ((ctx.get(bn_400, Value{1.0})).number() - (ctx.get(b_398, Value{1.0})).number())))}, Value{((ctx.get(b_398, Value{2.0})).number() + ((t_425).number() * ((ctx.get(bn_400, Value{2.0})).number() - (ctx.get(b_398, Value{2.0})).number())))}, Value{((ctx.get(b_398, Value{3.0})).number() + ((t_425).number() * ((ctx.get(bn_400, Value{3.0})).number() - (ctx.get(b_398, Value{3.0})).number())))}};
                        ctx.set(_table29, _key30, _values31[2]);
                        ctx.set(_table27, _key28, _values31[1]);
                        ctx.set(_table25, _key26, _values31[0]);
                    }
                }
            }
            if ((withinSweep_338_22(ctx, Row{a0_410, b0_411, a1_421, b1_422, ctx.get(intervals_414, k_420), rA_418, rB_419})[0]).truth()) {
                const auto _values32 = find_linear_389_25(ctx, Row{a0_410, b0_411, a1_421, b1_422, c0_412, c1_423, rA_418, rB_419}, M_26, contact_slop_32, body_288, abs_28, edge_a_286, edge_b_287, tiny2_31, sqrt_27, max_30, min_29);
                Value s_426 = _values32[0];
                Value v_427 = _values32[1];
                Value nx_428 = _values32[2];
                Value ny_429 = _values32[3];
                Value nz_430 = _values32[4];
                if ((s_426).truth()) {
                    return Row{s_426, v_427, nx_428, ny_429, nz_430};
                }
            }
            {
                const auto _values33 = Row{a1_421, b1_422, c1_423};
                c0_412 = _values33[2];
                b0_411 = _values33[1];
                a0_410 = _values33[0];
            }
        }
    }
    return {};
}

// IAS reference, line 540
Row rotateBy_540_27(Context& ctx, const Row& args) {
    Value i_433 = args[0];
    Value j_434 = args[1];
    Value k_435 = args[2];
    Value w_436 = args[3];
    Value x_437 = args[4];
    Value y_438 = args[5];
    Value z_439 = args[6];
    const auto _values1 = Row{Value{(2.0 * (((j_434).number() * (z_439).number()) - ((k_435).number() * (y_438).number())))}, Value{(2.0 * (((k_435).number() * (x_437).number()) - ((i_433).number() * (z_439).number())))}, Value{(2.0 * (((i_433).number() * (y_438).number()) - ((j_434).number() * (x_437).number())))}};
    Value a_440 = _values1[0];
    Value b_441 = _values1[1];
    Value c_442 = _values1[2];
    return Row{Value{((((x_437).number() + ((w_436).number() * (a_440).number())) + ((j_434).number() * (c_442).number())) - ((k_435).number() * (b_441).number()))}, Value{((((y_438).number() + ((w_436).number() * (b_441).number())) + ((k_435).number() * (a_440).number())) - ((i_433).number() * (c_442).number()))}, Value{((((z_439).number() + ((w_436).number() * (c_442).number())) + ((i_433).number() * (b_441).number())) - ((j_434).number() * (a_440).number()))}};
}

// IAS reference, line 544
Row rotate_544_28(Context& ctx, const Row& args) {
    Value q_444 = args[0];
    Value x_445 = args[1];
    Value y_446 = args[2];
    Value z_447 = args[3];
    return rotateBy_540_27(ctx, Row{ctx.get(q_444, Value{4.0}), ctx.get(q_444, Value{5.0}), ctx.get(q_444, Value{6.0}), ctx.get(q_444, Value{7.0}), x_445, y_446, z_447});
}

// IAS reference, line 547
Row point_547_29(Context& ctx, const Row& args) {
    Value q_449 = args[0];
    Value x_450 = args[1];
    Value y_451 = args[2];
    Value z_452 = args[3];
    const auto _values1 = rotate_544_28(ctx, Row{q_449, x_450, y_451, z_452});
    Value a_453 = _values1[0];
    Value b_454 = _values1[1];
    Value c_455 = _values1[2];
    return Row{Value{((a_453).number() + (ctx.get(q_449, Value{1.0})).number())}, Value{((b_454).number() + (ctx.get(q_449, Value{2.0})).number())}, Value{((c_455).number() + (ctx.get(q_449, Value{3.0})).number())}};
}

// IAS reference, line 551
Row direction_551_30(Context& ctx, const Row& args, Cell* sqrt_22) {
    Value x_457 = args[0];
    Value y_458 = args[1];
    Value z_459 = args[2];
    Value fx_460 = args[3];
    Value fy_461 = args[4];
    Value fz_462 = args[5];
    Value d_463 = Value{((((x_457).number() * (x_457).number()) + ((y_458).number() * (y_458).number())) + ((z_459).number() * (z_459).number()))};
    if ((d_463 < Value{1e-14})) {
        return Row{fx_460, fy_461, fz_462};
    }
    d_463 = Value{(1.0 / std::sqrt((d_463).number()))};
    return Row{Value{((x_457).number() * (d_463).number())}, Value{((y_458).number() * (d_463).number())}, Value{((z_459).number() * (d_463).number())}};
}

// IAS reference, line 557
Row swing_557_31(Context& ctx, const Row& args, Cell* sqrt_22) {
    Value x_465 = args[0];
    Value y_466 = args[1];
    Value z_467 = args[2];
    Value a_468 = args[3];
    Value b_469 = args[4];
    Value c_470 = args[5];
    Value s_471 = Value{(((1.0 + ((x_465).number() * (a_468).number())) + ((y_466).number() * (b_469).number())) + ((z_467).number() * (c_470).number()))};
    if ((s_471 < Value{1e-7})) {
        if ((Value{std::abs((x_465).number())} < Value{.8})) {
            {
                const auto _values1 = direction_551_30(ctx, Row{Value{0.0}, z_467, Value{(-(y_466).number())}, Value{0.0}, Value{0.0}, Value{1.0}}, sqrt_22);
                c_470 = _values1[2];
                b_469 = _values1[1];
                a_468 = _values1[0];
            }
        }
        else {
            {
                const auto _values2 = direction_551_30(ctx, Row{Value{(-(z_467).number())}, Value{0.0}, x_465, Value{0.0}, Value{0.0}, Value{1.0}}, sqrt_22);
                c_470 = _values2[2];
                b_469 = _values2[1];
                a_468 = _values2[0];
            }
        }
        return Row{a_468, b_469, c_470, Value{0.0}};
    }
    const auto _values3 = Row{Value{(((y_466).number() * (c_470).number()) - ((z_467).number() * (b_469).number()))}, Value{(((z_467).number() * (a_468).number()) - ((x_465).number() * (c_470).number()))}, Value{(((x_465).number() * (b_469).number()) - ((y_466).number() * (a_468).number()))}};
    Value i_472 = _values3[0];
    Value j_473 = _values3[1];
    Value k_474 = _values3[2];
    Value n_475 = Value{(1.0 / std::sqrt((((((i_472).number() * (i_472).number()) + ((j_473).number() * (j_473).number())) + ((k_474).number() * (k_474).number())) + ((s_471).number() * (s_471).number()))))};
    return Row{Value{((i_472).number() * (n_475).number())}, Value{((j_473).number() * (n_475).number())}, Value{((k_474).number() * (n_475).number())}, Value{((s_471).number() * (n_475).number())}};
}

// IAS reference, line 568
Row multiply_568_32(Context& ctx, const Row& args) {
    Value out_477 = args[0];
    Value i_478 = args[1];
    Value j_479 = args[2];
    Value k_480 = args[3];
    Value w_481 = args[4];
    Value src_482 = args[5];
    const auto _values1 = Row{ctx.get(src_482, Value{4.0}), ctx.get(src_482, Value{5.0}), ctx.get(src_482, Value{6.0}), ctx.get(src_482, Value{7.0})};
    Value a_483 = _values1[0];
    Value b_484 = _values1[1];
    Value c_485 = _values1[2];
    Value d_486 = _values1[3];
    {
        const Value _table2 = out_477;
        const Value _key3 = Value{4.0};
        const Value _table4 = out_477;
        const Value _key5 = Value{5.0};
        const Value _table6 = out_477;
        const Value _key7 = Value{6.0};
        const Value _table8 = out_477;
        const Value _key9 = Value{7.0};
        const auto _values10 = Row{Value{(((((w_481).number() * (a_483).number()) + ((i_478).number() * (d_486).number())) + ((j_479).number() * (c_485).number())) - ((k_480).number() * (b_484).number()))}, Value{(((((w_481).number() * (b_484).number()) - ((i_478).number() * (c_485).number())) + ((j_479).number() * (d_486).number())) + ((k_480).number() * (a_483).number()))}, Value{(((((w_481).number() * (c_485).number()) + ((i_478).number() * (b_484).number())) - ((j_479).number() * (a_483).number())) + ((k_480).number() * (d_486).number()))}, Value{(((((w_481).number() * (d_486).number()) - ((i_478).number() * (a_483).number())) - ((j_479).number() * (b_484).number())) - ((k_480).number() * (c_485).number()))}};
        ctx.set(_table8, _key9, _values10[3]);
        ctx.set(_table6, _key7, _values10[2]);
        ctx.set(_table4, _key5, _values10[1]);
        ctx.set(_table2, _key3, _values10[0]);
    }
    return {};
}

// IAS reference, line 572
Row updateColliderBounds_572_33(Context& ctx, const Row& args) {
    Value profile_488 = args[0];
    Value n_489 = args[1];
    Value box_490 = args[2];
    Value fat_491 = ctx.get(ctx.get(profile_488, Value{"fat"}), n_489);
    if (((((((!((ctx.get(fat_491, Value{1.0})).truth()) || (ctx.get(box_490, Value{1.0}) < ctx.get(fat_491, Value{1.0}))) || (ctx.get(box_490, Value{2.0}) < ctx.get(fat_491, Value{2.0}))) || (ctx.get(box_490, Value{3.0}) < ctx.get(fat_491, Value{3.0}))) || (ctx.get(fat_491, Value{4.0}) < ctx.get(box_490, Value{4.0}))) || (ctx.get(fat_491, Value{5.0}) < ctx.get(box_490, Value{5.0}))) || (ctx.get(fat_491, Value{6.0}) < ctx.get(box_490, Value{6.0})))) {
        Value margin_492 = ([&] { const Value _operand1 = ([&] { const Value _operand2 = ([&] { const Value _operand3 = ctx.get(profile_488, Value{"clockGuard"}); return _operand3.truth() ? ctx.get(ctx.get(profile_488, Value{"clockGuard"}), Value{"fixed"}) : _operand3; }()); return _operand2.truth() ? Value{.005} : _operand2; }()); return !_operand1.truth() ? Value{.015} : _operand1; }());
        {
            double _index4 = 1.0;
            const double _limit5 = 3.0;
            for (; _index4 <= _limit5; ++_index4) {
                Value axis_493 = Value{_index4};
                {
                    const Value _table7 = fat_491;
                    const Value _key8 = axis_493;
                    const Value _table9 = fat_491;
                    const Value _key10 = Value{((axis_493).number() + 3.0)};
                    const auto _values11 = Row{Value{((ctx.get(box_490, axis_493)).number() - (margin_492).number())}, Value{((ctx.get(box_490, Value{((axis_493).number() + 3.0)})).number() + (margin_492).number())}};
                    ctx.set(_table9, _key10, _values11[1]);
                    ctx.set(_table7, _key8, _values11[0]);
                }
            }
        }
        put(ctx, { profile_488, Value{"generation"}, Value{((ctx.get(profile_488, Value{"generation"})).number() + 1.0)} });
    }
    return {};
}

// IAS reference, line 586
Row collider_points_586_34(Context& ctx, const Row& args, Cell* updateColliderBounds_487, Cell* Contacts_431, Cell* abs_25, Cell* sqrt_22) {
    Value profile_495 = args[0];
    Value poses_496 = args[1];
    Value fixed_497 = args[2];
    Value historyOnly_498 = args[3];
    Value shared_499 = args[4];
    Value previous_500 = ctx.get(profile_495, Value{"previousPose"});
    put(ctx, { profile_495, Value{"sweepStart"}, previous_500 });
    if (((fixed_497).truth() && (ctx.get(fixed_497, Value{"sweepStart"}) == previous_500))) {
        if (!((ctx.get(profile_495, Value{"ownCols"})).truth())) {
            {
                const Value _table1 = profile_495;
                const Value _key2 = Value{"ownCols"};
                const Value _table3 = profile_495;
                const Value _key4 = Value{"ownOldCols"};
                const auto _values5 = Row{ctx.get(profile_495, Value{"cols"}), ctx.get(profile_495, Value{"oldCols"})};
                ctx.set(_table3, _key4, _values5[1]);
                ctx.set(_table1, _key2, _values5[0]);
            }
        }
        {
            const Value _table6 = profile_495;
            const Value _key7 = Value{"cols"};
            const Value _table8 = profile_495;
            const Value _key9 = Value{"oldCols"};
            const auto _values10 = Row{ctx.get(fixed_497, Value{"cols"}), ctx.get(fixed_497, Value{"oldCols"})};
            ctx.set(_table8, _key9, _values10[1]);
            ctx.set(_table6, _key7, _values10[0]);
        }
        {
            double _index11 = 1.0;
            const double _limit12 = static_cast<double>(ctx.length(ctx.get(profile_495, Value{"colliders"})));
            for (; _index11 <= _limit12; ++_index11) {
                Value i_501 = Value{_index11};
                Value n_502 = ctx.get(ctx.get(profile_495, Value{"colliders"}), i_501);
                Value c_503 = ctx.get(ctx.get(profile_495, Value{"cols"}), n_502);
                if (((ctx.get(c_503, Value{9.0}) != Value{2.0}) && !((ctx.get(c_503, Value{"inside"})).truth()))) {
                    call(ctx, { updateColliderBounds_487->value, Row{profile_495, n_502, ctx.get(c_503, Value{"bounds"})} });
                }
            }
        }
        {
            const Value _table14 = profile_495;
            const Value _key15 = Value{"previousPose"};
            const Value _table16 = profile_495;
            const Value _key17 = Value{"stationary"};
            const auto _values18 = Row{poses_496, Value{(previous_500 == poses_496)}};
            ctx.set(_table16, _key17, _values18[1]);
            ctx.set(_table14, _key15, _values18[0]);
        }
        return Row{};
    }
    if ((ctx.get(profile_495, Value{"ownCols"})).truth()) {
        {
            const Value _table19 = profile_495;
            const Value _key20 = Value{"cols"};
            const Value _table21 = profile_495;
            const Value _key22 = Value{"oldCols"};
            const auto _values23 = Row{ctx.get(profile_495, Value{"ownCols"}), ctx.get(profile_495, Value{"ownOldCols"})};
            ctx.set(_table21, _key22, _values23[1]);
            ctx.set(_table19, _key20, _values23[0]);
        }
        {
            const Value _table24 = profile_495;
            const Value _key25 = Value{"ownCols"};
            const Value _table26 = profile_495;
            const Value _key27 = Value{"ownOldCols"};
            const auto _values28 = Row{Value{}, Value{}};
            ctx.set(_table26, _key27, _values28[1]);
            ctx.set(_table24, _key25, _values28[0]);
        }
        {
            const Value _table29 = profile_495;
            const Value _key30 = Value{"previousPose"};
            const Value _table31 = profile_495;
            const Value _key32 = Value{"stationary"};
            const auto _values33 = Row{Value{}, Value{false}};
            ctx.set(_table31, _key32, _values33[1]);
            ctx.set(_table29, _key30, _values33[0]);
        }
        if ((previous_500).truth()) {
            collider_points_586_34(ctx, Row{profile_495, previous_500, Value{}, Value{true}}, updateColliderBounds_487, Contacts_431, abs_25, sqrt_22);
        }
        put(ctx, { profile_495, Value{"sweepStart"}, previous_500 });
    }
    Value same_504 = Value{(ctx.get(profile_495, Value{"previousPose"}) == poses_496)};
    if (((same_504).truth() && (ctx.get(profile_495, Value{"stationary"})).truth())) {
        return Row{};
    }
    put(ctx, { profile_495, Value{"stationary"}, same_504 });
    {
        const Value _table34 = profile_495;
        const Value _key35 = Value{"oldCols"};
        const Value _table36 = profile_495;
        const Value _key37 = Value{"cols"};
        const auto _values38 = Row{ctx.get(profile_495, Value{"cols"}), ctx.get(profile_495, Value{"oldCols"})};
        ctx.set(_table36, _key37, _values38[1]);
        ctx.set(_table34, _key35, _values38[0]);
    }
    Value state_505 = ctx.get(profile_495, Value{"sampleState"});
    Value cache_506 = Value{};
    if (((!((historyOnly_498).truth()) && (state_505).truth()) && (ctx.get(state_505, Value{"frameSample"}) == poses_496))) {
        shared_499 = ctx.get(state_505, Value{"sampledCols"});
        cache_506 = ctx.get(state_505, Value{"frameBodies"});
    }
    Value map_507 = ([&] { const Value _operand39 = shared_499; return _operand39.truth() ? ctx.get(ctx.get(profile_495, Value{"def"}), Value{"sharedCols"}) : _operand39; }());
    {
        const Value _table41 = ctx.get(profile_495, Value{"colliders"});
        for (int _index42 = 1;; ++_index42) {
            const Value _entry40 = ctx.get(_table41, Value{_index42});
            if (_entry40.isNil()) break;
            Value __508 = Value{_index42};
            Value n_509 = _entry40;
            Value s_510 = ctx.get(ctx.get(ctx.get(profile_495, Value{"def"}), Value{"cols"}), n_509);
            Value c_511 = ctx.get(ctx.get(profile_495, Value{"cols"}), n_509);
            Value source_512 = ([&] { const Value _operand43 = ([&] { const Value _operand44 = cache_506; return _operand44.truth() ? ctx.get(cache_506, n_509) : _operand44; }()); return !_operand43.truth() ? ([&] { const Value _operand45 = map_507; return _operand45.truth() ? ctx.get(shared_499, ctx.get(map_507, n_509)) : _operand45; }()) : _operand43; }());
            if ((source_512).truth()) {
                {
                    const Value _table46 = c_511;
                    const Value _key47 = Value{1.0};
                    const Value _table48 = c_511;
                    const Value _key49 = Value{2.0};
                    const Value _table50 = c_511;
                    const Value _key51 = Value{3.0};
                    const auto _values52 = Row{ctx.get(source_512, Value{1.0}), ctx.get(source_512, Value{2.0}), ctx.get(source_512, Value{3.0})};
                    ctx.set(_table50, _key51, _values52[2]);
                    ctx.set(_table48, _key49, _values52[1]);
                    ctx.set(_table46, _key47, _values52[0]);
                }
            }
            else {
                {
                    const Value _table53 = c_511;
                    const Value _key54 = Value{1.0};
                    const Value _table55 = c_511;
                    const Value _key56 = Value{2.0};
                    const Value _table57 = c_511;
                    const Value _key58 = Value{3.0};
                    const auto _values59 = point_547_29(ctx, Row{ctx.get(poses_496, ctx.get(s_510, Value{1.0})), ctx.get(s_510, Value{3.0}), ctx.get(s_510, Value{4.0}), ctx.get(s_510, Value{5.0})});
                    ctx.set(_table57, _key58, _values59[2]);
                    ctx.set(_table55, _key56, _values59[1]);
                    ctx.set(_table53, _key54, _values59[0]);
                }
            }
            put(ctx, { c_511, Value{8.0}, ctx.get(s_510, Value{9.0}) });
            put(ctx, { c_511, Value{9.0}, ctx.get(s_510, Value{10.0}) });
            put(ctx, { c_511, Value{"inside"}, ctx.get(s_510, Value{11.0}) });
            if ((ctx.get(c_511, Value{9.0}) == Value{2.0})) {
                if ((source_512).truth()) {
                    {
                        const Value _table60 = c_511;
                        const Value _key61 = Value{4.0};
                        const Value _table62 = c_511;
                        const Value _key63 = Value{5.0};
                        const Value _table64 = c_511;
                        const Value _key65 = Value{6.0};
                        const auto _values66 = Row{ctx.get(source_512, Value{4.0}), ctx.get(source_512, Value{5.0}), ctx.get(source_512, Value{6.0})};
                        ctx.set(_table64, _key65, _values66[2]);
                        ctx.set(_table62, _key63, _values66[1]);
                        ctx.set(_table60, _key61, _values66[0]);
                    }
                }
                else {
                    {
                        const Value _table67 = c_511;
                        const Value _key68 = Value{4.0};
                        const Value _table69 = c_511;
                        const Value _key70 = Value{5.0};
                        const Value _table71 = c_511;
                        const Value _key72 = Value{6.0};
                        const auto _values73 = direction_551_30(ctx, rotate_544_28(ctx, Row{ctx.get(poses_496, ctx.get(s_510, Value{1.0})), ctx.get(s_510, Value{6.0}), ctx.get(s_510, Value{7.0}), ctx.get(s_510, Value{8.0})}), sqrt_22);
                        ctx.set(_table71, _key72, _values73[2]);
                        ctx.set(_table69, _key70, _values73[1]);
                        ctx.set(_table67, _key68, _values73[0]);
                    }
                }
            }
            else {
                if ((ctx.get(c_511, Value{9.0}) == Value{0.0})) {
                    {
                        const Value _table74 = c_511;
                        const Value _key75 = Value{4.0};
                        const Value _table76 = c_511;
                        const Value _key77 = Value{5.0};
                        const Value _table78 = c_511;
                        const Value _key79 = Value{6.0};
                        const auto _values80 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
                        ctx.set(_table78, _key79, _values80[2]);
                        ctx.set(_table76, _key77, _values80[1]);
                        ctx.set(_table74, _key75, _values80[0]);
                    }
                }
                else if ((source_512).truth()) {
                    {
                        const Value _table81 = c_511;
                        const Value _key82 = Value{4.0};
                        const Value _table83 = c_511;
                        const Value _key84 = Value{5.0};
                        const Value _table85 = c_511;
                        const Value _key86 = Value{6.0};
                        const auto _values87 = Row{ctx.get(source_512, Value{4.0}), ctx.get(source_512, Value{5.0}), ctx.get(source_512, Value{6.0})};
                        ctx.set(_table85, _key86, _values87[2]);
                        ctx.set(_table83, _key84, _values87[1]);
                        ctx.set(_table81, _key82, _values87[0]);
                    }
                }
                else {
                    const auto _values88 = point_547_29(ctx, Row{ctx.get(poses_496, ctx.get(s_510, Value{2.0})), ctx.get(s_510, Value{6.0}), ctx.get(s_510, Value{7.0}), ctx.get(s_510, Value{8.0})});
                    Value bx_513 = _values88[0];
                    Value by_514 = _values88[1];
                    Value bz_515 = _values88[2];
                    {
                        const Value _table89 = c_511;
                        const Value _key90 = Value{4.0};
                        const Value _table91 = c_511;
                        const Value _key92 = Value{5.0};
                        const Value _table93 = c_511;
                        const Value _key94 = Value{6.0};
                        const auto _values95 = Row{Value{((bx_513).number() - (ctx.get(c_511, Value{1.0})).number())}, Value{((by_514).number() - (ctx.get(c_511, Value{2.0})).number())}, Value{((bz_515).number() - (ctx.get(c_511, Value{3.0})).number())}};
                        ctx.set(_table93, _key94, _values95[2]);
                        ctx.set(_table91, _key92, _values95[1]);
                        ctx.set(_table89, _key90, _values95[0]);
                    }
                }
                if ((ctx.get(c_511, Value{"inside"})).truth()) {
                    Value len_516 = Value{((square((ctx.get(c_511, Value{4.0})).number()) + square((ctx.get(c_511, Value{5.0})).number())) + square((ctx.get(c_511, Value{6.0})).number()))};
                    put(ctx, { c_511, Value{7.0}, ([&] { const Value _operand96 = ([&] { const Value _operand97 = Value{(Value{1e-12} < len_516)}; return _operand97.truth() ? Value{(1.0 / (len_516).number())} : _operand97; }()); return !_operand96.truth() ? Value{0.0} : _operand96; }()) });
                }
                else if ((!((ctx.get(profile_495, Value{"swingBodies"})).truth()) || (ctx.get(ctx.get(profile_495, Value{"swingBodies"}), n_509)).truth())) {
                    call(ctx, { ctx.get(Contacts_431->value, Value{"prepare"}), Row{ctx.get(profile_495, Value{"previousPose"}), poses_496, s_510, ctx.get(ctx.get(profile_495, Value{"oldCols"}), n_509), c_511} });
                    put(ctx, { c_511, Value{"rootX"}, Value{} });
                    Value pieces_517 = ([&] { const Value _operand98 = ([&] { const Value _operand99 = ctx.get(c_511, Value{"arcSamples"}); return _operand99.truth() ? Value{(static_cast<double>(ctx.length(ctx.get(c_511, Value{"arcSamples"}))) + 1.0)} : _operand99; }()); return !_operand98.truth() ? Value{1.0} : _operand98; }());
                    put(ctx, { c_511, Value{"contactPad"}, Value{(((ctx.get(c_511, Value{"sweepPadding"})).number() * (((pieces_517).number() * (pieces_517).number()) + 2.0)) + 1e-6)} });
                    put(ctx, { c_511, Value{"worldRoundoff"}, Value{(((std::abs((ctx.get(c_511, Value{1.0})).number()) + std::abs((ctx.get(c_511, Value{2.0})).number())) + std::abs((ctx.get(c_511, Value{3.0})).number())) * 1e-12)} });
                    if (!((historyOnly_498).truth())) {
                        call(ctx, { updateColliderBounds_487->value, Row{profile_495, n_509, ctx.get(c_511, Value{"bounds"})} });
                    }
                }
            }
            if (((cache_506).truth() && !((source_512).truth()))) {
                put(ctx, { cache_506, n_509, c_511 });
            }
        }
    }
    put(ctx, { profile_495, Value{"previousPose"}, poses_496 });
    return {};
}

// IAS reference, line 663
Row sub_663_35(Context& ctx, const Row& args) {
    Value a_520 = args[0];
    Value b_521 = args[1];
    return Row{ctx.table(Row{Value{((ctx.get(a_520, Value{1.0})).number() - (ctx.get(b_521, Value{1.0})).number())}, Value{((ctx.get(a_520, Value{2.0})).number() - (ctx.get(b_521, Value{2.0})).number())}, Value{((ctx.get(a_520, Value{3.0})).number() - (ctx.get(b_521, Value{3.0})).number())}})};
}

// IAS reference, line 664
Row add_664_36(Context& ctx, const Row& args) {
    Value a_523 = args[0];
    Value b_524 = args[1];
    return Row{ctx.table(Row{Value{((ctx.get(a_523, Value{1.0})).number() + (ctx.get(b_524, Value{1.0})).number())}, Value{((ctx.get(a_523, Value{2.0})).number() + (ctx.get(b_524, Value{2.0})).number())}, Value{((ctx.get(a_523, Value{3.0})).number() + (ctx.get(b_524, Value{3.0})).number())}})};
}

// IAS reference, line 665
Row scale_665_37(Context& ctx, const Row& args) {
    Value v_526 = args[0];
    Value s_527 = args[1];
    return Row{ctx.table(Row{Value{((ctx.get(v_526, Value{1.0})).number() * (s_527).number())}, Value{((ctx.get(v_526, Value{2.0})).number() * (s_527).number())}, Value{((ctx.get(v_526, Value{3.0})).number() * (s_527).number())}})};
}

// IAS reference, line 666
Row dot_666_38(Context& ctx, const Row& args) {
    Value a_529 = args[0];
    Value b_530 = args[1];
    return Row{Value{((((ctx.get(a_529, Value{1.0})).number() * (ctx.get(b_530, Value{1.0})).number()) + ((ctx.get(a_529, Value{2.0})).number() * (ctx.get(b_530, Value{2.0})).number())) + ((ctx.get(a_529, Value{3.0})).number() * (ctx.get(b_530, Value{3.0})).number()))}};
}

// IAS reference, line 667
Row cross_667_39(Context& ctx, const Row& args) {
    Value a_532 = args[0];
    Value b_533 = args[1];
    return Row{ctx.table(Row{Value{(((ctx.get(a_532, Value{2.0})).number() * (ctx.get(b_533, Value{3.0})).number()) - ((ctx.get(a_532, Value{3.0})).number() * (ctx.get(b_533, Value{2.0})).number()))}, Value{(((ctx.get(a_532, Value{3.0})).number() * (ctx.get(b_533, Value{1.0})).number()) - ((ctx.get(a_532, Value{1.0})).number() * (ctx.get(b_533, Value{3.0})).number()))}, Value{(((ctx.get(a_532, Value{1.0})).number() * (ctx.get(b_533, Value{2.0})).number()) - ((ctx.get(a_532, Value{2.0})).number() * (ctx.get(b_533, Value{1.0})).number()))}})};
}

// IAS reference, line 670
Row norm_670_40(Context& ctx, const Row& args, Cell* sqrt_22) {
    Value v_535 = args[0];
    return Row{Value{std::sqrt((dot_666_38(ctx, Row{v_535, v_535})[0]).number())}};
}

// IAS reference, line 671
Row unit_671_41(Context& ctx, const Row& args, Cell* sqrt_22) {
    Value v_537 = args[0];
    Value fallback_538 = args[1];
    Value n_539 = norm_670_40(ctx, Row{v_537}, sqrt_22)[0];
    return Row{([&] { const Value _operand1 = ([&] { const Value _operand2 = Value{(Value{1e-7} < n_539)}; return _operand2.truth() ? scale_665_37(ctx, Row{v_537, Value{(1.0 / (n_539).number())}})[0] : _operand2; }()); return !_operand1.truth() ? fallback_538 : _operand1; }())};
}

// IAS reference, line 675
Row orthogonal_675_42(Context& ctx, const Row& args, Cell* sqrt_22) {
    Value v_541 = args[0];
    return unit_671_41(ctx, Row{cross_667_39(ctx, Row{v_541, ([&] { const Value _operand1 = ([&] { const Value _operand2 = Value{(Value{std::abs((ctx.get(v_541, Value{1.0})).number())} < Value{.8})}; return _operand2.truth() ? ctx.table(Row{Value{1.0}, Value{0.0}, Value{0.0}}) : _operand2; }()); return !_operand1.truth() ? ctx.table(Row{Value{0.0}, Value{1.0}, Value{0.0}}) : _operand1; }())})[0], ctx.table(Row{Value{0.0}, Value{0.0}, Value{1.0}})}, sqrt_22);
}

// IAS reference, line 678
Row planar_678_43(Context& ctx, const Row& args) {
    Value v_543 = args[0];
    Value n_544 = args[1];
    return sub_663_35(ctx, join({ Row{v_543}, scale_665_37(ctx, join({ Row{n_544}, dot_666_38(ctx, Row{v_543, n_544}) })) }));
}

// IAS reference, line 679
Row clamp_679_44(Context& ctx, const Row& args, Cell* max_23, Cell* min_24) {
    Value x_546 = args[0];
    Value lo_547 = args[1];
    Value hi_548 = args[2];
    return Row{Value{std::max((lo_547).number(), std::min((x_546).number(), (hi_548).number()))}};
}

// IAS reference, line 680
Row orientedLimit_680_45(Context& ctx, const Row& args, Cell* atan2_2, Cell* min_24, Cell* sqrt_22, Cell* max_23) {
    Value desired_550 = args[0];
    Value candidate_551 = args[1];
    Value axis_552 = args[2];
    Value j_553 = args[3];
    axis_552 = unit_671_41(ctx, Row{axis_552, ctx.table(Row{Value{1.0}, Value{0.0}, Value{0.0}})}, sqrt_22)[0];
    if ((ctx.get(j_553, Value{11.0}) == Value{"HINGE"})) {
        desired_550 = unit_671_41(ctx, join({ Row{planar_678_43(ctx, Row{desired_550, axis_552})[0]}, orthogonal_675_42(ctx, Row{axis_552}, sqrt_22) }), sqrt_22)[0];
        candidate_551 = unit_671_41(ctx, Row{planar_678_43(ctx, Row{candidate_551, axis_552})[0], desired_550}, sqrt_22)[0];
        Value angle_554 = clamp_679_44(ctx, Row{call(ctx, { atan2_2->value, join({ Row{dot_666_38(ctx, join({ Row{axis_552}, cross_667_39(ctx, Row{desired_550, candidate_551}) }))[0]}, dot_666_38(ctx, Row{desired_550, candidate_551}) }) })[0], Value{(-(ctx.get(j_553, Value{12.0})).number())}, ctx.get(j_553, Value{12.0})}, max_23, min_24)[0];
        return add_664_36(ctx, join({ Row{scale_665_37(ctx, join({ Row{desired_550}, Row{Value{std::cos((angle_554).number())}} }))[0]}, scale_665_37(ctx, join({ Row{cross_667_39(ctx, Row{axis_552, desired_550})[0]}, Row{Value{std::sin((angle_554).number())}} })) }));
    }
    Value cosine_555 = clamp_679_44(ctx, Row{dot_666_38(ctx, Row{desired_550, candidate_551})[0], Value{(-1.0)}, Value{1.0}}, max_23, min_24)[0];
    Value tx_556 = unit_671_41(ctx, join({ Row{planar_678_43(ctx, Row{axis_552, desired_550})[0]}, orthogonal_675_42(ctx, Row{desired_550}, sqrt_22) }), sqrt_22)[0];
    Value radial_557 = unit_671_41(ctx, Row{planar_678_43(ctx, Row{candidate_551, desired_550})[0], tx_556}, sqrt_22)[0];
    const auto _values1 = join({ Row{dot_666_38(ctx, Row{radial_557, tx_556})[0]}, dot_666_38(ctx, join({ Row{radial_557}, cross_667_39(ctx, Row{desired_550, tx_556}) })) });
    Value x_558 = _values1[0];
    Value y_559 = _values1[1];
    Value denom_560 = Value{0.0};
    {
        const Value _table3 = ctx.table(Row{x_558, y_559});
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value i_561 = Value{_index4};
            Value v_562 = _entry2;
            if ((Value{1e-6} < Value{std::abs((v_562).number())})) {
                if ((ctx.get(j_553, Value{(11.0 + (i_561).number())}) <= Value{1e-6})) {
                    return Row{desired_550};
                }
                denom_560 = Value{((denom_560).number() + square(((v_562).number() / (ctx.get(j_553, Value{(11.0 + (i_561).number())})).number())))};
            }
        }
    }
    Value limit_563 = ([&] { const Value _operand5 = ([&] { const Value _operand6 = Value{(Value{0.0} < denom_560)}; return _operand6.truth() ? Value{std::min(pi, (1.0 / std::sqrt((denom_560).number())))} : _operand6; }()); return !_operand5.truth() ? Value{pi} : _operand5; }());
    if ((Value{std::acos((cosine_555).number())} <= limit_563)) {
        return Row{candidate_551};
    }
    return add_664_36(ctx, join({ Row{scale_665_37(ctx, join({ Row{desired_550}, Row{Value{std::cos((limit_563).number())}} }))[0]}, scale_665_37(ctx, join({ Row{radial_557}, Row{Value{std::sin((limit_563).number())}} })) }));
}

// IAS reference, line 704
Row shift_704_46(Context& ctx, const Row& args) {
    Value state_565 = args[0];
    Value offset_566 = args[1];
    Value weight_567 = args[2];
    {
        double _index1 = 1.0;
        const double _limit2 = 3.0;
        for (; _index1 <= _limit2; ++_index1) {
            Value i_568 = Value{_index1};
            put(ctx, { state_565, i_568, Value{((ctx.get(state_565, i_568)).number() + ((ctx.get(offset_566, i_568)).number() * (weight_567).number()))} });
        }
    }
    if ((ctx.get(state_565, Value{"revision"})).truth()) {
        put(ctx, { state_565, Value{"revision"}, Value{((ctx.get(state_565, Value{"revision"})).number() + 1.0)} });
    }
    return {};
}

// IAS reference, line 710
Row samplePosition_710_47(Context& ctx, const Row& args) {
    Value out_570 = args[0];
    Value a_571 = args[1];
    Value b_572 = args[2];
    Value t_573 = args[3];
    put(ctx, { out_570, Value{1.0}, Value{((ctx.get(a_571, Value{1.0})).number() + (((ctx.get(b_572, Value{1.0})).number() - (ctx.get(a_571, Value{1.0})).number()) * (t_573).number()))} });
    put(ctx, { out_570, Value{2.0}, Value{((ctx.get(a_571, Value{2.0})).number() + (((ctx.get(b_572, Value{2.0})).number() - (ctx.get(a_571, Value{2.0})).number()) * (t_573).number()))} });
    put(ctx, { out_570, Value{3.0}, Value{((ctx.get(a_571, Value{3.0})).number() + (((ctx.get(b_572, Value{3.0})).number() - (ctx.get(a_571, Value{3.0})).number()) * (t_573).number()))} });
    return {};
}

// IAS reference, line 718
Row stripGrid_718_48(Context& ctx, const Row& args) {
    Value p_575 = args[0];
    Value states_576 = args[1];
    Value joints_577 = args[2];
    Value count_578 = args[3];
    if ((Value{static_cast<double>(ctx.length(states_576))} == count_578)) {
        return Row{states_576, joints_577};
    }
    const auto _values1 = Row{ctx.table(), ctx.table()};
    Value points_579 = _values1[0];
    Value ids_580 = _values1[1];
    {
        double _index2 = 1.0;
        const double _limit3 = (count_578).number();
        for (; _index2 <= _limit3; ++_index2) {
            Value n_581 = Value{_index2};
            Value numerator_582 = Value{(((n_581).number() - 1.0) * (static_cast<double>(ctx.length(states_576)) - 1.0))};
            Value index_583 = Value{(1.0 + std::floor(((numerator_582).number() / ((count_578).number() - 1.0))))};
            Value t_584 = Value{(modulo((numerator_582).number(), ((count_578).number() - 1.0)) / ((count_578).number() - 1.0))};
            if ((t_584 == Value{0.0})) {
                {
                    const Value _table5 = points_579;
                    const Value _key6 = n_581;
                    const Value _table7 = ids_580;
                    const Value _key8 = n_581;
                    const auto _values9 = Row{ctx.get(states_576, index_583), ctx.get(joints_577, index_583)};
                    ctx.set(_table7, _key8, _values9[1]);
                    ctx.set(_table5, _key6, _values9[0]);
                }
            }
            else {
                Value u_585 = ([&] { const Value _operand10 = ([&] { const Value _operand11 = Value{(index_583 == Value{1.0})}; return _operand11.truth() ? Value{0.0} : _operand11; }()); return !_operand10.truth() ? Value{(1.0 - (t_584).number())} : _operand10; }());
                Value v_586 = ([&] { auto _table12 = ctx.table(); put(ctx, { _table12, Value{"a"}, ctx.get(states_576, index_583) }); put(ctx, { _table12, Value{"b"}, ctx.get(states_576, Value{((index_583).number() + 1.0)}) }); put(ctx, { _table12, Value{"t"}, t_584 }); put(ctx, { _table12, Value{"u"}, u_585 }); put(ctx, { _table12, Value{"mass"}, Value{(((u_585).number() * (u_585).number()) + ((t_584).number() * (t_584).number()))} }); put(ctx, { _table12, Value{"idA"}, ctx.get(ctx.get(ctx.get(joints_577, index_583), Value{1.0}), Value{1.0}) }); put(ctx, { _table12, Value{"idB"}, ctx.get(ctx.get(ctx.get(joints_577, Value{((index_583).number() + 1.0)}), Value{1.0}), Value{1.0}) }); put(ctx, { _table12, Value{"samplePose"}, ctx.table() }); return _table12; }());
                {
                    const Value _table13 = points_579;
                    const Value _key14 = n_581;
                    const Value _table15 = ids_580;
                    const Value _key16 = n_581;
                    const auto _values17 = Row{v_586, ctx.get(joints_577, index_583)};
                    ctx.set(_table15, _key16, _values17[1]);
                    ctx.set(_table13, _key14, _values17[0]);
                }
                put(ctx, { p_575, Value{"stripSamples"}, ([&] { const Value _operand18 = ctx.get(p_575, Value{"stripSamples"}); return !_operand18.truth() ? ctx.table() : _operand18; }()) });
                put(ctx, { ctx.get(p_575, Value{"stripSamples"}), Value{(static_cast<double>(ctx.length(ctx.get(p_575, Value{"stripSamples"}))) + 1.0)}, v_586 });
            }
        }
    }
    return Row{points_579, ids_580};
}

// IAS reference, line 740
Row moveSample_740_49(Context& ctx, const Row& args) {
    Value k_588 = args[0];
    Value x_589 = args[1];
    Value y_590 = args[2];
    Value z_591 = args[3];
    const auto _values1 = Row{ctx.get(k_588, Value{"a"}), ctx.get(k_588, Value{"b"}), ctx.get(k_588, Value{"u"}), ctx.get(k_588, Value{"t"})};
    Value a_592 = _values1[0];
    Value b_593 = _values1[1];
    Value u_594 = _values1[2];
    Value t_595 = _values1[3];
    {
        const Value _table2 = a_592;
        const Value _key3 = Value{1.0};
        const Value _table4 = a_592;
        const Value _key5 = Value{2.0};
        const Value _table6 = a_592;
        const Value _key7 = Value{3.0};
        const auto _values8 = Row{Value{((ctx.get(a_592, Value{1.0})).number() + ((x_589).number() * (u_594).number()))}, Value{((ctx.get(a_592, Value{2.0})).number() + ((y_590).number() * (u_594).number()))}, Value{((ctx.get(a_592, Value{3.0})).number() + ((z_591).number() * (u_594).number()))}};
        ctx.set(_table6, _key7, _values8[2]);
        ctx.set(_table4, _key5, _values8[1]);
        ctx.set(_table2, _key3, _values8[0]);
    }
    {
        const Value _table9 = b_593;
        const Value _key10 = Value{1.0};
        const Value _table11 = b_593;
        const Value _key12 = Value{2.0};
        const Value _table13 = b_593;
        const Value _key14 = Value{3.0};
        const auto _values15 = Row{Value{((ctx.get(b_593, Value{1.0})).number() + ((x_589).number() * (t_595).number()))}, Value{((ctx.get(b_593, Value{2.0})).number() + ((y_590).number() * (t_595).number()))}, Value{((ctx.get(b_593, Value{3.0})).number() + ((z_591).number() * (t_595).number()))}};
        ctx.set(_table13, _key14, _values15[2]);
        ctx.set(_table11, _key12, _values15[1]);
        ctx.set(_table9, _key10, _values15[0]);
    }
    if (((ctx.get(a_592, Value{"revision"})).truth() && (u_594 != Value{0.0}))) {
        put(ctx, { a_592, Value{"revision"}, Value{((ctx.get(a_592, Value{"revision"})).number() + 1.0)} });
    }
    if ((ctx.get(b_593, Value{"revision"})).truth()) {
        put(ctx, { b_593, Value{"revision"}, Value{((ctx.get(b_593, Value{"revision"})).number() + 1.0)} });
    }
    return {};
}

// IAS reference, line 750
Row bindLinks_750_50(Context& ctx, const Row& args, Cell* max_23) {
    Value p_597 = args[0];
    Value chains_598 = ([&] { const Value _operand1 = ctx.get(p_597, Value{"authoredChains"}); return !_operand1.truth() ? ctx.get(p_597, Value{"chains"}) : _operand1; }());
    const auto _values2 = Row{ctx.table(), ctx.table(), ctx.table()};
    Value links_599 = _values2[0];
    Value frames_600 = _values2[1];
    Value seen_601 = _values2[2];
    {
        const Value _table3 = p_597;
        const Value _key4 = Value{"links"};
        const Value _table5 = p_597;
        const Value _key6 = Value{"stripRows"};
        const auto _values7 = Row{links_599, frames_600};
        ctx.set(_table5, _key6, _values7[1]);
        ctx.set(_table3, _key4, _values7[0]);
    }
    {
        const Value _table9 = ctx.get(ctx.get(p_597, Value{"def"}), Value{"links"});
        for (int _index10 = 1;; ++_index10) {
            const Value _entry8 = ctx.get(_table9, Value{_index10});
            if (_entry8.isNil()) break;
            Value index_602 = Value{_index10};
            Value link_603 = _entry8;
            const auto _values11 = Row{ctx.get(chains_598, ctx.get(link_603, Value{1.0})), ctx.get(chains_598, ctx.get(link_603, Value{2.0}))};
            auto* a_604 = ctx.cell(_values11[0]);
            auto* b_605 = ctx.cell(_values11[1]);
            const auto _values12 = Row{ctx.get(ctx.get(ctx.get(ctx.get(p_597, Value{"def"}), Value{"chains"}), ctx.get(link_603, Value{1.0})), Value{"j"}), ctx.get(ctx.get(ctx.get(ctx.get(p_597, Value{"def"}), Value{"chains"}), ctx.get(link_603, Value{2.0})), Value{"j"})};
            auto* ja_606 = ctx.cell(_values12[0]);
            auto* jb_607 = ctx.cell(_values12[1]);
            Value row_608 = ([&] { auto _table13 = ctx.table(); put(ctx, { _table13, Value{"source"}, link_603 }); put(ctx, { _table13, Value{"a"}, a_604->value }); put(ctx, { _table13, Value{"b"}, b_605->value }); put(ctx, { _table13, Value{"strength"}, ctx.get(link_603, Value{3.0}) }); put(ctx, { _table13, Value{"limit"}, ctx.get(link_603, Value{4.0}) }); return _table13; }());
            put(ctx, { links_599, index_602, row_608 });
            put(ctx, { row_608, Value{"segmentVisits"}, ([&] { const Value _operand14 = Value{(Value{0.0} < ([&] { const Value _operand15 = ctx.get(ctx.get(ctx.get(ctx.get(p_597, Value{"def"}), Value{"chains"}), ctx.get(link_603, Value{1.0})), Value{"segment_count"}); return !_operand15.truth() ? Value{0.0} : _operand15; }()))}; return !_operand14.truth() ? Value{(Value{0.0} < ([&] { const Value _operand16 = ctx.get(ctx.get(ctx.get(ctx.get(p_597, Value{"def"}), Value{"chains"}), ctx.get(link_603, Value{2.0})), Value{"segment_count"}); return !_operand16.truth() ? Value{0.0} : _operand16; }()))} : _operand14; }()) });
            if ((ctx.get(link_603, Value{5.0})).truth()) {
                auto* edges_609 = ctx.cell(ctx.table());
                put(ctx, { row_608, Value{"edges"}, edges_609->value });
                Value count_610 = Value{std::max(static_cast<double>(ctx.length(a_604->value)), static_cast<double>(ctx.length(b_605->value)))};
                {
                    const auto _values17 = stripGrid_718_48(ctx, Row{p_597, a_604->value, ja_606->value, count_610});
                    ja_606->value = _values17[1];
                    a_604->value = _values17[0];
                }
                {
                    const auto _values18 = stripGrid_718_48(ctx, Row{p_597, b_605->value, jb_607->value, count_610});
                    jb_607->value = _values18[1];
                    b_605->value = _values18[0];
                }
                {
                    double _index19 = 2.0;
                    const double _limit20 = static_cast<double>(ctx.length(a_604->value));
                    for (; _index19 <= _limit20; ++_index19) {
                        Value i_617 = Value{_index19};
                        edge_766_51(ctx, Row{i_617, i_617, Value{.05}}, edges_609, a_604, b_605, ja_606, jb_607);
                        edge_766_51(ctx, Row{Value{((i_617).number() - 1.0)}, i_617, Value{.08}}, edges_609, a_604, b_605, ja_606, jb_607);
                        edge_766_51(ctx, Row{i_617, Value{((i_617).number() - 1.0)}, Value{.08}}, edges_609, a_604, b_605, ja_606, jb_607);
                    }
                }
                {
                    double _index22 = 1.0;
                    const double _limit23 = 2.0;
                    for (; _index22 <= _limit23; ++_index22) {
                        Value side_618 = Value{_index22};
                        const auto _values25 = Row{ctx.get(link_603, side_618), ctx.get(link_603, Value{(3.0 - (side_618).number())})};
                        Value ci_619 = _values25[0];
                        Value peer_620 = _values25[1];
                        if (!((ctx.get(seen_601, ci_619)).truth())) {
                            put(ctx, { seen_601, ci_619, Value{true} });
                            Value ch_621 = ctx.get(ctx.get(ctx.get(p_597, Value{"def"}), Value{"chains"}), ci_619);
                            const auto _values26 = stripGrid_718_48(ctx, Row{p_597, ctx.get(chains_598, peer_620), ctx.get(ctx.get(ctx.get(ctx.get(p_597, Value{"def"}), Value{"chains"}), peer_620), Value{"j"}), Value{static_cast<double>(ctx.length(ctx.get(ch_621, Value{"j"})))}});
                            Value across_622 = _values26[0];
                            Value other_623 = _values26[1];
                            Value start_624 = ([&] { const Value _operand27 = ([&] { const Value _operand28 = ctx.get(ch_621, Value{"root_swing"}); return _operand28.truth() ? Value{1.0} : _operand28; }()); return !_operand27.truth() ? Value{2.0} : _operand27; }());
                            {
                                double _index29 = (start_624).number();
                                const double _limit30 = static_cast<double>(ctx.length(ctx.get(ch_621, Value{"j"})));
                                for (; _index29 <= _limit30; ++_index29) {
                                    Value i_625 = Value{_index29};
                                    Value j_626 = ([&] { const Value _operand32 = ([&] { const Value _operand33 = Value{(i_625 < Value{static_cast<double>(ctx.length(ctx.get(ch_621, Value{"j"})))})}; return _operand33.truth() ? Value{((i_625).number() + 1.0)} : _operand33; }()); return !_operand32.truth() ? Value{((i_625).number() - 1.0)} : _operand32; }());
                                    put(ctx, { frames_600, Value{(static_cast<double>(ctx.length(frames_600)) + 1.0)}, ([&] { auto _table34 = ctx.table(); put(ctx, { _table34, Value{1}, ctx.get(ctx.get(chains_598, ci_619), i_625) }); put(ctx, { _table34, Value{2}, ctx.get(ctx.get(chains_598, ci_619), j_626) }); put(ctx, { _table34, Value{3}, ctx.get(across_622, i_625) }); put(ctx, { _table34, Value{4}, ctx.get(across_622, j_626) }); put(ctx, { _table34, Value{5}, ctx.get(ctx.get(ctx.get(ctx.get(ch_621, Value{"j"}), i_625), Value{1.0}), Value{1.0}) }); put(ctx, { _table34, Value{6}, ctx.get(ctx.get(ctx.get(ctx.get(ch_621, Value{"j"}), j_626), Value{1.0}), Value{1.0}) }); put(ctx, { _table34, Value{7}, ctx.get(ctx.get(ctx.get(other_623, i_625), Value{1.0}), Value{1.0}) }); put(ctx, { _table34, Value{8}, ctx.get(ctx.get(ctx.get(other_623, j_626), Value{1.0}), Value{1.0}) }); put(ctx, { _table34, Value{"states"}, ctx.get(chains_598, ci_619) }); put(ctx, { _table34, Value{"tip"}, Value{(i_625 == Value{static_cast<double>(ctx.length(ctx.get(ch_621, Value{"j"})))})} }); put(ctx, { _table34, Value{"swingRoot"}, ctx.get(ch_621, Value{"root_swing"}) }); put(ctx, { _table34, Value{"reverse"}, ([&] { const Value _operand35 = Value{(i_625 == Value{static_cast<double>(ctx.length(ctx.get(ch_621, Value{"j"})))})}; return _operand35.truth() ? Value{(start_624 < i_625)} : _operand35; }()) }); return _table34; }()) });
                                }
                            }
                        }
                    }
                }
            }
            else {
                Value count_627 = Value{((static_cast<double>(ctx.length(a_604->value)) + static_cast<double>(ctx.length(b_605->value))) - 2.0)};
                {
                    const Value _table36 = row_608;
                    const Value _key37 = Value{"weightA"};
                    const Value _table38 = row_608;
                    const Value _key39 = Value{"weightB"};
                    const auto _values40 = Row{Value{((static_cast<double>(ctx.length(b_605->value)) - 1.0) / (count_627).number())}, Value{((-(static_cast<double>(ctx.length(a_604->value)) - 1.0)) / (count_627).number())}};
                    ctx.set(_table38, _key39, _values40[1]);
                    ctx.set(_table36, _key37, _values40[0]);
                }
                {
                    const Value _table41 = row_608;
                    const Value _key42 = Value{"ja"};
                    const Value _table43 = row_608;
                    const Value _key44 = Value{"jb"};
                    const auto _values45 = Row{ja_606->value, jb_607->value};
                    ctx.set(_table43, _key44, _values45[1]);
                    ctx.set(_table41, _key42, _values45[0]);
                }
            }
        }
    }
    return {};
}

// IAS reference, line 766
Row edge_766_51(Context& ctx, const Row& args, Cell* edges_609, Cell* a_604, Cell* b_605, Cell* ja_606, Cell* jb_607) {
    Value i_612 = args[0];
    Value j_613 = args[1];
    Value band_614 = args[2];
    put(ctx, { edges_609->value, Value{(static_cast<double>(ctx.length(edges_609->value)) + 1.0)}, ctx.table(Row{ctx.get(a_604->value, i_612), ctx.get(b_605->value, j_613), ctx.get(ctx.get(ctx.get(ja_606->value, i_612), Value{1.0}), Value{1.0}), ctx.get(ctx.get(ctx.get(jb_607->value, j_613), Value{1.0}), Value{1.0}), Value{(1.0 - (.8 * (band_614).number()))}, Value{(1.0 + (.8 * (band_614).number()))}, Value{(Value{1.0} < i_612)}, Value{(Value{1.0} < j_613)}}) });
    if (((ctx.get(ctx.get(a_604->value, i_612), Value{"mass"})).truth() || (ctx.get(ctx.get(b_605->value, j_613), Value{"mass"})).truth())) {
        Value ma_615 = ([&] { const Value _operand1 = ctx.get(ctx.get(a_604->value, i_612), Value{"mass"}); return !_operand1.truth() ? ([&] { const Value _operand2 = ([&] { const Value _operand3 = Value{(Value{1.0} < i_612)}; return _operand3.truth() ? Value{1.0} : _operand3; }()); return !_operand2.truth() ? Value{0.0} : _operand2; }()) : _operand1; }());
        Value mb_616 = ([&] { const Value _operand4 = ctx.get(ctx.get(b_605->value, j_613), Value{"mass"}); return !_operand4.truth() ? ([&] { const Value _operand5 = ([&] { const Value _operand6 = Value{(Value{1.0} < j_613)}; return _operand6.truth() ? Value{1.0} : _operand6; }()); return !_operand5.truth() ? Value{0.0} : _operand5; }()) : _operand4; }());
        put(ctx, { ctx.get(edges_609->value, Value{static_cast<double>(ctx.length(edges_609->value))}), Value{"inverseMass"}, Value{(1.0 / ((ma_615).number() + (mb_616).number()))} });
    }
    return {};
}

// IAS reference, line 807
Row prepareLinks_807_52(Context& ctx, const Row& args, Cell* sqrt_22, Cell* max_23) {
    Value p_629 = args[0];
    Value poses_630 = args[1];
    Value fixed_631 = args[2];
    if (!((ctx.get(p_629, Value{"links"})).truth())) {
        bindLinks_750_50(ctx, Row{p_629}, max_23);
    }
    if ((ctx.get(p_629, Value{"stripSamples"})).truth()) {
        {
            const Value _table2 = ctx.get(p_629, Value{"stripSamples"});
            for (int _index3 = 1;; ++_index3) {
                const Value _entry1 = ctx.get(_table2, Value{_index3});
                if (_entry1.isNil()) break;
                Value __632 = Value{_index3};
                Value k_633 = _entry1;
                samplePosition_710_47(ctx, Row{ctx.get(k_633, Value{"samplePose"}), ctx.get(poses_630, ctx.get(k_633, Value{"idA"})), ctx.get(poses_630, ctx.get(k_633, Value{"idB"})), ctx.get(k_633, Value{"t"})});
            }
        }
    }
    Value shared_634 = ([&] { const Value _operand4 = fixed_631; return _operand4.truth() ? ctx.get(fixed_631, Value{"links"}) : _operand4; }());
    {
        double _index5 = 1.0;
        const double _limit6 = static_cast<double>(ctx.length(ctx.get(p_629, Value{"links"})));
        for (; _index5 <= _limit6; ++_index5) {
            Value i_635 = Value{_index5};
            Value link_636 = ctx.get(ctx.get(p_629, Value{"links"}), i_635);
            Value edges_637 = ctx.get(link_636, Value{"edges"});
            if ((((edges_637).truth() && (shared_634).truth()) && (ctx.get(fixed_631, Value{"targets"}) == poses_630))) {
                Value previous_638 = ctx.get(ctx.get(shared_634, i_635), Value{"edges"});
                {
                    double _index8 = 1.0;
                    const double _limit9 = static_cast<double>(ctx.length(edges_637));
                    for (; _index8 <= _limit9; ++_index8) {
                        Value n_639 = Value{_index8};
                        const auto _values11 = Row{ctx.get(edges_637, n_639), ctx.get(previous_638, n_639)};
                        Value edge_640 = _values11[0];
                        Value src_641 = _values11[1];
                        {
                            const Value _table12 = edge_640;
                            const Value _key13 = Value{"rx"};
                            const Value _table14 = edge_640;
                            const Value _key15 = Value{"ry"};
                            const Value _table16 = edge_640;
                            const Value _key17 = Value{"rz"};
                            const auto _values18 = Row{ctx.get(src_641, Value{"rx"}), ctx.get(src_641, Value{"ry"}), ctx.get(src_641, Value{"rz"})};
                            ctx.set(_table16, _key17, _values18[2]);
                            ctx.set(_table14, _key15, _values18[1]);
                            ctx.set(_table12, _key13, _values18[0]);
                        }
                        {
                            const Value _table19 = edge_640;
                            const Value _key20 = Value{"length"};
                            const Value _table21 = edge_640;
                            const Value _key22 = Value{9.0};
                            const Value _table23 = edge_640;
                            const Value _key24 = Value{10.0};
                            const auto _values25 = Row{ctx.get(src_641, Value{"length"}), ctx.get(src_641, Value{9.0}), ctx.get(src_641, Value{10.0})};
                            ctx.set(_table23, _key24, _values25[2]);
                            ctx.set(_table21, _key22, _values25[1]);
                            ctx.set(_table19, _key20, _values25[0]);
                        }
                    }
                }
            }
            else if ((edges_637).truth()) {
                {
                    double _index26 = 1.0;
                    const double _limit27 = static_cast<double>(ctx.length(edges_637));
                    for (; _index26 <= _limit27; ++_index26) {
                        Value n_642 = Value{_index26};
                        Value edge_643 = ctx.get(edges_637, n_642);
                        Value a_644 = ([&] { const Value _operand29 = ctx.get(ctx.get(edge_643, Value{1.0}), Value{"samplePose"}); return !_operand29.truth() ? ctx.get(poses_630, ctx.get(edge_643, Value{3.0})) : _operand29; }());
                        Value b_645 = ([&] { const Value _operand30 = ctx.get(ctx.get(edge_643, Value{2.0}), Value{"samplePose"}); return !_operand30.truth() ? ctx.get(poses_630, ctx.get(edge_643, Value{4.0})) : _operand30; }());
                        const auto _values31 = Row{Value{((ctx.get(b_645, Value{1.0})).number() - (ctx.get(a_644, Value{1.0})).number())}, Value{((ctx.get(b_645, Value{2.0})).number() - (ctx.get(a_644, Value{2.0})).number())}, Value{((ctx.get(b_645, Value{3.0})).number() - (ctx.get(a_644, Value{3.0})).number())}};
                        Value x_646 = _values31[0];
                        Value y_647 = _values31[1];
                        Value z_648 = _values31[2];
                        Value r_649 = Value{};
                        if ((((ctx.get(edge_643, Value{"rx"}) == x_646) && (ctx.get(edge_643, Value{"ry"}) == y_647)) && (ctx.get(edge_643, Value{"rz"}) == z_648))) {
                            r_649 = ctx.get(edge_643, Value{"length"});
                        }
                        else {
                            r_649 = Value{std::sqrt(((((x_646).number() * (x_646).number()) + ((y_647).number() * (y_647).number())) + ((z_648).number() * (z_648).number())))};
                        }
                        {
                            const Value _table32 = edge_643;
                            const Value _key33 = Value{"rx"};
                            const Value _table34 = edge_643;
                            const Value _key35 = Value{"ry"};
                            const Value _table36 = edge_643;
                            const Value _key37 = Value{"rz"};
                            const auto _values38 = Row{x_646, y_647, z_648};
                            ctx.set(_table36, _key37, _values38[2]);
                            ctx.set(_table34, _key35, _values38[1]);
                            ctx.set(_table32, _key33, _values38[0]);
                        }
                        if ((ctx.get(edge_643, Value{"length"}) != r_649)) {
                            put(ctx, { edge_643, Value{"length"}, r_649 });
                            {
                                const Value _table39 = edge_643;
                                const Value _key40 = Value{9.0};
                                const Value _table41 = edge_643;
                                const Value _key42 = Value{10.0};
                                const auto _values43 = Row{Value{((r_649).number() * (ctx.get(edge_643, Value{5.0})).number())}, Value{((r_649).number() * (ctx.get(edge_643, Value{6.0})).number())}};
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

// IAS reference, line 849
Row averageDisplacement_849_53(Context& ctx, const Row& args) {
    Value states_651 = args[0];
    Value joints_652 = args[1];
    Value poses_653 = args[2];
    const auto _values1 = Row{Value{0.0}, Value{0.0}, Value{0.0}};
    Value x_654 = _values1[0];
    Value y_655 = _values1[1];
    Value z_656 = _values1[2];
    {
        double _index2 = 2.0;
        const double _limit3 = static_cast<double>(ctx.length(states_651));
        for (; _index2 <= _limit3; ++_index2) {
            Value i_657 = Value{_index2};
            const auto _values5 = Row{ctx.get(states_651, i_657), ctx.get(poses_653, ctx.get(ctx.get(ctx.get(joints_652, i_657), Value{1.0}), Value{1.0}))};
            Value v_658 = _values5[0];
            Value r_659 = _values5[1];
            {
                const auto _values6 = Row{Value{((x_654).number() + ((ctx.get(v_658, Value{1.0})).number() - (ctx.get(r_659, Value{1.0})).number()))}, Value{((y_655).number() + ((ctx.get(v_658, Value{2.0})).number() - (ctx.get(r_659, Value{2.0})).number()))}, Value{((z_656).number() + ((ctx.get(v_658, Value{3.0})).number() - (ctx.get(r_659, Value{3.0})).number()))}};
                z_656 = _values6[2];
                y_655 = _values6[1];
                x_654 = _values6[0];
            }
        }
    }
    Value inv_660 = Value{(1.0 / (static_cast<double>(ctx.length(states_651)) - 1.0))};
    return Row{Value{((x_654).number() * (inv_660).number())}, Value{((y_655).number() * (inv_660).number())}, Value{((z_656).number() * (inv_660).number())}};
}

// IAS reference, line 861
Row translateChain_861_54(Context& ctx, const Row& args) {
    Value states_662 = args[0];
    Value x_663 = args[1];
    Value y_664 = args[2];
    Value z_665 = args[3];
    Value weight_666 = args[4];
    {
        const auto _values1 = Row{Value{((x_663).number() * (weight_666).number())}, Value{((y_664).number() * (weight_666).number())}, Value{((z_665).number() * (weight_666).number())}};
        z_665 = _values1[2];
        y_664 = _values1[1];
        x_663 = _values1[0];
    }
    {
        double _index2 = 2.0;
        const double _limit3 = static_cast<double>(ctx.length(states_662));
        for (; _index2 <= _limit3; ++_index2) {
            Value n_667 = Value{_index2};
            Value k_668 = ctx.get(states_662, n_667);
            {
                const Value _table5 = k_668;
                const Value _key6 = Value{1.0};
                const Value _table7 = k_668;
                const Value _key8 = Value{2.0};
                const Value _table9 = k_668;
                const Value _key10 = Value{3.0};
                const auto _values11 = Row{Value{((ctx.get(k_668, Value{1.0})).number() + (x_663).number())}, Value{((ctx.get(k_668, Value{2.0})).number() + (y_664).number())}, Value{((ctx.get(k_668, Value{3.0})).number() + (z_665).number())}};
                ctx.set(_table9, _key10, _values11[2]);
                ctx.set(_table7, _key8, _values11[1]);
                ctx.set(_table5, _key6, _values11[0]);
            }
            if ((ctx.get(k_668, Value{"revision"})).truth()) {
                put(ctx, { k_668, Value{"revision"}, Value{((ctx.get(k_668, Value{"revision"})).number() + 1.0)} });
            }
        }
    }
    return {};
}

// IAS reference, line 870
Row linkProjection_870_55(Context& ctx, const Row& args, Cell* sqrt_22, Cell* min_24) {
    Value link_670 = args[0];
    Value poses_671 = args[1];
    Value gain_672 = args[2];
    Value edges_673 = ctx.get(link_670, Value{"edges"});
    const auto _values1 = Row{([&] { const Value _operand2 = gain_672; return !_operand2.truth() ? ctx.get(link_670, Value{"strength"}) : _operand2; }()), ctx.get(link_670, Value{"limit"})};
    Value strength_674 = _values1[0];
    Value limit_675 = _values1[1];
    if (!((edges_673).truth())) {
        const auto _values3 = Row{ctx.get(link_670, Value{"a"}), ctx.get(link_670, Value{"b"})};
        Value a_676 = _values3[0];
        Value b_677 = _values3[1];
        const auto _values4 = averageDisplacement_849_53(ctx, Row{b_677, ctx.get(link_670, Value{"jb"}), poses_671});
        Value bx_678 = _values4[0];
        Value by_679 = _values4[1];
        Value bz_680 = _values4[2];
        const auto _values5 = averageDisplacement_849_53(ctx, Row{a_676, ctx.get(link_670, Value{"ja"}), poses_671});
        Value ax_681 = _values5[0];
        Value ay_682 = _values5[1];
        Value az_683 = _values5[2];
        const auto _values6 = Row{Value{((bx_678).number() - (ax_681).number())}, Value{((by_679).number() - (ay_682).number())}, Value{((bz_680).number() - (az_683).number())}};
        Value x_684 = _values6[0];
        Value y_685 = _values6[1];
        Value z_686 = _values6[2];
        Value length_687 = Value{std::sqrt(((((x_684).number() * (x_684).number()) + ((y_685).number() * (y_685).number())) + ((z_686).number() * (z_686).number())))};
        if ((length_687 < Value{1e-8})) {
            return Row{Value{0.0}};
        }
        Value amount_688 = Value{std::min((strength_674).number(), ((limit_675).number() / (length_687).number()))};
        {
            const auto _values7 = Row{Value{((x_684).number() * (amount_688).number())}, Value{((y_685).number() * (amount_688).number())}, Value{((z_686).number() * (amount_688).number())}};
            z_686 = _values7[2];
            y_685 = _values7[1];
            x_684 = _values7[0];
        }
        translateChain_861_54(ctx, Row{a_676, x_684, y_685, z_686, ctx.get(link_670, Value{"weightA"})});
        translateChain_861_54(ctx, Row{b_677, x_684, y_685, z_686, ctx.get(link_670, Value{"weightB"})});
        return Row{Value{std::sqrt(((((x_684).number() * (x_684).number()) + ((y_685).number() * (y_685).number())) + ((z_686).number() * (z_686).number())))}};
    }
    Value residual_689 = Value{0.0};
    Value segmentVisits_690 = ctx.get(link_670, Value{"segmentVisits"});
    {
        double _index8 = 1.0;
        const double _limit9 = static_cast<double>(ctx.length(edges_673));
        for (; _index8 <= _limit9; ++_index8) {
            Value i_691 = Value{_index8};
            Value edge_692 = ctx.get(edges_673, i_691);
            const auto _values11 = Row{ctx.get(edge_692, Value{1.0}), ctx.get(edge_692, Value{2.0})};
            Value left_693 = _values11[0];
            Value right_694 = _values11[1];
            if ((ctx.get(edge_692, Value{"inverseMass"})).truth()) {
                if ((ctx.get(left_693, Value{"mass"})).truth()) {
                    samplePosition_710_47(ctx, Row{left_693, ctx.get(left_693, Value{"a"}), ctx.get(left_693, Value{"b"}), ctx.get(left_693, Value{"t"})});
                }
                if ((ctx.get(right_694, Value{"mass"})).truth()) {
                    samplePosition_710_47(ctx, Row{right_694, ctx.get(right_694, Value{"a"}), ctx.get(right_694, Value{"b"}), ctx.get(right_694, Value{"t"})});
                }
            }
            const auto _values12 = Row{Value{((ctx.get(right_694, Value{1.0})).number() - (ctx.get(left_693, Value{1.0})).number())}, Value{((ctx.get(right_694, Value{2.0})).number() - (ctx.get(left_693, Value{2.0})).number())}, Value{((ctx.get(right_694, Value{3.0})).number() - (ctx.get(left_693, Value{3.0})).number())}};
            Value dx_695 = _values12[0];
            Value dy_696 = _values12[1];
            Value dz_697 = _values12[2];
            Value d_698 = Value{std::sqrt(((((dx_695).number() * (dx_695).number()) + ((dy_696).number() * (dy_696).number())) + ((dz_697).number() * (dz_697).number())))};
            const auto _values13 = Row{ctx.get(edge_692, Value{9.0}), ctx.get(edge_692, Value{10.0})};
            Value lo_699 = _values13[0];
            Value hi_700 = _values13[1];
            if ((((d_698 < lo_699) || (hi_700 < d_698)) || (limit_675 < Value{0.0}))) {
                Value correction_701 = Value{(((d_698).number() - (([&] { const Value _operand14 = ([&] { const Value _operand15 = Value{(d_698 < lo_699)}; return _operand15.truth() ? lo_699 : _operand15; }()); return !_operand14.truth() ? hi_700 : _operand14; }())).number()) * (strength_674).number())};
                if ((limit_675 < correction_701)) {
                    correction_701 = limit_675;
                }
                if ((correction_701 < Value{(-(limit_675).number())})) {
                    correction_701 = Value{(-(limit_675).number())};
                }
                Value inv_702 = Value{};
                if ((Value{1e-7} < d_698)) {
                    inv_702 = Value{(1.0 / (d_698).number())};
                }
                else if ((Value{1e-7} < ctx.get(edge_692, Value{"length"}))) {
                    {
                        const auto _values16 = Row{ctx.get(edge_692, Value{"rx"}), ctx.get(edge_692, Value{"ry"}), ctx.get(edge_692, Value{"rz"})};
                        dz_697 = _values16[2];
                        dy_696 = _values16[1];
                        dx_695 = _values16[0];
                    }
                    inv_702 = Value{(1.0 / (ctx.get(edge_692, Value{"length"})).number())};
                }
                else {
                    {
                        const auto _values17 = Row{Value{1.0}, Value{0.0}, Value{0.0}, Value{1.0}};
                        inv_702 = _values17[3];
                        dz_697 = _values17[2];
                        dy_696 = _values17[1];
                        dx_695 = _values17[0];
                    }
                }
                const auto _values18 = Row{ctx.get(edge_692, Value{7.0}), ctx.get(edge_692, Value{8.0})};
                Value moveA_703 = _values18[0];
                Value moveB_704 = _values18[1];
                Value amount_705 = ([&] { const Value _operand19 = ([&] { const Value _operand20 = ([&] { const Value _operand21 = moveA_703; return _operand21.truth() ? moveB_704 : _operand21; }()); return _operand20.truth() ? Value{((correction_701).number() / 2.0)} : _operand20; }()); return !_operand19.truth() ? correction_701 : _operand19; }());
                if ((ctx.get(edge_692, Value{"inverseMass"})).truth()) {
                    amount_705 = Value{((correction_701).number() * (ctx.get(edge_692, Value{"inverseMass"})).number())};
                }
                {
                    const auto _values22 = Row{Value{(((dx_695).number() * (inv_702).number()) * (amount_705).number())}, Value{(((dy_696).number() * (inv_702).number()) * (amount_705).number())}, Value{(((dz_697).number() * (inv_702).number()) * (amount_705).number())}};
                    dz_697 = _values22[2];
                    dy_696 = _values22[1];
                    dx_695 = _values22[0];
                }
                if ((ctx.get(left_693, Value{"mass"})).truth()) {
                    moveSample_740_49(ctx, Row{left_693, dx_695, dy_696, dz_697});
                }
                else if ((moveA_703).truth()) {
                    {
                        const Value _table23 = left_693;
                        const Value _key24 = Value{1.0};
                        const Value _table25 = left_693;
                        const Value _key26 = Value{2.0};
                        const Value _table27 = left_693;
                        const Value _key28 = Value{3.0};
                        const auto _values29 = Row{Value{((ctx.get(left_693, Value{1.0})).number() + (dx_695).number())}, Value{((ctx.get(left_693, Value{2.0})).number() + (dy_696).number())}, Value{((ctx.get(left_693, Value{3.0})).number() + (dz_697).number())}};
                        ctx.set(_table27, _key28, _values29[2]);
                        ctx.set(_table25, _key26, _values29[1]);
                        ctx.set(_table23, _key24, _values29[0]);
                    }
                    if ((ctx.get(left_693, Value{"revision"})).truth()) {
                        put(ctx, { left_693, Value{"revision"}, Value{((ctx.get(left_693, Value{"revision"})).number() + 1.0)} });
                    }
                }
                if ((ctx.get(right_694, Value{"mass"})).truth()) {
                    moveSample_740_49(ctx, Row{right_694, Value{(-(dx_695).number())}, Value{(-(dy_696).number())}, Value{(-(dz_697).number())}});
                }
                else if ((moveB_704).truth()) {
                    {
                        const Value _table30 = right_694;
                        const Value _key31 = Value{1.0};
                        const Value _table32 = right_694;
                        const Value _key33 = Value{2.0};
                        const Value _table34 = right_694;
                        const Value _key35 = Value{3.0};
                        const auto _values36 = Row{Value{((ctx.get(right_694, Value{1.0})).number() - (dx_695).number())}, Value{((ctx.get(right_694, Value{2.0})).number() - (dy_696).number())}, Value{((ctx.get(right_694, Value{3.0})).number() - (dz_697).number())}};
                        ctx.set(_table34, _key35, _values36[2]);
                        ctx.set(_table32, _key33, _values36[1]);
                        ctx.set(_table30, _key31, _values36[0]);
                    }
                    if ((ctx.get(right_694, Value{"revision"})).truth()) {
                        put(ctx, { right_694, Value{"revision"}, Value{((ctx.get(right_694, Value{"revision"})).number() + 1.0)} });
                    }
                }
                if ((correction_701 < Value{0.0})) {
                    correction_701 = Value{(-(correction_701).number())};
                }
                if ((residual_689 < correction_701)) {
                    residual_689 = correction_701;
                }
            }
            else if ((segmentVisits_690).truth()) {
                if (((ctx.get(edge_692, Value{7.0})).truth() && (ctx.get(left_693, Value{"revision"})).truth())) {
                    put(ctx, { left_693, Value{"revision"}, Value{((ctx.get(left_693, Value{"revision"})).number() + 1.0)} });
                }
                if (((ctx.get(edge_692, Value{8.0})).truth() && (ctx.get(right_694, Value{"revision"})).truth())) {
                    put(ctx, { right_694, Value{"revision"}, Value{((ctx.get(right_694, Value{"revision"})).number() + 1.0)} });
                }
            }
        }
    }
    return Row{residual_689};
}

// IAS reference, line 938
Row axis_938_56(Context& ctx, const Row& args, Cell* sqrt_22) {
    Value x_707 = args[0];
    Value y_708 = args[1];
    Value z_709 = args[2];
    Value fx_710 = args[3];
    Value fy_711 = args[4];
    Value fz_712 = args[5];
    Value length_713 = Value{std::sqrt(((((x_707).number() * (x_707).number()) + ((y_708).number() * (y_708).number())) + ((z_709).number() * (z_709).number())))};
    if ((Value{1e-7} < length_713)) {
        Value inv_714 = Value{(1.0 / (length_713).number())};
        return Row{Value{((x_707).number() * (inv_714).number())}, Value{((y_708).number() * (inv_714).number())}, Value{((z_709).number() * (inv_714).number())}};
    }
    return Row{fx_710, fy_711, fz_712};
}

// IAS reference, line 947
Row stripAxes_947_57(Context& ctx, const Row& args, Cell* sqrt_22) {
    Value a_716 = args[0];
    Value b_717 = args[1];
    Value c_718 = args[2];
    Value d_719 = args[3];
    Value fx_720 = args[4];
    Value fy_721 = args[5];
    Value fz_722 = args[6];
    const auto _values1 = axis_938_56(ctx, Row{Value{((ctx.get(b_717, Value{1.0})).number() - (ctx.get(a_716, Value{1.0})).number())}, Value{((ctx.get(b_717, Value{2.0})).number() - (ctx.get(a_716, Value{2.0})).number())}, Value{((ctx.get(b_717, Value{3.0})).number() - (ctx.get(a_716, Value{3.0})).number())}, fx_720, fy_721, fz_722}, sqrt_22);
    Value x_723 = _values1[0];
    Value y_724 = _values1[1];
    Value z_725 = _values1[2];
    Value u_726 = Value{(((ctx.get(c_718, Value{1.0})).number() - (ctx.get(a_716, Value{1.0})).number()) + ((ctx.get(d_719, Value{1.0})).number() - (ctx.get(b_717, Value{1.0})).number()))};
    Value v_727 = Value{(((ctx.get(c_718, Value{2.0})).number() - (ctx.get(a_716, Value{2.0})).number()) + ((ctx.get(d_719, Value{2.0})).number() - (ctx.get(b_717, Value{2.0})).number()))};
    Value w_728 = Value{(((ctx.get(c_718, Value{3.0})).number() - (ctx.get(a_716, Value{3.0})).number()) + ((ctx.get(d_719, Value{3.0})).number() - (ctx.get(b_717, Value{3.0})).number()))};
    Value projection_729 = Value{((((u_726).number() * (x_723).number()) + ((v_727).number() * (y_724).number())) + ((w_728).number() * (z_725).number()))};
    return join({ Row{x_723, y_724, z_725}, axis_938_56(ctx, Row{Value{((u_726).number() - ((x_723).number() * (projection_729).number()))}, Value{((v_727).number() - ((y_724).number() * (projection_729).number()))}, Value{((w_728).number() - ((z_725).number() * (projection_729).number()))}}, sqrt_22) });
}

// IAS reference, line 956
Row hasSpan_956_58(Context& ctx, const Row& args) {
    Value a_731 = args[0];
    Value b_732 = args[1];
    const auto _values1 = Row{Value{((ctx.get(a_731, Value{1.0})).number() - (ctx.get(b_732, Value{1.0})).number())}, Value{((ctx.get(a_731, Value{2.0})).number() - (ctx.get(b_732, Value{2.0})).number())}, Value{((ctx.get(a_731, Value{3.0})).number() - (ctx.get(b_732, Value{3.0})).number())}};
    Value x_733 = _values1[0];
    Value y_734 = _values1[1];
    Value z_735 = _values1[2];
    return Row{Value{(Value{1e-14} < Value{((((x_733).number() * (x_733).number()) + ((y_734).number() * (y_734).number())) + ((z_735).number() * (z_735).number()))})}};
}

// IAS reference, line 963
Row publishStripSwing_963_59(Context& ctx, const Row& args, Cell* sqrt_22) {
    Value p_737 = args[0];
    Value row_738 = args[1];
    Value poses_739 = args[2];
    Value out_740 = args[3];
    const auto _values1 = Row{ctx.get(row_738, Value{1.0}), ctx.get(row_738, Value{2.0})};
    Value a_741 = _values1[0];
    Value b_742 = _values1[1];
    Value states_743 = ctx.get(row_738, Value{"states"});
    Value contact_744 = Value{!((ctx.get(p_737, Value{"refits"})).truth())};
    Value frames_745 = ([&] { const Value _operand2 = ([&] { const Value _operand3 = contact_744; return _operand3.truth() ? ([&] { const Value _operand4 = ctx.get(states_743, Value{"garmentFrames"}); return !_operand4.truth() ? ctx.get(states_743, Value{"branch"}) : _operand4; }()) : _operand3; }()); return !_operand2.truth() ? poses_739 : _operand2; }());
    Value src_746 = ctx.get(frames_745, ctx.get(row_738, Value{5.0}));
    if ((((ctx.get(row_738, Value{"tip"})).truth() && !((ctx.get(row_738, Value{"swingRoot"})).truth())) && !(((contact_744).truth() && (ctx.get(states_743, Value{"garmentFrames"})).truth())))) {
        {
            const Value _table5 = out_740;
            const Value _key6 = Value{4.0};
            const Value _table7 = out_740;
            const Value _key8 = Value{5.0};
            const Value _table9 = out_740;
            const Value _key10 = Value{6.0};
            const Value _table11 = out_740;
            const Value _key12 = Value{7.0};
            const auto _values13 = Row{ctx.get(src_746, Value{4.0}), ctx.get(src_746, Value{5.0}), ctx.get(src_746, Value{6.0}), ctx.get(src_746, Value{7.0})};
            ctx.set(_table11, _key12, _values13[3]);
            ctx.set(_table9, _key10, _values13[2]);
            ctx.set(_table7, _key8, _values13[1]);
            ctx.set(_table5, _key6, _values13[0]);
        }
        return Row{};
    }
    Value ax_747 = Value{};
    Value ay_748 = Value{};
    Value az_749 = Value{};
    if ((contact_744).truth()) {
        if ((ctx.get(row_738, Value{"tip"})).truth()) {
            {
                const auto _values14 = Row{b_742, a_741};
                b_742 = _values14[1];
                a_741 = _values14[0];
            }
        }
        Value f_750 = ([&] { const Value _operand15 = ctx.get(b_742, Value{"animation"}); return !_operand15.truth() ? b_742 : _operand15; }());
        {
            const auto _values16 = Row{ctx.get(f_750, Value{"ux"}), ctx.get(f_750, Value{"uy"}), ctx.get(f_750, Value{"uz"})};
            az_749 = _values16[2];
            ay_748 = _values16[1];
            ax_747 = _values16[0];
        }
    }
    else {
        Value target_751 = ctx.get(poses_739, ctx.get(row_738, Value{6.0}));
        {
            const auto _values17 = direction_551_30(ctx, Row{Value{((ctx.get(target_751, Value{1.0})).number() - (ctx.get(src_746, Value{1.0})).number())}, Value{((ctx.get(target_751, Value{2.0})).number() - (ctx.get(src_746, Value{2.0})).number())}, Value{((ctx.get(target_751, Value{3.0})).number() - (ctx.get(src_746, Value{3.0})).number())}, Value{0.0}, Value{0.0}, Value{1.0}}, sqrt_22);
            az_749 = _values17[2];
            ay_748 = _values17[1];
            ax_747 = _values17[0];
        }
    }
    const auto _values18 = direction_551_30(ctx, Row{Value{((ctx.get(b_742, Value{1.0})).number() - (ctx.get(a_741, Value{1.0})).number())}, Value{((ctx.get(b_742, Value{2.0})).number() - (ctx.get(a_741, Value{2.0})).number())}, Value{((ctx.get(b_742, Value{3.0})).number() - (ctx.get(a_741, Value{3.0})).number())}, ax_747, ay_748, az_749}, sqrt_22);
    Value x_752 = _values18[0];
    Value y_753 = _values18[1];
    Value z_754 = _values18[2];
    const auto _values19 = swing_557_31(ctx, Row{ax_747, ay_748, az_749, x_752, y_753, z_754}, sqrt_22);
    Value i_755 = _values19[0];
    Value j_756 = _values19[1];
    Value k_757 = _values19[2];
    Value w_758 = _values19[3];
    multiply_568_32(ctx, Row{out_740, i_755, j_756, k_757, w_758, src_746});
    return {};
}

// IAS reference, line 992
Row sameStripRow_992_60(Context& ctx, const Row& args) {
    Value row_760 = args[0];
    Value prior_761 = args[1];
    {
        double _index1 = 1.0;
        const double _limit2 = 4.0;
        for (; _index1 <= _limit2; ++_index1) {
            Value i_762 = Value{_index1};
            Value k_763 = ctx.get(row_760, i_762);
            Value j_764 = Value{((i_762).number() * 3.0)};
            if ((((ctx.get(prior_761, Value{((j_764).number() - 2.0)}) != ctx.get(k_763, Value{1.0})) || (ctx.get(prior_761, Value{((j_764).number() - 1.0)}) != ctx.get(k_763, Value{2.0}))) || (ctx.get(prior_761, j_764) != ctx.get(k_763, Value{3.0})))) {
                return Row{Value{false}};
            }
        }
    }
    return Row{Value{true}};
}

// IAS reference, line 1001
Row stripFrames_1001_61(Context& ctx, const Row& args, Cell* atan2_2, Cell* sqrt_22) {
    Value p_766 = args[0];
    Value poses_767 = args[1];
    Value over_768 = args[2];
    Value publish_769 = args[3];
    Value selection_770 = args[4];
    Value rows_771 = ([&] { const Value _operand1 = selection_770; return !_operand1.truth() ? ctx.get(p_766, Value{"stripRows"}) : _operand1; }());
    if (!((rows_771).truth())) {
        return Row{};
    }
    if ((ctx.get(p_766, Value{"stripSamples"})).truth()) {
        {
            const Value _table3 = ctx.get(p_766, Value{"stripSamples"});
            for (int _index4 = 1;; ++_index4) {
                const Value _entry2 = ctx.get(_table3, Value{_index4});
                if (_entry2.isNil()) break;
                Value __772 = Value{_index4};
                Value k_773 = _entry2;
                samplePosition_710_47(ctx, Row{k_773, ctx.get(k_773, Value{"a"}), ctx.get(k_773, Value{"b"}), ctx.get(k_773, Value{"t"})});
            }
        }
    }
    Value q_774 = ctx.get(p_766, Value{"stripRotation"});
    if (!((q_774).truth())) {
        q_774 = ctx.table(Row{Value{0.0}, Value{0.0}, Value{0.0}});
        put(ctx, { p_766, Value{"stripRotation"}, q_774 });
    }
    Value reusable_775 = Value{false};
    Value capture_776 = ([&] { const Value _operand5 = selection_770; return _operand5.truth() ? Value{!((ctx.get(p_766, Value{"compact"})).truth())} : _operand5; }());
    Value reuse_777 = ([&] { const Value _operand6 = ctx.get(p_766, Value{"provisional"}); return _operand6.truth() ? Value{!((selection_770).truth())} : _operand6; }());
    {
        double _index7 = 1.0;
        const double _limit8 = static_cast<double>(ctx.length(rows_771));
        for (; _index7 <= _limit8; ++_index7) {
            Value n_778 = Value{_index7};
            Value row_779 = ctx.get(rows_771, n_778);
            Value src_780 = ctx.get(poses_767, ctx.get(row_779, Value{5.0}));
            Value prior_781 = ctx.get(row_779, Value{"provisional"});
            if (((capture_776).truth() && (prior_781).truth())) {
                put(ctx, { prior_781, Value{"valid"}, Value{false} });
            }
            if (((((reuse_777).truth() && (prior_781).truth()) && (ctx.get(prior_781, Value{"valid"})).truth()) && (sameStripRow_992_60(ctx, Row{row_779, prior_781})[0]).truth())) {
                const auto _values10 = Row{ctx.get(over_768, ctx.get(row_779, Value{5.0})), ctx.get(row_779, Value{1.0})};
                Value out_782 = _values10[0];
                Value point_783 = _values10[1];
                if ((publish_769).truth()) {
                    {
                        const Value _table11 = out_782;
                        const Value _key12 = Value{1.0};
                        const Value _table13 = out_782;
                        const Value _key14 = Value{2.0};
                        const Value _table15 = out_782;
                        const Value _key16 = Value{3.0};
                        const auto _values17 = Row{ctx.get(point_783, Value{1.0}), ctx.get(point_783, Value{2.0}), ctx.get(point_783, Value{3.0})};
                        ctx.set(_table15, _key16, _values17[2]);
                        ctx.set(_table13, _key14, _values17[1]);
                        ctx.set(_table11, _key12, _values17[0]);
                    }
                }
                {
                    const Value _table18 = out_782;
                    const Value _key19 = Value{4.0};
                    const Value _table20 = out_782;
                    const Value _key21 = Value{5.0};
                    const Value _table22 = out_782;
                    const Value _key23 = Value{6.0};
                    const Value _table24 = out_782;
                    const Value _key25 = Value{7.0};
                    const auto _values26 = Row{ctx.get(prior_781, Value{"i"}), ctx.get(prior_781, Value{"j"}), ctx.get(prior_781, Value{"k"}), ctx.get(prior_781, Value{"w"})};
                    ctx.set(_table24, _key25, _values26[3]);
                    ctx.set(_table22, _key23, _values26[2]);
                    ctx.set(_table20, _key21, _values26[1]);
                    ctx.set(_table18, _key19, _values26[0]);
                }
                {
                    const Value _table27 = q_774;
                    const Value _key28 = Value{4.0};
                    const Value _table29 = q_774;
                    const Value _key30 = Value{5.0};
                    const Value _table31 = q_774;
                    const Value _key32 = Value{6.0};
                    const Value _table33 = q_774;
                    const Value _key34 = Value{7.0};
                    const auto _values35 = Row{ctx.get(prior_781, Value{"x"}), ctx.get(prior_781, Value{"y"}), ctx.get(prior_781, Value{"z"}), ctx.get(prior_781, Value{"r"})};
                    ctx.set(_table33, _key34, _values35[3]);
                    ctx.set(_table31, _key32, _values35[2]);
                    ctx.set(_table29, _key30, _values35[1]);
                    ctx.set(_table27, _key28, _values35[0]);
                }
                reusable_775 = ctx.get(prior_781, Value{"reversible"});
            }
            else if ((((((ctx.get(row_779, Value{"reverse"})).truth() && (reusable_775).truth()) && !((selection_770).truth())) && (hasSpan_956_58(ctx, Row{src_780, ctx.get(poses_767, ctx.get(row_779, Value{6.0}))})[0]).truth()) && (hasSpan_956_58(ctx, Row{ctx.get(row_779, Value{1.0}), ctx.get(row_779, Value{2.0})})[0]).truth())) {
                Value out_784 = ctx.get(over_768, ctx.get(row_779, Value{5.0}));
                if ((publish_769).truth()) {
                    Value point_785 = ctx.get(row_779, Value{1.0});
                    {
                        const Value _table36 = out_784;
                        const Value _key37 = Value{1.0};
                        const Value _table38 = out_784;
                        const Value _key39 = Value{2.0};
                        const Value _table40 = out_784;
                        const Value _key41 = Value{3.0};
                        const auto _values42 = Row{ctx.get(point_785, Value{1.0}), ctx.get(point_785, Value{2.0}), ctx.get(point_785, Value{3.0})};
                        ctx.set(_table40, _key41, _values42[2]);
                        ctx.set(_table38, _key39, _values42[1]);
                        ctx.set(_table36, _key37, _values42[0]);
                    }
                }
                multiply_568_32(ctx, Row{out_784, ctx.get(q_774, Value{4.0}), ctx.get(q_774, Value{5.0}), ctx.get(q_774, Value{6.0}), ctx.get(q_774, Value{7.0}), src_780});
                reusable_775 = Value{false};
            }
            else {
                Value rx_786 = Value{};
                Value ry_787 = Value{};
                Value rz_788 = Value{};
                Value ux_789 = Value{};
                Value uy_790 = Value{};
                Value uz_791 = Value{};
                if ((ctx.get(row_779, Value{"tx"})).truth()) {
                    {
                        const auto _values43 = Row{ctx.get(row_779, Value{"tx"}), ctx.get(row_779, Value{"ty"}), ctx.get(row_779, Value{"tz"}), ctx.get(row_779, Value{"wx"}), ctx.get(row_779, Value{"wy"}), ctx.get(row_779, Value{"wz"})};
                        uz_791 = _values43[5];
                        uy_790 = _values43[4];
                        ux_789 = _values43[3];
                        rz_788 = _values43[2];
                        ry_787 = _values43[1];
                        rx_786 = _values43[0];
                    }
                }
                else {
                    Value a_792 = ([&] { const Value _operand44 = ctx.get(ctx.get(row_779, Value{3.0}), Value{"samplePose"}); return !_operand44.truth() ? ctx.get(poses_767, ctx.get(row_779, Value{7.0})) : _operand44; }());
                    Value b_793 = ([&] { const Value _operand45 = ctx.get(ctx.get(row_779, Value{4.0}), Value{"samplePose"}); return !_operand45.truth() ? ctx.get(poses_767, ctx.get(row_779, Value{8.0})) : _operand45; }());
                    {
                        const auto _values46 = stripAxes_947_57(ctx, Row{src_780, ctx.get(poses_767, ctx.get(row_779, Value{6.0})), a_792, b_793, Value{0.0}, Value{1.0}, Value{0.0}}, sqrt_22);
                        uz_791 = _values46[5];
                        uy_790 = _values46[4];
                        ux_789 = _values46[3];
                        rz_788 = _values46[2];
                        ry_787 = _values46[1];
                        rx_786 = _values46[0];
                    }
                }
                const auto _values47 = stripAxes_947_57(ctx, Row{ctx.get(row_779, Value{1.0}), ctx.get(row_779, Value{2.0}), ctx.get(row_779, Value{3.0}), ctx.get(row_779, Value{4.0}), rx_786, ry_787, rz_788}, sqrt_22);
                Value sx_794 = _values47[0];
                Value sy_795 = _values47[1];
                Value sz_796 = _values47[2];
                Value vx_797 = _values47[3];
                Value vy_798 = _values47[4];
                Value vz_799 = _values47[5];
                if ((publish_769).truth()) {
                    const auto _values48 = Row{ctx.get(over_768, ctx.get(row_779, Value{5.0})), ctx.get(row_779, Value{1.0})};
                    Value out_800 = _values48[0];
                    Value point_801 = _values48[1];
                    {
                        const Value _table49 = out_800;
                        const Value _key50 = Value{1.0};
                        const Value _table51 = out_800;
                        const Value _key52 = Value{2.0};
                        const Value _table53 = out_800;
                        const Value _key54 = Value{3.0};
                        const auto _values55 = Row{ctx.get(point_801, Value{1.0}), ctx.get(point_801, Value{2.0}), ctx.get(point_801, Value{3.0})};
                        ctx.set(_table53, _key54, _values55[2]);
                        ctx.set(_table51, _key52, _values55[1]);
                        ctx.set(_table49, _key50, _values55[0]);
                    }
                    if (!(((ux_789).truth() && (vx_797).truth()))) {
                        publishStripSwing_963_59(ctx, Row{p_766, row_779, poses_767, out_800}, sqrt_22);
                    }
                }
                reusable_775 = Value{false};
                if (((ux_789).truth() && (vx_797).truth())) {
                    {
                        const Value _table56 = q_774;
                        const Value _key57 = Value{4.0};
                        const Value _table58 = q_774;
                        const Value _key59 = Value{5.0};
                        const Value _table60 = q_774;
                        const Value _key61 = Value{6.0};
                        const Value _table62 = q_774;
                        const Value _key63 = Value{7.0};
                        const auto _values64 = swing_557_31(ctx, Row{rx_786, ry_787, rz_788, sx_794, sy_795, sz_796}, sqrt_22);
                        ctx.set(_table62, _key63, _values64[3]);
                        ctx.set(_table60, _key61, _values64[2]);
                        ctx.set(_table58, _key59, _values64[1]);
                        ctx.set(_table56, _key57, _values64[0]);
                    }
                    const auto _values65 = rotate_544_28(ctx, Row{q_774, ux_789, uy_790, uz_791});
                    Value x_802 = _values65[0];
                    Value y_803 = _values65[1];
                    Value z_804 = _values65[2];
                    Value twist_805 = Value{((((sx_794).number() * (((y_803).number() * (vz_799).number()) - ((z_804).number() * (vy_798).number()))) + ((sy_795).number() * (((z_804).number() * (vx_797).number()) - ((x_802).number() * (vz_799).number())))) + ((sz_796).number() * (((x_802).number() * (vy_798).number()) - ((y_803).number() * (vx_797).number()))))};
                    Value cosine_806 = Value{((((x_802).number() * (vx_797).number()) + ((y_803).number() * (vy_798).number())) + ((z_804).number() * (vz_799).number()))};
                    Value half_807 = Value{(.5 * std::atan2((twist_805).number(), (cosine_806).number()))};
                    reusable_775 = ([&] { const Value _operand66 = Value{(ctx.get(q_774, Value{7.0}) != Value{0.0})}; return _operand66.truth() ? ([&] { const Value _operand67 = Value{(twist_805 != Value{0.0})}; return !_operand67.truth() ? Value{(Value{0.0} < cosine_806)} : _operand67; }()) : _operand66; }());
                    Value sine_808 = Value{std::sin((half_807).number())};
                    multiply_568_32(ctx, Row{q_774, Value{((sx_794).number() * (sine_808).number())}, Value{((sy_795).number() * (sine_808).number())}, Value{((sz_796).number() * (sine_808).number())}, Value{std::cos((half_807).number())}, q_774});
                    Value out_809 = ctx.get(over_768, ctx.get(row_779, Value{5.0}));
                    multiply_568_32(ctx, Row{out_809, ctx.get(q_774, Value{4.0}), ctx.get(q_774, Value{5.0}), ctx.get(q_774, Value{6.0}), ctx.get(q_774, Value{7.0}), src_780});
                    if ((capture_776).truth()) {
                        prior_781 = ([&] { const Value _operand68 = prior_781; return !_operand68.truth() ? ctx.table() : _operand68; }());
                        put(ctx, { row_779, Value{"provisional"}, prior_781 });
                        {
                            double _index69 = 1.0;
                            const double _limit70 = 4.0;
                            for (; _index69 <= _limit70; ++_index69) {
                                Value i_810 = Value{_index69};
                                Value k_811 = ctx.get(row_779, i_810);
                                Value j_812 = Value{((i_810).number() * 3.0)};
                                {
                                    const Value _table72 = prior_781;
                                    const Value _key73 = Value{((j_812).number() - 2.0)};
                                    const Value _table74 = prior_781;
                                    const Value _key75 = Value{((j_812).number() - 1.0)};
                                    const Value _table76 = prior_781;
                                    const Value _key77 = j_812;
                                    const auto _values78 = Row{ctx.get(k_811, Value{1.0}), ctx.get(k_811, Value{2.0}), ctx.get(k_811, Value{3.0})};
                                    ctx.set(_table76, _key77, _values78[2]);
                                    ctx.set(_table74, _key75, _values78[1]);
                                    ctx.set(_table72, _key73, _values78[0]);
                                }
                            }
                        }
                        {
                            const Value _table79 = prior_781;
                            const Value _key80 = Value{"i"};
                            const Value _table81 = prior_781;
                            const Value _key82 = Value{"j"};
                            const Value _table83 = prior_781;
                            const Value _key84 = Value{"k"};
                            const Value _table85 = prior_781;
                            const Value _key86 = Value{"w"};
                            const auto _values87 = Row{ctx.get(out_809, Value{4.0}), ctx.get(out_809, Value{5.0}), ctx.get(out_809, Value{6.0}), ctx.get(out_809, Value{7.0})};
                            ctx.set(_table85, _key86, _values87[3]);
                            ctx.set(_table83, _key84, _values87[2]);
                            ctx.set(_table81, _key82, _values87[1]);
                            ctx.set(_table79, _key80, _values87[0]);
                        }
                        {
                            const Value _table88 = prior_781;
                            const Value _key89 = Value{"x"};
                            const Value _table90 = prior_781;
                            const Value _key91 = Value{"y"};
                            const Value _table92 = prior_781;
                            const Value _key93 = Value{"z"};
                            const Value _table94 = prior_781;
                            const Value _key95 = Value{"r"};
                            const auto _values96 = Row{ctx.get(q_774, Value{4.0}), ctx.get(q_774, Value{5.0}), ctx.get(q_774, Value{6.0}), ctx.get(q_774, Value{7.0})};
                            ctx.set(_table94, _key95, _values96[3]);
                            ctx.set(_table92, _key93, _values96[2]);
                            ctx.set(_table90, _key91, _values96[1]);
                            ctx.set(_table88, _key89, _values96[0]);
                        }
                        {
                            const Value _table97 = prior_781;
                            const Value _key98 = Value{"valid"};
                            const Value _table99 = prior_781;
                            const Value _key100 = Value{"reversible"};
                            const auto _values101 = Row{Value{true}, reusable_775};
                            ctx.set(_table99, _key100, _values101[1]);
                            ctx.set(_table97, _key98, _values101[0]);
                        }
                    }
                }
            }
        }
    }
    if ((capture_776).truth()) {
        put(ctx, { p_766, Value{"provisional"}, Value{true} });
    }
    return Row{Value{true}};
}

// IAS reference, line 1085
Row linkComponents_1085_62(Context& ctx, const Row& args) {
    Value p_814 = args[0];
    Value chains_815 = ctx.get(ctx.get(p_814, Value{"def"}), Value{"chains"});
    const auto _values1 = Row{ctx.table(), ctx.table(), ctx.table()};
    auto* parent_816 = ctx.cell(_values1[0]);
    Value owner_817 = _values1[1];
    Value particle_818 = _values1[2];
    {
        const Value _table3 = chains_815;
        for (int _index4 = 1;; ++_index4) {
            const Value _entry2 = ctx.get(_table3, Value{_index4});
            if (_entry2.isNil()) break;
            Value i_824 = Value{_index4};
            Value ch_825 = _entry2;
            put(ctx, { parent_816->value, i_824, i_824 });
            {
                const Value _table6 = ctx.get(ch_825, Value{"j"});
                for (int _index7 = 1;; ++_index7) {
                    const Value _entry5 = ctx.get(_table6, Value{_index7});
                    if (_entry5.isNil()) break;
                    Value n_826 = Value{_index7};
                    Value j_827 = _entry5;
                    if ((ctx.get(p_814, Value{"chains"})).truth()) {
                        put(ctx, { particle_818, ctx.get(ctx.get(ctx.get(p_814, Value{"chains"}), i_824), n_826), i_824 });
                    }
                    if (((Value{1.0} < n_826) || (ctx.get(ch_825, Value{"root_swing"})).truth())) {
                        {
                            const Value _table9 = ctx.get(j_827, Value{1.0});
                            for (int _index10 = 1;; ++_index10) {
                                const Value _entry8 = ctx.get(_table9, Value{_index10});
                                if (_entry8.isNil()) break;
                                Value __828 = Value{_index10};
                                Value node_829 = _entry8;
                                join_1095_64(ctx, Row{i_824, ctx.get(owner_817, node_829)}, parent_816);
                                put(ctx, { owner_817, node_829, i_824 });
                            }
                        }
                    }
                }
            }
        }
    }
    {
        const Value _table12 = chains_815;
        for (int _index13 = 1;; ++_index13) {
            const Value _entry11 = ctx.get(_table12, Value{_index13});
            if (_entry11.isNil()) break;
            Value i_830 = Value{_index13};
            Value ch_831 = _entry11;
            join_1095_64(ctx, Row{i_830, ctx.get(owner_817, ctx.get(ch_831, Value{"attach"}))}, parent_816);
            if (!((ctx.get(ch_831, Value{"root_swing"})).truth())) {
                join_1095_64(ctx, Row{i_830, ctx.get(owner_817, ctx.get(ctx.get(ctx.get(ctx.get(ch_831, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0}))}, parent_816);
            }
        }
    }
    Value links_832 = ([&] { const Value _operand14 = ctx.get(ctx.get(p_814, Value{"def"}), Value{"links"}); return !_operand14.truth() ? ctx.table() : _operand14; }());
    {
        const Value _table16 = links_832;
        for (int _index17 = 1;; ++_index17) {
            const Value _entry15 = ctx.get(_table16, Value{_index17});
            if (_entry15.isNil()) break;
            Value __833 = Value{_index17};
            Value link_834 = _entry15;
            join_1095_64(ctx, Row{ctx.get(link_834, Value{1.0}), ctx.get(link_834, Value{2.0})}, parent_816);
            {
                const Value _table19 = ctx.get(link_834, Value{6.0});
                for (int _index20 = 1;; ++_index20) {
                    const Value _entry18 = ctx.get(_table19, Value{_index20});
                    if (_entry18.isNil()) break;
                    Value __835 = Value{_index20};
                    Value cap_836 = _entry18;
                    {
                        const Value _table22 = ctx.get(cap_836, Value{3.0});
                        for (int _index23 = 1;; ++_index23) {
                            const Value _entry21 = ctx.get(_table22, Value{_index23});
                            if (_entry21.isNil()) break;
                            Value __837 = Value{_index23};
                            Value id_838 = _entry21;
                            join_1095_64(ctx, Row{ctx.get(link_834, Value{1.0}), ctx.get(owner_817, id_838)}, parent_816);
                        }
                    }
                }
            }
        }
    }
    Value dynamic_839 = ([&] { const Value _operand24 = ctx.get(ctx.get(p_814, Value{"def"}), Value{"dynamic"}); return !_operand24.truth() ? ctx.table() : _operand24; }());
    {
        const Value _table26 = dynamic_839;
        for (int _index27 = 1;; ++_index27) {
            const Value _entry25 = ctx.get(_table26, Value{_index27});
            if (_entry25.isNil()) break;
            Value __840 = Value{_index27};
            Value entry_841 = _entry25;
            Value shape_842 = ctx.get(ctx.get(ctx.get(p_814, Value{"def"}), Value{"cols"}), ctx.get(entry_841, Value{1.0}));
            Value a_843 = ctx.get(owner_817, ctx.get(shape_842, Value{1.0}));
            join_1095_64(ctx, Row{a_843, ctx.get(owner_817, ctx.get(shape_842, Value{2.0}))}, parent_816);
            {
                const Value _table29 = ctx.get(entry_841, Value{2.0});
                for (int _index30 = 1;; ++_index30) {
                    const Value _entry28 = ctx.get(_table29, Value{_index30});
                    if (_entry28.isNil()) break;
                    Value __844 = Value{_index30};
                    Value id_845 = _entry28;
                    join_1095_64(ctx, Row{a_843, ctx.get(owner_817, id_845)}, parent_816);
                }
            }
        }
    }
    const auto _values31 = Row{ctx.table(), ctx.table(), ctx.table()};
    Value groups_846 = _values31[0];
    Value byRoot_847 = _values31[1];
    Value byChain_848 = _values31[2];
    {
        const Value _table33 = chains_815;
        for (int _index34 = 1;; ++_index34) {
            const Value _entry32 = ctx.get(_table33, Value{_index34});
            if (_entry32.isNil()) break;
            Value i_849 = Value{_index34};
            Value ch_850 = _entry32;
            Value r_851 = root_1088_63(ctx, Row{i_849}, parent_816)[0];
            Value group_852 = ctx.get(byRoot_847, r_851);
            if (!((group_852).truth())) {
                group_852 = ([&] { auto _table35 = ctx.table(); put(ctx, { _table35, Value{"indices"}, ctx.table() }); put(ctx, { _table35, Value{"order"}, ctx.table() }); put(ctx, { _table35, Value{"chains"}, ctx.table() }); put(ctx, { _table35, Value{"links"}, ctx.table() }); put(ctx, { _table35, Value{"stripRows"}, ctx.table() }); return _table35; }());
                put(ctx, { byRoot_847, r_851, group_852 });
                put(ctx, { groups_846, Value{(static_cast<double>(ctx.length(groups_846)) + 1.0)}, group_852 });
            }
            put(ctx, { byChain_848, i_849, group_852 });
            put(ctx, { ctx.get(group_852, Value{"indices"}), Value{(static_cast<double>(ctx.length(ctx.get(group_852, Value{"indices"}))) + 1.0)}, i_849 });
            put(ctx, { ctx.get(group_852, Value{"order"}), Value{(static_cast<double>(ctx.length(ctx.get(group_852, Value{"order"}))) + 1.0)}, ch_850 });
            if ((ctx.get(p_814, Value{"chains"})).truth()) {
                put(ctx, { ctx.get(group_852, Value{"chains"}), Value{(static_cast<double>(ctx.length(ctx.get(group_852, Value{"chains"}))) + 1.0)}, ctx.get(ctx.get(p_814, Value{"chains"}), i_849) });
            }
            if (((ctx.get(ch_850, Value{"attach"})).truth() || (!((ctx.get(ch_850, Value{"root_swing"})).truth()) && (ctx.get(owner_817, ctx.get(ctx.get(ctx.get(ctx.get(ch_850, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0}))).truth()))) {
                put(ctx, { group_852, Value{"nested"}, Value{true} });
            }
        }
    }
    {
        const Value _table37 = ([&] { const Value _operand39 = ctx.get(p_814, Value{"links"}); return !_operand39.truth() ? ctx.table() : _operand39; }());
        for (int _index38 = 1;; ++_index38) {
            const Value _entry36 = ctx.get(_table37, Value{_index38});
            if (_entry36.isNil()) break;
            Value __853 = Value{_index38};
            Value row_854 = _entry36;
            Value group_855 = ctx.get(byChain_848, ctx.get(ctx.get(row_854, Value{"source"}), Value{1.0}));
            put(ctx, { ctx.get(group_855, Value{"links"}), Value{(static_cast<double>(ctx.length(ctx.get(group_855, Value{"links"}))) + 1.0)}, row_854 });
            if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(ctx.get(row_854, Value{"source"}), Value{6.0})))})) {
                put(ctx, { group_855, Value{"capsules"}, Value{true} });
            }
        }
    }
    {
        const Value _table41 = ([&] { const Value _operand43 = ctx.get(p_814, Value{"stripRows"}); return !_operand43.truth() ? ctx.table() : _operand43; }());
        for (int _index42 = 1;; ++_index42) {
            const Value _entry40 = ctx.get(_table41, Value{_index42});
            if (_entry40.isNil()) break;
            Value __856 = Value{_index42};
            Value row_857 = _entry40;
            Value group_858 = ctx.get(byChain_848, ctx.get(particle_818, ctx.get(row_857, Value{1.0})));
            put(ctx, { ctx.get(group_858, Value{"stripRows"}), Value{(static_cast<double>(ctx.length(ctx.get(group_858, Value{"stripRows"}))) + 1.0)}, row_857 });
        }
    }
    {
        const Value _table45 = ([&] { const Value _operand47 = ctx.get(p_814, Value{"stripSamples"}); return !_operand47.truth() ? ctx.table() : _operand47; }());
        for (int _index46 = 1;; ++_index46) {
            const Value _entry44 = ctx.get(_table45, Value{_index46});
            if (_entry44.isNil()) break;
            Value __859 = Value{_index46};
            Value k_860 = _entry44;
            Value group_861 = ctx.get(byChain_848, ctx.get(particle_818, ctx.get(k_860, Value{"a"})));
            put(ctx, { group_861, Value{"stripSamples"}, ([&] { const Value _operand48 = ctx.get(group_861, Value{"stripSamples"}); return !_operand48.truth() ? ctx.table() : _operand48; }()) });
            put(ctx, { ctx.get(group_861, Value{"stripSamples"}), Value{(static_cast<double>(ctx.length(ctx.get(group_861, Value{"stripSamples"}))) + 1.0)}, k_860 });
        }
    }
    {
        const Value _table50 = dynamic_839;
        for (int _index51 = 1;; ++_index51) {
            const Value _entry49 = ctx.get(_table50, Value{_index51});
            if (_entry49.isNil()) break;
            Value index_862 = Value{_index51};
            Value entry_863 = _entry49;
            Value group_864 = ctx.get(byChain_848, ctx.get(owner_817, ctx.get(ctx.get(ctx.get(ctx.get(p_814, Value{"def"}), Value{"cols"}), ctx.get(entry_863, Value{1.0})), Value{1.0})));
            put(ctx, { group_864, Value{"bars"}, ([&] { const Value _operand52 = ctx.get(group_864, Value{"bars"}); return !_operand52.truth() ? ctx.table() : _operand52; }()) });
            put(ctx, { ctx.get(group_864, Value{"bars"}), Value{(static_cast<double>(ctx.length(ctx.get(group_864, Value{"bars"}))) + 1.0)}, index_862 });
        }
    }
    return Row{groups_846, byChain_848, owner_817};
}

// IAS reference, line 1088
Row root_1088_63(Context& ctx, const Row& args, Cell* parent_816) {
    Value i_820 = args[0];
    while ((ctx.get(parent_816->value, i_820) != i_820)) {
        put(ctx, { parent_816->value, i_820, ctx.get(parent_816->value, ctx.get(parent_816->value, i_820)) });
        i_820 = ctx.get(parent_816->value, i_820);
    }
    return Row{i_820};
}

// IAS reference, line 1095
Row join_1095_64(Context& ctx, const Row& args, Cell* parent_816) {
    Value i_822 = args[0];
    Value j_823 = args[1];
    if (((i_822).truth() && (j_823).truth())) {
        put(ctx, { parent_816->value, root_1088_63(ctx, Row{j_823}, parent_816)[0], root_1088_63(ctx, Row{i_822}, parent_816)[0] });
    }
    return {};
}

// IAS reference, line 1170
Row poseViews_1170_65(Context& ctx, const Row& args, Cell* U_3, Cell* M_21) {
    auto* def_866 = ctx.cell(args[0]);
    auto* split_867 = ctx.cell(args[1]);
    auto* ordinary_868 = ctx.cell(args[2]);
    Value unit_869 = args[3];
    const auto _values1 = linkComponents_1085_62(ctx, Row{([&] { auto _table2 = ctx.table(); put(ctx, { _table2, Value{"def"}, def_866->value }); return _table2; }())});
    Value __870 = _values1[0];
    Value byChain_871 = _values1[1];
    Value owner_872 = _values1[2];
    const auto _values3 = Row{ctx.table(), ctx.table(), ctx.table()};
    auto* nodes_878 = ctx.cell(_values3[0]);
    Value rules_879 = _values3[1];
    auto* reads_880 = ctx.cell(_values3[2]);
    {
        const Value _table5 = ctx.get(def_866->value, Value{"localBones"});
        for (int _index6 = 1;; ++_index6) {
            const Value _entry4 = ctx.get(_table5, Value{_index6});
            if (_entry4.isNil()) break;
            Value __885 = Value{_index6};
            Value b_886 = _entry4;
            put(ctx, { nodes_878->value, ctx.get(b_886, Value{1.0}), ctx.table() });
        }
    }
    for (const auto& _entry7 : ctx.pairs(owner_872)) {
        Value id_887 = _entry7.first;
        Value index_888 = _entry7.second;
        if (((split_867->value).truth() && !((ctx.get(nodes_878->value, id_887)).truth()))) {
            return Row{};
        }
        join_1179_67(ctx, Row{ctx.get(byChain_871, index_888), ctx.get(nodes_878->value, id_887)});
        put(ctx, { nodes_878->value, id_887, ctx.get(byChain_871, index_888) });
    }
    {
        const Value _table9 = ctx.get(def_866->value, Value{"rules"});
        for (int _index10 = 1;; ++_index10) {
            const Value _entry8 = ctx.get(_table9, Value{_index10});
            if (_entry8.isNil()) break;
            Value i_889 = Value{_index10};
            Value rule_890 = _entry8;
            Value target_891 = ([&] { const Value _operand11 = ctx.get(nodes_878->value, ctx.get(rule_890, Value{"target"})); return !_operand11.truth() ? ctx.table() : _operand11; }());
            put(ctx, { rules_879, i_889, target_891 });
            {
                const Value _table13 = ctx.get(rule_890, Value{"inputs"});
                for (int _index14 = 1;; ++_index14) {
                    const Value _entry12 = ctx.get(_table13, Value{_index14});
                    if (_entry12.isNil()) break;
                    Value __892 = Value{_index14};
                    Value pair_893 = _entry12;
                    read_1184_68(ctx, Row{target_891, ctx.get(pair_893, Value{1.0})}, nodes_878, reads_880);
                    read_1184_68(ctx, Row{target_891, ctx.get(pair_893, Value{2.0})}, nodes_878, reads_880);
                }
            }
        }
    }
    {
        const Value _table16 = ctx.get(def_866->value, Value{"localBones"});
        for (int _index17 = 1;; ++_index17) {
            const Value _entry15 = ctx.get(_table16, Value{_index17});
            if (_entry15.isNil()) break;
            Value __894 = Value{_index17};
            Value b_895 = _entry15;
            read_1184_68(ctx, Row{ctx.get(nodes_878->value, ctx.get(b_895, Value{1.0})), ctx.get(b_895, Value{2.0})}, nodes_878, reads_880);
            join_1179_67(ctx, Row{ctx.get(nodes_878->value, ctx.get(b_895, Value{1.0})), ctx.get(rules_879, ctx.get(b_895, Value{5.0}))});
        }
    }
    {
        const Value _table19 = ctx.get(def_866->value, Value{"chains"});
        for (int _index20 = 1;; ++_index20) {
            const Value _entry18 = ctx.get(_table19, Value{_index20});
            if (_entry18.isNil()) break;
            Value i_900 = Value{_index20};
            Value ch_901 = _entry18;
            Value group_902 = ctx.get(byChain_871, i_900);
            {
                const Value _table22 = ctx.get(ch_901, Value{"j"});
                for (int _index23 = 1;; ++_index23) {
                    const Value _entry21 = ctx.get(_table22, Value{_index23});
                    if (_entry21.isNil()) break;
                    Value __903 = Value{_index23};
                    Value j_904 = _entry21;
                    read_1184_68(ctx, Row{group_902, ctx.get(ctx.get(j_904, Value{1.0}), Value{1.0})}, nodes_878, reads_880);
                    {
                        const Value _table25 = ctx.get(j_904, Value{7.0});
                        for (int _index26 = 1;; ++_index26) {
                            const Value _entry24 = ctx.get(_table25, Value{_index26});
                            if (_entry24.isNil()) break;
                            Value __905 = Value{_index26};
                            Value index_906 = _entry24;
                            mount_1211_69(ctx, Row{group_902, index_906}, def_866, nodes_878, reads_880);
                        }
                    }
                }
            }
        }
    }
    {
        const Value _table28 = ([&] { const Value _operand30 = ctx.get(def_866->value, Value{"dynamic"}); return !_operand30.truth() ? ctx.table() : _operand30; }());
        for (int _index29 = 1;; ++_index29) {
            const Value _entry27 = ctx.get(_table28, Value{_index29});
            if (_entry27.isNil()) break;
            Value __907 = Value{_index29};
            Value entry_908 = _entry27;
            Value group_909 = ctx.get(nodes_878->value, ctx.get(ctx.get(ctx.get(def_866->value, Value{"cols"}), ctx.get(entry_908, Value{1.0})), Value{1.0}));
            if ((ctx.get(entry_908, Value{4.0})).truth()) {
                read_1184_68(ctx, Row{group_909, ctx.get(ctx.get(entry_908, Value{4.0}), Value{1.0})}, nodes_878, reads_880);
            }
            {
                const Value _table32 = ([&] { const Value _operand34 = ctx.get(entry_908, Value{3.0}); return !_operand34.truth() ? ctx.table() : _operand34; }());
                for (int _index33 = 1;; ++_index33) {
                    const Value _entry31 = ctx.get(_table32, Value{_index33});
                    if (_entry31.isNil()) break;
                    Value __910 = Value{_index33};
                    Value index_911 = _entry31;
                    mount_1211_69(ctx, Row{group_909, index_911}, def_866, nodes_878, reads_880);
                }
            }
        }
    }
    if ((((unit_869).truth() && (Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(def_866->value, Value{"rules"})))})) && (ctx.get(U_3->value, Value{"scene_graph_parent"})).truth())) {
        const auto _values35 = Row{ctx.table(), ctx.table()};
        Value parents_912 = _values35[0];
        Value visited_913 = _values35[1];
        for (const auto& _entry36 : ctx.pairs(reads_880->value)) {
            Value group_914 = _entry36.first;
            Value list_915 = _entry36.second;
            for (const auto& _entry37 : ctx.pairs(list_915)) {
                Value id_916 = _entry37.first;
                Value n_917 = id_916;
                while ((((Value{0.0} < n_917) && !((ctx.get(nodes_878->value, n_917)).truth())) && (ctx.get(visited_913, n_917) != group_914))) {
                    put(ctx, { visited_913, n_917, group_914 });
                    if ((ctx.get(parents_912, n_917) == Value{})) {
                        const auto _values38 = call(ctx, { ctx.global("pcall"), Row{ctx.get(U_3->value, Value{"scene_graph_parent"}), unit_869, n_917} });
                        Value ok_918 = _values38[0];
                        Value parent_919 = _values38[1];
                        if (((((!((ok_918).truth()) || (call(ctx, { ctx.global("type"), Row{parent_919} })[0] != Value{"number"})) || (parent_919 < Value{1.0})) || (ctx.get(def_866->value, Value{"count"}) < parent_919)) || (parent_919 != Value{std::floor((parent_919).number())}))) {
                            parent_919 = Value{0.0};
                        }
                        put(ctx, { parents_912, n_917, parent_919 });
                    }
                    n_917 = ctx.get(parents_912, n_917);
                }
                if ((ctx.get(nodes_878->value, n_917)).truth()) {
                    join_1179_67(ctx, Row{group_914, ctx.get(nodes_878->value, n_917)});
                }
            }
        }
    }
    const auto _values39 = Row{ctx.table(), ctx.table(), ctx.table()};
    auto* free_920 = ctx.cell(_values39[0]);
    auto* swept_921 = ctx.cell(_values39[1]);
    auto* views_922 = ctx.cell(_values39[2]);
    {
        const Value _table41 = ([&] { const Value _operand43 = ctx.get(def_866->value, Value{"links"}); return !_operand43.truth() ? ctx.table() : _operand43; }());
        for (int _index42 = 1;; ++_index42) {
            const Value _entry40 = ctx.get(_table41, Value{_index42});
            if (_entry40.isNil()) break;
            Value __923 = Value{_index42};
            Value link_924 = _entry40;
            put(ctx, { root_1172_66(ctx, Row{ctx.get(byChain_871, ctx.get(link_924, Value{1.0}))})[0], Value{"linked"}, Value{true} });
        }
    }
    {
        const Value _table45 = ([&] { const Value _operand47 = ctx.get(def_866->value, Value{"dynamic"}); return !_operand47.truth() ? ctx.table() : _operand47; }());
        for (int _index46 = 1;; ++_index46) {
            const Value _entry44 = ctx.get(_table45, Value{_index46});
            if (_entry44.isNil()) break;
            Value __925 = Value{_index46};
            Value entry_926 = _entry44;
            put(ctx, { root_1172_66(ctx, Row{ctx.get(nodes_878->value, ctx.get(ctx.get(ctx.get(def_866->value, Value{"cols"}), ctx.get(entry_926, Value{1.0})), Value{1.0}))})[0], Value{"dynamic"}, Value{true} });
        }
    }
    if ((split_867->value).truth()) {
        {
            const Value _table49 = ctx.get(def_866->value, Value{"chains"});
            for (int _index50 = 1;; ++_index50) {
                const Value _entry48 = ctx.get(_table49, Value{_index50});
                if (_entry48.isNil()) break;
                Value i_927 = Value{_index50};
                Value ch_928 = _entry48;
                if ((Value{0.0} < ([&] { const Value _operand51 = ctx.get(ch_928, Value{"segment_count"}); return !_operand51.truth() ? Value{0.0} : _operand51; }()))) {
                    put(ctx, { root_1172_66(ctx, Row{ctx.get(byChain_871, i_927)})[0], Value{"swept"}, Value{true} });
                }
            }
        }
        {
            const Value _table53 = ([&] { const Value _operand55 = ctx.get(def_866->value, Value{"tailRecovery"}); return !_operand55.truth() ? ctx.table() : _operand55; }());
            for (int _index54 = 1;; ++_index54) {
                const Value _entry52 = ctx.get(_table53, Value{_index54});
                if (_entry52.isNil()) break;
                Value __929 = Value{_index54};
                Value i_930 = _entry52;
                Value group_931 = root_1172_66(ctx, Row{ctx.get(byChain_871, i_930)})[0];
                if ((((group_931).truth() && (ctx.get(group_931, Value{"dynamic"})).truth()) && !((ctx.get(group_931, Value{"linked"})).truth()))) {
                    put(ctx, { group_931, Value{"swept"}, Value{true} });
                }
            }
        }
        {
            const Value _table57 = ([&] { const Value _operand59 = ctx.get(def_866->value, Value{"dynamic"}); return !_operand59.truth() ? ctx.table() : _operand59; }());
            for (int _index58 = 1;; ++_index58) {
                const Value _entry56 = ctx.get(_table57, Value{_index58});
                if (_entry56.isNil()) break;
                Value __932 = Value{_index58};
                Value entry_933 = _entry56;
                Value shape_934 = ctx.get(ctx.get(def_866->value, Value{"cols"}), ctx.get(entry_933, Value{1.0}));
                if ((call(ctx, { ctx.get(M_21->value, Value{"sweptBar"}), Row{entry_933, shape_934} })[0]).truth()) {
                    put(ctx, { root_1172_66(ctx, Row{ctx.get(nodes_878->value, ctx.get(shape_934, Value{1.0}))})[0], Value{"swept"}, Value{true} });
                }
            }
        }
        Value count_935 = Value{0.0};
        {
            const Value _table61 = byChain_871;
            for (int _index62 = 1;; ++_index62) {
                const Value _entry60 = ctx.get(_table61, Value{_index62});
                if (_entry60.isNil()) break;
                Value __936 = Value{_index62};
                Value group_937 = _entry60;
                if ((ctx.get(root_1172_66(ctx, Row{group_937})[0], Value{"swept"})).truth()) {
                    count_935 = Value{((count_935).number() + 1.0)};
                }
            }
        }
        if (((count_935 == Value{0.0}) || (count_935 == Value{static_cast<double>(ctx.length(byChain_871))}))) {
            return Row{};
        }
    }
    else {
        Value parents_938 = ctx.table();
        if ((ordinary_868->value).truth()) {
            {
                const Value _table64 = ctx.get(def_866->value, Value{"localBones"});
                for (int _index65 = 1;; ++_index65) {
                    const Value _entry63 = ctx.get(_table64, Value{_index65});
                    if (_entry63.isNil()) break;
                    Value __939 = Value{_index65};
                    Value b_940 = _entry63;
                    if ((!((ctx.get(b_940, Value{5.0})).truth()) && !((ctx.get(b_940, Value{7.0})).truth()))) {
                        put(ctx, { parents_938, ctx.get(b_940, Value{1.0}), ([&] { const Value _operand66 = ctx.get(parents_938, ctx.get(b_940, Value{2.0})); return !_operand66.truth() ? ctx.get(b_940, Value{2.0}) : _operand66; }()) });
                    }
                }
            }
        }
        {
            const Value _table68 = ctx.get(def_866->value, Value{"chains"});
            for (int _index69 = 1;; ++_index69) {
                const Value _entry67 = ctx.get(_table68, Value{_index69});
                if (_entry67.isNil()) break;
                Value i_941 = Value{_index69};
                Value ch_942 = _entry67;
                Value group_943 = root_1172_66(ctx, Row{ctx.get(byChain_871, i_941)})[0];
                Value id_944 = ctx.get(ctx.get(ctx.get(ctx.get(ch_942, Value{"j"}), Value{1.0}), Value{1.0}), Value{1.0});
                if (!((ordinary_868->value).truth())) {
                    {
                        const Value _table71 = ctx.get(ch_942, Value{"j"});
                        for (int _index72 = 1;; ++_index72) {
                            const Value _entry70 = ctx.get(_table71, Value{_index72});
                            if (_entry70.isNil()) break;
                            Value __945 = Value{_index72};
                            Value joint_946 = _entry70;
                            if ((Value{0.0} < Value{static_cast<double>(ctx.length(ctx.get(joint_946, Value{7.0})))})) {
                                put(ctx, { group_943, Value{"masked"}, Value{true} });
                                break;
                            }
                        }
                    }
                }
                if (((ordinary_868->value).truth() && (ctx.get(ch_942, Value{"root_swing"})).truth())) {
                    id_944 = ([&] { const Value _operand73 = ctx.get(parents_938, id_944); return !_operand73.truth() ? id_944 : _operand73; }());
                }
                if (((ctx.get(group_943, Value{"anchor"})).truth() && (ctx.get(group_943, Value{"anchor"}) != id_944))) {
                    put(ctx, { group_943, Value{"multiRoot"}, Value{true} });
                }
                put(ctx, { group_943, Value{"anchor"}, id_944 });
            }
        }
    }
    const auto _values74 = Row{ctx.table(), ctx.table()};
    Value index_960 = _values74[0];
    Value ruleIndex_961 = _values74[1];
    {
        const Value _table76 = ctx.get(def_866->value, Value{"chains"});
        for (int _index77 = 1;; ++_index77) {
            const Value _entry75 = ctx.get(_table76, Value{_index77});
            if (_entry75.isNil()) break;
            Value i_962 = Value{_index77};
            Value ch_963 = _entry75;
            Value part_964 = view_1295_70(ctx, Row{ctx.get(byChain_871, i_962)}, split_867, swept_921, free_920, ordinary_868, def_866, views_922)[0];
            put(ctx, { index_960, i_962, append_1322_72(ctx, Row{part_964, Value{"chains"}, ch_963})[0] });
            if ((Value{0.0} < ([&] { const Value _operand78 = ctx.get(ch_963, Value{"segment_count"}); return !_operand78.truth() ? Value{0.0} : _operand78; }()))) {
                put(ctx, { part_964, Value{"contactSolver"}, Value{true} });
            }
            if ((ctx.get(ctx.get(byChain_871, i_962), Value{"nested"})).truth()) {
                put(ctx, { part_964, Value{"nested"}, Value{true} });
            }
        }
    }
    {
        const Value _table80 = ([&] { const Value _operand82 = ctx.get(def_866->value, Value{"poseChainOrder"}); return !_operand82.truth() ? ctx.table() : _operand82; }());
        for (int _index81 = 1;; ++_index81) {
            const Value _entry79 = ctx.get(_table80, Value{_index81});
            if (_entry79.isNil()) break;
            Value __965 = Value{_index81};
            Value i_966 = _entry79;
            append_1322_72(ctx, Row{view_1295_70(ctx, Row{ctx.get(byChain_871, i_966)}, split_867, swept_921, free_920, ordinary_868, def_866, views_922)[0], Value{"poseChainOrder"}, ctx.get(index_960, i_966)});
        }
    }
    {
        const Value _table84 = ([&] { const Value _operand86 = ctx.get(def_866->value, Value{"tailRecovery"}); return !_operand86.truth() ? ctx.table() : _operand86; }());
        for (int _index85 = 1;; ++_index85) {
            const Value _entry83 = ctx.get(_table84, Value{_index85});
            if (_entry83.isNil()) break;
            Value __967 = Value{_index85};
            Value i_968 = _entry83;
            Value group_969 = root_1172_66(ctx, Row{ctx.get(byChain_871, i_968)})[0];
            if ((((group_969).truth() && (ctx.get(group_969, Value{"dynamic"})).truth()) && !((ctx.get(group_969, Value{"linked"})).truth()))) {
                append_1322_72(ctx, Row{view_1295_70(ctx, Row{group_969}, split_867, swept_921, free_920, ordinary_868, def_866, views_922)[0], Value{"tailRecovery"}, ctx.get(index_960, i_968)});
            }
        }
    }
    {
        const Value _table88 = ([&] { const Value _operand90 = ctx.get(def_866->value, Value{"links"}); return !_operand90.truth() ? ctx.table() : _operand90; }());
        for (int _index89 = 1;; ++_index89) {
            const Value _entry87 = ctx.get(_table88, Value{_index89});
            if (_entry87.isNil()) break;
            Value __970 = Value{_index89};
            Value link_971 = _entry87;
            Value row_972 = copy_1317_71(ctx, Row{link_971})[0];
            {
                const Value _table91 = row_972;
                const Value _key92 = Value{1.0};
                const Value _table93 = row_972;
                const Value _key94 = Value{2.0};
                const auto _values95 = Row{ctx.get(index_960, ctx.get(link_971, Value{1.0})), ctx.get(index_960, ctx.get(link_971, Value{2.0}))};
                ctx.set(_table93, _key94, _values95[1]);
                ctx.set(_table91, _key92, _values95[0]);
            }
            append_1322_72(ctx, Row{view_1295_70(ctx, Row{ctx.get(byChain_871, ctx.get(link_971, Value{1.0}))}, split_867, swept_921, free_920, ordinary_868, def_866, views_922)[0], Value{"links"}, row_972});
        }
    }
    {
        const Value _table97 = ([&] { const Value _operand99 = ctx.get(def_866->value, Value{"dynamic"}); return !_operand99.truth() ? ctx.table() : _operand99; }());
        for (int _index98 = 1;; ++_index98) {
            const Value _entry96 = ctx.get(_table97, Value{_index98});
            if (_entry96.isNil()) break;
            Value __973 = Value{_index98};
            Value entry_974 = _entry96;
            append_1322_72(ctx, Row{view_1295_70(ctx, Row{ctx.get(nodes_878->value, ctx.get(ctx.get(ctx.get(def_866->value, Value{"cols"}), ctx.get(entry_974, Value{1.0})), Value{1.0}))}, split_867, swept_921, free_920, ordinary_868, def_866, views_922)[0], Value{"dynamic"}, entry_974});
        }
    }
    {
        const Value _table101 = ctx.get(def_866->value, Value{"rules"});
        for (int _index102 = 1;; ++_index102) {
            const Value _entry100 = ctx.get(_table101, Value{_index102});
            if (_entry100.isNil()) break;
            Value i_975 = Value{_index102};
            Value rule_976 = _entry100;
            put(ctx, { ruleIndex_961, i_975, append_1322_72(ctx, Row{view_1295_70(ctx, Row{ctx.get(rules_879, i_975)}, split_867, swept_921, free_920, ordinary_868, def_866, views_922)[0], Value{"rules"}, rule_976})[0] });
        }
    }
    {
        const Value _table104 = ctx.get(def_866->value, Value{"localBones"});
        for (int _index105 = 1;; ++_index105) {
            const Value _entry103 = ctx.get(_table104, Value{_index105});
            if (_entry103.isNil()) break;
            Value __977 = Value{_index105};
            Value bone_978 = _entry103;
            Value row_979 = bone_978;
            if ((ctx.get(bone_978, Value{5.0})).truth()) {
                row_979 = copy_1317_71(ctx, Row{bone_978})[0];
                put(ctx, { row_979, Value{5.0}, ctx.get(ruleIndex_961, ctx.get(bone_978, Value{5.0})) });
            }
            append_1322_72(ctx, Row{view_1295_70(ctx, Row{ctx.get(nodes_878->value, ctx.get(bone_978, Value{1.0}))}, split_867, swept_921, free_920, ordinary_868, def_866, views_922)[0], Value{"localBones"}, row_979});
        }
    }
    if ((Value{static_cast<double>(ctx.length(views_922->value))} < Value{2.0})) {
        return Row{};
    }
    for (const auto& _entry106 : ctx.pairs(reads_880->value)) {
        Value group_980 = _entry106.first;
        Value list_981 = _entry106.second;
        Value required_982 = ctx.get(view_1295_70(ctx, Row{group_980}, split_867, swept_921, free_920, ordinary_868, def_866, views_922)[0], Value{"sources"});
        for (const auto& _entry107 : ctx.pairs(list_981)) {
            Value id_983 = _entry107.first;
            put(ctx, { required_982, id_983, Value{true} });
        }
    }
    {
        const Value _table109 = views_922->value;
        for (int _index110 = 1;; ++_index110) {
            const Value _entry108 = ctx.get(_table109, Value{_index110});
            if (_entry108.isNil()) break;
            Value __984 = Value{_index110};
            Value part_985 = _entry108;
            Value required_986 = ctx.get(part_985, Value{"sources"});
            put(ctx, { part_985, Value{"sources"}, ctx.table() });
            {
                const Value _table112 = ctx.get(def_866->value, Value{"sources"});
                for (int _index113 = 1;; ++_index113) {
                    const Value _entry111 = ctx.get(_table112, Value{_index113});
                    if (_entry111.isNil()) break;
                    Value __987 = Value{_index113};
                    Value id_988 = _entry111;
                    if (((ctx.get(required_986, id_988)).truth() || ((ctx.get(nodes_878->value, id_988)).truth() && (view_1295_70(ctx, Row{ctx.get(nodes_878->value, id_988)}, split_867, swept_921, free_920, ordinary_868, def_866, views_922)[0] == part_985)))) {
                        put(ctx, { ctx.get(part_985, Value{"sources"}), Value{(static_cast<double>(ctx.length(ctx.get(part_985, Value{"sources"}))) + 1.0)}, id_988 });
                    }
                }
            }
        }
    }
    if ((split_867->value).truth()) {
        return Row{ctx.get(free_920->value, Value{"view"}), ctx.get(swept_921->value, Value{"view"})};
    }
    return Row{views_922->value};
}

} // namespace ias::game::secondary::compiled
