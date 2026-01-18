#version 330 core

layout(location = 0) in vec2 i_vpos;
layout(location = 1) in vec2 i_tex;

uniform bool u_instanced;

uniform vec3  u_pos;
uniform vec2  u_scale;
uniform float u_rot;
uniform vec4  u_color;

layout(location = 2) in vec3  i_pos;
layout(location = 3) in vec2  i_scale;
layout(location = 4) in float i_rot;
layout(location = 5) in vec4  i_color;
layout(location = 6) in float i_round;

uniform mat4 u_view;
uniform mat4 u_proj;

out vec2  local_pos;
out vec2  tex_coord;
out vec4  instance_color;
out float round;

void main() {
    vec3  pos   = u_instanced ? i_pos   : u_pos;
    vec2  scale = u_instanced ? i_scale : u_scale;
    float rot   = u_instanced ? i_rot   : u_rot;
    vec4  color = u_instanced ? i_color : u_color;

    local_pos  = i_vpos;
    instance_color = color;
    round = i_round;

    float c = cos(rot);
    float s = sin(rot);
    mat2 r = mat2(c, -s, s, c);

    vec2 world = r * (i_vpos * scale) + pos.xy;

    gl_Position = u_proj * u_view * vec4(world, pos.z, 1.0);
}