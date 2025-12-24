/******************************************************************************
 * File: lib_aimez.h
 * Copyright (c) 2025 Asahi Kasei Microdevices Corporation, Japan
 *
 * Provided "AS IS" without warranty. See README.md for full details.
 ******************************************************************************/
#ifndef INCLUDE_LIB_CAPON_H
#define INCLUDE_LIB_CAPON_H

// *****************************************************************************
// Include File
// *****************************************************************************
#include "sdkconfig.h"
#include "esp_dsp.h"
#include "math.h"
#include "func_common.h"
#include "func_csi.h"
// *****************************************************************************
// Parameter Capon
// *****************************************************************************
/** @def NAZ
 *  @brief Number of Azimuth bin
 */
#define NAZ 32

/** @def NEL
 *  @brief Number of Elevation bin
 */
#define NEL 32

/** @def MAX_CH
 *  @brief Number of Antenna
 */
#define MAX_CH 16

/** @def F_REF_HZ
 *  @brief Reference frequency (Hz)
 */
#define F_REF_HZ 64e9f

/** @def C_LIGHT
 *  @brief Speed of light in vacuum (m/s)
 *  Approximate value: 3.0 × 10^8 m/s.
 *  For higher precision, use 2.99792458e8.
 */
#define C_LIGHT  3e8f

/** @def DELTA
 *  @brief Diagonal loading factor for covariance matrix regularization.
 */
#define DELTA 0.001f

/** @def AZ_MIN
 *  @brief Minimum azimuth angle (degrees)
 */
#define AZ_MIN -90.0f

/** @def AZ_MAX
 *  @brief Maximum azimuth angle (degrees)
 */
#define AZ_MAX 90.0f

/** @def EL_MIN
 *  @brief Minimum elevation angle (degrees)
 */
#define EL_MIN -90.0f

/** @def EL_MAX
 *  @brief Maximum elevation angle (degrees)
 */
#define EL_MAX 90.0f

/** @def AZ_STEP
 *  @brief Azimuth angle step size (degrees)
 */
#define AZ_STEP (AZ_MAX - AZ_MIN) / (NAZ - 1)

/** @def EL_STEP
 *  @brief Elevation angle step size (degrees)
 */
#define EL_STEP (EL_MAX - EL_MIN) / (NEL - 1)

/**
 * @brief Structure representing a complex number.
 *
 * Contains real and imaginary parts as floating-point values.
 */
typedef struct { float re, im; } cfloat;


/**
 * @brief 3D grid of complex numbers.
 *
 * Each element is of type cfloat and can be accessed as a_grid[x][y][z].
 */
extern cfloat ***a_grid;


/**
 * @brief Structure representing a 3D position vector.
 *
 * Contains coordinates along X, Y, and Z axes.
 */
typedef struct { float x,y,z; } vec3;


/**
 * @brief Array of positions for each channel.
 *
 * Each element is a vec3 representing the spatial location of an antenna or sensor.
 */
extern vec3 array_pos[MAX_CH];

// *****************************************************************************
// Parameter Signal Processing
// *****************************************************************************
/** @def MAX_RCFAR_DET
 *  @brief Maximum Rcfar detect bin
 */
#define MAX_RCFAR_DET 64

/** @def MAX_TGTLIST
 *  @brief Maximum DoA detect bin
 */
#define MAX_TGTLIST 1024


/**
 * @struct TargetList
 * @brief Represents a detected target with its spatial and power information.
 *
 * This structure holds the bin index, elevation and azimuth angles, and
 * the power level of a detected target in the radar processing chain.
 */
typedef struct {
    int bin;    /**< FFT bin index corresponding to the target's range. */
    int el;     /**< Elevation angle index (in degrees or index units). */
    int az;     /**< Azimuth angle index (in degrees or index units). */
    float power;/**< Power level of the detected target. */
} TargetList;
extern TargetList tgt_list;


/**
 * @struct PClud
 * @brief Represents a point in 3D space for point cloud data.
 *
 * This structure stores the Cartesian coordinates of a point in a point cloud.
 */
typedef struct {
    float x; /**< X-coordinate in meters. */
    float y; /**< Y-coordinate in meters. */
    float z; /**< Z-coordinate in meters. */
} PClud;

/** @def MAX_CLUSTER
 *  @brief Maximum cluster number
 */
#define MAX_CLUSTER 8


/**
 * @struct Cluster
 * @brief Represents a detected cluster in the point cloud.
 *
 * This structure aggregates multiple points into a single cluster and
 * stores summary attributes such as the geometric center, the number of
 * points, and tracking identifiers/status used by the processing pipeline.
 */
typedef struct {
    PClud center;    /**< Geometric center of the cluster (Cartesian coordinates in meters). */
    int count;     /**< Number of points contained in the cluster. */
    int tgt_id;    /**< Tracking/target identifier associated with this cluster. */
    uint8_t status;  /**< Cluster status flags. */

    int last_k_val;  /**< Last Kalman-step index or iteration counter used for tracking (implementation-specific). */
    uint8_t disp_icons; /**< Display flags for UI/overlay icons */
}Cluster;


/**
 * @struct KalmanState
 * @brief Kalman filter state for a tracked target in 3D space.
 *
 * This structure stores the current kinematic estimates produced by the
 * tracking pipeline, including the estimated position, velocity, and
 * uncertainty metrics, along with validity flags and loss counters.
 */
typedef struct {
    PClud velocity;     /**< Estimated velocity vector (m/s) in Cartesian coordinates. */
    PClud estimated;    /**< Estimated position (m) in Cartesian coordinates (x, y, z). */
    float P[3];         /**< Position uncertainty per axis. */
    uint8_t valid;      /**< Validity flag (non-zero if the state is valid/initialized). */
    uint8_t lost_count; /**< Number of consecutive frames without a successful measurement update. */
} KalmanState;

