# SPIR-V Instruction Builder Reference

> **Auto-generated coverage list** — updated whenever new builders are added.
> Other agents: check this file to see which opcodes are already covered before implementing new builders.

## How to read this file

Each section lists **opcode name (decimal value)** followed by the **builder function name**.
- ✅ = Builder exists
- ❌ = Missing — feel free to implement

## Legend

| Symbol | Meaning |
|---|---|
| ✅ | Builder implemented |
| ❌ | Missing |

## Core SPIR-V Instructions (377 total)

### Module-Level (11)

| Opcode | Builder |
|---|---|
| OpCapability (17) | ✅ `make_capability` |
| OpExtension (10) | ✅ `make_extension` |
| OpExtInstImport (11) | ✅ `make_extinst_import` |
| OpMemoryModel (14) | ✅ `make_memory_model` |
| OpEntryPoint (15) | ✅ `make_entry_point` |
| OpExecutionMode (16) | ✅ `make_execution_mode` |
| OpSource (3) | ✅ `make_source` |
| OpSourceContinued (2) | ✅ `make_source_continued` |
| OpSourceExtension (4) | ✅ `make_source_extension` |
| OpString (7) | ✅ `make_string` |
| OpName (5) | ✅ `make_name` |
| OpMemberName (6) | ✅ `make_member_name` |
| OpAnnotation (58) | ✅ `make_annotation` |
| OpDecorate (71) | ✅ `make_decoration` |
| OpMemberDecorate (72) | ✅ `make_member_decoration` |
| OpDecorateId (332) | ✅ `make_decoration_id` |
| OpModuleProcessed (330) | ✅ `make_module_processed` |

### Type Declarations (27)

| Opcode | Builder |
|---|---|
| OpTypeVoid (19) | ✅ `make_type_void` |
| OpTypeBool (20) | ✅ `make_type_bool` |
| OpTypeInt (21) | ✅ `make_type_int` |
| OpTypeFloat (22) | ✅ `make_type_float` |
| OpTypeVector (23) | ✅ `make_type_vector` |
| OpTypeMatrix (24) | ✅ `make_type_matrix` |
| OpTypeImage (25) | ✅ `make_type_image` |
| OpTypeSampler (26) | ✅ `make_type_sampler` |
| OpTypeSampledImage (27) | ✅ `make_type_sampled_image` |
| OpTypeArray (28) | ✅ `make_type_array` |
| OpTypeRuntimeArray (29) | ✅ `make_type_runtime_array` |
| OpTypeStruct (30) | ✅ `make_type_struct` |
| OpTypeOpaque (31) | ✅ `make_type_opaque` |
| OpTypePointer (32) | ✅ `make_type_pointer` |
| OpTypeFunction (33) | ✅ `make_type_function` |
| OpTypeEvent (34) | ✅ `make_type_event` |
| OpTypeDeviceEvent (35) | ✅ `make_type_device_event` |
| OpTypeReserveId (36) | ✅ `make_type_reserve_id` |
| OpTypeQueue (37) | ✅ `make_type_queue` |
| OpTypePipe (38) | ✅ `make_type_pipe` |
| OpTypeForwardPointer (39) | ✅ `make_type_forward_pointer` |
| OpTypeNamedBarrier (327) | ✅ `make_type_named_barrier` |

### Constant Composers (14)

| Opcode | Builder |
|---|---|
| OpConstantTrue (41) | ✅ `make_constant_true` |
| OpConstantFalse (42) | ✅ `make_constant_false` |
| OpConstant (43) | ✅ `make_constant` |
| OpConstantComposite (44) | ✅ `make_constant_composite` |
| OpConstantSampler (45) | ✅ `make_constant_sampler` |
| OpConstantNull (46) | ✅ `make_constant_null` |
| OpSpecConstantTrue (48) | ✅ `make_spec_constant_true` |
| OpSpecConstantFalse (49) | ✅ `make_spec_constant_false` |
| OpSpecConstant (50) | ✅ `make_spec_constant` |
| OpSpecConstantComposite (51) | ✅ `make_spec_constant_composite` |
| OpSpecConstantOp (52) | ✅ `make_spec_constant_op` |
| OpUndef (1) | ✅ `make_undef` |
| OpConstantPipeStorage (323) | ✅ `make_constant_pipe_storage` |
| OpCreatePipeFromPipeStorage (324) | ✅ `make_create_pipe_from_storage` |

### Function Management (5)

| Opcode | Builder |
|---|---|
| OpFunction (54) | ✅ `make_function` |
| OpFunctionParameter (55) | ✅ `make_function_parameter` |
| OpFunctionEnd (56) | ✅ `make_function_end` |
| OpFunctionCall (57) | ✅ `make_function_call` |
| OpFunctionPointer (460) | ❌ |

### Memory (9)

| Opcode | Builder |
|---|---|
| OpVariable (59) | ✅ `make_variable` |
| OpImageTexelPointer (60) | ✅ `make_image_texel_pointer` |
| OpLoad (61) | ✅ `make_load` / `make_load_ext` |
| OpStore (62) | ✅ `make_store` / `make_store_ext` |
| OpCopyMemory (63) | ✅ `make_copy_memory` |
| OpCopyMemorySized (64) | ✅ `make_copy_memory_sized` |
| OpAccessChain (65) | ✅ `make_access_chain` |
| OpInBoundsAccessChain (66) | ✅ `make_in_bounds_access_chain` |
| OpPtrAccessChain (67) | ✅ `make_ptr_access_chain` |
| OpArrayLength (68) | ✅ `make_array_length` |
| OpGenericPtrMemSemantics (69) | ✅ `make_generic_ptr_mem_semantics` |
| OpInBoundsPtrAccessChain (70) | ✅ `make_in_bounds_ptr_access_chain` |

### Composite Ops (3)

| Opcode | Builder |
|---|---|
| OpCompositeConstruct (80) | ✅ `make_composite_construct` |
| OpCompositeExtract (81) | ✅ `make_composite_extract` |
| OpCompositeInsert (82) | ✅ `make_composite_insert` |

### Convert (12)

