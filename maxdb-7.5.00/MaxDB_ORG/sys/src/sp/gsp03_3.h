
/* some common prolog for every module
 */

#ifndef GSP03_3_H
#define GSP03_3_H


/******************************************
 *            I N C L U D E S             *
 ******************************************/


#ifndef GSP00_2_H
#include "gsp00_2.h"
#endif

#ifndef GSP00_H
#include "gsp00.h"
#endif

#ifndef GGG00_H
#include "ggg00.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define csp3_bd_msg                         53000
#define csp3_sysdev_missing                 53001
#define csp3_missing_archive_log            53002
#define csp3_archive_log_not_allowed        53003
#define csp3_fill1                          53004
#define csp3_maxdatadevs_too_small          53005
#define csp3_maxarchivelogs_too_small       53006
#define csp3_illegal_datadev_sizes          53007
#define csp3_illegal_devtype                53008
#define csp3_fill2                          53009
#define csp3_io_error                       53010
#define csp3_2io_error                      53011
#define csp3_asynio_error                   53012
#define csp3_attach_error                   53013
#define csp3_mirrored_dev_not_supported      53014
#define csp3_fill3                          53015
#define csp3_devname_msg                    53016
#define csp3_dev_msg                        53017
#define csp3_free_pno_check                 53018
#define csp3_verify_check                   53019
#define csp3_bd_save_check                  53020
#define csp3_bad_file                       53021
#define csp3_check_file                     53022
#define csp3_file_repaired                  53023
#define csp3_fast_merge_failed              53024
#define csp3_b10_pages_used                 53025
#define csp3_conv_restart_duplicate         53030
#define csp3_conv_nil_cbptr                 53031
#define csp3_conv_check                     53032
#define csp3_conv_pid_queue_empty           53033
#define csp3_conv_pno_found                 53034
#define csp3_repl_conv_pno_not_found        53035
#define csp3_use_conv_pno_not_found         53036
#define csp3_conv_lru1_check                53037
#define csp3_conv_lru2_check                53038
#define csp3_eval                           53039
#define csp3_cache_datawri                  53040
#define csp3_b12check_1                     53041
#define csp3_b12check_2                     53042
#define csp3_b12data_1                      53043
#define csp3_b12data_2                      53044
#define csp3_b15x1_allocate                 53048
#define csp3_b16_fill1                      53049
#define csp3_b75x1_invalid_region_cnt       53050
#define csp3_b75x1_illegal_index_lock       53051
#define csp3_b75x1_lockstate_mismatch       53052
#define csp3_b75c1_illegal_call             53053
#define csp3_b76c1_no_lockrequest           53054
#define csp3_b76c2_no_lockrequest           53055
#define csp3_b76c1_invalid_resume_cnt       53056
#define csp3_b76c2_invalid_resume_cnt       53057
#define csp3_b76x1_request_overflow         53058
#define csp3_b76x1_lockentry_not_found      53059
#define csp3_b76_fill1                      53060
#define csp3_b77c1_illegal_pointer          53061
#define csp3_b77c2_illegal_pointer          53062
#define csp3_b77x1_lock_overflow            53063
#define csp3_b77x1_check                    53064
#define csp3_b77x1_index_occupied           53065
#define csp3_b77x1_pid_found                53066
#define csp3_b77x1_second_lock              53067
#define csp3_b77x1_lockentry_not_found      53068
#define csp3_b77x2_lockentry_not_found      53069
#define csp3_b20_prepare_savepoint          53070
#define csp3_b20_savepoint_completed        53071
#define csp3_b20_io_bound_percent           53072
#define csp3_b20_io_max_elems               53073
#define csp3_b20_copy_overflow              53074
#define csp3_b20_cache_overflow_1           53075
#define csp3_b20_lru_overflow_1             53076
#define csp3_b20_lru_overflow_2             53077
#define csp3_b20_fill1                      53078
#define csp3_b20_copy_cb                    53079
#define csp3_b20_copy_no_not_zero           53080
#define csp3_b20x1_copy_no_not_zero         53082
#define csp3_b20x1_invalid_io_state         53084
#define csp3_b20x1_illegal_page_no          53085
#define csp3_b20x1_invalid_region_cnt       53086
#define csp3_b20x2_invalid_region_cnt       53087
#define csp3_b20x1_pno_found                53088
#define csp3_b20x1_pno_not_found            53089
#define csp3_b20x2_pno_not_found            53090
#define csp3_b20x3_pno_not_found            53091
#define csp3_b20x4_pno_not_found            53092
#define csp3_b20x5_pno_not_found            53093
#define csp3_b20x6_pno_not_found            53094
#define csp3_b20x7_pno_not_found            53095
#define csp3_b20x1_check_lru                53097
#define csp3_b20x2_check_lru                53098
#define csp3_b20x1_check_io_cnt             53099
    /**/
