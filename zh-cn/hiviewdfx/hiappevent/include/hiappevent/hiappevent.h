/*
 * Copyright (c) 2021-2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @addtogroup HiAppEvent
 * @{
 *
 * @brief 提供应用事件打点功能。
 *
 * 为应用提供事件打点功能，记录故障、统计、安全、用户行为等
 * 运行过程中上报的事件。通过事件信息，可以分析应用程序的
 * 运行状态。
 *
 * @since 8
 */
/**
 * @file hiappevent.h
 *
 * @brief HiAppEvent模块为应用开发者提供的事件订阅和事件打点函数定义。在执行应用事件打点之前，开发者必须先构造一个参数列表对象来存储输入的事件参数，并指定事件领域、事件名称和事件类型。<p>事件领域：
 * 用于标识事件打点的领域的字符串。<p>事件名称：用于标识事件打点的名称的字符串。<p>事件类型：故障、统计、安全、行为。<p>参数列表：用于存储事件参数的链表，每个参数由参数名和参数值组成。
 *
 * > **注意：**
 * > 本模块的部分接口涉及I/O操作，调用耗时与设备I/O性能相关，在部分设备上可能耗时较长。为避免阻塞主线程、造成应用卡顿，建议在子线程中调用相关接口。
 *
 * @syscap SystemCapability.HiviewDFX.HiAppEvent
 * @include <hiappevent/hiappevent.h>
 * @library libhiappevent_ndk.z.so
 * @kit PerformanceAnalysisKit
 * @since 8
 */

#ifndef HIVIEWDFX_HIAPPEVENT_H
#define HIVIEWDFX_HIAPPEVENT_H

#include <stdbool.h>
#include <stdint.h>

#include "hiappevent_cfg.h"
#include "hiappevent_event.h"
#include "hiappevent_param.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 错误码定义。
 *
 * @since 15
 */
typedef enum {
    /**
     * @brief 操作成功。
     * @since 15
     */
    HIAPPEVENT_SUCCESS = 0,
    /**
     * @brief 参数值长度无效。
     * @since 18
     */
    HIAPPEVENT_INVALID_PARAM_VALUE_LENGTH = 4,
    /**
     * @brief 事件处理者为空。
     * @since 18
     */
    HIAPPEVENT_PROCESSOR_IS_NULL = -7,
    /**
     * @brief 事件处理者不存在。
     * @since 18
     */
    HIAPPEVENT_PROCESSOR_NOT_FOUND = -8,
    /**
     * @brief 参数值无效。
     * @since 15
     */
    HIAPPEVENT_INVALID_PARAM_VALUE = -9,
    /**
     * @brief 事件配置为空。
     * @since 15
     */
    HIAPPEVENT_EVENT_CONFIG_IS_NULL = -10,
    /**
     * @brief 操作失败。
     * @since 18
     */
    HIAPPEVENT_OPERATE_FAILED = -100,
    /**
     * @brief 无效的用户标识。
     * @since 18
     */
    HIAPPEVENT_INVALID_UID = -200,
    /**
     * @brief 报告频率超限。
     * @since 26.0.0
     */
    HIAPPEVENT_REPORT_FREQUENCY_EXCEEDED = -300
} HiAppEvent_ErrorCode;

/**
 * @brief 事件类型。建议开发者根据不同的使用场景选择不同的事件类型。
 *
 * @since 8
 */
typedef enum EventType {
    /**
     * @brief 故障事件类型。
     *
     * @since 8
     */
    FAULT = 1,

    /**
     * @brief 统计事件类型。
     *
     * @since 8
     */
    STATISTIC = 2,

    /**
     * @brief 安全事件类型。
     *
     * @since 8
     */
    SECURITY = 3,

    /**
     * @brief 行为事件类型。
     *
     * @since 8
     */
    BEHAVIOR = 4
} EventType;

/**
 * @brief 单个事件信息，包含事件领域、事件名称、事件类型和事件携带的用JSON格式字符串表示的自定义参数列表。
 *
 * @since 12
 */
typedef struct HiAppEvent_AppEventInfo {
    /**
     * @brief 事件领域。表示事件所属的业务领域或功能模块，用于事件分类和管理。
     *
     * @since 12
     */
    const char *domain;
    /**
     * @brief 事件名称。与domain配合使用唯一标识具体的事件。
     *
     * @since 12
     */
    const char *name;
    /**
     * @brief 事件的类型。
     *
     * @since 12
     */
    enum EventType type;
    /**
     * @brief JSON格式字符串类型的事件参数列表。
     *
     * @since 12
     */
    const char *params;
} HiAppEvent_AppEventInfo;

/**
 * @brief 一组事件信息，用于管理和组织具有相同名称的事件信息。该结构体包含事件组的名称，按名称分组的单个事件信息数组，事件数组的长度。
 *
 * @since 12
 */
typedef struct HiAppEvent_AppEventGroup {
    /**
     * @brief 事件数组中相同的事件名称。
     *
     * @since 12
     */
    const char *name;
    /**
     * @brief 具有相同事件名称的事件数组。
     *
     * @since 12
     */
    const struct HiAppEvent_AppEventInfo *appEventInfos;
    /**
     * @brief 具有相同事件名称的事件数组的长度。
     *
     * @since 12
     */
    uint32_t infoLen;
} HiAppEvent_AppEventGroup;

/**
 * @brief 事件参数列表节点。用于组织和管理事件参数列表信息，通过ParamListNode可以构建参数链表，支持多参数事件的参数传递。
 *
 * @since 8
 */
typedef struct ParamListNode *ParamList;

