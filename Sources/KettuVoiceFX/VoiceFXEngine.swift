import Foundation

public enum VoiceFXMode: Sendable { case bypass, robot, deep, chipmunk }

/// PCM effect processor only. It does not capture, route, or transmit microphone audio.
public final class VoiceFXEngine: @unchecked Sendable {
    public let sampleRate: Float
    public let channels: Int
    public var mode: VoiceFXMode = .bypass
    public var robotFrequency: Float = 38
    public var robotMix: Float = 0.75
    public var pitchRatio: Float = 0.82
    private var phase: Float = 0

    public init(sampleRate: Float, channels: Int) {
        self.sampleRate = max(1, sampleRate)
        self.channels = max(1, channels)
    }

    /// Mutates an interleaved Float32 PCM buffer in place.
    public func process(_ samples: inout [Float]) {
        guard samples.count >= channels, samples.count % channels == 0 else { return }
        switch mode {
        case .bypass: return
        case .robot: processRobot(&samples)
        case .deep: processVariableRate(&samples, ratio: min(max(pitchRatio, 0.5), 0.98))
        case .chipmunk: processVariableRate(&samples, ratio: min(max(1 / max(pitchRatio, 0.5), 1.02), 2.0))
        }
    }

    private func processRobot(_ samples: inout [Float]) {
        let frequency = min(max(robotFrequency, 1), sampleRate * 0.45)
        let mix = min(max(robotMix, 0), 1)
        let step = 2 * Float.pi * frequency / sampleRate
        for i in samples.indices {
            let carrier = sin(phase)
            samples[i] = samples[i] * (1 - mix) + samples[i] * carrier * mix
            phase += step
            if phase >= 2 * Float.pi { phase -= 2 * Float.pi }
        }
    }

    /// Experimental lo-fi pitch/speed shift. Not formant-preserving.
    private func processVariableRate(_ samples: inout [Float], ratio: Float) {
        let frames = samples.count / channels
        guard frames > 1 else { return }
        let source = samples
        var position: Float = 0
        for frame in 0..<frames {
            let base = Int(position) % frames
            let next = (base + 1) % frames
            let fraction = position - floor(position)
            for channel in 0..<channels {
                let a = source[base * channels + channel]
                let b = source[next * channels + channel]
                samples[frame * channels + channel] = a + (b - a) * fraction
            }
            position += ratio
            if position >= Float(frames) { position -= Float(frames) }
        }
    }
}