#define csp3_b20x1_check                    53101
#define csp3_b20x2_check                    53102
#define csp3_b20x3_check                    53103
#define csp3_b20x4_check                    53104
#define csp3_b20x1_nil_cbptr                53110
#define csp3_b20x2_nil_cbptr                53111
#define csp3_b20x3_nil_cbptr                53112
#define csp3_b20x4_nil_cbptr                53113
#define csp3_b20x5_nil_cbptr                53114
#define csp3_b20x6_nil_cbptr                53115
#define csp3_b20x7_nil_cbptr                53116
#define csp3_b20x8_nil_cbptr                53117
#define csp3_b20x1_buffer_to_small          53118
#define csp3_b20x1_pid_queue_not_empty      53120
#define csp3_b20x1_pid_queue_empty          53122
#define csp3_b20x2_pid_queue_empty          53123
#define csp3_b20x3_pid_queue_empty          53124
#define csp3_b20x4_pid_queue_empty          53125
#define csp3_b20x5_pid_queue_empty          53126
#define csp3_b20x6_pid_queue_empty          53127
#define csp3_b20x7_pid_queue_empty          53128
#define csp3_b20x8_pid_queue_empty          53129
#define csp3_b20x1_illegal_request          53130
#define csp3_b20x2_illegal_request          53131
#define csp3_b20x3_illegal_request          53132
#define csp3_b20x4_illegal_request          53133
#define csp3_b20x1_usage_is_zero            53135
#define csp3_b20x2_usage_is_zero            53136
#define csp3_b20x3_usage_is_zero            53137
#define csp3_b20_fill2                      53148
#define csp3_b20_fill3                      53149
#define csp3_b21x1_pno_not_found            53150
#define csp3_b21x2_pno_not_found            53151
#define csp3_b21x3_pno_not_found            53152
#define csp3_b21x1_pno_found                53155
#define csp3_b21x1_usage_is_zero            53157
#define csp3_b21x1_check_cache              53158
#define csp3_b21x1_check_lru                53159
#define csp3_b21x2_check_lru                53160
#define csp3_b21x1_illegal_page_no          53161
#define csp3_b21_fill1                      53169
#define csp3_data_full                      53170
#define csp3_b15x1_illegal_fbm_access       53171
#define csp3_b01_1_illegal_mess_type        53172
#define csp3_b01_1_invalid_filetype         53173
#define csp3_b01_2_invalid_filetype         53174
#define csp3_b01_3_invalid_filetype         53175
#define csp3_b01_bad_index_cnt              53176
#define csp3_b51x1_invalid_separator        53185
#define csp3_b51x2_invalid_separator        53186
#define csp3_b53x1_invalid_separator        53187
#define csp3_b53x2_invalid_separator        53188
#define csp3_bd30_1_bad_file                53189
#define csp3_bd30_2_bad_file                53190
#define csp3_bd30_reset_bad_file            53192
    /**/
