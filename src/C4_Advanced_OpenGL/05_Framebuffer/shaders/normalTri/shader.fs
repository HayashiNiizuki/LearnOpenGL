#version 330 core

in vec3 FragPos;
in vec3 FragNormal;

out vec4 FragColor;

uniform vec3 objColor;
uniform vec3 lightColor;
uniform vec3 lightPos;
uniform vec3 viewPos;

struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
}; 
  
uniform Material material;

void main() {
  vec3 ambientSum = material.ambient * lightColor;

  vec3 normal = normalize(FragNormal);
  vec3 lightDir = normalize(lightPos - FragPos);
  vec3 viewDir = normalize(viewPos - FragPos);
  float diffuseS = max(dot(normal, lightDir), 0.0);
  vec3 diffuseSum = diffuseS * lightColor * material.diffuse;

  // Blinn-Phong
  float specS = 0.0;
  vec3 halfSum = lightDir + viewDir;
  if (diffuseS > 0.0 && dot(halfSum, halfSum) > 0.0) {
    vec3 halfwayDir = normalize(halfSum);
    specS = pow(max(dot(normal, halfwayDir), 0.0), material.shininess);
  }
  vec3 specSum = specS * lightColor * material.specular;

  vec3 result = (ambientSum + diffuseSum + specSum) * objColor;
  FragColor = vec4(result, 1.0f);
}