/**
 * @brief 接收应用事件的事件观察者。用于对应用事件进行监听和处理。
 *
 * @since 12
 */
typedef struct HiAppEvent_Watcher HiAppEvent_Watcher;

/**
 * @brief 应用事件上报的处理者。用于事件的上报和管理，开发者可自定义数据处理配置，满足不同的数据处理需求。
 *
 * @since 18
 */
typedef struct HiAppEvent_Processor HiAppEvent_Processor;

/**
 * @brief 设置系统事件自定义规格的配置对象。可以用来自定义系统事件规格参数，参数列表设置可参考应用事件的{@link 宏定义}。
 *
 * @since 15
 */
typedef struct HiAppEvent_Config HiAppEvent_Config;

/**
 * @brief 事件观察者接收到事件后，将触发该回调，将事件内容传递给调用方。注意：回调中的指针所指对象的生命周期仅限于该回调函数内，请勿在该回调函数外直接使用该指针，若需缓存该信息，请对指针指向的内容进行深拷贝。
 *
 * @param domain [in] 接收到的应用事件的领域。
 * @param appEventGroups [in] 按照不同事件名称分组的事件组数组。
 * @param groupLen [in] 事件组数组的长度。
 * @since 12
 */
typedef void (*OH_HiAppEvent_OnReceive)(
    const char *domain, const struct HiAppEvent_AppEventGroup *appEventGroups, uint32_t groupLen);

/**
 * @brief 事件观察者收到事件后，若事件观察者中未设置OH_HiAppEvent_OnReceive()回调，将保存该事件。
 * 当保存的事件满足通过{@link OH_HiAppEvent_SetTriggerCondition}设定的条件后，将触发该回调。回调结束后，当新保存的事件消息再次满足设定的条件后，将再次进行回调。
 *
 * @param row [in] 事件观察者新接收到的事件消息的数量。
 * @param size [in] 事件观察者新接收的事件消息的大小总和（单个事件大小计算方式为：将消息转换为JSON字符串后，字符串的长度），单位为byte。
 * @since 12
 */
typedef void (*OH_HiAppEvent_OnTrigger)(int row, int size);

/**
 * @brief 使用{@link OH_HiAppEvent_TakeWatcherData}获取事件观察者接收到的事件时，事件观察者接收到的事件将通过该回调函数传递给调用者。注意：回调中的指针所指对象的生命周期仅限于该回调函数内，
 * 请勿在该回调函数外直接使用该指针。若需缓存该信息，请对指针指向的内容进行深拷贝。
 *
 * @param events [in] JSON字符串格式的事件数组。
 * @param eventLen [in] 事件数组大小。
 * @since 12
 */
typedef void (*OH_HiAppEvent_OnTake)(const char *const *events, uint32_t eventLen);

/**
 * @brief 创建一个指向参数列表对象的指针。用于存储应用事件打点时需要携带的自定义参数。注意：创建的指向参数列表对象的指针不再使用后，
 * 必须通过{@link OH_HiAppEvent_DestroyParamList}接口进行销毁。
 *
 * @return 指向参数列表对象的指针。
 * @release OH_HiAppEvent_DestroyParamList {return}
 * @since 8
 */
ParamList OH_HiAppEvent_CreateParamList(void);

/**
 * @brief 销毁一个指向参数列表对象的指针，释放其分配内存。
 *
 * @param list [in] 参数列表对象指针。
 * @since 8
 */
void OH_HiAppEvent_DestroyParamList(ParamList list);

/**
 * @brief 添加一个布尔参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param boolean [in] 需要添加的布尔参数值。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddBoolParam(ParamList list, const char *name, bool boolean);

/**
 * @brief 添加一个布尔数组参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param booleans [in] 需要添加的布尔数组参数值。
 * @param arrSize [in] 需要添加的参数数组大小。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddBoolArrayParam(ParamList list, const char *name, const bool *booleans, int arrSize);

/**
 * @brief 添加一个int8_t参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param num [in] 需要添加的int8_t参数值。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddInt8Param(ParamList list, const char *name, int8_t num);

/**
 * @brief 添加一个int8_t数组参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param nums [in] 需要添加的int8_t数组参数值。
 * @param arrSize [in] 需要添加的参数数组大小。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddInt8ArrayParam(ParamList list, const char *name, const int8_t *nums, int arrSize);

/**
 * @brief 添加一个int16_t参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param num [in] 需要添加的int16_t参数值。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddInt16Param(ParamList list, const char *name, int16_t num);

/**
 * @brief 添加一个int16_t数组参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param nums [in] 需要添加的int16_t数组参数值。
 * @param arrSize [in] 需要添加的参数数组大小。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddInt16ArrayParam(ParamList list, const char *name, const int16_t *nums, int arrSize);

/**
 * @brief 添加一个int32_t参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param num [in] 需要添加的int32_t参数值。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddInt32Param(ParamList list, const char *name, int32_t num);

/**
 * @brief 添加一个int32_t数组参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param nums [in] 需要添加的int32_t数组参数值。
 * @param arrSize [in] 需要添加的参数数组大小。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddInt32ArrayParam(ParamList list, const char *name, const int32_t *nums, int arrSize);

/**
 * @brief 添加一个int64_t参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param num [in] 需要添加的int64_t参数值。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddInt64Param(ParamList list, const char *name, int64_t num);

/**
 * @brief 添加一个int64_t数组参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param nums [in] 需要添加的int64_t数组参数值。
 * @param arrSize [in] 需要添加的参数数组大小。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddInt64ArrayParam(ParamList list, const char *name, const int64_t *nums, int arrSize);

/**
 * @brief 添加一个float参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param num [in] 需要添加的float参数值。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddFloatParam(ParamList list, const char *name, float num);

/**
 * @brief 添加一个float数组参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param nums [in] 需要添加的float数组参数值。
 * @param arrSize [in] 需要添加的参数数组大小。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddFloatArrayParam(ParamList list, const char *name, const float *nums, int arrSize);

/**
 * @brief 添加一个double参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param num [in] 需要添加的double参数值。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddDoubleParam(ParamList list, const char *name, double num);

/**
 * @brief 添加一个double数组参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param nums [in] 需要添加的double数组参数值。
 * @param arrSize [in] 需要添加的参数数组大小。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddDoubleArrayParam(ParamList list, const char *name, const double *nums, int arrSize);

/**
 * @brief 添加一个字符串参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param str [in] 需要添加的字符串参数值。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddStringParam(ParamList list, const char *name, const char *str);

/**
 * @brief 添加一个字符串数组参数到参数列表中。
 *
 * @param list [in] 需要添加参数的参数列表指针。
 * @param name [in] 需要添加的参数名称。
 * @param strs [in] 需要添加的字符串数组参数值。
 * @param arrSize [in] 需要添加的参数数组大小。
 * @return 添加参数后的参数列表指针。
 * @since 8
 */