#define csp3_b54x1_invalid_indexorder       53200
#define csp3_b72x1_sfile_statistic          53201
#define csp3_b72x1_pleaf_statistic          53202
#define csp3_b72x2_pleaf_statistic          53203
#define csp3_b53_1_invalid_invseparator      53204
#define csp3_b53_2_invalid_invseparator      53205
#define csp3_b53_3_invalid_invseparator      53206
#define csp3_b53_4_invalid_invseparator      53208
#define csp3_b54_1_invalid_indexorder       53209
#define csp3_b41_1_invalid_invlist          53210
#define csp3_b41_2_invalid_invlist          53211
#define csp3_b41_3_invalid_invlist          53212
#define csp3_b17_1_reset_read_only          53213
#define csp3_b30_1_set_read_only            53214
#define csp3_bd46_imerge_intersect          53215
#define csp3_bd46_merge                     53216
#define csp3_b41_next_in_invlist            53217
#define csp3_b41_prev_in_invlist            53218
#define csp3_b40_nsearch_next_invlist       53219
#define csp3_bd40_search_prev_invlist       53220
#define csp3_b75x1_counter_mismatch         53221
#define csp3_b41_rnext_reckey               53222
#define csp3_b77x3_lockentry_not_found      53231
#define csp3_b77x4_lockentry_not_found      53232
#define csp3_b77x5_lockentry_not_found      53233
#define csp3_b77x6_lockentry_not_found      53234
#define csp3_b90c1_wrong_slotno             53240
#define csp3_b90c2_wrong_slotno             53241
#define csp3_b90_wrong_class                53242
#define csp3_b90_wrong_obj_body_len         53243
#define csp3_b90_damaged_chain              53244
#define csp3_b90_wrong_obj_key_len          53245
#define csp3_b90_damaged_obj_page           53246
#define csp3_b90_damaged_obj_chain          53247
#define csp3_b90_damaged_page_chain         53248
#define csp3_bad_index                      53250
#define csp3_bad_long                       53251
#define csp3_index_not_restored             53252
#define csp3_b50_1_invalid_structure        53253
#define csp3_b50_2_invalid_structure        53254
#define csp3_b49_tmerge                     53255
#define csp3_b49_send                       53256
#define csp3_b49_1_alloc                    53257
#define csp3_b49_2_alloc                    53258
#define csp3_b49_3_alloc                    53259
#define csp3_b49_4_alloc                    53260
#define csp3_b49_5_alloc                    53261
#define csp3_b49_6_alloc                    53262
#define csp3_b49_7_alloc                    53263
#define csp3_b49_8_alloc                    53264
#define csp3_b49c1_comp                     53265
#define csp3_b49_1_malloc                   53266
#define csp3_b49_1_overflow                 53267
#define csp3_b49_2_overflow                 53268
#define csp3_b49_3_overflow                 53269
#define csp3_b49_4_overflow                 53270
#define csp3_b49_1_process_keyrange         53271
#define csp3_b50_3_invalid_structure        53272
#define csp3_b07_1_invalid_filetype         53273
#define csp3_b07_2_invalid_filetype         53274
#define csp3_b07_3_invalid_filetype         53275
#define csp3_b07_4_invalid_filetype         53276
#define csp3_b07_5_invalid_filetype         53277
#define csp3_b07_6_invalid_filetype         53278
#define csp3_b07_7_invalid_filetype         53279
#define csp3_b07_8_invalid_filetype         53280
#define csp3_b07_9_invalid_filetype         53281
#define bd04WrongObjKeyLen                  53284
#define bd04c1WrongObjKeyLen_csp03          53285
#define bd04c2WrongObjKeyLen_csp03          53286
#define csp03_b13c1_illegal_node_req        53287
#define csp03_b13c2_illegal_node_req        53288
#define csp03_b01_1_param_not_saved         53289
#define csp03_b12_reinitialization          53290
#define csp03_b13_illegal_obj_file_type      53291
    /**/
#define csp03_b15_1_maxdatapages_too_small      53300
#define csp03_b15_2_maxdatapages_too_small      53301
#define csp03_b15_3_maxdatapages_too_small      53302
#define csp03_b31_1_illegal_entrypos        53303
#define csp03_b31_2_illegal_entrypos        53304
#define csp03_b31_3_illegal_entrypos        53305
#define csp03_b31_4_illegal_entrypos        53306
#define csp03_b31_5_illegal_entrypos        53307
#define csp03_b31_6_illegal_entrypos        53308
#define csp03_b31_7_illegal_entrypos        53309
#define csp03_b36_1_illegal_entrypos        53310
#define csp03_b36_2_illegal_entrypos        53311
#define csp03_b36_3_illegal_entrypos        53312
#define csp03_b36_4_illegal_entrypos        53313
#define csp03_b36_5_illegal_entrypos        53314
#define csp03_b48_1_illegal_entrypos        53315
#define csp03_b48_2_illegal_entrypos        53316
#define csp03_b49_1_illegal_entrypos        53317
#define csp03_b50_1_illegal_entrypos        53318
#define csp03_b50_2_illegal_entrypos        53319
#define csp03_b50_3_illegal_entrypos        53320
    /**/
