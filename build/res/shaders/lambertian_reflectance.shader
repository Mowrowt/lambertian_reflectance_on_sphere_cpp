#shader vertex
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 n;

uniform mat3 uRotation;
out float lightIntensity;


void main()
{
    vec3 animatedPos = uRotation*  aPos;
    vec3 animatedNormal = normalize(uRotation*n);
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