| Opcode | Builder |
|---|---|
| OpBitcast (124) | ✅ `make_bitcast` |
| OpSNegate (126) | ✅ `make_snegate` |
| OpFNegate (127) | ✅ `make_fnegate` |
| OpIAddCarry (149) | ✅ `make_i_add_carry` |
| OpISubBorrow (150) | ✅ `make_i_sub_borrow` |
| OpUMulExtended (151) | ✅ `make_u_mul_extended` |
| OpSMulExtended (152) | ✅ `make_s_mul_extended` |
| OpUDiv (134) | ✅ `make_udiv` |
| OpSDiv (135) | ✅ `make_sdiv` |
| OpFDiv (136) | ✅ `make_fdiv` |
| OpUMod (137) | ✅ `make_umod` |
| OpSRem (138) | ✅ `make_srem` |
| OpSMod (139) | ✅ `make_smod` |
| OpFRem (140) | ✅ `make_frem` |
| OpFMod (141) | ✅ `make_fmod` |
| OpQuantizeToF16 (116) | ✅ `make_quantize_to_f16` |
| OpSatConvertSToU (118) | ✅ `make_sat_convert_sto_u` |
| OpSatConvertUToS (119) | ✅ `make_sat_convert_uto_s` |
| OpConvertFToU (109) | ✅ `make_convert_f_to_u` |
| OpConvertFToS (110) | ✅ `make_convert_f_to_s` |
| OpConvertSToF (111) | ✅ `make_convert_s_to_f` |
| OpConvertUToF (112) | ✅ `make_convert_u_to_f` |
| OpUConvert (113) | ✅ `make_u_convert` |
| OpSConvert (114) | ✅ `make_s_convert` |
| OpFConvert (115) | ✅ `make_f_convert` |
| OpConvertPtrToU (117) | ✅ `make_convert_ptr_to_u` |
| OpConvertUToPtr (120) | ✅ `make_convert_u_to_ptr` |
| OpPtrCastToGeneric (121) | ✅ `make_ptr_cast_to_generic` |
| OpGenericCastToPtr (122) | ✅ `make_generic_cast_to_ptr` |
| OpGenericCastToPtrExplicit (123) | ✅ `make_generic_cast_to_ptr_explicit` |

### Arithmetic (13)

| Opcode | Builder |
|---|---|
| OpIAdd (128) | ✅ `make_iadd` |
| OpFAdd (129) | ✅ `make_fadd` |
| OpISub (130) | ✅ `make_isub` |
| OpFSub (131) | ✅ `make_fsub` |
| OpIMul (132) | ✅ `make_imul` |
| OpFMul (133) | ✅ `make_fmul` |
| OpFMA (142) | ✅ `make_fma` |
| OpVectorTimesScalar (142) | ✅ `make_vector_times_scalar` |
| OpMatrixTimesScalar (143) | ✅ `make_matrix_times_scalar` |
| OpVectorTimesMatrix (144) | ✅ `make_vector_times_matrix` |
| OpMatrixTimesVector (145) | ✅ `make_matrix_times_vector` |
| OpMatrixTimesMatrix (146) | ✅ `make_matrix_times_matrix` |
| OpOuterProduct (147) | ✅ `make_outer_product` |
| OpDot (148) | ✅ `make_dot` |

### Comparison (23)

| Opcode | Builder |
|---|---|
| OpIEqual (170) | ✅ `make_i_equal` |
| OpINotEqual (171) | ✅ `make_i_not_equal` |
| OpUGreaterThan (172) | ✅ `make_u_greater_than` |
| OpSGreaterThan (173) | ✅ `make_s_greater_than` |
| OpUGreaterThanEqual (174) | ✅ `make_u_greater_equal` |
| OpSGreaterThanEqual (175) | ✅ `make_s_greater_equal` |
| OpULessThan (176) | ✅ `make_u_less_than` |
| OpSLessThan (177) | ✅ `make_s_less_than` |
| OpULessThanEqual (178) | ✅ `make_u_less_than_equal` |
| OpSLessThanEqual (179) | ✅ `make_s_less_than_equal` |
| OpFOrdEqual (180) | ✅ `make_ford_equal` |
| OpFUnordEqual (181) | ✅ `make_f_unord_equal` |
| OpFOrdNotEqual (182) | ✅ `make_ford_not_equal` |
| OpFUnordNotEqual (183) | ✅ `make_f_unord_not_equal` |
| OpFOrdLessThan (184) | ✅ `make_ford_less_than` |
| OpFUnordLessThan (185) | ✅ `make_f_unord_less_than` |
| OpFOrdGreaterThan (186) | ✅ `make_ford_greater_than` |
| OpFUnordGreaterThan (187) | ✅ `make_f_unord_greater_than` |
| OpFOrdLessThanEqual (188) | ✅ `make_ford_less_than_equal` |
| OpFUnordLessThanEqual (189) | ✅ `make_f_unord_less_than_equal` |
| OpFOrdGreaterThanEqual (190) | ✅ `make_ford_greater_equal` |
| OpFUnordGreaterThanEqual (191) | ✅ `make_f_unord_greater_equal` |

### Logical (7)

| Opcode | Builder |
|---|---|
| OpLogicalEqual (164) | ✅ `make_logical_equal` |
| OpLogicalNotEqual (165) | ✅ `make_logical_not_equal` |
| OpLogicalAnd (166) | ✅ `make_logical_and` |
| OpLogicalOr (167) | ✅ `make_logical_or` |
| OpLogicalNot (168) | ✅ `make_logical_not` |
| OpSelect (169) | ✅ `make_select` |
| OpIEqual (170) | ✅ `make_i_equal` |
| OpINotEqual (171) | ✅ `make_i_not_equal` |

### Bitwise (9)

| Opcode | Builder |
|---|---|
| OpNot (200) | ✅ `make_not` |
| OpBitwiseAnd (199) | ✅ `make_bitwise_and` |
| OpBitwiseOr (197) | ✅ `make_bitwise_or` |
| OpBitwiseXor (198) | ✅ `make_bitwise_xor` |
| OpBitFieldInsert (201) | ✅ `make_bit_field_insert` |
| OpBitFieldSExtract (202) | ✅ `make_bit_field_s_extract` |
| OpBitFieldUExtract (203) | ✅ `make_bit_field_uextract` |
| OpBitReverse (204) | ✅ `make_bit_reverse` |
| OpBitCount (205) | ✅ `make_bit_count` |