/** @def MAX_LOST_COUNT
 *  @brief Maximum number of consecutive frames without a successful measurement update.
 */
#define MAX_LOST_COUNT 3


/**
 * @struct PoseThreshold
 * @brief Linear threshold parameters used to compute a z-dependent threshold.
 *
 * Each instance defines a line: threshold(z) = slope * z + intercept.
 * Multiple instances can be provided to cover different z ranges.
 */
typedef struct {
    float slope;     /**< Line slope for the threshold as a function of z. */
    float intercept; /**< Line intercept for the threshold at z = 0. */
} PoseThreshold;

// Parallel Task Parameter
extern EventGroupHandle_t start_event;
extern EventGroupHandle_t done_event;


/**
 * @struct doa_task_args_t
 * @brief Arguments passed to each core for DOA (Direction of Arrival) processing in a dual-core setup.
 *
 * This structure encapsulates per-core inputs, shared 2D maps (NEL × NAZ),
 * FFT buffers, and synchronization primitives used to coordinate work
 * between cores (start/done events).
 */
typedef struct { 
    int *detected_bins;
    int num_bins;
    int idx_offset;

    float (*doa_map)[NEL][NAZ]; // doa_map 全体 
    float (*acfar_th)[NEL][NAZ]; // acfar_threshold 全体 
    uint8_t (*acfar_tmpbuf)[NEL][NAZ]; // 一時バッファ 
    uint8_t (*acfar_detect)[NEL][NAZ]; // 検出フラグ 

    float *fft_result_buffer;
    size_t sampl_pts;

    EventGroupHandle_t start_event; 
    EventGroupHandle_t done_event; 
    EventBits_t start_bit; 
    EventBits_t done_bit; 
} doa_task_args_t;

// *****************************************************************************
// Prototypes Capon
// *****************************************************************************
/**
 * @brief Precompute a 2D grid of steering vectors for Capon/MVDR processing.
 *
 * Allocates and fills the global steering grid @b a_grid across the elevation
 * and azimuth search space. @n 
 * For each grid point, a channel-length complex
 * steering vector is generated and stored.
 *
 * @param[in] ch -- Number of antenna channels (length of each steering vector).
 *
 * Notes:
 * - Grid axes are defined by macros:
 *   - EL_MIN, EL_MAX, EL_STEP  (NEL samples)
 *   - AZ_MIN, AZ_MAX, AZ_STEP  (NAZ samples)
 * - Memory is allocated in SPIRAM via heap_caps_malloc(MALLOC_CAP_SPIRAM).
 * - The caller is responsible for freeing @b a_grid and all nested allocations.
 * - Writes to the global pointer @b a_grid (declared elsewhere).
 *
 * Example layout:
 * @code
 * a_grid[iel][iaz][c]  // iel: 0..NEL-1 (elevation)
 *                      // iaz: 0..NAZ-1 (azimuth)
 *                      // c:   0..ch-1  (channel)
 * @endcode
 */
void precompute_steering_grid(int ch);


/**
 * @brief Compute Capon spatial spectrum for a given FFT bin and output a heat map.
 *
 * The function builds the sample covariance matrix R from channel snapshots, @n
 * computes its inverse Rinv, and evaluates the Capon spectrum
 * over a precomputed 2D steering grid @b a_grid. @n
 * The result is written to @b map_out.
 *
 * @param[in]  fft_result_buffer -- Pointer to FFT result buffer (interleaved real/imag for general bins).
 * @param[in]  bin_number        -- Target FFT bin index.
 * @param[in]  ch                -- Number of channels (matrix/vector dimension).
 * @param[in]  sampl_pts         -- Total FFT points per frame; used to calculate buffer indexing.
 * @param[out] map_out           -- Output 2D spectrum buffer [NEL][NAZ].
 *
 * @note
 * - Steering vectors are assumed to be precomputed and stored in the global @b a_grid by ::precompute_steering_grid.
 * - Current implementation writes *linear* Capon power to @b map_out.
 * - Assumes macros @b NAZ, @b NEL, @b AZ_MIN/@b AZ_MAX/@b AZ_STEP and @b EL_MIN/@b EL_MAX/@b EL_STEP are defined.
 *
 */
void CalcCapon(
    const float *fft_result_buffer,
    int bin_number,
    int ch, int sampl_pts,
    float map_out[NEL][NAZ] // output
);

// *****************************************************************************
// Prototypes Signal Processing
// *****************************************************************************
/**
 * @brief Compute a windowed real-to-complex FFT of ADC data and write the spectrum to an external buffer.
 *
 * @param[in]  adc_data     -- Pointer to the real-valued input samples (length = adc_data_len).
 * @param[in]  adc_data_len -- Number of samples in @b adc_data (FFT length).
 * @param[in]  win          -- Window coefficients (length = adc_data_len), applied sample-wise before FFT.
 * @param[out] fft_cplx_buf -- Output buffer for the complex-packed FFT data.
 *
 * @note
 * - Uses ESP-DSP routines: dsps_fft2r_fc32, dsps_bit_rev_fc32, dsps_cplx2reC_fc32.
 * - Ensure @b win length matches @b adc_data_len.
 * - Allocate @b fft_cplx_buf with sufficient capacity for intermediate re/im pairs
 *   (typically at least 2 * adc_data_len floats, depending on your packing convention).
 */
void RangeFFT(float *adc_data, int adc_data_len, const float *win, float *fft_cplx_buf);


