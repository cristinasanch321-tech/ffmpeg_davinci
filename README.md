# ffmpeg_davinci — FFmpeg Encoder Plugin para DaVinci Resolve (macOS)

Fork personalizado de [ipnostudio/davinci-ffmpeg-encoder](https://github.com/ipnostudio/davinci-ffmpeg-encoder) (a su vez fork del original de [Edvin Nilsson](https://github.com/EdvinNilsson/ffmpeg_encoder_plugin)), ajustado para producir exportaciones **compatibles con QuickTime/VLC y equivalentes a HandBrake**.

## Cambios respecto al upstream

1. **x264 defaults estilo HandBrake**: CRF 23→**20**, preset medium→**fast**, GOP 30→**240** (10 s a 24 fps, min-keyint automático = 24).
2. **GOP cerrada siempre** en x264 por software (antes solo en CBR); equivalente a HandBrake que nunca usa open-GOP.
3. **x265 defaults alineados** con x264: CRF 20, preset fast.
4. **Aviso en la UI**: los formatos 4:4:4 se muestran como `x264 8-bit 4:4:4 (FFmpeg) [no QuickTime]` — el perfil High 4:4:4 Predictive no lo decodifica QuickTime/AVFoundation y VLC va a tirones (solo software).

> ⚠️ El plugin solo codifica; el contenedor (MP4/MOV/MKV) lo escribe Resolve. Para audio compatible elegir en la pestaña **Audio → Codec → AAC** (no MP3).

## Instalación (binario macOS arm64 precompilado)

1. Copiar `dist/macos/ffmpeg_encoder_plugin.dvcp` dentro de un bundle:
   ```
   ffmpeg_encoder_plugin.dvcp.bundle/Contents/MacOS/ffmpeg_encoder_plugin.dvcp
   ```
2. Copiar el bundle a:
   ```
   /Library/Application Support/Blackmagic Design/DaVinci Resolve/IOPlugins/
   ```
3. Reiniciar DaVinci Resolve Studio. En Deliver → Codec H.264 → Encoder `x264 8-bit 4:2:0 (FFmpeg)`.

El binario enlaza dinámicamente con FFmpeg de Homebrew (`/opt/homebrew/opt/ffmpeg/lib/`). Requisitos: macOS arm64, [Homebrew FFmpeg](https://formulae.brew.sh/formula/ffmpeg) instalado.

## Compilar en macOS

```bash
brew install cmake ffmpeg
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

Produce `build/ffmpeg_encoder_plugin.dvcp` (arm64).

## Entrega recomendada (equivalente a HandBrake "Fast")

| Ajuste | Valor |
|---|---|
| Encoder | x264 8-bit 4:2:0 (FFmpeg) |
| Quality Control | Constant Rate Factor |
| Factor | 20 |
| Encoder Preset | fast |
| Keyframe Interval | 240 |
| Perfil / Nivel | Auto / Auto |
| Audio | AAC LC (FFmpeg), 256–320 kb/s |

## Licencia

GPL-3.0 (heredada del proyecto original). Ver [README-UPSTREAM.md](README-UPSTREAM.md) para la documentación original.