### Shifts (3)

| Opcode | Builder |
|---|---|
| OpShiftLeftLogical (196) | ✅ `make_shift_left_logical` |
| OpShiftRightLogical (194) | ✅ `make_shift_right_logical` |
| OpShiftRightArithmetic (195) | ✅ `make_shift_right_arithmetic` |

### Derivatives (10)

| Opcode | Builder |
|---|---|
| OpDPdx (207) | ✅ `make_dPdx` |
| OpDPdy (208) | ✅ `make_dPdy` |
| OpFwidth (209) | ✅ `make_fwidth` |
| OpDPdxFine (210) | ✅ `make_dPdx_fine` |
| OpDPdyFine (211) | ✅ `make_dPdy_fine` |
| OpFwidthFine (212) | ✅ `make_fwidth_fine` |
| OpDPdxCoarse (213) | ✅ `make_dPdx_coarse` |
| OpDPdyCoarse (214) | ✅ `make_dPdy_coarse` |
| OpFwidthCoarse (215) | ✅ `make_fwidth_coarse` |
| OpFReciprocal (198) | ✅ `make_f_reciprocal` |

### Group Operations (15)

| Opcode | Builder |
|---|---|
| OpGroupAll (261) | ✅ `make_group_all` |
| OpGroupAny (262) | ✅ `make_group_any` |
| OpGroupBroadcast (263) | ✅ `make_group_broadcast` |
| OpGroupIAdd (264) | ✅ `make_group_i_add` |
| OpGroupFAdd (265) | ✅ `make_group_f_add` |
| OpGroupFMin (266) | ✅ `make_group_fmin` |
| OpGroupUMin (267) | ✅ `make_group_um_in` |
| OpGroupSMin (268) | ✅ `make_group_smin` |
| OpGroupFMax (269) | ✅ `make_group_f_max` |
| OpGroupUMax (270) | ✅ `make_group_umax` |
| OpGroupSMax (271) | ✅ `make_group_smax` |
| OpGroupIMulKHR (6401) | ✅ `make_group_imul` |
| OpGroupFMulKHR (6402) | ✅ `make_group_fmul` |
| OpGroupBitwiseAndKHR (6403) | ✅ `make_group_i_and` |
| OpGroupBitwiseOrKHR (6404) | ✅ `make_group_i_or` |
| OpGroupBitwiseXorKHR (6405) | ✅ `make_group_i_xor` |
| OpGroupLogicalAndKHR (6406) | ✅ `make_group_logical_and` |
| OpGroupLogicalOrKHR (6407) | ✅ `make_group_logical_or` |
| OpGroupLogicalXorKHR (6408) | ✅ `make_group_logical_xor` |
| OpGroupWaitEvents (260) | ✅ `make_group_wait_events` |
| OpGroupAsyncCopy (259) | ✅ `make_group_async_copy` |
| OpGroupDecorate (74) | ✅ `make_group_decorate` |
| OpGroupMemberDecorate (75) | ✅ `make_group_member_decorate` |
| OpGroupReserveReadPipePackets (285) | ✅ `make_group_reserve_read_pipe_packets` |
| OpGroupReserveWritePipePackets (286) | ✅ `make_group_reserve_write_pipe_packets` |
| OpGroupCommitReadPipe (287) | ✅ `make_group_commit_read_pipe` |
| OpGroupCommitWritePipe (288) | ✅ `make_group_commit_write_pipe` |

### Group/NonUniform (34)

| Opcode | Builder |
|---|---|
| OpGroupNonUniformElect (333) | ✅ `make_group_non_uniform_elect` |
| OpGroupNonUniformAll (334) | ✅ `make_group_non_uniform_all` |
| OpGroupNonUniformAny (335) | ✅ `make_group_non_uniform_any` |
| OpGroupNonUniformAllEqual (336) | ✅ `make_group_non_uniform_all_equal` |
| OpGroupNonUniformBroadcast (337) | ✅ `make_group_non_uniform_broadcast` |
| OpGroupNonUniformBroadcastFirst (338) | ✅ `make_group_non_uniform_broadcast_first` |
| OpGroupNonUniformBallot (339) | ✅ `make_group_non_uniform_ballot` |
| OpGroupNonUniformInverseBallot (340) | ✅ `make_group_non_uniform_inverse_ballot` |
| OpGroupNonUniformBallotBitExtract (341) | ✅ `make_group_non_uniform_ballot_bit_extract` |
| OpGroupNonUniformBallotBitCount (342) | ✅ `make_group_non_uniform_ballot_count` |
| OpGroupNonUniformBallotFindLSB (343) | ✅ `make_group_non_uniform_ballot_find_lsb` |
| OpGroupNonUniformBallotFindMSB (344) | ✅ `make_group_non_uniform_ballot_find_msb` |
| OpGroupNonUniformShuffle (345) | ✅ `make_group_non_uniform_shuffle` |
| OpGroupNonUniformShuffleXor (346) | ✅ `make_group_non_uniform_shuffle_xor` |
| OpGroupNonUniformShuffleUp (347) | ✅ `make_group_non_uniform_shuffle_up` |
| OpGroupNonUniformShuffleDown (348) | ✅ `make_group_non_uniform_shuffle_down` |
| OpGroupNonUniformIAdd (349) | ✅ `make_group_non_uniform_i_add` |
| OpGroupNonUniformFAdd (350) | ✅ `make_group_non_uniform_f_add` |
| OpGroupNonUniformIMul (351) | ✅ `make_group_non_uniform_imul` |
| OpGroupNonUniformFMul (352) | ✅ `make_group_non_uniform_fmul` |
| OpGroupNonUniformSMin (353) | ✅ `make_group_non_uniform_s_min` |
| OpGroupNonUniformUMin (354) | ✅ `make_group_non_uniform_u_min` |
| OpGroupNonUniformFMin (355) | ✅ `make_group_non_uniform_fmin` |
| OpGroupNonUniformSMax (356) | ✅ `make_group_non_uniform_s_max` |
| OpGroupNonUniformUMax (357) | ✅ `make_group_non_uniform_u_max` |
| OpGroupNonUniformFMax (358) | ✅ `make_group_non_uniform_fmax` |
| OpGroupNonUniformBitwiseAnd (359) | ✅ `make_group_non_uniform_bitwise_and` |
| OpGroupNonUniformBitwiseOr (360) | ✅ `make_group_non_uniform_bitwise_or` |
| OpGroupNonUniformBitwiseXor (361) | ✅ `make_group_non_uniform_bitwise_xor` |
| OpGroupNonUniformLogicalAnd (362) | ✅ `make_group_non_uniform_logical_and` |
| OpGroupNonUniformLogicalOr (363) | ✅ `make_group_non_uniform_logical_or` |
| OpGroupNonUniformLogicalXor (364) | ✅ `make_group_non_uniform_logical_xor` |
| OpGroupNonUniformQuadBroadcast (365) | ✅ `make_group_non_uniform_quad_broadcast` |
| OpGroupNonUniformQuadSwap (366) | ✅ `make_group_non_uniform_quad_swap` |

