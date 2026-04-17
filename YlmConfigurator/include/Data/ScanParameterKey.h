//          Copyright 2024 HOKUYO AUTOMATIC CO.,LTD.

#ifndef SCAN_PARAMETER_KEY_H
#define SCAN_PARAMETER_KEY_H

class ScanParameterKey
{
public:
    static constexpr const char *angle = "angle_range";
    static constexpr const char *angleMin = "angle_min";
    static constexpr const char *angleMax = "angle_max";
    static constexpr const char *stepMin = "step_min";
    static constexpr const char *stepMax = "step_max";
    static constexpr const char *low = "low";
    static constexpr const char *high = "high";
    static constexpr const char *options = "options";
    static constexpr const char *fps = "fps_multiple";
    static constexpr const char *frameRate = "frame_rate_hz";
    static constexpr const char *laserPower = "laser_power_percent";
    static constexpr const char *integrated = "inte_time_us";
    static constexpr const char *maxRange = "max_range_m";
    static constexpr const char *binning = "binning";
    static constexpr const char *thr = "snr_threshold";
    static constexpr const char *nn = "nn_level";
    static constexpr const char *userTag = "user_tag";
    static constexpr const char *interleave = "interleave";
    static constexpr const char *dspMode = "dsp_mode";
    static constexpr const char *hdrThr = "hdr_threshold";
    static constexpr const char *hdrLaserPower = "hdr_laser_power_percent";
    static constexpr const char *hdrIntegrated = "hdr_inte_time_us";
};

#endif // ! SCAN_PARAMETER_KEY_H
