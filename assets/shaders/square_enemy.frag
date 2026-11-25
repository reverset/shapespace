#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;
uniform float gameTime;

out vec4 finalColor;

const float GRID = 10.0;

void main() {
    float time = gameTime;

    // snap to the art pixel grid, p is in art pixels with the center at 0
    vec2 p = floor(fract(fragTexCoord) * GRID) + 0.5 - GRID * 0.5;
    vec2 a = abs(p);
    float ring = max(a.x, a.y); // square distance, 0.5 to 4.5

    // chipped corners
    if (a.x + a.y > 8.5) discard;

    vec3 tint = fragColor.rgb * colDiffuse.rgb * texture(texture0, fragTexCoord).rgb;
    vec3 hot = mix(tint, vec3(1.0, 0.95, 0.75), 0.75);

    vec3 col;

    if (ring > 4.0) {
        col = tint * 0.2; // outline
    } else if (ring > 3.0) {
        col = tint * ((p.x + p.y < 0.0) ? 1.0 : 0.55);
    } else {
        float dist = length(p);
        float falloff = exp(-dist * dist * 0.22);

        float ripple = sin(dist * 1.6 - time * 2.5);
        float twinkle = sin(time * 3.0 + (p.x + p.y * 17.0) * 6.2831853);
        float glow = clamp(falloff * (0.8 + 0.2 * ripple + 0.1 * twinkle), 0.0, 1.0);

        col = mix(tint * 0.35, tint, smoothstep(0.0, 0.6, glow));
        col = mix(col, hot, smoothstep(0.45, 1.0, glow));
    }

    finalColor = vec4(col, fragColor.a * colDiffuse.a);
}
