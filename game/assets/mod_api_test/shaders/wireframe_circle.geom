#version 330 core

layout(points) in;
layout(line_strip, max_vertices = 65) out;

in float i_fRadius[];

uniform vec2 u_vScreenInv; // vec2(2.0 / width, -2.0 / height)

const float TWO_PI = 6.28318530718;

void main() {
    vec2  center = gl_in[0].gl_Position.xy;
    float radius = i_fRadius[0];

    if (radius <= 0.0) {
        return;
    }

    int segments = clamp(int(radius * 0.75), 16, 64);
    float stepAngle = TWO_PI / float(segments);

    for (int i = 0; i <= segments; i++) {
        float angle = float(i) * stepAngle;
        vec2 offset = vec2(cos(angle), sin(angle)) * radius;
        vec2 pxPos  = center + offset + vec2(0.5);
        vec2 ndc    = pxPos * u_vScreenInv + vec2(-1.0, 1.0);

        gl_Position = vec4(ndc, 0.0, 1.0);
        EmitVertex();
    }

    EndPrimitive();
}