ParamList OH_HiAppEvent_AddStringArrayParam(ParamList list, const char *name, const char *const *strs, int arrSize);

/**
 * @brief 实现对参数为列表类型的应用事件打点。在应用事件打点前，该接口会先对该事件的参数进行校验。如果校验成功，则接口会将事件写入事件文件。
 *
 * @param domain [in] 事件领域。开发者可以根据需要自定义事件领域。
 *     事件领域名称支持数字、字母、下划线字符，需要以字母开头且不能以下划线结尾，长度非空且不超过32个字符。
 * @param name [in] 事件名称。开发者可以根据需要自定义事件名称。
 *     首字符必须为字母字符或$字符，中间字符必须为数字字符、字母字符或下划线字符，结尾字符必须为数字字符或字母字符，长度非空且不超过48个字符。
 * @param type [in] 事件类型，在{@link EventType}中定义。
 * @param list [in] 事件参数列表，每个参数由参数名和参数值组成，其规格定义如下：
 *     <br>1、参数名为字符串类型。
 *     首字符必须为字母字符或$字符，中间字符必须为数字字符、字母字符或下划线字符，结尾字符必须为数字字符或字母字符，长度非空且不超过32个字符。
 *     <br>2、参数值支持字符串、数值、布尔、数组类型。字符串类型参数长度需在8 * 1024个字符以内，超出会做丢弃处理；
 *     数组类型参数中的元素类型只能为字符串、数值、布尔中的一种，且元素个数需在100以内，超出会做丢弃处理。
 *     <br>3、参数个数需在32个以内，超出的参数会做丢弃处理。
 * @return 如果事件参数校验成功，则返回0，将事件写入事件文件；
 *     如果事件中存在无效参数，则返回正值，丢弃无效参数后将事件写入事件文件；
 *     如果事件参数校验失败，则返回负值，并且事件将不会写入事件文件。
 *     <br>0 事件参数校验成功。
 *     <br>-1 非法的事件名称。
 *     <br>-4 非法的事件领域名称。
 *     <br>-99 打点功能被关闭。
 *     <br>1 非法的事件参数名称。
 *     <br>4 非法的事件参数字符串长度。
 *     <br>5 非法的事件参数数量。
 *     <br>6 非法的事件参数数组长度。
 *     <br>8 重复的事件参数名称。
 * @since 8
 */
int OH_HiAppEvent_Write(const char *domain, const char *name, enum EventType type, const ParamList list);

/**
 * @brief 实现应用事件打点的配置功能。应用事件打点配置接口，用于配置事件打点开关、事件文件目录存储配额大小等功能。
 *
 * @param name [in] 配置项名称。名称可填{@link DISABLE}和{@link MAX_STORAGE}。
 * @param value [in] 配置项值。如果配置项名称是{@link DISABLE}，值可以填“true”或者“false”；
 *     如果配置项名称是{@link MAX_STORAGE}，配额值字符串只由数字字符和大小单位字符（单位字符支持[b\|k\|kb\|m\|mb\|g\|gb\|t\|tb]，不区分大小写）构成。
 *     配额值字符串必须以数字开头，后面可以选择不传单位字符（默认使用byte作为单位），或者以单位字符结尾。
 * @return 配置结果。如果配置成功，则返回true；如果配置失败则返回false。
 * @since 8
 */
bool OH_HiAppEvent_Configure(const char *name, const char *value);

/**
 * @brief 创建一个用于监听应用事件的事件观察者。注意：创建的事件观察者不再使用后，必须通过{@link OH_HiAppEvent_DestroyWatcher}接口进行销毁。
 *
 * @param name [in] 事件观察者名称。
 * @return 接口调用成功时返回指向的新建事件观察者的指针，当name为空指针时返回NULL。
 * @release OH_HiAppEvent_DestroyWatcher {return}
 * @since 12
 */
HiAppEvent_Watcher *OH_HiAppEvent_CreateWatcher(const char *name);

/**
 * @brief 销毁已创建的事件观察者。注意：已创建的事件观察者不再使用后，需要将其销毁，释放内存，防止内存泄漏，销毁后需将对应指针置空。
 *
 * > **注意：**
 * > 该接口涉及I/O操作，耗时可能较长。为避免阻塞主线程、造成应用卡顿，建议不要在主线程中调用该接口。
 *
 * @param watcher [in] 指向事件观察者的指针（即{@link OH_HiAppEvent_CreateWatcher}接口返回的指针}）。
 * @since 12
 */
