import AppKit
// Read-only: prints each display macOS currently sees and how much HDR headroom it offers.
let f = DateFormatter(); f.dateFormat = "yyyy-MM-dd HH:mm:ss"
print("##### edr probe \(f.string(from: Date()))")
for (i, s) in NSScreen.screens.enumerated() {
    let px = s.frame.size, scale = s.backingScaleFactor
    print("screen \(i): \"\(s.localizedName)\" \(Int(px.width))x\(Int(px.height)) pt, scale \(scale) -> \(Int(px.width*scale))x\(Int(px.height*scale)) px, max \(s.maximumFramesPerSecond) Hz")
    print("   EDR now: \(s.maximumExtendedDynamicRangeColorComponentValue)   EDR potential: \(s.maximumPotentialExtendedDynamicRangeColorComponentValue)   EDR reference: \(s.maximumReferenceExtendedDynamicRangeColorComponentValue)")
    print("   color space: \(s.colorSpace?.localizedName ?? "?")")
}
print("(EDR potential 1.0 = SDR only; above 1.0 = the display can show highlights that many times brighter than UI white)")