/**
 * @brief Apply MTI (Moving Target Indication) high-pass filtering to range frames.
 *
 * This routine suppresses static/clutter and emphasizes moving targets by applying
 * a simple one-pole HPF per sample. @n
 * On the first call, it initializes internal state and returns without processing
 * (copies the latest frame into @b prev_frame).
 *
 * @param[in,out] current_frame -- Pointer to the concatenated range frames to be filtered.
 *                              The buffer is modified in place (HPF output).
 *                              Length must be @b num_samples.
 * @param[in,out] prev_frame    -- Per-sample HPF state (previous low-pass output).
 *                              Must have length @b frame_len (= num_samples / N_FRAME).
 *                              Updated each call.
 * @param[in]     num_samples   -- Total number of samples in @b current_frame
 *                              (typically N_FRAME * frame_len).
 * @param[in]     setting       -- Pointer to MCU settings structure.
 *                              Uses:
 *                              - @b mti_cutoff: packs HPF/LPF exponents (HPF in upper byte, LPF in lower byte).
 *                              - @b n_sftfrm: number of frames to process on subsequent calls.
 *
 * @note
 * - Frame partitioning: @b frame_len = num_samples / N_FRAME.
 * - On the first invocation, internal `mti_initialized` is set and the function returns
 *   after copying the latest frame into @b prev_frame (no filtering applied).
 * - Processing starts at frame index @b f_start, which is either 0 (first run)
 *   or @b N_FRAME - @b n_sftfrm on subsequent runs, allowing partial frame updates.
 * - HPF configuration:
 *   - HPF exponent = upper byte of @b mti_cutoff.
 *   - @b alpha = 1 / (2^HPF_exp), @b one_minus_alpha = 1 - alpha.
 *   - HPF implemented as: @c output = current - LPF(prev,current).
 * - LPF and gain correction are currently computed but not applied (future extension).
 * - In-place writes: @b current_frame is overwritten with the HPF-filtered samples.
 * - All buffers must be valid and sized as described; no bounds or NULL checks are performed.
 *
 * @warning
 * - If @p num_samples is not divisible by @c N_FRAME, @c frame_len becomes inconsistent.
 * - Ensure @p prev_frame is at least @c frame_len elements.
 */
void ApplyMTI(float *current_frame, float *prev_frame, size_t num_samples, const mcu_setting_t *setting);


/**
 * @brief Compute the average magnitude per FFT bin across channels.
 *
 * The input FFT data is arranged per channel, each channel holding interleaved
 * real/imag pairs: [Re0, Im0, Re1, Im1, ...]. This routine accumulates power
 * (Re^2 + Im^2) over channels for each bin, divides by the number of channels,
 * and returns the square root (i.e., RMS magnitude).
 *
 * @param[out] ret_avg_mag  -- Output array of length @b len_per_ch/2 holding the average
 *                          magnitude per bin across @b ch channels.
 * @param[in]  fft_data     -- Input FFT data buffer. Layout is channel-major and
 *                          interleaved complex pairs per channel:
 *                          channel c starts at @b fft_data + c * len_per_ch.
 * @param[in]  len_per_ch   -- Number of @b float elements per channel in @b fft_data.
 *                          Must be an even number (2 * n_bins) since data is [Re, Im] pairs.
 * @param[in]  ch           -- Number of channels to average over.
 *
 * @note
 * - Number of bins: @c n_bins = len_per_ch / 2.
 * - The output is RMS magnitude: sqrt( (sum over channels of (Re^2+Im^2)) / ch ).
 * - No argument validation is performed; ensure non-NULL pointers and consistent sizes.
 */
void CalcRangeMagAve(float *ret_avg_mag, const float *fft_data, size_t len_per_ch, size_t ch);

/**
 * @brief  Compute CFAR (Constant False Alarm Rate) thresholds for range bins.
 * @details
 * This function computes detection thresholds for each range bin using one of the CFAR variants:
 *   - 0: CA-CFAR (Cell Averaging) – average over valid training cells on both sides.
 *   - 1: GO-CFAR (Greatest Of) – larger of the left/right averages.
 *   - 2: SO-CFAR (Smallest Of) – smaller of the left/right averages.
 *
 * @note
 * - Division by zero is avoided by adding a small constant (1e-6f) to the denominator in CA-CFAR.
 * - @b thresholds and @b input must reference arrays of length at least @b len.
 * - @b n_guard and @b n_train are assumed to be non-negative.
 *
 * @param[out] thresholds  -- Output thresholds per bin; must have length @b len.
 * @param[in]  input       -- Input power values per range bin (e.g., FFT magnitudes); length @p len.
 * @param[in]  len         -- Number of bins to process.
 * @param[in]  setting     -- CFAR configuration structure:
 *                         - rcfar_mode      : CFAR mode (0=CA, 1=GO, 2=SO)
 *                         - rcfar_guard     : Number of guard cells
 *                         - rcfar_ntrain    : Number of training cells
 *                         - rcfar_th_factor : Threshold scaling factor applied when idle_cnt >= 4
 * @param[in]  idle_cnt    -- Idle counter. When >= 4, apply rcfar_th_factor; otherwise use a large
 *                         multiplier to suppress detection.
 *
 * @warning
 * - Large @b n_guard or @b n_train values and edge bins reduce the number of valid training samples,
 *   which can affect sensitivity.
 * - Inappropriate threshold scaling can lead to false alarms or missed detections.
 *
 */
void CalcRangeCFAR(float *thresholds, const float *input, size_t len, const mcu_setting_t *setting, int idle_cnt);