void OH_HiAppEvent_DestroyWatcher(HiAppEvent_Watcher *watcher);

/**
 * @brief 用于设置事件观察者{@link OH_HiAppEvent_OnTrigger}回调的触发条件。
 * 分别可以从事件观察者新接收事件数量、新接收事件大小、onTrigger触发超时时间，设置触发条件。调用方应至少保证从一个方面设置触发条件。
 *
 * @param watcher [in] 指向事件观察者的指针（即{@link OH_HiAppEvent_CreateWatcher}接口返回的指针）。
 * @param row [in] 当输入值大于0，且新接收事件的数量大于等于该值时，将调用设置的onTrigger回调函数；
 *     当输入值小于等于0时，不再以接收数量多少为维度来触发onTrigger回调。
 * @param size [in] 单位为byte，当输入值大于0，且新接收事件的大小（单个事件大小计算方式为，将事件转换为JSON字符串后，字符串的长度）大于等于该值时，将调用设置的onTrigger回调函数；
 *     当输入值小于等于0时，不再以新接收事件大小为维度触发onTrigger回调。
 * @param timeOut [in] 单位为秒，实际生效值为timeOut * 30秒。timeOut>0时，每timeOut * 30秒检查新事件，有则触发onTrigger，触发后重新计时；
 *     timeOut≤0时不启用超时触发。
 * @return 0：接口调用成功；-5：watcher入参空指针。
 * @since 12
 */
int OH_HiAppEvent_SetTriggerCondition(HiAppEvent_Watcher *watcher, int row, int size, int timeOut);

/**
 * @brief 用于设置事件观察者需要监听的事件的类型。该函数可以重复调用，可添加多个过滤规则，而非替换，事件观察者将收到满足任一过滤规则的事件的通知。
 *
 * @param watcher [in] 指向事件观察者的指针（即{@link OH_HiAppEvent_CreateWatcher}接口返回的指针）。
 * @param domain [in] 需要监听事件的领域。
 * @param eventTypes [in] 需要监听事件的事件类型。使用按位与方式进行匹配，可支持监听多种类型的事件。
 *     <br>第一位为1（数值为1）表示支持监听故障类型的事件；
 *     <br>第二位为1（数值为2）表示支持监听统计类型的事件；
 *     <br>第三位为1（数值为4）表示支持监听安全类型的事件；
 *     <br>第四位为1（数值为8）表示支持监听行为类型的事件。
 *     <br>都为1（数值为15）或者都为0（数值为0）表示支持所有类型事件。
 * @param names [in] 需要监听的事件名称数组。
 * @param namesLen [in] 监听的事件名称的数组长度。
 * @return 0：接口调用成功；-1：names参数异常；-4：domain参数异常；-5：watcher入参空指针。
 * @since 12
 */
int OH_HiAppEvent_SetAppEventFilter(HiAppEvent_Watcher *watcher, const char *domain, uint8_t eventTypes,
    const char *const *names, int namesLen);

/**
 * @brief 用于设置事件观察者onTrigger回调的接口。
 * 如果未设置OnReceive回调或已将其设置为nullptr，则将保存观察者接收到的应用事件。当保存的应用事件满足onTrigger回调的触发条件时，将调用onTrigger回调。
 *
 * @param watcher [in] 指向事件观察者的指针（即{@link OH_HiAppEvent_CreateWatcher}接口返回的指针）。
 * @param onTrigger [in] 需要设置的回调。
 * @return 0：接口调用成功；-5：watcher入参空指针。
 * @since 12
 */
int OH_HiAppEvent_SetWatcherOnTrigger(HiAppEvent_Watcher *watcher, OH_HiAppEvent_OnTrigger onTrigger);

/**
 * @brief 用于设置事件观察者onReceive回调函数的接口。当事件观察者监听到相应事件后，onReceive回调函数将被调用。
 *
 * @param watcher [in] 指向事件观察者的指针（即{@link OH_HiAppEvent_CreateWatcher}接口返回的指针）。
 * @param onReceive [in] 回调函数的函数指针。
 * @return 0：接口调用成功；-5：watcher入参空指针。
 * @since 12
 */
int OH_HiAppEvent_SetWatcherOnReceive(HiAppEvent_Watcher *watcher, OH_HiAppEvent_OnReceive onReceive);

/**
 * @brief 用于获取事件观察者收到后保存的事件。
 *
 * > **注意：**
 * > 该接口涉及I/O操作，耗时可能较长。为避免阻塞主线程、造成应用卡顿，建议不要在主线程中调用该接口。
 *
 * @param watcher [in] 指向事件观察者的指针（即{@link OH_HiAppEvent_CreateWatcher}接口返回的指针）。
 * @param eventNum [in] 当输入值小于等于0时，取全部已保存事件；当输入值大于0时，按照事件发生时间倒序排列，取指定数量的已保存事件。
 * @param onTake [in] 回调函数指针，事件通过调用该函数返回事件信息。
 * @return 0：接口调用成功；-5：watcher入参空指针；-6：还未调用{@link OH_HiAppEvent_AddWatcher}，操作顺序有误；
 *     -100：系统调用异常。
 * @since 12
 */
int OH_HiAppEvent_TakeWatcherData(HiAppEvent_Watcher *watcher, uint32_t eventNum, OH_HiAppEvent_OnTake onTake);

