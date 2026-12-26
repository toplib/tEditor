#pragma once

#include <string_view>

#define LC_TEDITOR_VERSION_STRING "0.0.1"
#define LC_TEDITOR_VERSION_MAJOR 0
#define LC_TEDITOR_VERSION_MINOR 0
#define LC_TEDITOR_VERSION_HOTFIX 1

#define LC_TEDITOR_BUILD "dev"

#define LC_TEDITOR_META_FILE_EXTENSION ".meta"

inline constexpr std::string_view fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;

uniform sampler2D m_texture;

in vec2 TexCoord;
in vec3 Normal;
in vec3 FragPos;


void main()
{
    FragColor = texture(m_texture, TexCoord);
}
    )";

inline constexpr std::string_view vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in vec3 aNormal;

uniform mat4 uModel;
uniform mat4 uViewProjection;

out vec2 TexCoord;
out vec3 Normal;
out vec3 FragPos;
void main()
{
    gl_Position = uViewProjection * uModel * vec4(aPos, 1.0);
    TexCoord = vec2(aTexCoord.x, aTexCoord.y);
    Normal = aNormal;
    FragPos = aPos;
}
    )";
