// swift-tools-version: 5.9
import PackageDescription

let package = Package(
    name: "KettuVoiceFX",
    platforms: [.iOS(.v15), .macOS(.v12)],
    products: [.library(name: "KettuVoiceFX", targets: ["KettuVoiceFX"])],
    targets: [
        .target(name: "KettuVoiceFX"),
        .testTarget(name: "KettuVoiceFXTests", dependencies: ["KettuVoiceFX"])
    ]
)