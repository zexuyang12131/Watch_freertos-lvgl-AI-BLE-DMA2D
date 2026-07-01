/**
  ******************************************************************************
  * @file    health_data_params.c
  * @author  AST Embedded Analytics Research Platform
  * @date    2026-06-24T15:21:24+0800
  * @brief   AI Tool Automatic Code Generator for Embedded NN computing
  ******************************************************************************
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  ******************************************************************************
  */

#include "health_data_params.h"


/**  Activations Section  ****************************************************/
ai_handle g_health_activations_table[1 + 2] = {
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
  AI_HANDLE_PTR(NULL),
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
};




/**  Weights Section  ********************************************************/
AI_ALIGNED(32)
const ai_u64 s_health_weights_array_u64[503] = {
  0x3ec76ed33eb86d6fU, 0x3e9b3f96becd1f39U, 0x3f1205543e918c5aU, 0xbbe52fe0beaaf8b9U,
  0x3e1257be3e88e502U, 0x3e45fc3fbde155bbU, 0xbf1682523e7534c7U, 0xbd8851f8be85c3ccU,
  0x3ba6d2c0bed9636dU, 0xbebae88b3e58233cU, 0x3dc1f142bea73710U, 0xbeba927bbe55fff0U,
  0xbe9181aabed9fb1bU, 0x3e417dad3ea0f155U, 0xbe8512bcbe54e9d1U, 0x3d32ddf8bec8bf02U,
  0x3d048908bec4a6d8U, 0x3e9d91a9bdb50cecU, 0x3edebaacbde17c78U, 0xbe3d02bd3e9730aaU,
  0x3dc4a7ecbe7d820bU, 0x3eb90dad3d1f1bd5U, 0xbd56275fbe4dc520U, 0xbe071ca13db122abU,
  0x3ebb8e373f007b78U, 0xbe154589be86125cU, 0xbe92afe4bee81da7U, 0x3e2b4bef3e9a39c9U,
  0xbebd01503e013382U, 0x3eac121f3eabffe7U, 0xbda8aa703d3f4858U, 0xbd4f54ffbeb1baa9U,
  0xbc9b852e3d8f61deU, 0x3f016b043ea12a6eU, 0xbe97aa55be9790deU, 0xbe6589a23d7365ddU,
  0xbe7d8c90be659045U, 0x3d110b683e8de97cU, 0xba7c08003e95df6bU, 0xbedd231ebd6f36a0U,
  0xbd2a28583e92daceU, 0xbe2fbfc2be25d8c2U, 0xbe194d1fbd0d2b1aU, 0xbed85ea0be6ac8d1U,
  0x3e70d279bed14df1U, 0xbe83a6f7bd2d60a3U, 0xbd4223193ec74c44U, 0xbc52ad953db983e6U,
  0xbe8ad6c5beb535c4U, 0x3e859ea23eeb1c55U, 0x3e03dd953d0be299U, 0xbe755752bf0a70ceU,
  0x3e345ddc3d46c947U, 0xbf2a6256beb9b475U, 0x3e5d306dbe705074U, 0xbe7486eebc192fb7U,
  0x3e803c003ce84507U, 0xbea400f9bf49e859U, 0x3e81ead3beabd66aU, 0xbe9f4f1d3cf51642U,
  0xbdd819cc3e0e1f34U, 0xbe1dbd9cbeb4b7d5U, 0x3d404880be2b185eU, 0x3e1014bbbe15feedU,
  0x3e001e953e2ce556U, 0x3e33711cbea1563bU, 0xbeaf0a363dff8dbfU, 0x3d0c9d88beb380a8U,
  0x3e66c68cbcdb19e0U, 0xbe55a7f5bd97af24U, 0x3d4f7eadbf028578U, 0x3d090e0d3e085ea3U,
  0x3e455d63beb12bafU, 0xbefc59eb3e9e8364U, 0xbe16a2343d6bdad1U, 0xbe4ef688bcd625b1U,
  0xbd580c1d3edc3077U, 0x3ea119f83eb88d15U, 0xbe8ba33cbd838528U, 0xbe823f91be4d219dU,
  0x3e4bd97ebeaee05eU, 0xbf05f577bd3a3ee6U, 0xbe8edd10bf403bbcU, 0x3d326a97be6b2641U,
  0x3e2dab023b009f96U, 0x3ca4423d00000000U, 0x3da656bf00000000U, 0xba2d8218be3c5cebU,
  0x3d1fd420bd7e8498U, 0xbd72cb61U, 0x3e05de473d255931U, 0x3dd6e7e7bccc290eU,
  0xbe0f995fU, 0xbca821bdU, 0xbda10b98bdf2faf5U, 0x3e4d975e3bdc5e9aU,
  0xc0b09906bf039725U, 0xc054107541887b20U, 0x3f4086b641995b08U, 0xc01c2c9d40f85483U,
  0x40ea10a5bf7e1b5aU, 0xbf5b05b53ebe5591U, 0xbde8ec78c197a8d3U, 0xc1375bc040ca846aU,
  0x41603717bff8617fU, 0x3fe770943fea8473U, 0x4118a38f417a8356U, 0x3fbb5b48c16c11d0U,
  0xbfbe690bc011e992U, 0xc04b2aaabf1f514fU, 0x4019e1993f806bb8U, 0xbfd66c85c01a9978U,
  0xc0a48109c0bae3d9U, 0x40ca2a7e3d3283ceU, 0xc0974ee941349d57U, 0x40ea71723e4ef589U,
  0x3e133bb03fd98187U, 0xc1363725bf88fd52U, 0xc125091d40e530ddU, 0x418e592140f75f6aU,
  0xbe6b6c95c003047aU, 0x40337de2bebc95daU, 0x3f94aacac10263eaU, 0x3faeaf81c050e5e1U,
  0xc1ac3367bf28b9feU, 0x410f13b540dc2471U, 0x4115f994411061c1U, 0x409a64e0bfb88412U,
  0x41206150bf5cbf00U, 0xc114efb03f094c2dU, 0x40b4d467c093fe40U, 0xbfb5023bc1b0eccfU,
  0xbf995e87c100b329U, 0xc0b8296fc05fdfccU, 0x4025ab74402b1bc6U, 0xc0b9e839c03ed1c5U,
  0x417bd56c40d01e18U, 0x418d7a15c08d15eaU, 0x420470d1c17f1402U, 0xc06e2fd040506c37U,
  0x40cbacc9bfdf6040U, 0xc1666dc1bfb11107U, 0xc0113ed2401b499cU, 0xc000109d41306bd2U,
  0xc0648991c0a9fce6U, 0xc0fdb96f40ca5d8fU, 0x4101651b418eefffU, 0xc0c2fe3a402cf8c5U,
  0x40f3fdc241233aa7U, 0x4052512cc090b03aU, 0x410adea93f28a30cU, 0xc1062da040f883b2U,
  0x41213e3ec113146fU, 0xc0ef38afbe926024U, 0xc0a9a570404fe7dbU, 0x414dd7edc193d2ccU,
  0xc0a293a4c0574842U, 0xc0c04fb9419541c5U, 0x40e1bc8d40b1d8abU, 0xc033dcff4026b063U,
  0x4095420240d65a76U, 0x41909f6fbfe34c52U, 0x412112c940c8a50bU, 0xc115fc4d4014a3b1U,
  0x41aa3ad8c16bdb95U, 0xc159f80cbf202c24U, 0xc007e6ea40941d6aU, 0x4075f03dc0d8c79bU,
  0x4065d1493fbb89f5U, 0xbfcfca51c08eb574U, 0xbf603dfb40f33643U, 0x3f2b38a8bef875f4U,
  0x4229876e40d7a55fU, 0x4072eca13fc860eaU, 0xc0a8d491c140edacU, 0xc09f79a14030fd5dU,
  0xc0c9058b4069a314U, 0xc0eccada3eb1ae4fU, 0xc11646d2c05aa9dbU, 0x409ce00740f57c46U,
  0x3f54299ebec8a6a1U, 0x3f7af7a13f1a339dU, 0xbec93e2741146093U, 0x3f8adcef40975cbbU,
  0xc1244de7c0a7cf87U, 0x40a5e5ab40f225ddU, 0x3ff57e013f2420efU, 0x40fceacdc0c94484U,
  0xc1304ed8c00a7166U, 0xbf6a60a13eed56bcU, 0xc0d690ac3fc7fe4aU, 0x412ddb643f60e198U,
  0x402d8002bfffe018U, 0xc077b1ae410603e9U, 0x3fbb9c4740a0eed8U, 0xc0159ff6c0f84a57U,
  0xc12f17173febf326U, 0xbfcc402f4070d671U, 0x41a0c194400d0d61U, 0xc159e69ac0403213U,
  0x409b0ff6c05f5639U, 0xc16b1cc3bf41fafdU, 0x4116797cbfd6e3b7U, 0xc09be44ec00f6deaU,
  0x3f794251c016938cU, 0xbfa754f24170dc41U, 0x4000b0624191b267U, 0xbfc3c0b73f7f5ceaU,
  0xc194a3c741217021U, 0x417cf88ac01a4b73U, 0x4136098cc1190bbbU, 0xc15afff3409c86d1U,
  0x415bdf34c069fabbU, 0xc1aa0a1bbe8e9503U, 0xc133db45c105e8f1U, 0xc1890d63bf017100U,
  0xbfb30621c0751c06U, 0x3fdb4aebc0da3009U, 0x3f2d2f72c0ba7a14U, 0xc0194697bf19e535U,
  0xc14d0ada4146253aU, 0xc0a74de7400fb02eU, 0x411c52a6c0081e45U, 0x412990033fb139bfU,
  0xc11c887240f34992U, 0x40b4c00abf90fb2eU, 0xc08d95d5c08c87cdU, 0x41b3be33418a90bdU,
  0xc03fdc77c0a29ea7U, 0x3ecdb3d9416bf461U, 0x407cbda6414a05f2U, 0xc0197fa7bfc97d6dU,
  0xc120385d418ec9fbU, 0x4198b7e53d2d2b1fU, 0x40103ac5410dd208U, 0x40b9db4dbed86546U,
  0x4177fda2408a318aU, 0xc10e02e03e2c5967U, 0x40d3120941304688U, 0x413e6f53c124aabfU,
  0xbf7541ec40819c65U, 0x405a5036c072c356U, 0x3fb6976cc0d98142U, 0x40380ddec0d1ce2eU,
  0xc10f8a8ac11d58f7U, 0xc0cd30f7400e315aU, 0xc155b0c1c072dd4eU, 0xc162628cc05bbaafU,
  0x4091101040080dd1U, 0xc120e43fbf83802fU, 0x410257eb407073beU, 0xc1b31bfb3fbc7046U,
  0xc0add6a340db6d1dU, 0x404666454096ffd9U, 0x4018edd140ba64d3U, 0xbf1058ad4036897dU,
  0xc1ac8fed40d8f0dfU, 0xc0d316fdbf75d212U, 0xc15e343ac14b6b1cU, 0xbf4cdd99bef07dd7U,
  0x40a1890e40fbd7c7U, 0xc15f6cd13f9a6630U, 0xc00ee6b43fae0ec7U, 0x414c69b640feee0dU,
  0xc0f91786bfba726fU, 0x40903d9dbe5d0911U, 0x3fde57a1c143dd77U, 0xbfdae48d4101403dU,
  0xc1d1ac65c133f2ffU, 0xc144e63d4014f6cdU, 0x411cff2141328f53U, 0x417e8f73bea43deeU,
  0xc02a0792c02d9e32U, 0x4110f34fc011a4b4U, 0xc10f3a46bf1be9d6U, 0x407caeedc089126fU,
  0x4058f02c40206365U, 0xbe93fbe8bfe00726U, 0xc08dd8d0c06fd400U, 0xbf9cde3a3facb7d4U,
  0x41957e05c0fc3d5fU, 0x3f15d60c40999904U, 0x41027a5bc09b6021U, 0x41518c1ec0c1ae82U,
  0xc1050d79c0c5cb57U, 0x410f6ce6c002e632U, 0xc065f422bf1b2673U, 0x40e4ab9fc12430e8U,
  0x401b2f1bbfe583feU, 0x40d4da9b3fbe9b0cU, 0x4072a3be408772f1U, 0x3e132252bfd88d53U,
  0x4058929e4042f88eU, 0x406c3baf402ba313U, 0xc07e70f1bfa67166U, 0xbf526b0e3fb87917U,
  0xbeb5bc68be9d5f6aU, 0x3e216b7abe1fc1c1U, 0xbe9fa657bee93c8aU, 0xbda1fd72bd6cce4dU,
  0xbee2a1babed18cc2U, 0x3e497b1ebdc08ebdU, 0x3ea217fc3f1017c0U, 0xbefd1fd6be7be5bcU,
  0x3eb4eb513e41ab56U, 0xbee1b975bd92608fU, 0xbe57f8aebeb413b8U, 0x3e330c54bded7188U,
  0xbe9e3bc2beb28f66U, 0x3d3b8a90bef69802U, 0xbd8f6c12bc82527dU, 0xbdb52f333e0275c5U,
  0x3e90d00f3e45987bU, 0xbecb43d33f05c49fU, 0xbe4327e5be6d256dU, 0x3de68a403dd1ce67U,
  0xbf15d99ebd745c5eU, 0x3dd30f233cf69665U, 0x3e8275563e99dd30U, 0xbc8cd2563ea147b0U,
  0xbdcf916abb8ca78bU, 0xbe4bea38bea079dcU, 0xbdfc82efbeb1319fU, 0xbe6103aabeac246aU,
  0xbe8f3da7be74b785U, 0x3e3fab0f3f1f6747U, 0xbe12729e3dfb616eU, 0x3eac9d5ebd4dab0cU,
  0xbdc912283f0aebaaU, 0x3cec59ba3d8d23b8U, 0xbd175c25be30147cU, 0xbe2cd786bc65db2cU,
  0xbef3f3493e7de40dU, 0x3c4dcb46bcebcecbU, 0x3ca442e23e893c82U, 0xbeae55e1be68015eU,
  0xbe1c1d20be8c1069U, 0xbdf0de80bb4c0191U, 0xbea3a70bbeeb758bU, 0x3df43a5fbdcb019fU,
  0xbf1d97433e494827U, 0x3e7428043e9e26c8U, 0xbeabe0443e0947b0U, 0xbd951072bea2cf10U,
  0x3e227d2abc7c9861U, 0xbf05baf93e92bceaU, 0x3e7f4c0d3df257d3U, 0x3ca482b3bdf29dceU,
  0xbd6fa330bde29c01U, 0x3e8c40eabde3720bU, 0xbd817a253d065628U, 0xbe87546f3e86ff2cU,
  0x3d6a867abe0026ccU, 0x3e1fcda0be9547a2U, 0x3d88718e3ddca355U, 0x3ded9fc8beca994aU,
  0x3e8debebbd858a64U, 0xbb9addbbbf107d2eU, 0x3cc422e7beb66f32U, 0xbe96ea89bec0947aU,
  0x3d871026bda7281cU, 0x3ce62f703de85030U, 0x3eb18f773ec0ed1dU, 0x3eafaba33e0046d3U,
  0xbeed478f3de37be4U, 0xbe34316bbebe34cbU, 0xbe8a93713ea1a68fU, 0x3f0ebd683e8e68e7U,
  0x3f5d6f6e3eb1f1f3U, 0xbf0304623e8bebe1U, 0x3e91593c3e997c7bU, 0x3d163b043f153992U,
  0xbe7818c0be58dd2bU, 0x3e8007ce3db60adcU, 0x3e18b8813e986325U, 0xbdd4713a3edc6671U,
  0x3f224a12beaef40fU, 0xbee32b47bf50ae76U, 0xbe2baeaabebb2e55U, 0xbf5a1786bee03bceU,
  0xbf3150ecbe36aaa1U, 0xbee23ff7bf45f6fdU, 0x3e4ca8273e801e36U, 0xbe36871f3ecfa216U,
  0x3e7153bcbe01ccb0U, 0x3eb0a03dbc3f2414U, 0x3ea70669be1c32e5U, 0xbf1873eb3f508376U,
  0x3ebc1c0abe60b2c5U, 0xbf286634bbf1a915U, 0x3efea5a83e2c05d4U, 0xbee270d5bece3394U,
  0xbdc92ce2bf387705U, 0x3d91eaafbe91e46bU, 0x3e46820c3eef9088U, 0x3d8722463ecb22ddU,
  0x3f110e79bef07716U, 0x3d5a7ee73f5e9fd0U, 0x3e8ad873be99bd3bU, 0xbe80f6b43d2ad84cU,
  0x3f155cfdbe95d61aU, 0xbdd4273fbe071f5bU, 0x3e7252febe198261U, 0xbe05f6f83e87fec1U,
  0xbcf5a13abe9bde35U, 0xbec1c1f53e6f88ddU, 0x3f2737793e83e945U, 0xbefd36943d65e656U,
  0x3f2f8a22bba9dd47U, 0x3e3f0d96be0b82ebU, 0x3f39ffa43e87d3d0U, 0xbf15711b3f79758aU,
  0x3d0bdc8ebe9b6aa8U, 0xbf3742acbdaf7084U, 0x3eb50a043eade4f4U, 0xbe28368f3dc16d57U,
  0xbec1e5b8bec15caaU, 0x3f16f80e3e0494ffU, 0xbe61fd7abedd78f9U, 0xbe85843abe298564U,
  0x3eca70963e0ca3c5U, 0xbdcc55b7bd76e8b3U, 0x3e9fbfac3ea6c70fU, 0x3f465aae3e526311U,
  0xbeb126493d8d42d6U, 0xbe15bd81be7b28ebU, 0xbdc896d0bf18e36fU, 0x3f354d173dd50ea6U,
  0xbf0f4c823f03dc6fU, 0xbe34d04c3e6c440cU, 0x3e23f9c2bf0933a8U, 0xbe7310073e8a0192U,
  0x3f59aee53f22df91U, 0xbe65c0183f399695U, 0x3f79c660be521f56U, 0x3ec767af3eca1ba4U,
  0xbe9f341bbe10ee77U, 0x3dcc0f4e3ec0c52fU, 0x3c1e4ef23b77e3d2U, 0xbec5894f3ee671adU,
  0x3e85c692bdbb651eU, 0x3eb970603f21b465U, 0xbf150981beb72b3dU, 0xbe5bdab8bead3bc9U,
  0xbead228a3ec6aee3U, 0x3ee31b8abeaea0b9U, 0xbec163743ee9545eU, 0x3efc48433e939921U,
  0xbe6df003bd9cd04cU, 0x3e853523bda79f26U, 0x3e80f2bd3f6bdf2aU, 0xbcbbbcc63e97f25aU,
  0x3f8a226bbd9e5f11U, 0xbd198e363f3b8f3aU, 0x3d2154693eb2975aU, 0xbe05fff93d2d6262U,
  0x3e966f29be17f986U, 0xbef83305be9dae71U, 0x3efc81d93f2ad391U, 0x3e9cdaa93e8c5b27U,
  0x3f039f163dcb0abcU, 0xbe5e8d863f198c3aU, 0xbf8af07a3d9a60deU, 0xbe79f11cbf735ae0U,
  0x3e43ae773e8c872cU, 0x3eaf16693c1313d5U, 0x3f117f2e3e886302U, 0xbe9949323eb314d2U,
  0x3eb250ed3ebbf282U, 0x3ea5b48ebed04319U, 0xbdfc0f2d3e993836U, 0xbf4f7190bf6edea7U,
  0xbe46d711bcb913afU, 0x3ea4022bbf0a8b89U, 0x3e8912883f84b3b4U, 0xbe92b3f13ef265c3U,
  0xbf10ea87be66af90U, 0x3ec97262bf6f07d2U, 0x3e3b390fbe8acc62U, 0x3f4f2b36be37fdfaU,
  0xbeddb845be343af8U, 0xbd0db0f13ec20117U, 0xbf8cbdd2bf3da955U, 0xbe3f3c22bc77fa9fU,
  0xbf89aee8bf58d727U, 0x3e2b0bf0bf2e685dU, 0xbf0d7ee93f38a525U, 0xbf87b846be4b6cd3U,
  0x3e4de10f3efba5baU, 0xbef9eb553f528316U, 0x3e425253bf810141U, 0x3ed1d338be14af7bU,
  0x3cafb3a8be082cbaU, 0xbf399e593f30af0bU, 0xbe9cce91bf7a4affU, 0xbf7742fdbe49ae43U,
  0xbfcf807b3e8276e1U, 0x3f29c2e6bf3c4074U, 0xbec395aebe7f0f28U, 0x3e44d50b3e9bf5f7U,
  0x3e6228883d62c829U, 0xbd2ffd79bda9fbbaU, 0xbec048cabe8a78a6U,
};


ai_handle g_health_weights_table[1 + 2] = {
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
  AI_HANDLE_PTR(s_health_weights_array_u64),
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
};