/**
 * @brief  Apply CFAR thresholding with non-maximum suppression on range data.
 * @details
 * This function compares the input power array @b data with CFAR thresholds @b cfar
 * and applies a non-maximum suppression (NMS) within a symmetric window around each bin
 * to retain only local peaks. Detections are limited to the configured range interval
 * [ @b min_r, @b max_r ].
 *
 * @note
 * - The function assumes the CFAR thresholds have been precomputed (e.g., by ::CalcRangeCFAR).
 * - Out-of-range indices for the NMS neighborhood are skipped.
 * - @b peak_flags is currently not used in the active implementation; it can be repurposed
 *   if a two-pass peak marking approach is reintroduced.
 *
 * @param[out] ret         -- Binary detection flags per bin (1 = detected peak, 0 = no detection);
 *                         array of length @b len.
 * @param[in]  data        -- Input power per range bin; array of length @b len.
 * @param[in]  cfar        -- CFAR threshold per range bin; array of length @b len.
 * @param[in]  len         -- Number of bins to process.
 * @param[in]  setting     -- CFAR configuration structure; uses:
 *                         - rcfar_min_r : minimum valid range bin index
 *                         - rcfar_max_r : maximum valid range bin index
 *                         - rcfar_pwindow : half-width of the NMS window (peak window radius)
 * @param[out] peak_flags  -- Optional buffer for peak flags (currently unused in active code);
 *                         must be at least @b len elements if used.
 *
 * @return Number of detected peaks (count of bins with ret[i] == 1).
 *
 * @warning
 * - Large @b rcfar_pwindow values can suppress closely spaced peaks.
 * - Ensure @b rcfar_min_r, @b rcfar_max_r are within [0, len-1] and min_r <= max_r.
 * - @b ret, @b data, and @b cfar must point to valid arrays of at least @b len elements.
 */
int  ApplyRangeCFAR(uint8_t *ret, const float *data, const float *cfar, size_t len, const mcu_setting_t *setting, uint8_t *peak_flags);


/**
 * @brief Convert range/angle bin information for multiple targets to Cartesian coordinates (X, Y, Z).
 * @details
 * This function converts detected targets' bin indices (range bin, azimuth bin, elevation bin)
 * into Cartesian coordinates using RFIC settings and sampling parameters. It processes @b n targets
 * in a loop and writes results into @b pclud array.
 *
 * Range step is derived from the FMCW radar formula:
 * @code
 * range_step = (c / (2 * |slope|)) * (fs / N * T_chirp)
 * @endcode
 * where:
 * - @b c : speed of light (C_LIGHT, in m/s)
 * - @b slope : frequency sweep slope (rfic_setting.sfsweepa_GHz, in GHz/us; absolute value)
 * - @b fs : ADC sampling rate (derived from rfic_setting.rad_rate)
 * - @b N : number of sample points (Get_SamplPts())
 * - @b T_chirp : chirp time (rfic_setting.stm1a_us, in microseconds)
 *
 * Azimuth and elevation angles are converted from degrees to radians using:
 * @code
 * azi_rad = deg2radf(AZ_MIN + tgt[i].az * AZ_STEP)
 * ele_rad = deg2radf(EL_MIN + tgt[i].el * EL_STEP)
 * @endcode
 *
 * Cartesian coordinates:
 * @code
 * x = range * sin(azi_rad)
 * y = range * sin(ele_rad)
 * z = range * sqrt( max(0, 1 - sin^2(azi_rad) - sin^2(ele_rad)) )
 * @endcode
 * z is clamped to non-negative values.
 *
 * @param[in]  tgt    -- Array of target descriptors; each contains:
 *                     - tgt[i].bin : range bin index
 *                     - tgt[i].az  : azimuth bin index
 *                     - tgt[i].el  : elevation bin index
 * @param[out] pclud  -- Output array of points; each element receives:
 *                     - pclud[i].x : Cartesian X (meters)
 *                     - pclud[i].y : Cartesian Y (meters)
 *                     - pclud[i].z : Cartesian Z (meters)
 * @param[in]  n      -- Number of targets to process.
 * @param[in]  setting -- MCU settings structure; currently uses:
 *                     - degree_pitch / degree_yaw (reserved for future orientation compensation).
 *
 * @note
 * - Sweep slope (sfsweepa_GHz) is used in absolute value and scaled (GHz→Hz, µs→s).
 * - fs is derived from rad_rate (e.g., v53Msps → 640/12 MHz; else 40 MHz).
 * - Angle bases and steps (AZ_MIN, AZ_STEP, EL_MIN, EL_STEP) must match tgt indices.
 *
 * @warning
 * - Ensure rfic_setting.sfsweepa_GHz is non-zero; otherwise range_step becomes invalid.
 * - If tmp < 0 in z computation, z is set to 0 to avoid NaN.
 */
void BinToXYZ(TargetList* tgt, PClud* pclud, size_t n, const mcu_setting_t *setting);

void InversePitchYaw(PClud* src, size_t n, const mcu_setting_t *setting);

