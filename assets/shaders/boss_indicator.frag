#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;

uniform float time = 0.0;      // seconds since indicator start
uniform float duration = 3.0;
uniform vec2 size = vec2(450.0, 32.0);
uniform float textWidth = 0.0;

out vec4 finalColor;

const float OPEN_TIME = 0.22;
const float CLOSE_TIME = 0.28;
const float BEAT_PERIOD = 0.85;
const float BORDER = 3.0;

const vec3 DEEP = vec3(0.22, 0.0, 0.02);
const vec3 CRIMSON = vec3(0.62, 0.02, 0.05);
const vec3 HOT = vec3(1.0, 0.22, 0.12);
const vec3 WHITE_HOT = vec3(1.0, 0.92, 0.85);

float easeOutBack(float x) {
    const float c1 = 2.2;
    const float c3 = c1 + 1.0;
    float t = x - 1.0;
    return 1.0 + c3 * t * t * t + c1 * t * t;
}

float heartbeat(float t) {
    float phase = mod(t, BEAT_PERIOD);
    float first = exp(-phase * 18.0);
    float second = exp(-max(phase - 0.16, 0.0) * 22.0) * step(0.16, phase) * 0.7;
    return first + second;
}

void main() {
    float closeStart = duration - CLOSE_TIME;
    float openT = clamp(time / OPEN_TIME, 0.0, 1.0);
    float closeT = clamp((time - closeStart) / CLOSE_TIME, 0.0, 1.0);

    vec2 halfSize = size * 0.5;

    vec2 px = floor(fragTexCoord * size) + 0.5;
    vec2 c = px - halfSize;

    float openHalfW = halfSize.x * easeOutBack(openT);
    float closeHalfH = mix(halfSize.y, 0.75, smoothstep(0.0, 0.55, closeT));
    float closeHalfW = halfSize.x * (1.0 - smoothstep(0.55, 1.0, closeT));
    float halfW = min(openHalfW, closeHalfW);

    if (abs(c.x) > halfW || abs(c.y) > closeHalfH) discard;

    float vy = abs(c.y) / halfSize.y;
    vec3 col = mix(DEEP, CRIMSON, vy * vy);

    float beat = heartbeat(time);
    col += CRIMSON * beat * 0.45;

    float fromEdge = halfSize.x - abs(c.x);
    float textHalf = textWidth * 0.5 + 10.0;
    float chevZone = max(halfSize.x - textHalf, 0.0);
    if (chevZone > 4.0) {
        float march = time * 40.0;
        float chev = mod(fromEdge + abs(c.y) * 0.9 - march, 14.0);
        float chevMask = step(chev, 5.0) * step(abs(c.y), halfSize.y - BORDER - 1.0);
        float fade = 1.0 - smoothstep(chevZone * 0.35, chevZone, fromEdge);
        col = mix(col, HOT * (0.7 + 0.5 * beat), chevMask * fade);
    }

    float sweepT = mod(time, BEAT_PERIOD) / 0.45;
    float sweepX = mix(-halfSize.x - 30.0, halfSize.x + 30.0, sweepT);
    float slant = c.x - sweepX + c.y * 0.6;
    float sweep = exp(-slant * slant * 0.004) * step(sweepT, 1.0);
    float behindText = 1.0 - 0.6 * (1.0 - smoothstep(textHalf - 20.0, textHalf + 20.0, abs(c.x)));
    col += HOT * sweep * 0.55 * behindText;

    float border = step(halfSize.y - BORDER, abs(c.y));
    float stripe = step(0.5, fract((px.x + px.y * sign(c.y) + time * 36.0) / 12.0));
    vec3 borderCol = mix(vec3(0.06, 0.0, 0.0), HOT * (0.85 + 0.6 * beat), stripe);
    col = mix(col, borderCol, border);

    float innerEdge = step(halfSize.y - BORDER - 1.0, abs(c.y)) * (1.0 - border);
    col = mix(col, HOT * 0.9, innerEdge);

    float flash = 1.0 - smoothstep(0.0, OPEN_TIME * 1.4, time);
    col = mix(col, WHITE_HOT, flash);
    col = mix(col, WHITE_HOT, smoothstep(0.2, 0.6, closeT));

    finalColor = vec4(col, fragColor.a * colDiffuse.a);
}