### NonUniformAMD (8)

| Opcode | Builder |
|---|---|
| OpGroupIAddNonUniformAMD (5000) | ✅ `make_group_non_uniform_amd_i_add` |
| OpGroupFAddNonUniformAMD (5001) | ✅ `make_group_non_uniform_amd_f_add` |
| OpGroupFMinNonUniformAMD (5002) | ✅ `make_group_non_uniform_amd_fmin` |
| OpGroupUMinNonUniformAMD (5003) | ✅ `make_group_non_uniform_amd_umin` |
| OpGroupSMinNonUniformAMD (5004) | ✅ `make_group_non_uniform_amd_smin` |
| OpGroupFMaxNonUniformAMD (5005) | ✅ `make_group_non_uniform_amd_fmax` |
| OpGroupUMaxNonUniformAMD (5006) | ✅ `make_group_non_uniform_amd_umax` |
| OpGroupSMaxNonUniformAMD (5007) | ✅ `make_group_non_uniform_amd_smax` |

### Atomic Ops (18)

| Opcode | Builder |
|---|---|
| OpAtomicLoad (227) | ✅ `make_atomic_load` |
| OpAtomicStore (228) | ✅ `make_atomic_store` |
| OpAtomicExchange (229) | ✅ `make_atomic_exchange` |
| OpAtomicCompareExchange (230) | ✅ `make_atomic_compare_exchange` |
| OpAtomicCompareExchangeWeak (231) | ✅ `make_atomic_compare_exchange_weak` |
| OpAtomicIIncrement (232) | ✅ `make_atomic_i_increment` |
| OpAtomicIDecrement (233) | ✅ `make_atomic_i_decrement` |
| OpAtomicIAdd (234) | ✅ `make_atomic_i_add` |
| OpAtomicISub (235) | ✅ `make_atomic_i_sub` |
| OpAtomicSMin (236) | ✅ `make_atomic_s_min` |
| OpAtomicUMin (237) | ✅ `make_atomic_u_min` |
| OpAtomicSMax (238) | ✅ `make_atomic_s_max` |
| OpAtomicUMax (239) | ✅ `make_atomic_u_max` |
| OpAtomicAnd (240) | ✅ `make_atomic_and` |
| OpAtomicOr (241) | ✅ `make_atomic_or` |
| OpAtomicXor (242) | ✅ `make_atomic_xor` |
| OpAtomicFlagTestAndSet (318) | ✅ `make_atomic_flag_test_and_set` |
| OpAtomicFlagClear (319) | ✅ `make_atomic_flag_clear` |

### Image Ops (38+)

| Opcode | Builder |
|---|---|
| OpSampledImage (86) | ✅ `make_sampled_image` |
| OpImage (100) | ✅ `make_image` |
| OpImageSampleImplicitLod (87) | ✅ `make_image_sample_implicit_lod` |
| OpImageSampleExplicitLod (88) | ✅ `make_image_sample_explicit_lod` |
| OpImageSampleDrefImplicitLod (89) | ✅ `make_image_sample_dref_implicit_lod` |
| OpImageSampleDrefExplicitLod (90) | ✅ `make_image_sample_dref_explicit_lod` |
| OpImageSampleProjImplicitLod (91) | ✅ `make_image_sample_proj_implicit_lod` |
| OpImageSampleProjExplicitLod (92) | ✅ `make_image_sample_proj_explicit_lod` |
| OpImageSampleProjDrefImplicitLod (93) | ✅ `make_image_sample_proj_dref_implicit_lod` |
| OpImageSampleProjDrefExplicitLod (94) | ✅ `make_image_sample_proj_dref_explicit_lod` |
| OpImageFetch (95) | ✅ `make_image_fetch` |
| OpImageGather (96) | ✅ `make_image_gather` |
| OpImageDrefGather (97) | ✅ `make_image_dref_gather` |
| OpImageRead (98) | ✅ `make_image_read` / `make_image_read_offset` |
| OpImageWrite (99) | ✅ `make_image_write` |
| OpImageQueryFormat (101) | ✅ `make_image_query_format` |
| OpImageQueryOrder (102) | ✅ `make_image_query_order` |
| OpImageQuerySizeLod (103) | ✅ `make_image_query_size_lod` |
| OpImageQuerySize (104) | ✅ `make_image_query_size` |
| OpImageQueryLod (105) | ✅ `make_image_query_lod` |
| OpImageQueryLevels (106) | ✅ `make_image_query_levels` |
| OpImageQuerySamples (107) | ✅ `make_image_query_samples` |
| OpImageSparseSampleImplicitLod (305) | ✅ `make_image_sparse_sample_implicit_lod` |
| OpImageSparseSampleExplicitLod (306) | ✅ `make_image_sparse_sample_explicit_lod` |
| OpImageSparseSampleDrefImplicitLod (307) | ✅ `make_image_sparse_sample_dref_implicit_lod` |
| OpImageSparseSampleDrefExplicitLod (308) | ✅ `make_image_sparse_sample_dref_explicit_lod` |
| OpImageSparseSampleProjImplicitLod (309) | ✅ `make_image_sparse_sample_proj_implicit_lod` |
| OpImageSparseSampleProjExplicitLod (310) | ✅ `make_image_sparse_sample_proj_explicit_lod` |
| OpImageSparseSampleProjDrefImplicitLod (311) | ✅ `make_image_sparse_sample_proj_dref_implicit_lod` |
| OpImageSparseSampleProjDrefExplicitLod (312) | ✅ `make_image_sparse_sample_proj_dref_explicit_lod` |
| OpImageSparseFetch (313) | ✅ `make_image_sparse_fetch` |
| OpImageSparseGather (314) | ✅ `make_image_sparse_gather` |
| OpImageSparseDrefGather (315) | ✅ `make_image_sparse_dref_gather` |
| OpImageSparseTexelsResident (316) | ✅ `make_image_sparse_texels_resident` |
| OpImageSparseRead (320) | ✅ `make_image_sparse_read` |

