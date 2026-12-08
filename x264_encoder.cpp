#include "x264_encoder.h"

const EncoderInfo X264Encoder::encoderInfo = {
    .UUID{0x10, 0x33, 0x0b, 0xa7, 0x8e, 0xf2, 0x9c, 0xc6, 0x19, 0xa3, 0x56, 0xa7, 0x8a, 0xa5, 0x17, 0xc8},
    .codecGroup = "H.264",
    .fourCC = 'avc1',
    .encoder = "libx264",
    .hwAcceleration = None,
    .qualityModes = CQP | CRF | VBR | CBR,
    // CRF 20 por defecto: equivalente aproximado al ~8000 kb/s que usa el
    // usuario en HandBrake para 1080p (su referencia de calidad).
    .qp = {0, 20, 51},
    .presets =
        {
            {0, "ultrafast"},
            {1, "superfast"},
            {2, "veryfast"},
            {3, "faster"},
            {4, "fast"},
            {5, "medium"},
            {6, "slow"},
            {7, "slower"},
            {8, "veryslow"},
        },
    // "fast": mismo preset x264 que usan las exportaciones de HandBrake del
    // usuario (ref=2 subme=6 8x8dct=0 según el SEI de sus archivos).
    .defaultPreset = 4,
    .customParamsKey = "x264-params",
    .formats =
        {
            {
                .codecName = "x264 8-bit 4:2:0 (FFmpeg)",
                .bitDepth = 8,
                .colorModel = clrNV12,
                .hSubsampling = 2,
                .vSubsampling = 2,
                .pixelFormat = AV_PIX_FMT_NV12,
            },
            {
                .codecName = "x264 10-bit 4:2:0 (FFmpeg)",
                .bitDepth = 10,
                .colorModel = clrNV12,
                .hSubsampling = 2,
                .vSubsampling = 2,
                .pixelFormat = AV_PIX_FMT_YUV420P10LE,
                .srcPixelFormat = AV_PIX_FMT_P010,
            },
            {
                .codecName = "x264 8-bit 4:2:2 (FFmpeg)",
                .bitDepth = 8,
                .colorModel = clrUYVY,
                .hSubsampling = 2,
                .vSubsampling = 1,
                .pixelFormat = AV_PIX_FMT_YUV422P,
                .srcPixelFormat = AV_PIX_FMT_UYVY422,
            },
            {
                .codecName = "x264 10-bit 4:2:2 (FFmpeg)",
                .bitDepth = 16,
                .colorModel = clrYUVp,
                .hSubsampling = 2,
                .vSubsampling = 1,
                .pixelFormat = AV_PIX_FMT_YUV422P10LE,
                .srcPixelFormat = AV_PIX_FMT_YUV422P16LE,
            },
            {
                // Perfil High 4:4:4 Predictive: QuickTime/AVFoundation y los
                // decodificadores por hardware NO lo reproducen.
                .codecName = "x264 8-bit 4:4:4 (FFmpeg) [no QuickTime]",
                .bitDepth = 8,
                .colorModel = clrYUVp,
                .hSubsampling = 1,
                .vSubsampling = 1,
                .pixelFormat = AV_PIX_FMT_YUV444P,
            },
            {
                // Ídem: solo decodificable por software (VLC lento).
                .codecName = "x264 10-bit 4:4:4 (FFmpeg) [no QuickTime]",
                .bitDepth = 16,
                .colorModel = clrYUVp,
                .hSubsampling = 1,
                .vSubsampling = 1,
                .pixelFormat = AV_PIX_FMT_YUV444P10LE,
                .srcPixelFormat = AV_PIX_FMT_YUV444P16LE,
            },
        },
    .supportsProfile = true,
    .supportsLevel   = true,
    .supportsGOP     = true,
};

X264Encoder::X264Encoder(const int formatIndex) {
    FFmpegEncoder::encoderInfo = encoderInfo;
    FFmpegEncoder::formatIndex = formatIndex;
}

StatusCode X264Encoder::RegisterCodecs(HostListRef* list) { return FFmpegEncoder::RegisterCodecs(list, encoderInfo); }

StatusCode X264Encoder::GetEncoderSettings(HostPropertyCollectionRef* values, HostListRef* settingsList) {
    return FFmpegEncoder::GetEncoderSettings(values, settingsList, encoderInfo);
}