/**
 * @brief 添加事件观察者的接口，事件观察者开始监听系统消息。
 *
 * > **注意：**
 * > {@link OH_HiAppEvent_AddWatcher}接口涉及I/O操作，耗时可能较长。为避免阻塞主线程、造成应用卡顿，建议不要在主线程中调用该接口。
 * > 订阅接口{@link OH_HiAppEvent_AddWatcher}传入的名称name是唯一的，相同的name，后一次调用会覆盖前一次的订阅。
 *
 * @param watcher [in] 指向事件观察者的指针（即{@link OH_HiAppEvent_CreateWatcher}接口返回的指针）。
 * @return 0：接口调用成功；-5：watcher入参空指针。
 * @since 12
 */
int OH_HiAppEvent_AddWatcher(HiAppEvent_Watcher *watcher);

/**
 * @brief 移除事件观察者的接口，事件观察者停止监听系统消息。注意：该接口仅仅使事件观察者停止监听系统消息，并未销毁该事件观察者，该事件观察者依然常驻内存，直至调用
 * {@link OH_HiAppEvent_DestroyWatcher}接口，内存才会释放。
 *
 * > **注意：**
 * > 该接口涉及I/O操作，耗时可能较长。为避免阻塞主线程、造成应用卡顿，建议不要在主线程中调用该接口。
 *
 * @param watcher [in] 指向事件观察者的指针（即{@link OH_HiAppEvent_CreateWatcher}接口返回的指针）。
 * @return 0：接口调用成功；-5：watcher入参空指针；-6：还未调用{@link OH_HiAppEvent_AddWatcher}，操作顺序有误。
 * @since 12
 */
int OH_HiAppEvent_RemoveWatcher(HiAppEvent_Watcher *watcher);

/**
 * @brief 清除所有事件观察者保存的所有事件。
 *
 * > **注意：**
 * > 该接口涉及I/O操作，耗时可能较长。为避免阻塞主线程、造成应用卡顿，建议不要在主线程中调用该接口。
 *
 * @since 12
 */
void OH_HiAppEvent_ClearData();

/**
 * @brief 创建一个用于处理应用事件上报的处理者。注意：创建的处理者不再使用后，必须通过{@link OH_HiAppEvent_DestroyProcessor}接口进行销毁。
 *
 * @param name [in] 处理者名称。只能包含大小写字母、数字、下划线和$，不能以数字开头，长度非空且不超过256个字符。
 * @return 接口调用成功时返回指向的新建处理者的指针，name参数异常时返回NULL。
 * @release OH_HiAppEvent_DestroyProcessor {return}
 * @since 18
 */
HiAppEvent_Processor *OH_HiAppEvent_CreateProcessor(const char *name);

/**
 * @brief 设置处理者事件上报路由的接口。
 *
 * @param processor [in] 指向处理者的指针（即{@link OH_HiAppEvent_CreateProcessor}接口返回的指针）。
 * @param appId [in] 处理者的应用ID。
 * @param routeInfo [in] 服务器位置信息，默认为空字符串。传入字符串长度不能超8KB，超过时会被置为默认值。
 * @return <ul>
 *         <li>{@link HIAPPEVENT_SUCCESS} 接口调用成功</li>
 *         <li>{@link HIAPPEVENT_PROCESSOR_IS_NULL} processor入参为空</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE} 参数值无效</li>
 *         <li>{@link HIAPPEVENT_INVALID_UID} 用户标识无效</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE_LENGTH} 参数值长度无效</li>
 *         </ul>
 *     具体可参考{@link HiAppEvent_ErrorCode}。
 * @since 18
 */
int OH_HiAppEvent_SetReportRoute(HiAppEvent_Processor *processor, const char *appId, const char *routeInfo);

/**
 * @brief 设置处理者事件上报策略的接口。
 *
 * @param processor [in] 指向处理者的指针（即{@link OH_HiAppEvent_CreateProcessor}接口返回的指针）。
 * @param periodReport [in] 事件定时上报周期，单位为秒。传入数值需大于等于0。
 * @param batchReport [in] 事件上报阈值，当事件条数达到阈值时上报事件。传入数值范围[0,1000]。
 * @param onStartReport [in] 数据处理者在启动时是否上报事件。配置值为true表示上报事件，false表示不上报事件。
 * @param onBackgroundReport [in] 应用程序进入后台时是否上报事件。配置值为true表示上报事件，false表示不上报事件。
 * @return <ul>
 *         <li>{@link HIAPPEVENT_SUCCESS} 接口调用成功</li>
 *         <li>{@link HIAPPEVENT_PROCESSOR_IS_NULL} processor入参为空</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE} 参数值无效</li>
 *         <li>{@link HIAPPEVENT_INVALID_UID} 用户标识无效</li>
 *         </ul>
 *     具体可参考{@link HiAppEvent_ErrorCode}。
 * @since 18
 */
int OH_HiAppEvent_SetReportPolicy(HiAppEvent_Processor *processor, int periodReport, int batchReport,
    bool onStartReport, bool onBackgroundReport);

