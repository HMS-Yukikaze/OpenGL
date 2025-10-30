#version 330 core
out vec4 FragColor;

in vec2 TexCoords;
in vec3 Normal;
in vec3 FragPos;

uniform sampler2D texture1;

// 摄像机位置 (用于镜面反射计算)
uniform vec3 viewPos;

// ======================= 材质结构体 =======================
// 这里使用漫反射贴图的颜色作为材质的主体颜色 (diffuse/ambient)
struct Material {
    // vec3 ambient;  // 环境光反射率
    sampler2D diffuse; // 漫反射贴图
    vec3 specular; // 镜面反射颜色 (例如: 0.5, 0.5, 0.5)
    float shininess; // 镜面高光强度 (例如: 32.0)
}; 
uniform Material material;


// ======================= 点光源结构体 =======================
struct PointLight {
    vec3 position; // 世界空间位置
    vec3 ambient;  // 环境光颜色/强度 (例如: 0.1, 0.1, 0.1)
    vec3 diffuse;  // 漫反射颜色/强度 (例如: 0.8, 0.8, 0.8)
    vec3 specular; // 镜面反射颜色/强度 (例如: 1.0, 1.0, 1.0)
    
    // 衰减因子 (这里不实现)
    // float constant;
    // float linear;
    // float quadratic;
};
#define NR_POINT_LIGHTS 2
uniform PointLight pointLights[NR_POINT_LIGHTS];


// ======================= 光照计算函数 =======================
vec3 CalcPointLight(PointLight light, vec3 norm, vec3 viewDir, vec3 texColor)
{
    vec3 lightDir = normalize(light.position - FragPos);
    
    // 1. 环境光 (Ambient)
    // 使用贴图颜色作为环境反射率
    vec3 ambient = light.ambient * texColor;
    
    // 2. 漫反射 (Diffuse)
    float diff = max(dot(norm, lightDir), 0.0);
    // 使用贴图颜色作为漫反射反射率
    vec3 diffuse = light.diffuse * diff * texColor;
    
    // 3. 镜面反射 (Specular)
    vec3 reflectDir = normalize(reflect(-lightDir, norm));  
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 specular = light.specular * spec * material.specular;  

    // 4. 衰减 (这里简化, 仅使用恒定强度)
    // float distance    = length(light.position - FragPos);
    // float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));    
    // ambient  *= attenuation;
    // diffuse  *= attenuation;
    // specular *= attenuation;  

    return (ambient + diffuse + specular);
}


void main()
{
    // 获取贴图颜色
    vec3 texColor = texture(material.diffuse, TexCoords).rgb;

    // 预处理
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos); // 观察方向

    vec3 result = vec3(0.0);

    // 计算点光源贡献
    for(int i = 0; i < NR_POINT_LIGHTS; i++)
        result += CalcPointLight(pointLights[i], norm, viewDir, texColor);    

    FragColor = vec4(result, 1.0);
}
