import XCTest
@testable import KettuVoiceFX

final class VoiceFXEngineTests: XCTestCase {
    func testBypassLeavesSamplesUnchanged() {
        let engine = VoiceFXEngine(sampleRate: 48_000, channels: 1)
        var samples: [Float] = [0, 0.25, -0.5, 1]
        let original = samples
        engine.process(&samples)
        XCTAssertEqual(samples, original)
    }

    func testRobotProducesFiniteChangedOutput() {
        let engine = VoiceFXEngine(sampleRate: 48_000, channels: 1)
        engine.mode = .robot
        var samples = (0..<512).map { sin(Float($0) * 0.08) }
        let original = samples
        engine.process(&samples)
        XCTAssertTrue(samples.allSatisfy { $0.isFinite })
        XCTAssertNotEqual(samples, original)
    }

    func testStereoChipmunkKeepsBufferShape() {
        let engine = VoiceFXEngine(sampleRate: 48_000, channels: 2)
        engine.mode = .chipmunk
        var samples = (0..<1024).map { sin(Float($0) * 0.04) }
        engine.process(&samples)
        XCTAssertEqual(samples.count, 1024)
        XCTAssertTrue(samples.allSatisfy { $0.isFinite })
    }

    func testMalformedInterleavedBufferIsIgnored() {
        let engine = VoiceFXEngine(sampleRate: 48_000, channels: 2)
        engine.mode = .robot
        var samples: [Float] = [0.1, 0.2, 0.3]
        let original = samples
        engine.process(&samples)
        XCTAssertEqual(samples, original)
    }
}