/**
 * @brief 设置处理者上报事件的接口。
 *
 * @param processor [in] 指向处理者的指针（即{@link OH_HiAppEvent_CreateProcessor}接口返回的指针）。
 * @param domain [in] 上报事件的领域。事件领域名称支持数字、字母、下划线字符，需要以字母开头且不能以下划线结尾，长度非空且不超过32个字符。
 * @param name [in] 上报事件的名称。首字符必须为字母字符或$字符，中间字符必须为数字字符、字母字符或下划线字符，结尾字符必须为数字字符或字母字符，长度非空且不超过48个字符。
 * @param isRealTime [in] 是否实时上报。配置为true表示实时上报，false表示不实时上报。
 * @return <ul>
 *         <li>{@link HIAPPEVENT_SUCCESS} 接口调用成功</li>
 *         <li>{@link HIAPPEVENT_PROCESSOR_IS_NULL} processor入参为空</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE} 参数值无效</li>
 *         <li>{@link HIAPPEVENT_INVALID_UID} 用户标识无效</li>
 *         </ul>
 *     具体可参考{@link HiAppEvent_ErrorCode}。
 * @since 18
 */
int OH_HiAppEvent_SetReportEvent(HiAppEvent_Processor *processor, const char *domain, const char *name,
    bool isRealTime);

/**
 * @brief 设置处理者自定义扩展参数的接口。
 *
 * @param processor [in] 指向处理者的指针（即{@link OH_HiAppEvent_CreateProcessor}接口返回的指针）。
 * @param key [in] 参数名，长度不超过32个字符。
 * @param value [in] 参数值，长度不超过1024个字符。
 * @return <ul>
 *         <li>{@link HIAPPEVENT_SUCCESS} 接口调用成功</li>
 *         <li>{@link HIAPPEVENT_PROCESSOR_IS_NULL} processor入参为空</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE} 参数值无效</li>
 *         <li>{@link HIAPPEVENT_INVALID_UID} 用户标识无效</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE_LENGTH} 参数值长度无效</li>
 *         </ul>
 *     具体可参考{@link HiAppEvent_ErrorCode}。
 * @since 18
 */
int OH_HiAppEvent_SetCustomConfig(HiAppEvent_Processor *processor, const char *key, const char *value);

/**
 * @brief 设置处理者配置ID的接口。
 *
 * @param processor [in] 指向处理者的指针（即{@link OH_HiAppEvent_CreateProcessor}接口返回的指针）。
 * @param configId [in] 数据处理者配置id，自然数。
 * @return <ul>
 *         <li>{@link HIAPPEVENT_SUCCESS} 接口调用成功</li>
 *         <li>{@link HIAPPEVENT_PROCESSOR_IS_NULL} processor入参为空</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE} 参数值无效</li>
 *         <li>{@link HIAPPEVENT_INVALID_UID} 用户标识无效</li>
 *         </ul>
 *     具体可参考{@link HiAppEvent_ErrorCode}。
 * @since 18
 */
int OH_HiAppEvent_SetConfigId(HiAppEvent_Processor *processor, int configId);

/**
 * @brief 设置处理者的配置名称的接口。
 *
 * @param processor [in] 指向处理者的指针（即{@link OH_HiAppEvent_CreateProcessor}接口返回的指针）。
 * @param configName [in] <!--RP1-->数据处理者的配置名称。只能包含大小写字母、数字、下划线和$，不能以数字开头，长度非空且不超过256个字符。
 *     <!--RP1End-->
 * @return <ul>
 *         <li>{@link HIAPPEVENT_SUCCESS} 接口调用成功</li>
 *         <li>{@link HIAPPEVENT_PROCESSOR_IS_NULL} processor入参为空</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE} 参数值无效</li>
 *         <li>{@link HIAPPEVENT_INVALID_UID} 用户标识无效</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE_LENGTH} 参数值长度无效</li>
 *         </ul>
 *     具体可参考{@link HiAppEvent_ErrorCode}。
 * @since 20
 */
int OH_HiAppEvent_SetConfigName(HiAppEvent_Processor *processor, const char *configName);

/**
 * @brief 设置处理者用户ID的接口。
 *
 * @param processor [in] 指向处理者的指针（即{@link OH_HiAppEvent_CreateProcessor}接口返回的指针）。
 * @param userIdNames [in] 处理者可以上报的用户ID的name数组。
 * @param size [in] 用户ID的name数组长度。
 * @return <ul>
 *         <li>{@link HIAPPEVENT_SUCCESS}：接口调用成功；</li>
 *         <li>{@link HIAPPEVENT_PROCESSOR_IS_NULL}：processor入参为空；</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE}：参数值无效；</li>
 *         <li>{@link HIAPPEVENT_INVALID_UID}：用户标识无效；</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE_LENGTH}：参数值长度无效。</li>
 *         </ul>
 *     具体可参考{@link HiAppEvent_ErrorCode}。
 * @since 18
 */
int OH_HiAppEvent_SetReportUserId(HiAppEvent_Processor *processor, const char *const *userIdNames, int size);

/**
 * @brief 设置处理者用户属性的接口。
 *
 * @param processor [in] 指向处理者的指针（即{@link OH_HiAppEvent_CreateProcessor}接口返回的指针）。
 * @param userPropertyNames [in] 处理者可以上报的用户属性数组。
 * @param size [in] 用户属性数组的长度。
 * @return <ul>
 *         <li>{@link HIAPPEVENT_SUCCESS}：接口调用成功；</li>
 *         <li>{@link HIAPPEVENT_PROCESSOR_IS_NULL}：processor入参为空；</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE}：参数值无效；</li>
 *         <li>{@link HIAPPEVENT_INVALID_UID}：用户标识无效；</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE_LENGTH}：参数值长度无效。</li>
 *         </ul>
 *     具体可参考{@link HiAppEvent_ErrorCode}。
 * @since 18
 */
int OH_HiAppEvent_SetReportUserProperty(HiAppEvent_Processor *processor, const char *const *userPropertyNames,
    int size);