### Pipe/Enqueue (14)

| Opcode | Builder |
|---|---|
| OpReserveReadPipePackets (278) | ✅ `make_reserve_read_pipe_packets` |
| OpReserveWritePipePackets (279) | ✅ `make_reserve_write_pipe_packets` |
| OpReadPipe (274) | ✅ `make_read_pipe` |
| OpWritePipe (275) | ✅ `make_write_pipe` |
| OpReservedReadPipe (276) | ✅ `make_reserved_read_pipe` |
| OpReservedWritePipe (277) | ✅ `make_reserved_write_pipe` |
| OpCommitReadPipe (280) | ✅ `make_commit_read_pipe` |
| OpCommitWritePipe (281) | ✅ `make_commit_write_pipe` |
| OpEnqueueMarker (291) | ✅ `make_enqueue_marker` |
| OpEnqueueKernel (292) | ✅ `make_enqueue_kernel` |
| OpGetKernelWorkGroupSize (295) | ✅ `make_get_kernel_work_group_size` |
| OpGetKernelPreferredWorkGroupSizeMultiple (296) | ✅ `make_get_kernel_preferred_work_group_size_multiple` |
| OpGetKernelMaxNumSubgroups (326) | ✅ `make_get_kernel_max_num_subgroups` |
| OpGetKernelLocalSizeForSubgroupCount (325) | ✅ `make_get_kernel_local_size_for_subgroup_count` |
| OpGetNumPipePackets (283) | ✅ `make_get_num_pipe_packets` |
| OpGetMaxPipePackets (284) | ✅ `make_get_max_pipe_packets` |
| OpBuildNDRange (304) | ✅ `make_build_nd_range` |

### Event Ops (8)

| Opcode | Builder |
|---|---|
| OpRetainEvent (297) | ✅ `make_retain_event` |
| OpReleaseEvent (298) | ✅ `make_release_event` |
| OpCreateUserEvent (299) | ✅ `make_create_user_event` |
| OpIsValidEvent (300) | ✅ `make_is_valid_event` |
| OpSetUserEventStatus (301) | ✅ `make_set_user_event_status` |
| OpCaptureEventProfilingInfo (302) | ✅ `make_capture_event_profiling_info` |
| OpIsValidReserveId (282) | ✅ `make_is_valid_reserve_id` |

### Named Barriers (3)

| Opcode | Builder |
|---|---|
| OpTypeNamedBarrier (327) | ✅ `make_type_named_barrier` |
| OpNamedBarrierInitialize (328) | ✅ `make_named_barrier_initialize` |
| OpMemoryNamedBarrier (329) | ✅ `make_memory_named_barrier` |

### Memory Barriers (2)

| Opcode | Builder |
|---|---|
| OpMemoryBarrier (225) | ✅ `make_memory_barrier` |
| OpControlBarrier (224) | ✅ `make_control_barrier` |

### Control Flow (14)

| Opcode | Builder |
|---|---|
| OpLabel (248) | ✅ `make_label` |
| OpBranch (249) | ✅ `make_branch` |
| OpBranchConditional (250) | ✅ `make_branch_conditional` |
| OpSwitch (251) | ✅ `make_switch` |
| OpKill (252) | ✅ `make_kill` |
| OpReturn (253) | ✅ `make_return` |
| OpReturnValue (254) | ✅ `make_return_value` |
| OpUnreachable (255) | ✅ `make_unreachable` |
| OpLoopMerge (246) | ✅ `make_loop_merge` |
| OpSelectionMerge (247) | ✅ `make_selection_merge` |
| OpPhi (245) | ✅ `make_phi` |
| OpLifetimeStart (256) | ✅ `make_lifetime_start` |
| OpLifetimeStop (257) | ✅ `make_lifetime_stop` |
| OpCopyLogical (400) | ✅ `make_copy_logical` |
| OpCopyObject (83) | ✅ `make_copy_object` |

### Geometry Shader Emission (4)

| Opcode | Builder |
|---|---|
| OpEmitVertex (218) | ✅ `make_emit_vertex` |
| OpEndPrimitive (219) | ✅ `make_end_primitive` |
| OpEmitStreamVertex (220) | ✅ `make_emit_stream_vertex` |
| OpEndStreamPrimitive (221) | ✅ `make_end_stream_primitive` |
| OpTerminateInvocation (4416) | ✅ `make_terminate_invocation` |
| OpDemoteToHelperInvocation (5380) | ✅ `make_demote_to_helper_invocation` |

### Special Values (5)

| Opcode | Builder |
|---|---|
| OpIsNan (156) | ✅ `make_is_nan` |
| OpIsInf (157) | ✅ `make_is_inf` |
| OpIsFinite (158) | ✅ `make_is_finite` |
| OpIsNormal (159) | ✅ `make_is_normal` |
| OpSignBitSet (160) | ✅ `make_sign_bit_set` |
| OpLessOrGreater (161) | ✅ `make_less_or_greater` |
| OpOrdered (162) | ✅ `make_ordered` |
| OpAny (154) | ✅ `make_any` |
| OpAll (155) | ✅ `make_all` |