/**
 * @brief  Cluster 3D points into groups using nearest-cluster assignment with a distance-scaled radius.
 * @details
 * Iterates all input points and assigns each to the nearest existing cluster
 * if the squared distance is within a dynamic radius threshold; otherwise creates
 * a new cluster (up to ::MAX_CLUSTER). After assignment, clusters are filtered by
 * a distance-dependent minimum size and compacted.
 *
 * - **Distance plane selection** (by @b setting->location):
 *   - If @b location == 1: XY-plane distance → @c dist2 = dx^2 + dy^2
 *   - Else:                XZ-plane distance → @c dist2 = dx^2 + dz^2
 *
 * - **Dynamic radius** increases with range:
 *   @code
 *   range = sqrt(x^2 + y^2 + z^2)
 *   dynamic_radius = cluster_radius + range * 0.1f
 *   dynamic_radius_sq = dynamic_radius^2
 *   @endcode
 *
 * - **Nearest-cluster assignment**:
 *   Finds the nearest cluster with @c dist2 < dynamic_radius_sq.
 *   If found, updates the cluster center via a moving average and increments count:
 *   @code
 *   center.x = (center.x * count + point.x) / (count + 1)
 *   center.y = (center.y * count + point.y) / (count + 1)
 *   center.z = (center.z * count + point.z) / (count + 1)
 *   count += 1
 *   tgt_id = i
 *   @endcode
 *   If none found and capacity allows, creates a new cluster with:
 *   @code
 *   center = point; count = 1; last_k_val = 0; disp_icons = 0;
 *   @endcode
 *
 * - **Post filtering** by dynamic minimum size (distance scaled, clipped to >= 2):
 *   @code
 *   dynamic_min_size = round( min_cluster_size / (1 + range * 0.1f) )
 *   dynamic_min_size = max(dynamic_min_size, 2)
 *   keep cluster if count >= dynamic_min_size
 *   compact kept entries to the front and return their count
 *   @endcode
 *
 * - **Range gate filtering**:
 *   Points outside [cluster_xmin, cluster_xmax], [cluster_ymin, cluster_ymax],
 *   [cluster_zmin, cluster_zmax] are skipped before clustering.
 *
 * @param[in]  points     -- Array of input points (length >= tgt_count). Each PClud has x,y,z in meters.
 * @param[out] clusters   -- Output array (length >= ::MAX_CLUSTER). Entries updated/created with:
 *                           center (x,y,z), count, last_k_val, disp_icons, tgt_id.
 * @param[in]  tgt_count  -- Number of input points to process.
 * @param[in]  setting    -- MCU settings:
 *                           - @b cluster_xmin/xmax, @b cluster_ymin/ymax, @b cluster_zmin/zmax: range gates
 *                           - @b cluster_radius: base clustering radius (meters)
 *                           - @b min_cluster_size: base minimum cluster size
 *                           - @b location: distance plane selection (XY or XZ)
 *
 * @return Number of valid clusters after post-filtering (compacted to the front of @p clusters).
 *
 * @note
 * - Dynamic radius grows linearly with range (scale factor 0.1), allowing larger tolerance for distant points.
 * - Moving average updates the cluster center to reduce jitter as points accumulate.
 * - The plane-dependent distance metric should match sensor placement (e.g., ceiling vs. floor mounting).
 *
 * @warning
 * - Ensure @p clusters has capacity for up to ::MAX_CLUSTER entries; otherwise new cluster creation will exceed bounds.
 * - Plane selection via @b location (XY vs. XZ) changes association behavior; verify it matches deployment geometry.
 * - Excessively large @b cluster_radius may over-merge distinct targets; too small values may fragment clusters.
 * - Points outside configured range gates are ignored; confirm gate settings to avoid discarding valid targets.
 */
int CalcCluster(PClud* points, Cluster* clusters, int tgt_count, const mcu_setting_t *setting); 



/**
 * @brief Match newly detected clusters to previous-frame clusters and smooth attributes.
 * @details
 * This function attempts to associate each cluster in the current frame (@b c_new) with
 * the closest cluster from the previous frame (@b c_old) using a plane-dependent distance metric:
 * - If @b setting->location == 1: XY-plane distance (dx^2 + dy^2).
 * - Otherwise: XZ-plane distance (dx^2 + dz^2).
 *
 * For a match:
 * - Applies a low-pass filter (LPF) with alpha = 0.34 on one axis:
 *   - If location == 1: LPF on z-axis.
 *   - Else: LPF on y-axis.
 *   Formula: @c new = alpha * new + (1 - alpha) * old.
 * - Propagates meta fields:
 *   - @b last_k_val copied from matched cluster.
 *   - @b status incremented by 1, capped at 10.
 *
 * If no match is found:
 * - Initializes cluster: @b status = 0, @b last_k_val = 0, @b disp_icons = 1.
 *
 * @note
 * - Distance is computed against the midpoint between new and old centers
 *   ((new + old)/2) per axis, not direct center-to-center difference.
 * - LPF applies only to one axis (y or z) depending on location; extend if full-axis smoothing is needed.
 *
 * @param[in,out] c_new     -- Array of clusters for the current frame; length >= new_count.
 * @param[in]     c_old     -- Array of clusters from the previous frame; length >= old_count.
 * @param[in]     new_count -- Number of clusters in the current frame.
 * @param[in]     old_count -- Number of clusters in the previous frame.
 * @param[in]     setting   -- MCU settings structure; uses @b location to select axis for LPF and distance metric.
 *
 * @warning
 * - Plane selection (XY vs XZ) based on @b location affects association behavior; ensure it matches your geometry.
 * - Midpoint-based distance effectively halves direct center distance and may bias matches; consider direct center difference if unintended.
 */
void MatchClusters(Cluster *c_new, Cluster *c_old, int new_count, int old_count, const mcu_setting_t *setting);