/**
 * @brief 添加数据处理者的接口。开发者可添加数据处理者，用于提供事件上云功能。数据处理者的实现可预置在设备中，开发者可根据数据处理者的约束设置属性。注意：Processor的配置信息需要由数据处理者提供，
 * 目前设备内暂未预置可供交互的数据处理者，因此当前事件上云功能不可用。
 *
 * > **注意：**
 * > 该接口涉及I/O操作，耗时可能较长。为避免阻塞主线程、造成应用卡顿，建议不要在主线程中调用该接口。
 *
 * @param processor [in] 指向处理者的指针（即{@link OH_HiAppEvent_CreateProcessor}接口返回的指针）。
 * @return <ul>
 *         <li>调用成功时返回处理者唯一ID，大于0；</li>
 *         <li>{@link HIAPPEVENT_PROCESSOR_IS_NULL}：processor入参为空；</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE}：参数值无效；</li>
 *         <li>{@link HIAPPEVENT_OPERATE_FAILED}：数据处理者名称未找到或注册失败；</li>
 *         <li>{@link HIAPPEVENT_INVALID_UID}：用户标识无效。</li>
 *         </ul>
 *     具体可参考{@link HiAppEvent_ErrorCode}。
 * @since 18
 */
int64_t OH_HiAppEvent_AddProcessor(HiAppEvent_Processor *processor);

/**
 * @brief 销毁已创建的数据处理者。注意：已创建的处理者不再使用后，需要将其销毁，释放内存，防止内存泄漏，销毁后需将对应指针置空。
 *
 * @param processor [in] 指向处理者的指针（即{@link OH_HiAppEvent_CreateProcessor}接口返回的指针）。
 * @since 18
 */
void OH_HiAppEvent_DestroyProcessor(HiAppEvent_Processor *processor);

/**
 * @brief 移除数据处理者的接口，处理者停止上报事件。注意：该接口仅仅使处理者停止上报事件，并未销毁该处理者，该处理者依然常驻内存，直至调用{@link OH_HiAppEvent_DestroyProcessor}接口，
 * 内存才会释放。
 *
 * > **注意：**
 * > 该接口涉及I/O操作，耗时可能较长。为避免阻塞主线程、造成应用卡顿，建议不要在主线程中调用该接口。
 *
 * @param processorId [in] 处理者唯一ID。
 * @return <ul>
 *         <li>{@link HIAPPEVENT_SUCCESS}：接口调用成功；</li>
 *         <li>{@link HIAPPEVENT_PROCESSOR_NOT_FOUND}：事件处理者不存在；</li>
 *         <li>{@link HIAPPEVENT_OPERATE_FAILED}：操作失败；</li>
 *         <li>{@link HIAPPEVENT_INVALID_UID}：用户标识无效。</li>
 *         </ul>
 *     具体可参考{@link HiAppEvent_ErrorCode}。
 * @since 18
 */
int OH_HiAppEvent_RemoveProcessor(int64_t processorId);

/**
 * @brief 创建一个指向设置系统事件自定义规格的配置对象的指针。注意：创建的指向设置系统事件自定义规格的配置对象的指针不再使用后，必须通过{@link OH_HiAppEvent_DestroyConfig}接口进行销毁。
 *
 * @return 指向设置系统事件自定义规格的配置对象的指针。
 * @release OH_HiAppEvent_DestroyConfig {return}
 * @since 15
 */
HiAppEvent_Config *OH_HiAppEvent_CreateConfig(void);

/**
 * @brief 销毁已创建的配置对象。注意：已创建的配置对象不再使用后，需要将其销毁，释放内存，防止内存泄漏，销毁后需要将对应指针置空。
 *
 * @param config [in] 指向配置对象的指针（即{@link OH_HiAppEvent_CreateConfig}接口返回的指针）。
 * @since 15
 */
void OH_HiAppEvent_DestroyConfig(HiAppEvent_Config *config);

/**
 * @brief 设置配置对象中的配置项。
 *
 * @param config [in] 指向配置对象的指针（即{@link OH_HiAppEvent_CreateConfig}接口返回的指针）。
 * @param itemName [in] 待设定配置项的名称。
 * @param itemValue [in] 待设定配置项的值。
 * @return <ul>
 *         <li>{@link HIAPPEVENT_SUCCESS}：接口调用成功；</li>
 *         <li>{@link HIAPPEVENT_EVENT_CONFIG_IS_NULL}：传入的指向配置对象的指针为空；</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE}：设定的配置项无效。</li>
 *         </ul>
 *     具体可参考{@link HiAppEvent_ErrorCode}。
 * @since 15
 */
int OH_HiAppEvent_SetConfigItem(HiAppEvent_Config *config, const char *itemName, const char *itemValue);

/**
 * @brief 事件相关的配置参数设置方法。
 *
 * 不同的事件有不同的配置项，目前仅支持以下事件：
 * **MAIN_THREAD_JANK**。
 * **MAIN_THREAD_JANK_V2**。
 * **EVENT_APP_CRASH**，从API version 24开始支持该事件。
 *
 * > **注意：**
 * > 该接口涉及I/O操作，耗时可能较长。为避免阻塞主线程、造成应用卡顿，建议不要在主线程中调用该接口。
 *
 * @param name [in] 系统事件的名称。
 * @param config [in] 指向配置对象的指针（即{@link OH_HiAppEvent_CreateConfig}接口返回的指针）。
 * @return <ul>
 *         <li>{@link HIAPPEVENT_SUCCESS}：接口调用成功；</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE}：设置的参数无效。</li>
 *         </ul>
 *     具体可参考{@link HiAppEvent_ErrorCode}。
 * @since 15
 */