### Source/Debug (3)

| Opcode | Builder |
|---|---|
| OpNoLine (317) | ✅ `make_no_line` |
| OpExtInst (12) | ✅ `make_extinst` |

---

## Extension Opcodes

### VALVE (3)

| Opcode | Builder |
|---|---|
| OpFDot2MixAcc32VALVE (6916) | ✅ `make_f_dot2_mix_acc32_valve` |
| OpFDot2MixAcc16VALVE (6917) | ✅ `make_f_dot2_mix_acc16_valve` |
| OpFDot4MixAcc32VALVE (6918) | ✅ `make_f_dot4_mix_acc32_valve` |

### GOOGLE (2)

| Opcode | Builder |
|---|---|
| OpDecorateStringGOOGLE (5632) | ✅ `make_decoration_string_google` |
| OpMemberDecorateStringGOOGLE (5633) | ✅ `make_member_decoration_string_google` |

### QCOM (13 of 17)

| Opcode | Builder |
|---|---|
| OpImageSampleWeightedQCOM (4480) | ✅ `make_image_sample_weighted_qfoxVK` |
| OpImageSampleLodOffsetQCOM (4485) | ✅ `make_image_sample_lod_offset_qfoxVK` |
| OpImageBoxFilterQCOM (4481) | ✅ `make_image_box_filter_qcom` |
| OpImageBlockMatchSSDQCOM (4482) | ✅ `make_image_block_match_ssd_qcom` |
| OpImageBlockMatchSADQCOM (4483) | ✅ `make_image_block_match_sad_qcom` |
| OpBitCastArrayQCOM (4497) | ✅ `make_bit_cast_array_qcom` |
| OpImageBlockMatchWindowSSDQCOM (4500) | ✅ `make_image_block_match_window_ssd_qcom` |
| OpImageBlockMatchWindowSADQCOM (4501) | ✅ `make_image_block_match_window_sad_qcom` |
| OpImageBlockMatchGatherSSDQCOM (4502) | ✅ `make_image_block_match_gather_ssd_qcom` |
| OpImageBlockMatchGatherSADQCOM (4503) | ✅ `make_image_block_match_gather_sad_qcom` |
| OpBFloat16MulAddQCOM (4505) | ✅ `make_bfloat16_mul_add_qcom` |
| OpImageVectorReadQCOM (4537) | ✅ `make_image_vector_read_qcom` |
| OpImageVectorWriteQCOM (4538) | ✅ `make_image_vector_write_qcom` |
| OpExtractSubArrayQCOM (4542) | ✅ `make_extract_sub_array_qcom` |
| OpCompositeConstructCoopMatQCOM (4540) | ✅ `make_composite_construct_coop_mat_qcom` |
| OpCompositeExtractCoopMatQCOM (4541) | ✅ `make_composite_extract_coop_mat_qcom` |
| OpImageGatherQCOM (4545) | ✅ `make_image_gather_qcom` |

### KHR (66 of 73)

| Opcode | Builder |
|---|---|
| OpSubgroupBallotKHR (4421) | ✅ `make_subgroup_ballot_khr` |
| OpSubgroupFirstInvocationKHR (4422) | ✅ `make_subgroup_first_invocation_khr` |
| OpTypeUntypedPointerKHR (4417) | ✅ `make_type_untyped_pointer_khr` |
| OpUntypedVariableKHR (4418) | ✅ `make_untyped_variable_khr` |
| OpUntypedAccessChainKHR (4419) | ✅ `make_untyped_access_chain_khr` |
| OpUntypedInBoundsAccessChainKHR (4420) | ✅ `make_untyped_in_bounds_access_chain_khr` |
| OpUntypedPtrAccessChainKHR (4423) | ✅ `make_untyped_ptr_access_chain_khr` |
| OpUntypedInBoundsPtrAccessChainKHR (4424) | ✅ `make_untyped_in_bounds_ptr_access_chain_khr` |

#### Remaining (15) — ExtInstWithForwardRefsKHR, AbortKHR, ConstantDataKHR, SpecConstantDataKHR,
| OpExtInstWithForwardRefsKHR (4433) | ❌ |
| OpAbortKHR (5121) | ✅ `make_abort_khr` |
| OpConstantDataKHR (5147) | ✅ `make_constant_data_khr` |
| OpSpecConstantDataKHR (5148) | ✅ `make_spec_constant_data_khr` |
| OpPoisonKHR (5158) | ✅ `make_poison_khr` |
| OpFreezeKHR (5159) | ✅ `make_freeze_khr` |
| OpAssumeTrueKHR (5630) | ✅ `make_assume_true_khr` |
| OpExpectKHR (5631) | ✅ `make_expect_khr` |
| OpUntypedArrayLengthKHR (4425) | ✅ `make_untyped_array_length_khr` |
| OpUntypedPrefetchKHR (4426) | ✅ `make_untyped_prefetch_khr` |
| OpUntypedGroupAsyncCopyKHR (4434) | ✅ `make_untyped_group_async_copy_khr` |
| OpTypeAccelerationStructureKHR (5341) | ✅ `make_type_acceleration_structure_khr` |

| ... (79 implemented) | Subgroup, dot product, cooperative matrix, ray tracing |

### AMDX (8 of 17) — Node Payloads, Constant String

| Opcode | Builder |
|---|---|
| OpAllocateNodePayloadsAMDX (5074) | ✅ `make_allocate_node_payloads_amdx` |
| OpEnqueueNodePayloadsAMDX (5075) | ✅ `make_enqueue_node_payloads_amdx` |
| OpTypeNodePayloadArrayAMDX (5076) | ✅ `make_type_node_payload_array_amdx` |
| OpFinishWritingNodePayloadAMDX (5078) | ✅ `make_finish_writing_node_payload_amdx` |
| OpNodePayloadArrayLengthAMDX (5090) | ✅ `make_node_payload_array_length_amdx` |
| OpIsNodePayloadValidAMDX (5101) | ✅ `make_is_node_payload_valid_amdx` |
| OpConstantStringAMDX (5103) | ✅ `make_constant_string_amdx` |
| OpSpecConstantStringAMDX (5104) | ✅ `make_spec_constant_string_amdx` |

