#version 330 core

layout(points) in;
layout(triangle_strip, max_vertices = 128) out;

in float i_fRadius[];

uniform vec2 u_vScreenInv;

const float PI = 3.14159265359;

void main() {
    vec2  center = gl_in[0].gl_Position.xy;
    float radius = i_fRadius[0];

    if (radius <= 0.0) {
        return;
    }

    int segments = clamp(int(radius * 0.75), 16, 64);
    float stepAngle = PI / float(segments - 1);

    for (int i = 0; i < segments; i++) {
        float angle = float(i) * stepAngle;
        float c = cos(angle) * radius;
        float s = sin(angle) * radius;

        vec2 topPx  = center + vec2(c, -s);
        gl_Position = vec4(topPx * u_vScreenInv + vec2(-1.0, 1.0), 0.0, 1.0);
        EmitVertex();

        vec2 botPx  = center + vec2(c, s);
        gl_Position = vec4(botPx * u_vScreenInv + vec2(-1.0, 1.0), 0.0, 1.0);
        EmitVertex();
    }

    EndPrimitive();
}