int OH_HiAppEvent_SetEventConfig(const char *name, HiAppEvent_Config *config);

/**
 * @brief 系统事件类型。
 *
 * 建议根据不同的使用场景选择不同的系统事件类型。
 *
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief 崩溃事件。
     *
     * @since 26.0.1
     */
    OH_APP_CRASH = 1,

    /**
     * @brief 应用冻屏事件。
     *
     * @since 26.0.1
     */
    OH_APP_FREEZE = 2,

    /**
     * @brief 资源泄漏事件。
     *
     * @since 26.0.1
     */
    OH_RESOURCE_OVERLIMIT = 3,

    /**
     * @brief 地址越界事件。
     *
     * @since 26.0.1
     */
    OH_ADDRESS_SANITIZER = 4,

    /**
     * @brief 任务执行超时事件。
     *
     * @since 26.0.1
     */
    OH_APP_HICOLLIE = 5,

    /**
     * @brief CPU高负载事件。
     *
     * @since 26.0.1
     */
    OH_CPU_USAGE_HIGH = 6
} OH_HiAppEvent_SysEvent;

/**
 * @brief 该结构体用于描述外部日志信息，包括文件路径、生成时间戳、文件大小、系统事件类型。
 *
 * @since 26.0.1
 */
typedef struct OH_HiAppEvent_ExternalLog {
    /**
     * @brief 日志文件路径。
     *
     * @since 26.0.1
     */
    const char *filePath;
    /**
     * @brief 文件生成的时间戳，单位为ms。
     *
     * @since 26.0.1
     */
    int64_t generationTs;
    /**
     * @brief 文件大小（以KB为单位）。
     *
     * @since 26.0.1
     */
    int64_t fileSize;
    /**
     * @brief 系统事件类型。
     *
     * @since 26.0.1
     */
    OH_HiAppEvent_SysEvent event;
} OH_HiAppEvent_ExternalLog;

/**
 * @brief OH_HiAppEvent_RegExternalLogCapacityReachedCallback函数的参数
 *    当外部日志目录容量达到时，作为回调函数。
 *
 * @param externalLogArr [in] 外部日志信息数组。
 * @param arrLen [in] 外部LogArr的长度。
 * @since 26.0.1
 */
typedef void (*OH_HiAppEvent_ExternalLogCapacityReachedCallback)(
    OH_HiAppEvent_ExternalLog *externalLogArr, uint32_t arrLen);

/**
 * @brief 设置外部日志目录容量达到时的回调。
 *
 * @param callback [in] 当外部日志目录容量达到时的回调函数。
 * @return <ul>
 *         <li>{@link HIAPPEVENT_SUCCESS} 操作成功。</li>
 *         <li>{@link HIAPPEVENT_OPERATE_FAILED} 操作失败。</li>
 *         </ul>
 * @since 26.0.1
 */
int OH_HiAppEvent_RegExternalLogCapacityReachedCallback(OH_HiAppEvent_ExternalLogCapacityReachedCallback callback);

/**
 * @brief 应用框架类型。建议开发者根据实际的使用场景选择对应的应用框架类型。
 *
 * @since 26.0.0
 */
typedef enum OH_HiAppEvent_FrameworkType {
    /**
     * @brief Flutter_dart类型。
     *
     * @since 26.0.0
     */
    OH_FLUTTER_DART = 0,

    /**
     * @brief React_native_hermes类型。
     *
     * @since 26.0.0
     */
    OH_REACT_NATIVE_HERMES = 1,

    /**
     * @brief Kmp_kotlin类型。
     *
     * @since 26.0.0
     */
    OH_KMP_KOTLIN = 2
} OH_HiAppEvent_FrameworkType;

/**
 * @brief 报告应用框架内存占用异常的信息。
 * <br>该接口的调用频率限制为：1分钟最多能成功调用1次，超过频率限制会返回错误码HIAPPEVENT_REPORT_FREQUENCY_EXCEEDED。
 * <br>当应用检测到应用框架内存占用异常，并且调用该接口返回操作成功时：
 * <br>1. 若开发者已经订阅了事件领域domain为“HIVIEWDFX”，且事件名称names为“FW_MEM_ANOMALY”的应用事件，则应用中将会收到应用框架内存占用异常信息的回调。
 * <br>2. 若开发者未订阅该应用事件，则应用中将不会收到应用框架内存占用异常信息的回调。
 *
 * > **注意：**
 * > 该接口涉及I/O操作，耗时可能较长。为避免阻塞主线程、造成应用卡顿，建议不要在主线程中调用该接口。
 *
 * @param frameworkType [in] 应用框架类型。
 * @param frameworkVersion [in] 应用框架版本。
 * @param description [in] 应用框架内存占用异常的描述信息。
 * @return <ul>
 *         <li>{@link HIAPPEVENT_SUCCESS} 操作成功。</li>
 *         <li>{@link HIAPPEVENT_INVALID_PARAM_VALUE} 参数值无效。</li>
 *         <li>{@link HIAPPEVENT_OPERATE_FAILED} 系统/应用事件写入失败或时间戳提取失败。</li>
 *         <li>{@link HIAPPEVENT_REPORT_FREQUENCY_EXCEEDED} 报告频率超出。</li>
 *         </ul>
 * @since 26.0.0
 */
int OH_HiAppEvent_ReportFrameworkMemAnomaly(
    enum OH_HiAppEvent_FrameworkType frameworkType, const char *frameworkVersion, const char *description);
#ifdef __cplusplus
}
#endif
#endif // HIVIEWDFX_HIAPPEVENT_H
/** @} */