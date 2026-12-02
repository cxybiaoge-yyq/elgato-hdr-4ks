import AppKit
import AVFoundation
import CoreMedia
import CoreVideo
import VideoToolbox
import Metal
import QuartzCore

enum ColorMode: String { case pq, hlg, sdr }
/// smooth: frames paced onto an even vsync grid (adds a ~34 ms cushion). game: drawn on arrival, shown at the next
/// vsync (no tearing). immediate: drawn on arrival without vsync (lowest latency, can tear in full screen).
enum Presentation: String { case smooth, game, immediate }
/// format: the card's UVC format index (4K S: 5 = 10-bit P010, 2 = 8-bit NV12, which the helper widens to P010).
/// sdr: an 8-bit mode; the picture is shown and recorded as SDR (BT.709) whatever the colour setting says.
/// rawHDR: an 8-bit NV12 mode with the card's tone mapping switched off, so the picture is the source's PQ signal at 8 bits.
struct Mode { let name: String; let frame: Int; let fps: Double; var format: Int = 5; var sdr: Bool = false; var rawHDR: Bool = false }
// Elgato 4K S: P010 is format 5 with two frames (1 = 1920x1080, 2 = 1280x720), each at 60/50/30/25 fps.
let modes: [Mode] = [
    Mode(name: "1080p 60", frame: 1, fps: 60),
    Mode(name: "1080p 50", frame: 1, fps: 50),
    Mode(name: "1080p 30", frame: 1, fps: 30),
    Mode(name: "720p 60", frame: 2, fps: 60),
    // 8-bit NV12 (format 2): frame 1 = 3840x2160 (30/25 fps), frame 3 = 2560x1440 (60/50/30/25 fps). No HDR at these sizes.
    Mode(name: "4K 30 SDR", frame: 1, fps: 30, format: 2, sdr: true),
    Mode(name: "1440p 60 SDR", frame: 3, fps: 60, format: 2, sdr: true),
    // Experimental: 4K NV12 with tone mapping off = the PS5's PQ picture at 8 bits (may band in smooth gradients). Kept last so saved mode numbers stay valid.
    Mode(name: "4K 30 HDR 8-bit", frame: 1, fps: 30, format: 2, rawHDR: true),
]