/**
 * @brief  Estimate posture class per cluster and update display indicators with asymmetric smoothing.
 * @details
 * For each cluster, this function determines a posture category (e.g., standing / seated / fallen)
 * by comparing a height-derived signal @c z against dynamically generated thresholds. The thresholds
 * are produced from wall/ceiling parameters and installation geometry. The discrete posture score
 * (@c k_val in {127, 64, 0}) is then low-pass filtered with asymmetric rise/fall sensitivities,
 * and corresponding display icons (@c disp_icons) are updated.
 *
 * Processing steps per cluster:
 * - **Speed gating**:
 *   - Compute speed from Kalman velocity: @c speed = sqrt(vx^2 + vy^2 + vz^2).
 *   - If @c speed > 0.3f, set @c disp_icons = 1 and skip posture estimation for this cluster.
 *
 * - **Height signal and thresholds** (by @b setting->location):
 *   - If @b location == 1 (ceiling-mounted):
 *     - @c z = ceiling_height - center.z
 *     - @c upper_line = ceiling_upper
 *     - @c lower_line = ceiling_lower
 *     - @c fallen_line = 0.0f
 *   - Else (wall-mounted):
 *     - @c z = center.y
 *     - @c upper_line = gen_threshold(center.z, stand_params)
 *     - @c lower_line = gen_threshold(center.z, seated_params)
 *     - @c fallen_line = cluster_ymin
 *     - Threshold sets (@c stand_params, @c seated_params) are derived by @c calcLineStand()
 *       from wall height points: (@c wall_stand_1m/2m/3m, @c wall_seated_1m/2m/3m).
 *
 * - **Posture classification**:
 *   @code
 *   mid_upper_lower   = (upper_line + lower_line) / 2
 *   mid_lower_fallen  = (lower_line + fallen_line) / 2
 *   if (z >= mid_upper_lower)       k_val = 127;  // standing-like
 *   else if (z >= mid_lower_fallen) k_val = 64;   // seated-like
 *   else                            k_val = 0;    // fallen-like
 *   @endcode
 *
 * - **Asymmetric smoothing** of @c last_k_val:
 *   - Choose @c alpha = posture_rise_sensitivity if @c k_val > last_k_val,
 *     else @c alpha = posture_fall_sensitivity.
 *   - Update: @c filtered_val = alpha * k_val + (1 - alpha) * last_k_val (integer cast).
 *   - Store: @c clusters[j].last_k_val = filtered_val.
 *
 * - **Display icon update**:
 *   - For both locations:
 *     @code
 *     disp_icons = (filtered_val >= 96) ? 1 :
 *                  (filtered_val >= 16) ? 1 : 3;
 *     @endcode
 *     (Note: current mapping shows the same icon (1) for mid and high classes.)
 *
 * @param[in]      tgt_list       -- Pointer to target list (reserved for future use; not used in current logic).
 * @param[in,out]  clusters       -- Array of clusters; reads center and last_k_val, updates last_k_val and disp_icons.
 * @param[in]      cluster_count  -- Number of clusters to process.
 * @param[in]      ks             -- Array of Kalman states providing velocity for speed gating; length >= cluster_count.
 * @param[in]      setting        -- MCU settings:
 *                                  - @b wall_stand_1m/2m/3m, @b wall_seated_1m/2m/3m: wall-based threshold anchors
 *                                  - @b location: mounting (ceiling==1 / wall!=1) and axis conventions
 *                                  - @b ceiling_height, @b ceiling_upper, @b ceiling_lower: ceiling-based thresholds
 *                                  - @b cluster_ymin: fallen-line baseline for wall mounting
 *                                  - @b posture_rise_sensitivity, @b posture_fall_sensitivity: asymmetric LPF gains
 *
 * @note
 * - Thresholds are derived from installation geometry; ensure wall_* and ceiling_* parameters
 *   are calibrated to your environment.
 * - Axis conventions differ by location:
 *   - ceiling: z uses (ceiling_height - center.z)
 *   - wall:    z uses center.y, while threshold generation references center.z
 *   Verify these conventions match your coordinate system.
 * - Speed gating prevents posture switching during rapid motion (> 0.3 m/s).
 *
 * @warning
 * - Miscalibration of threshold parameters (wall_stand_*, wall_seated_*, ceiling_upper/lower) leads
 *   to incorrect posture decisions.
 * - Axis selection and signs are critical; mixing y/z or inverting axes can flip classifications.
 * - The current icon mapping uses the same icon for mid and high classes; adjust if distinct icons are required.
 */
void EstimatePose(TargetList* tgt_list, Cluster* clusters, int cluster_count, KalmanState* ks, const mcu_setting_t *setting);


/**
 * @brief  Initialize a Kalman filter state with an initial position.
 *
 * @note
 * - Velocity is set to zero regardless of initial motion
 *
 * @param[out] ks           -- KalmanState structure to initialize; fields estimated, velocity,
 *                           P[], and valid are updated.
 * @param[in]  initial_pos  -- Pointer to initial position (PClud) used to set ks->estimated.
 *
 * @warning
 * - Ensure ks points to a valid KalmanState structure before calling.
 * - initial_pos must be a valid pointer; passing NULL will cause undefined behavior.
 * - This function does not allocate memory; both ks and initial_pos must be pre-allocated.
 */
void InitKalmanState(KalmanState *ks, const PClud *initial_pos);



/**
 * @brief Perform a 1D-per-axis Kalman update (predict + correct) on position/velocity with adaptive settings.
 * @details
 * This function updates the KalmanState across x, y, z dimensions using a scalar Kalman filter per axis,
 * with additional handling for height axis and velocity smoothing:
 *
 * - Predict:
 *   @code
 *   est = est + vel * dt
 *   P   = P + Q
 *   @endcode
 *
 * - Update (position only):
 *   @code
 *   K   = P / (P + R)
 *   est = est + K * (pos - est)
 *   P   = (1 - K) * P
 *   @endcode
 *
 * - Velocity update:
 *   @code
 *   vel_meas = (pos - prev_est) / dt
 *   vel = (1 - alpha) * vel + alpha * vel_meas
 *   vel *= (1 - vel_drag)
 *   @endcode
 *   Height axis applies stronger smoothing (smaller alpha), drag, and optional clipping.
 *
 * @param[in,out] ks        -- Kalman filter state to update:
 *                          - reads: ks->velocity, ks->estimated, ks->P
 *                          - writes: ks->estimated, ks->velocity, ks->P, ks->lost_count
 * @param[in]     measured  -- Measured position for x, y, z used in the correction step.
 * @param[in]     dt        -- Time step in seconds between updates; must be positive and non-zero.
 * @param[in]     setting   -- MCU settings structure:
 *                          - @b location: determines which axis is treated as height (z or y).
 *
 * @note
 * - Q and R are fixed base values, with R scaled for the height axis (R_scale_h).
 * - Velocity LPF coefficient alpha differs for horizontal vs height axis.
 * - Height axis applies velocity drag and optional clipping to limit extreme values.
 * - lost_count is reset to 0 after successful update.
 *
 * @warning
 * - @b dt must be > 0; zero or very small dt will cause large velocity estimates and instability.
 * - The scalar-per-axis approach ignores cross-axis correlations; for coupled motion, consider a full
 *   multi-dimensional Kalman model.
 * - Ensure measured is valid (non-NULL) and contains meaningful positions; garbage inputs will corrupt
 *   the state.
 */
