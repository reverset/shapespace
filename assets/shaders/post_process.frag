#version 330

// adapted from previous projects and various online resources

in vec2 fragTexCoord;

uniform sampler2D texture0;

// 0 = no hurt vignette, 1 = full
uniform float hurt = 0.0;

uniform float bloomThreshold = 0.6;
uniform float bloomIntensity = 1.0;
uniform float vignetteStrength = 0.4;
uniform float aberrationStrength = 0.02;

out vec4 finalColor;

const vec3 HURT_COLOR = vec3(0.65, 0.0, 0.03);

const int TAPS = 9;
const float OFFSETS[TAPS] = float[](-7.5, -5.5, -3.5, -1.5, 0.0, 1.5, 3.5, 5.5, 7.5);
const float WEIGHTS[TAPS] = float[](0.0363, 0.0807, 0.1404, 0.1910, 0.1032, 0.1910, 0.1404, 0.0807, 0.0363);

vec3 brightPart(vec3 color) {
    float brightness = max(color.r, max(color.g, color.b));
    return color * smoothstep(bloomThreshold, 1.0, brightness);
}

vec3 bloom(vec2 uv, vec2 texel) {
    vec3 sum = vec3(0.0);
    for (int y = 0; y < TAPS; y++) {
        for (int x = 0; x < TAPS; x++) {
            vec2 offset = vec2(OFFSETS[x], OFFSETS[y]) * texel;
            sum += brightPart(texture(texture0, uv + offset).rgb) * WEIGHTS[x] * WEIGHTS[y];
        }
    }
    return sum;
}

vec3 chromaticAberration(vec2 uv, vec2 fromCenter) {
    // grows with distance
    vec2 shift = fromCenter * dot(fromCenter, fromCenter) * aberrationStrength;
    return vec3(
        texture(texture0, uv + shift).r,
        texture(texture0, uv).g,
        texture(texture0, uv - shift).b
    );
}

void main() {
    vec2 uv = fragTexCoord;
    vec2 texel = 1.0 / vec2(textureSize(texture0, 0));
    vec2 fromCenter = uv - 0.5;
    float edge = length(fromCenter) * 1.41421356;

    vec3 color = chromaticAberration(uv, fromCenter);

    vec3 glow = clamp(bloom(uv, texel) * bloomIntensity, 0.0, 1.0);
    color = 1.0 - (1.0 - color) * (1.0 - glow);

    color *= 1.0 - vignetteStrength * smoothstep(0.45, 1.0, edge);

    float hurtMask = smoothstep(0.35, 0.95, edge) * clamp(hurt, 0.0, 1.0);
    color = mix(color, HURT_COLOR, hurtMask * 0.85);

    finalColor = vec4(color, 1.0);
}