#define bd75x1IllegalResume_csp03           53321
#define bd16x1IllegalFlushState_csp03       53322
#define bd13x1IllegalPageNo_csp03           53323
#define bd13x1IllegalRecLen_csp03           53324
#define bd13x1IllegalBottom_csp03           53325
#define gbd600c1IllegalEntryPos_csp03       53326
#define gbd610c1DataPageCorrupted_csp03      53327
#define gbd610c2DataPageCorrupted_csp03      53328
#define gbd610c3DataPageCorrupted_csp03      53329
#define gbd610c4DataPageCorrupted_csp03      53330
#define gbd610c5DataPageCorrupted_csp03      53331
#define gbd610c1IllegalEntryPos_csp03       53332
#define bd600c1DataPageCorrupted_csp03      53333
#define bd600c2DataPageCorrupted_csp03      53334
#define bd600c1IllegalRecLen_csp03          53335
#define bd600c1WrongKeyOrder_csp03          53336
#define bd600c1IllegalBottom_csp03          53337
#define bd50c4IllegalEntryPos_csp03         53338
#define bd50c5IllegalEntryPos_csp03         53339
#define bd50c6IllegalEntryPos_csp03         53340
#define bd50c7IllegalEntryPos_csp03         53341
#define bd50c8IllegalEntryPos_csp03         53342
#define bd50c9IllegalEntryPos_csp03         53343
#define bd50c10IllegalEntryPos_csp03        53344
#define bd10c1BadConverterEntry_csp03       53345
#define bd10c2BadConverterEntry_csp03       53346
#define bd50c1LongColumnNotFound_csp03      53347
#define bd402c1IllegalRecord_csp03          53348
#define bd460c1IllegalRecord_csp03          53349
#define bd470c1IllegalRecord_csp03          53350
#define bd50x11IllegalEntryPos_csp03        53351
#define bd50x12IllegalEntryPos_csp03        53352
#define bd30x1IllegalLockHandling_csp03      53353
#define bd30x2IllegalLockHandling_csp03      53354
#define bd30x3IllegalLockHandling_csp03      53355
#define bd30x4IllegalLockHandling_csp03      53356
#define bd50x1IllegalLockHandling_csp03      53357
#define bd50x2IllegalLockHandling_csp03      53358
#define bd50x3IllegalLockHandling_csp03      53359
#define bd50x4IllegalLockHandling_csp03      53360
#define bd30ErrorDuringDrop_csp03           53361
#define bd31IllegalEntryLength_csp03        53362
#define bd50c1InvalidStructure_csp03        53363
#define bd50c2InvalidStructure_csp03        53364
#define bd50c3InvalidStructure_csp03        53365
#define bd50c4InvalidStructure_csp03        53366
#define bd400c1IllegalRecord_csp03          53367
#define bd400c1IllegalEntryPos_csp03        53368
#define bd400c1DataPageCorrupted_csp03      53369
#define bd13x1IllegalEntry_csp03            53370
#define bd54x1IndexorderExecutionFailed_csp03      53371
#define bd31x1TreeUpdateFailed_csp03        53372
#define bd31x2TreeUpdateFailed_csp03        53373
#define bd31x3TreeUpdateFailed_csp03        53374
#define bd31x4TreeUpdateFailed_csp03        53375
#define bd36Cancel_1_csp03                  53376
#define bd36Cancel_2_csp03                  53377
    /* */
#define BD405_CREATE_INDEX_BUFFER_OVERFLOW_SP03      53400
#define BD405_C1_INVALID_INVLIST_POS_SP03      53401
#define BD10_ADD_DEVSPACE_NOT_POSSIBLE_SP03      53402
#define BD490_CANCEL_1_SP03                 53403
#define BD490_SEND_SP03                     53404
#define BD491_OVERFLOW_1_SP03               53405
#define BD491_OVERFLOW_2_SP03               53406
#define BD491_ALLOCATE_1_SP03               53407
#define BD491_ALLOCATE_2_SP03               53408
#define BD491_ALLOCATE_3_SP03               53409
#define BD401_C1_ILLEGAL_RECORD_SP03        53410
#define BD403_MERGE_NOT_ENOUGH_MEMORY_SP03      53411
#define BD496_MERGE_SP03                    53412
#define BD496_OVERFLOW_1_SP03               53413
#define BD494_OVERFLOW_2_SP03               53414
#define BD496_MEMORY_1_SP03                 53415
#define BD494_ALLOCATE_1_SP03               53416
#define BD494_CANCEL_1_SP03                 53417
#define BD494_CANCEL_2_SP03                 53418
#define BD600_X1_INVALID_SEPARATOR_SP03      53419
#define BD600_X2_INVALID_SEPARATOR_SP03      53420
#define BD499_SIZEOFCHECK_SP03              53421
#define BD490_PROCESS_KEY_RANGE_SP03        53422
#define BD494_OUT_OF_MEMORY_SP03            53423
#define BD495_INVALID_INVLIST_POS_SP03      53424
#define BD495_WRONG_PRIMKEY_COUNT_SP03      53425
#define BD20_SVP_ITEMS_EXIST_SP03           53426
#define BD20_IO_QUEUE_IS_NOT_EMPTY_SP03      53427
#define BD20_ITEM_NOT_CHANGED_SP03          53428
#define BD300_OPEN_DATA_CACHE_ACCESSES_SP03      53429
#define BD720_CANCEL_1_SP03                 53430
#define BD720_CANCEL_2_SP03                 53431
#define BD60_INVALID_INDEX_STRUCTURE_SP03      53432
#define BD60_CHECK_BLOB_CANCELED_SP03       53433
#define BD05_PREFETCH_BLOB_CANCELED_SP03      53434
    /* */
#define ERR_INVALID_DEVNO_SP03              53500
#define ERR_ILLEGAL_TRANSITION_SP03         53501
#define ERR_NO_MORE_SPACE_SP03              53502
#define ERR_FBM_FREE_LIST_SP03              53503
#define ERR_FBM_ILLEGAL_BLOCK_ADDRESS       53504
#define ERR_FBM_WRONG_NUM_BUP_BLOCKS        53505
#define ERR_FBM_ILLEGAL_STATE_SP03          53506

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
