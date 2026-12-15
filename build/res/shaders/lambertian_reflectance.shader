#shader vertex
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 n;

uniform float uTime;
out float lightIntensity;
vec3 rotateDiagonal(vec3 pos, float t)
{
    return vec3((pos.x + pos.y + pos.z) * (1.0-cos(t))/3.0 + pos.x * cos(t) + (pos.z-pos.y)*sin(t)/sqrt(3.0), 
    (pos.x + pos.y + pos.z) * (1.0-cos(t))/3.0 + pos.y * cos(t) + (pos.x-pos.z)*sin(t)/sqrt(3.0), 
    (pos.x + pos.y + pos.z) * (1.0-cos(t))/3.0 + pos.z * cos(t) + (pos.y-pos.x)*sin(t)/sqrt(3.0));
}

void main()
{
    vec3 animatedPos = rotateDiagonal(aPos, uTime);
    vec3 animatedNormal = normalize(rotateDiagonal(n, uTime));
    vec3 L = normalize(vec3(-1.0, 1.0, -1.0));
    lightIntensity = max(0.1, dot(animatedNormal, L));
    gl_Position = vec4(animatedPos, 1.0);
    
}

#shader fragment
#version 330 core
out vec4 FragColor;

uniform vec4 uColor;
in float lightIntensity;

void main()
{
    vec3 baseColor = vec3(0.8,0.3,0.02);

    FragColor = vec4(lightIntensity * baseColor, 1.0);
}