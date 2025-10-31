#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

uniform sampler2D texture_diffuse1; // 可选纹理
uniform vec3 emissionColor;          // 发光颜色
uniform float emissionStrength;      // 发光强度
uniform float alpha;                 // 透明度

uniform vec3 lightPos;               // 场景光源位置
uniform vec3 viewPos;                // 摄像机位置
uniform bool useTexture;             // 是否使用纹理

void main()
{
    vec3 color = useTexture ? texture(texture_diffuse1, TexCoords).rgb : vec3(0.2, 0.2, 0.5);

    // 基础 Lambert 光照
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * color;

    // 自发光
    vec3 emission = emissionColor * emissionStrength;

    vec3 result = diffuse + emission;

    FragColor = vec4(result, alpha);
}
