#version 330 core

in vec2 local_pos;
in vec4 instance_color;

uniform bool u_instanced;
uniform bool u_round;

in float round;

out vec4 frag_color;

void main() {
    frag_color = instance_color;

    if (round == 1.0 && u_instanced) {
        float radius = 0.5;
        float dist = length(local_pos);

        float edge = fwidth(dist);
        float alpha = 1.0 - smoothstep(radius - edge, radius + edge, dist);
        frag_color = vec4(instance_color.rgb, instance_color.a * alpha);
        return;
    }

    if (u_round && !u_instanced) {
        float radius = 0.5;
        float dist = length(local_pos);

        float edge = fwidth(dist);
        float alpha = 1.0 - smoothstep(radius - edge, radius + edge, dist);
        frag_color = vec4(instance_color.rgb, instance_color.a * alpha);
    }
}