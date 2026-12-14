#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<fstream>
#include<string>
#include<cmath>
#include<sstream>
#include <vector>

struct ShaderProgramSource
{
    std::string VertexSource;
    std::string FragmentSource;
};

static ShaderProgramSource ParseShader(const std::string& filepath)
{
    std::ifstream stream(filepath);

    enum class ShaderType
    {
        NONE = -1, VERTEX = 0, FRAGMENT = 1
    };

    std::string line;
    std::stringstream ss[2];

    ShaderType type = ShaderType::NONE;

    while (getline(stream, line))
    {
        if (line.find("#shader") != std::string::npos)
        {
            if (line.find("vertex") != std::string::npos){
                type = ShaderType::VERTEX;
            }
            else if (line.find("fragment") != std::string::npos){
                type = ShaderType::FRAGMENT;
            }
                
        }
        else
        {
            ss[(int)type] << line << "\n";
        }
    }
    return {ss[0].str(), ss[1].str()};
}

static unsigned int CompileShader(unsigned int shader_type, const std::string source_code)
{

    // Här skapar vi en shader och hanterar källkoden
    unsigned int id = glCreateShader(shader_type);
    const char* src = source_code.c_str();

    // Läser in källkoder för vå shader
    glShaderSource(id ,1, &src, nullptr);
    glCompileShader(id);


    // kolla om något gått snett, detta är extrem hjälpsamt
    int result;
    glGetShaderiv(id , GL_COMPILE_STATUS, &result);
    
    if (result == GL_FALSE)
    {
        int length;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
        char* message = (char*)alloca(length * sizeof(char));
        glGetShaderInfoLog(id, length, &length, message);

        std::cout << "Failed to compile " << 
        (shader_type == GL_VERTEX_SHADER ? "vertex" : "fragment")
        << " shader!" << std::endl;
        std::cout << message << std::endl;

        glDeleteShader(id);
        return 0;

    }
    return id;
}

static unsigned int CreateShader(const std::string& vertexShader, const std::string& fragmentShader)
{
    unsigned int program = glCreateProgram();
    unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexShader);
    unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragmentShader);

    glAttachShader(program,vs);
    glAttachShader(program,fs);

    glLinkProgram(program);
    glValidateProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    return program;
}

int main() {

    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


    // Detta kommer bli tre sidor av en kub som vi kan använda för att se om shaders funkar senare :)
    GLfloat vertices[] = {
        //triangel 1
        -0.5f, 0.5f, -0.5f,     0,0,-1.0,
        0.5f, 0.5f, -0.5f,      0,0,-1.0,
        -0.5f, -0.5f, -0.5f,    0,0,-1.0,

        //triangel 2
        -0.5f, -0.5f, -0.5f,    0,0,-1.0,
        0.5f, 0.5f, -0.5f,      0,0,-1.0,
        0.5f, -0.5f, -0.5f,     0,0,-1.0,

        //trainagel 3
        -0.5f, 0.5f, 0.5f,      0,0,1.0,
        0.5f, 0.5f, 0.5f,       0,0,1.0,
        -0.5f, -0.5f, 0.5f,     0,0,1.0,

        //triangel 4
        -0.5f, -0.5f, 0.5f,     0,0,1.0,
        0.5f, 0.5f, 0.5f,       0,0,1.0,
        0.5f, -0.5f, 0.5f,      0,0,1.0,

        //triangel 5
        0.5, -0.5, 0.5,         1.0,0,0,
        0.5, 0.5, 0.5,          1.0,0,0,
        0.5, -0.5, -0.5,        1.0,0,0,

        //triangel 6
        
        0.5, -0.5f, -0.5f,      1.0,0,0,
        0.5, 0.5f, 0.5f,        1.0,0,0,
        0.5, 0.5f, -0.5f,       1.0,0,0,

    };

    // Här skapar vi fönstret som kommer visa våra fina renderingar!
    GLFWwindow* window = glfwCreateWindow(800, 800, "Lambertian Reflectance", NULL, NULL);

    if (window == NULL) // Vi måste kolla om det gick att skapa fönstret
    {
        std::cout << "Failed to create window" << std::endl;
        glfwTerminate();
        return -1;
    }


    // Här säger vi att vi ska måla i detta fönstret
    glfwMakeContextCurrent(window);

    // För att kunna använda alla OpenGL funktioner?
    gladLoadGL();


    // Denna fukntion används för att kunna skippa att rendera objekt som är bakom andra objekt.
    glEnable(GL_DEPTH_TEST);


    // Denna definierar koordinaterna i fönstret. Detta kommer bli vikigt för att inte stretcha våra bilder.
    glViewport(0,0,800,800);

    // Ändrar bakgrundsfärg
    glClearColor(0.07f, 0.13f, 0.17f, 1.0f);

    // Jag tror denna funktionen typ sätter färgen eller något för om man tar bort den registreras inte ändringarna.
    glClear(GL_COLOR_BUFFER_BIT);

    glfwSwapBuffers(window);

    while (!glfwWindowShouldClose(window))
    {
        // Clearar med filter för depth så vi inte målar saker som är bakom annat.
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glfwSwapBuffers(window);

        glfwPollEvents();
    }

    glfwDestroyWindow(window);

    glfwTerminate();

    return 0;
}

