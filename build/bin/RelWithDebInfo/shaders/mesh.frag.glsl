#version 410 core

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vTexCoord;

uniform vec3  uCamPos;
uniform vec3  uBaseColor;
uniform float uMetalness;
uniform float uRoughness;

out vec4 FragColor;

// ── Lights (hardcoded for now, will become UBO later) ────────────────────────
const vec3 LIGHT_DIR_1  = normalize(vec3( 0.6,  1.0,  0.5));
const vec3 LIGHT_COL_1  = vec3(1.0, 0.98, 0.95) * 2.2;
const vec3 LIGHT_DIR_2  = normalize(vec3(-0.8,  0.3, -0.5));
const vec3 LIGHT_COL_2  = vec3(0.3, 0.8,  0.75) * 0.5; // Rim (cyan)
const vec3 AMBIENT      = vec3(0.06, 0.07, 0.10);

// Simple Blinn-Phong with roughness→shininess mapping
vec3 blinnPhong(vec3 N, vec3 V, vec3 L, vec3 lightColor,
                vec3 albedo, float metalness, float roughness)
{
    float shininess = pow(2.0, (1.0 - roughness) * 10.0 + 1.0);

    vec3  H         = normalize(V + L);
    float NdotL     = max(dot(N, L), 0.0);
    float NdotH     = max(dot(N, H), 0.0);

    vec3 diffColor  = albedo * (1.0 - metalness);
    vec3 specColor  = mix(vec3(0.04), albedo, metalness);

    vec3 diffuse    = diffColor * NdotL;
    vec3 specular   = specColor * pow(NdotH, shininess) * NdotL;

    return lightColor * (diffuse + specular);
}

void main()
{
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uCamPos - vWorldPos);

    vec3 color = AMBIENT * uBaseColor;

    color += blinnPhong(N, V, LIGHT_DIR_1, LIGHT_COL_1, uBaseColor, uMetalness, uRoughness);
    color += blinnPhong(N, V, LIGHT_DIR_2, LIGHT_COL_2, uBaseColor, uMetalness, uRoughness);

    // Tone mapping (Reinhard)
    color = color / (color + vec3(1.0));

    // Gamma correction
    color = pow(color, vec3(1.0 / 2.2));

    FragColor = vec4(color, 1.0);
}
