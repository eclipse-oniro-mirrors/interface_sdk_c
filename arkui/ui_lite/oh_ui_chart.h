/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @file oh_ui_chart.h
 * @brief Defines the C API for the chart widget (pillar and polyline).
 *
 * A chart displays data series. Usage:
 * 1. Create a chart via {@link OH_UI_Chart_Create}.
 * 2. Create one or more serials via {@link OH_UI_ChartSerial_Create}.
 * 3. Configure each serial: {@link OH_UI_ChartSerial_SetMaxCount} (required
 *    before AddPoints), {@link OH_UI_ChartSerial_AddPoints},
 *    {@link OH_UI_ChartSerial_SetLineColor}.
 * 4. Attach each serial to the chart via {@link OH_UI_Chart_AddSerial}.
 *    <b>Ownership transfers</b> to the chart on success: the serial handle
 *    becomes a tombstone. After transfer, only {@link OH_UI_View_Delete}
 *    may be called on the serial handle; all other serial functions return
 *    {@link OH_UI_ERR_INVALID_PARAM}.
 * 5. Set axis ranges via {@link OH_UI_Chart_SetAxisRange}.
 * 6. Call {@link OH_UI_Chart_Refresh} to trigger a redraw.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Lite
 * @include <arkui/oh_ui_chart.h>
 * @library libohui_lite.so
 * @kit ArkUI
 * @since 26.0.1
 */

#ifndef OH_UI_CHART_H
#define OH_UI_CHART_H

#include "oh_ui_view.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Chart type.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Pillar (bar) chart.
     * @since 26.0.1
     */
    OH_UI_CHART_TYPE_PILLAR = 0,
    /**
     * @brief Polyline (line) chart.
     * @since 26.0.1
     */
    OH_UI_CHART_TYPE_POLYLINE = 1,
} OH_UI_ChartType;

/**
 * @brief A 2D data point for a chart serial.
 * @since 26.0.1
 */
typedef struct {
    /**
     * @brief X value.
     * @since 26.0.1
     */
    int32 x;
    /**
     * @brief Y value.
     * @since 26.0.1
     */
    int32 y;
} OH_UI_ChartPoint;

/**
 * @brief Creates a chart view.
 *
 * @param type [in] The chart type (pillar or polyline).
 * @return Pointer to the created handle, or NULL on failure.
 *     Free with {@link OH_UI_View_Delete}.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_Chart_Create(OH_UI_ChartType type);

/**
 * @brief Creates a chart data serial.
 *
 * A serial is an independent handle until attached to a chart via
 * {@link OH_UI_Chart_AddSerial}. Configure it (SetMaxCount, AddPoints,
 * SetLineColor) before attaching. If never attached, free it with
 * {@link OH_UI_View_Delete}.
 *
 * @return Pointer to the created handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_ChartSerial_Create(void);

/**
 * @brief Sets the maximum number of data points a serial can hold.
 *
 * Must be called before {@link OH_UI_ChartSerial_AddPoints}.
 *
 * @param serial [in] Handle from {@link OH_UI_ChartSerial_Create}.
 * @param count [in] Maximum point count (1..65535).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the maximum count is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if serial is invalid, already
 *         transferred, or count is outside 1..65535.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ChartSerial_SetMaxCount(OH_UI_ViewHandle* serial, uint32 count);

/**
 * @brief Adds data points to a serial (copy semantics).
 *
 * Points are copied into the serial's internal buffer. New points are
 * appended after existing ones. No more than SetMaxCount points can be
 * stored.
 *
 * @param serial [in] Handle from {@link OH_UI_ChartSerial_Create}.
 * @param points [in] Array of points to add.
 * @param count [in] Number of points in the array.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the points are added.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the serial, points, count or a point coordinate is invalid,
 *         or if the serial cannot accept the points.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating a temporary point buffer fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ChartSerial_AddPoints(OH_UI_ViewHandle* serial, const OH_UI_ChartPoint* points, uint32 count);

/**
 * @brief Sets the line color of a serial.
 *
 * For polyline charts this is the line color; for pillar charts this is
 * the fill (bar) color.
 *
 * @param serial [in] Handle from {@link OH_UI_ChartSerial_Create}.
 * @param color [in] Line/fill color in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if serial is invalid or already transferred.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ChartSerial_SetLineColor(OH_UI_ViewHandle* serial, uint32 color);

/**
 * @brief Attaches a serial to a chart (ownership transfer).
 *
 * On success, the serial handle becomes a tombstone: only
 * {@link OH_UI_View_Delete} may be called on it. The chart owns the
 * serial's data and releases it when the chart is deleted.
 *
 * @param chart [in] Handle from {@link OH_UI_Chart_Create}.
 * @param serial [in] Handle from {@link OH_UI_ChartSerial_Create} (must not be
 *     already transferred).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the serial is attached.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if chart is not a chart view,
 *         or serial is invalid or already transferred.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Chart_AddSerial(OH_UI_ViewHandle* chart, OH_UI_ViewHandle* serial);

/**
 * @brief Sets the data range of a chart axis.
 *
 * @param chart [in] Handle from {@link OH_UI_Chart_Create}.
 * @param isX [in] True for the X axis, false for the Y axis.
 * @param min [in] Minimum value (0..65535).
 * @param max [in] Maximum value (must be > min and <= 65535).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the range is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if chart or the range is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Chart_SetAxisRange(OH_UI_ViewHandle* chart, boolean isX, uint32 min, uint32 max);

/**
 * @brief Refreshes the chart (recomputes and redraws).
 *
 * Must be called explicitly after changing data or axis ranges; the chart
 * does not auto-refresh.
 *
 * @param chart [in] Handle from {@link OH_UI_Chart_Create}.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the chart is refreshed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if chart is not a chart view.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Chart_Refresh(OH_UI_ViewHandle* chart);

#ifdef __cplusplus
}
#endif

#endif /* OH_UI_CHART_H */