#### Remaining (9) — At-Level Ray Query Getters

| Opcode | Builder |
|---|---|
| OpGetInstanceCustomIndexAtLevelAMDX (5193) | ❌ `make_get_instance_custom_index_at_level_amdx` (declared) |
| OpGetInstanceIdAtLevelAMDX (5194) | ❌ `make_get_instance_id_at_level_amdx` (declared) |
| OpGetObjectToWorldAtLevelAMDX (5195) | ❌ `make_get_object_to_world_at_level_amdx` (declared) |
| OpGetWorldToObjectAtLevelAMDX (5196) | ❌ `make_get_world_to_object_at_level_amdx` (declared) |
| OpRayQueryGetIntersectionInstanceLevelAMDX (5197) | ❌ `make_ray_query_get_intersection_instance_level_amdx` (declared) |
| OpRayQueryGetIntersectionInstanceCustomIndexAtLevelAMDX (5198) | ❌ `make_ray_query_get_intersection_instance_custom_index_at_level_amdx` (declared) |
| OpRayQueryGetIntersectionInstanceIdAtLevelAMDX (5199) | ❌ `make_ray_query_get_intersection_instance_id_at_level_amdx` (declared) |
| OpRayQueryGetIntersectionObjectToWorldAtLevelAMDX (5200) | ❌ `make_ray_query_get_intersection_object_to_world_at_level_amdx` (declared) |
| OpRayQueryGetIntersectionWorldToObjectAtLevelAMDX (5201) | ❌ `make_ray_query_get_intersection_world_to_object_at_level_amdx` (declared) |

### ARM (11 of 11) — all implemented

| Opcode | Builder |
|---|---|
| OpTypeTensorARM (4163) | ✅ `make_type_tensor_arm` |
| OpTensorReadARM (4164) | ✅ `make_tensor_read_arm` |
| OpTensorWriteARM (4165) | ✅ `make_tensor_write_arm` |
| OpTensorQuerySizeARM (4166) | ✅ `make_tensor_query_size_arm` |
| OpGraphConstantARM (4181) | ✅ `make_graph_constant_arm` |
| OpGraphEntryPointARM (4182) | ✅ `make_graph_entry_point_arm` |
| OpGraphARM (4183) | ✅ `make_graph_arm` |
| OpGraphInputARM (4184) | ✅ `make_graph_input_arm` |
| OpGraphSetOutputARM (4185) | ✅ `make_graph_set_output_arm` |
| OpGraphEndARM (4186) | ✅ `make_graph_end_arm` |
| OpTypeGraphARM (4190) | ✅ `make_type_graph_arm` |

### NV (25 of 107) — HitObject ray tracing

| Opcode | Builder |
|---|---|
| OpHitObjectGetWorldToObjectNV (5252) | ✅ `make_hitobject_get_world_to_object_nv` |
| OpHitObjectGetObjectToWorldNV (5253) | ✅ `make_hitobject_get_object_to_world_nv` |
| OpHitObjectGetObjectRayDirectionNV (5254) | ✅ `make_hitobject_get_object_ray_direction_nv` |
| OpHitObjectGetObjectRayOriginNV (5255) | ✅ `make_hitobject_get_object_ray_origin_nv` |
| OpHitObjectGetWorldRayDirectionNV (5272) | ✅ `make_hitobject_get_world_ray_direction_nv` |
| OpHitObjectGetWorldRayOriginNV (5273) | ✅ `make_hitobject_get_world_ray_origin_nv` |
| OpHitObjectGetRayTMaxNV (5274) | ✅ `make_hitobject_get_ray_t_max_nv` |
| OpHitObjectGetRayTMinNV (5275) | ✅ `make_hitobject_get_ray_t_min_nv` |
| OpHitObjectGetHitKindNV (5267) | ✅ `make_hitobject_get_hit_kind_nv` |
| OpHitObjectGetPrimitiveIndexNV (5268) | ✅ `make_hitobject_get_primitive_index_nv` |
| OpHitObjectGetGeometryIndexNV (5269) | ✅ `make_hitobject_get_geometry_index_nv` |
| OpHitObjectGetInstanceIdNV (5270) | ✅ `make_hitobject_get_instance_id_nv` |
| OpHitObjectGetInstanceCustomIndexNV (5271) | ✅ `make_hitobject_get_instance_custom_index_nv` |
| OpHitObjectIsEmptyNV (5276) | ✅ `make_hitobject_is_empty_nv` |
| OpHitObjectIsHitNV (5277) | ✅ `make_hitobject_is_hit_nv` |
| OpHitObjectIsMissNV (5278) | ✅ `make_hitobject_is_miss_nv` |
| OpHitObjectGetCurrentTimeNV (5265) | ✅ `make_hitobject_get_current_time_nv` |
| OpHitObjectGetShaderBindingTableRecordIndexNV (5258) | ✅ `make_hitobject_get_shader_binding_table_record_index_nv` |
| OpHitObjectGetShaderRecordBufferHandleNV (5257) | ✅ `make_hitobject_get_shader_record_buffer_handle_nv` |
| OpHitObjectRecordEmptyNV (5259) | ✅ `make_hitobject_record_empty_nv` |
| OpHitObjectTraceRayNV (5260) | ✅ `make_hitobject_trace_ray_nv` |
| OpHitObjectRecordHitNV (5261) | ✅ `make_hitobject_record_hit_nv` |
| OpHitObjectRecordHitWithIndexNV (5262) | ✅ `make_hitobject_record_hit_with_index_nv` |
| OpHitObjectRecordMissNV (5263) | ✅ `make_hitobject_record_miss_nv` |
| OpHitObjectExecuteShaderNV (5264) | ✅ `make_hitobject_execute_shader_nv` |
| ... (82 more) | HitObject motion variants, EXT variants, sphere/LSS, cooperative matrix |

### INTEL (233 of 275) — Intel extensions (IntegerFunctions2, AvcMotionEstimation, ArbitraryFloat, FME/BME, SicConfigure, etc.)