void UpdateKalmanFilter(KalmanState *ks, const PClud *measured, float dt, const mcu_setting_t *setting);



/**
 * @brief Kalman predict-only step without measurement update, with optional velocity damping.
 * @details
 * This function advances the Kalman state by performing the prediction step for each
 * axis (x, y, z) while skipping the measurement correction. It updates:
 *   - estimated position: @c est = est + vel * dt
 *   - covariance (diagonal): @c P = P + Q_base
 *
 * Additionally:
 *   - Applies velocity damping (drag) to reduce instability, especially on the height axis.
 *   - Increments @b lost_count and invalidates the track (@b ks->valid = 0) if
 *     lost_count exceeds @c MAX_LOST_COUNT.
 *
 * @param[in,out] ks      -- Kalman state to be predicted:
 *                         - reads: ks->velocity, ks->estimated, ks->P, ks->lost_count
 *                         - writes: ks->estimated, ks->velocity, ks->P, ks->lost_count, ks->valid
 * @param[in]     dt      -- Time step in seconds; must be positive to ensure meaningful prediction.
 * @param[in]     setting -- MCU settings structure:
 *                         - @b location: determines which axis is treated as height (z or y).
 *
 * @note
 * - Use this function when no valid measurement is available (e.g., occlusions, detection loss).
 * - Q_base is fixed (0.05f); covariance grows linearly with predict-only steps.
 * - Height axis applies velocity drag (default 10%) to suppress sudden changes.
 * - Track validity is controlled by lost_count; exceeding @b MAX_LOST_COUNT marks the track invalid.
 *
 * @warning
 * - @b dt must be > 0; using zero or extremely small dt can cause numerical issues or negligible motion.
 * - Repeated predict-only steps without corrections will increase uncertainty (P) and may quickly
 *   invalidate the track via lost_count; ensure @b MAX_LOST_COUNT is tuned to your application.
 * - printf is used for logging invalidation; remove or replace for production environments.
 */
void PredictKalmanOnly(KalmanState *ks, float dt, const mcu_setting_t *setting);

//Parallel Task
/**
 * @brief  FreeRTOS task that processes a chunk of detected bins (Capon DOA + Angle CFAR) for parallel execution.
 * @details
 * This task is designed to run on two cores in parallel. The caller splits the global
 * detected bin list into two halves and configures two doa_task instances:
 *
 * Example split (performed by the caller): @n
 *   int num_detected = collect_detected_bins(rcfar_detect, sampl_pts/2, detected_bins); @n
 *   int half = num_detected / 2; @n
 *   // Core 0 processes the first half @n
 *   args0.detected_bins = detected_bins; @n
 *   args0.num_bins      = half; @n
 *   args0.idx_offset    = 0; @n
 *   // Core 1 processes the second half @n
 *   args1.detected_bins = detected_bins + half; @n
 *   args1.num_bins      = num_detected - half; @n
 *   args1.idx_offset    = half; @n
 *   // Start both tasks and wait for both to complete: @n
 *   xEventGroupSetBits(start_event, START_CORE0 | START_CORE1); @n
 *   xEventGroupWaitBits(done_event, DONE_CORE0 | DONE_CORE1, pdTRUE, pdTRUE, portMAX_DELAY); @n
 *
 * Within the task:
 * - Waits for a start event (start_event/start_bit).
 * - Iterates over its assigned subset: i = 0 .. num_bins-1.
 * - For each local index i:
 *   * bin = detected_bins[i]  (global range-bin index)
 *   * Compute Capon DOA:      CalcCapon
 *   * Compute Angle CFAR:     CalcAngleCfar
 *   * Apply Angle CFAR:       ApplyAngleCFAR
 * - Signals completion via done_event/done_bit.
 *
 * The use of (i + idx_offset) for the first dimension of doa_map/acfar_* buffers ensures that
 * the two cores write to disjoint regions, even though both use their local i starting at zero.
 *
 * @param[in]  pvParameters   Pointer to a doa_task_args_t struct providing inputs/outputs:
 *                            - Event synchronization:
 *                              * start_event : Event group to wait on before starting work.
 *                              * start_bit   : Bit mask to wait for (cleared on exit).
 *                              * done_event  : Event group to set upon completion.
 *                              * done_bit    : Bit mask to set when this task finishes.
 *                            - Work partition (parallelism):
 *                              * detected_bins : Pointer to the start of this task's slice
 *                                                 of global detected bin indices.
 *                              * num_bins      : Number of bins in this slice (local loop bound).
 *                              * idx_offset    : Global offset used to index output buffers so
 *                                                 each core writes to a unique region:
 *                                                 out[first_dim] = i + idx_offset.
 *                            - Data/outputs:
 *                              * fft_result_buffer : Input FFT results used by CalcCapon.
 *                              * sampl_pts         : Number of sample points per channel.
 *                              * doa_map           : Output DOA power map [*][NEL][NAZ] indexed by (i + idx_offset).
 *                              * acfar_th          : Output angle CFAR thresholds [*][NEL][NAZ] indexed by (i + idx_offset).
 *                              * acfar_tmpbuf      : Temporary CFAR buffer [*][NEL][NAZ].
 *                              * acfar_detect      : Output binary detection map [*][NEL][NAZ].
 *
 * @note
 * - The task clears start_bit on exit from the wait (pdTRUE) so subsequent iterations will wait
 *   for a new start signal; this supports repeated frames.
 * - Indexing decouples the global bin index (bin) from the buffer first dimension (i + idx_offset),
 *   which enables safe parallel writes by multiple cores while preserving the bin identity.
 * - Ensure that doa_task instances are pinned/balanced appropriately across cores according to
 *   system scheduling requirements.
 *
 * @warning
 * - Buffer sizing: doa_map, acfar_th, acfar_tmpbuf, and acfar_detect must be allocated with a
 *   first dimension large enough to cover (idx_offset + num_bins); NEL and NAZ must match all algorithms.
 * - Index consistency: bin = detected_bins[i] is the global range bin. Downstream consumers (e.g., target
 *   list generation) must use bin when referencing DOA/CFAR maps, not the local i. Mixing 'bin' and
 *   'i + idx_offset' incorrectly can lead to mismatched data.
 * - Concurrency: Each task must write to disjoint buffer regions (enforced by idx_offset). Any shared
 *   structures accessed concurrently must be protected or made per-task to avoid data races.
 * - Event ordering: The producer must set both START_CORE0 and START_CORE1 bits together and wait for
 *   both DONE_CORE0 and DONE_CORE1 bits with waitForAll=pdTRUE; misordered signaling may cause deadlocks
 *   or missed frames.
 */
void doa_task(void *pvParameters);


/**
 * @brief  Collect indices of bins flagged as detected (value == 1).
 * @details
 * Iterates over the CFAR detection mask @b rcfar_detect and copies the indices
 * of detected bins (i.e., entries equal to 1) into @b detected_bins until either
 * all bins have been processed or the capacity @b MAX_RCFAR_DET is reached.
 *
 * @param[in]  rcfar_detect   Pointer to an array of length @b num_bins containing binary
 *                            detection flags (1 = detected, 0 = not detected).
 * @param[in]  num_bins       Total number of bins to scan in @b rcfar_detect.
 * @param[out] detected_bins  Output array to store indices of detected bins. Must have
 *                            capacity for at least @b MAX_RCFAR_DET entries.
 *
 * @return The number of detected bin indices written into @b detected_bins.
 *
 * @note
 * - Only entries equal to 1 are considered detections.
 * - Writes are bounded by @b MAX_RCFAR_DET to avoid buffer overflow; additional detections
 *   beyond this limit are ignored.
 * - @b detected_bins must point to valid writable memory.
 *
 * @warning
 * - Ensure @b detected_bins has sufficient capacity; exceeding @b MAX_RCFAR_DET would otherwise
 *   lead to memory corruption (the function guards against this by stopping early).
 * - @b rcfar_detect and @b detected_bins must not be NULL.
 */
int collect_detected_bins(
    const uint8_t *rcfar_detect,
    int num_bins,
    int *detected_bins
);


/**
 * @brief  Generate a target list from detected range bins and DOA/ACFAR maps.
 * @details
 * For each detected range bin index in @b detected_bins, this function scans azimuth
 * and elevation indices and, where the ACFAR detection mask indicates a detection
 * (value == 1), it appends a new entry to @b tgt_list containing:
 * - bin index
 * - elevation index
 * - azimuth index
 * - power from @b doa_map at the corresponding indices
 *
 * The output list is capped at @b MAX_TGTLIST entries.
 *
 * @param[out] tgt_list      Output array of targets. Each entry receives {bin, el, az, power}.
 *                           Must have capacity for at least @b MAX_TGTLIST entries.
 * @param[in]  doa_map       3D array [NEL][NAZ] per bin providing power values (e.g., DOA map).
 *                           The first dimension corresponds to the range bin index.
 * @param[in]  acfar_detect  3D array [NEL][NAZ] per bin providing binary detection flags
 *                           (1 = detected). The first dimension corresponds to the range bin index.
 * @param[in]  detected_bins Array of range bin indices previously collected (length >= @b num_detected).
 * @param[in]  num_detected  Number of valid entries in @b detected_bins to process.
 *
 * @return The number of targets written into @b tgt_list (capped by @b MAX_TGTLIST).
 *
 * @note
 * - The function iterates elevation (0..NEL-1) and azimuth (0..NAZ-1) for each detected bin.
 * - Output is bounded by @b MAX_TGTLIST to avoid overflow.
 * - Ensure @b doa_map and @b acfar_detect share the same indexing convention for (bin, el, az).
 *
 * @warning
 * - @b tgt_list must have sufficient capacity; otherwise entries beyond @b MAX_TGTLIST are dropped.
 * - The indexing must be consistent: the bin index used to access @b acfar_detect and @b doa_map
 *   should match @b detected_bins[idx]. If mismatched (e.g., using @b idx instead of @b bin),
 *   targets will be incorrectly mapped.
 * - All pointers must be valid and arrays sized at least as specified by @b NEL and @b NAZ.
 */
int generate_tgt_list(
    TargetList *tgt_list,
    float (*doa_map)[NEL][NAZ],
    uint8_t (*acfar_detect)[NEL][NAZ],
    int *detected_bins,
    int num_detected
);

#endif // INCLUDE_LIB_CAPON_H