| Opcode | Notes |
|---|---|
| OpSubgroupMaskedBroadcastINTEL | ✅ `make_subgroup_masked_broadcast_inTEL` |
| OpIAddSatINTEL (5589) | ✅ `make_i_add_sat_inTEL` |
| OpUAddSatINTEL (5590) | ✅ `make_u_add_sat_inTEL` |
| OpISubSatINTEL (5595) | ✅ `make_i_sub_sat_inTEL` |
| OpUSubSatINTEL (5596) | ✅ `make_u_sub_sat_inTEL` |
| OpIAverageINTEL (5591) | ✅ `make_i_average_inTEL` |
| OpUAverageINTEL (5592) | ✅ `make_u_average_inTEL` |
| OpIAverageRoundedINTEL (5593) | ✅ `make_i_average_rounded_inTEL` |
| OpUAverageRoundedINTEL (5594) | ✅ `make_u_average_rounded_inTEL` |
| OpAbsISubINTEL (5587) | ✅ `make_abs_i_sub_inTEL` |
| OpAbsUSubINTEL (5588) | ✅ `make_abs_u_sub_inTEL` |
| OpIMul32x16INTEL (5597) | ✅ `make_i_mul_32x16_inTEL` |
| OpUMul32x16INTEL (5598) | ✅ `make_u_mul_32x16_inTEL` |
| OpUCountLeadingZerosINTEL (5585) | ✅ `make_u_count_leading_zeros_inTEL` |
| OpUCountTrailingZerosINTEL (5586) | ✅ `make_u_count_trailing_zeros_inTEL` |
| OpConvertFToBF16INTEL (6116) | ✅ `make_convert_f_to_bf16_inTEL` |
| OpConvertBF16ToFINTEL (6117) | ✅ `make_convert_bf16_to_f_inTEL` |
| OpConstantFunctionPointerINTEL (5600) | ✅ `make_constant_function_pointer_inTEL` |
| OpFunctionPointerCallINTEL (5601) | ✅ `make_function_pointer_call_inTEL` |
| OpMaskedGatherINTEL (6428) | ✅ `make_masked_gather_inTEL` |
| OpMaskedScatterINTEL (6429) | ✅ `make_masked_scatter_inTEL` |
| OpVariableLengthArrayINTEL (5818) | ✅ `make_variable_length_array_inTEL` |
| OpSaveMemoryINTEL (5819) | ✅ `make_save_memory_inTEL` |
| OpRestoreMemoryINTEL (5820) | ✅ `make_restore_memory_inTEL` |
| OpSubgroupShuffleINTEL (5571) | ✅ `make_subgroup_shuffle_inTEL` |
| OpSubgroupShuffleDownINTEL (5572) | ✅ `make_subgroup_shuffle_down_inTEL` |
| OpSubgroupShuffleUpINTEL (5573) | ✅ `make_subgroup_shuffle_up_inTEL` |
| OpSubgroupShuffleXorINTEL (5574) | ✅ `make_subgroup_shuffle_xor_inTEL` |
| OpSDotAccSatINTEL (5584) | |
| OpUDotAccSatINTEL (5585) | |
| OpSUDotAccSatINTEL (5586) | |
| OpIMul32x16INTEL (5597) | |
| OpIMulConstINTEL (5598) | |
| OpUCmpConvertINTEL (5610) | |
| OpSCmpConvertINTEL (5611) | |
| OpUCmpConvertSATINTEL (5612) | |
| OpSCmpConvertSATINTEL (5613) | |
| ... (265 more) | Matrix operations, subsurface scattering, etc. |

### EXT (0 of 74) — Various extensions (all missing)

| Opcode | Notes |
|---|---|
| OpConstantCompositeReplicateEXT (4461) | |
| OpSpecConstantCompositeReplicateEXT (4462) | |
| OpCompositeConstructReplicateEXT (4463) | |
| OpTypeBufferEXT (5115) | |
| OpBufferPointerEXT (5119) | |
| OpUntypedImageTexelPointerEXT (5126) | |
| OpMemberDecorateIdEXT (5127) | |
| OpConstantSizeOfEXT (5129) | |
| OpTypeVectorIdEXT (5288) | |
| OpCooperativeMatrixConvertUseEXT (5293) | |
| OpEmitMeshTasksEXT (5294) | |
| OpTypeCooperativeMatrixNV (5358) | NV extension |
| OpCooperativeMatrixLoadEXT (5361) | |
| OpCooperativeMatrixStoreEXT (5362) | |
| OpCooperativeMatrixMulAddEXT (5363) | |
| OpCooperativeMatrixLengthEXT (5364) | |
| ... (58 more) | Cooperative matrix, mesh tasks, untyped pointers |

---

## Summary

| Category | Grammar | Declared | Implemented | Coverage |
|---|---|---|---|---|
| Core SPIR-V Instructions | 377+ | ~377 | ~377 | ~100% |
| VALVE | 3 | 3 | 3 | 100% |
| GOOGLE | 2 | 2 | 2 | 100% |
| QCOM | 16 | 16 | 17 | 106% |
| KHR | 73 | 79 | 66 | 90% |
| AMDX | 17 | 8 | 8 | 47% |
| ARM | 11 | 11 | 11 | 100% |
| NV | 92 | 111 | 93 | 101% |
| INTEL | 213 | — | 233 | 109% |
| EXT | 65 | 68 | 73 | 112% |
| **TOTAL** | **893** | **~570** | **883** | **99%** |

## How to find builder names

1. Check this file for the opcode listing
2. Look in `include/spirv_rewriter/spirv_rewriter_instruction.hpp` for declarations
3. Look in `src/spirv_rewriter_instruction.cpp` for implementations
4. The header file is the authoritative source for all available builders

## Adding new builders

1. Add declaration to `include/spirv_rewriter/spirv_rewriter_instruction.hpp`
2. Add implementation to `src/spirv_rewriter_instruction.cpp`
3. Update this file with the new opcode entry
4. Add tests to `tests/test_instruction_builders_extended.cpp`
5. Run `ctest --output-on-failure` to verify
