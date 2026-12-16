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

void CrossProduct(float newVec[3], const float firstVec[3], const float secondVec[3])
{
    for (int i = 0; i<3; i++){
        int indexOne = (i+1)%3;
        int indexTwo = (i+2)%3;
        newVec[i] = firstVec[indexOne] * secondVec[indexTwo] - firstVec[indexTwo] * secondVec[indexOne];


    }
}

// Create an ON matrix with the first direction being specified
void ONBasis(float changeOfBasisMatrix[3][3], float firstVector[3])
{
    float firstVectorNorm = sqrt((firstVector[0] * firstVector[0] + firstVector[1] * firstVector[1] + firstVector[2] * firstVector[2]));
    for (int i = 0; i<3; i++)
        firstVector[i] /= firstVectorNorm;
    float linearilyindependent[3] = {0,0,0};
    float value = fabsf(firstVector[0]);
    int k = 0;
    for (int i = 1; i<3; i++){
        if (fabsf(firstVector[i]) < value){
            value = fabsf(firstVector[i]);
            k = i;
        }
    }
    linearilyindependent[k] = 1;
    float secondVector[3];
    float thirdVector[3];
    // Compute crossproduct
    CrossProduct(secondVector, firstVector, linearilyindependent);
    float secondVectorNorm = sqrt((secondVector[0] * secondVector[0] + secondVector[1] * secondVector[1] + secondVector[2] * secondVector[2]));
    for (int i = 0; i<3; i++)
        secondVector[i] /= secondVectorNorm;
    CrossProduct(thirdVector, firstVector, secondVector);
    float* columns[3] = {firstVector, secondVector, thirdVector};
    for (int i = 0; i<3; i++)
    {
        for(int j = 0; j<3; j++){
            changeOfBasisMatrix[i][j] = columns[j][i];
        }
    }
    
}

void matmul3x3(float AB[3][3], const float A[3][3], const float B[3][3])
{
    for (int i = 0; i<3; i++)
    {
        for (int j = 0; j<3; j++)
        {
            AB[i][j] = 0;
            for (int k = 0; k<3; k++)
                AB[i][j] += A[i][k] * B[k][j];
        }
    }
}

void transpose(float matrixTranspose[3][3], const float matrix[3][3])
{
    for(int i = 0; i<3; i++)
    {
        for (int j = 0; j<3; j++)
        {
            matrixTranspose[i][j] = matrix[j][i];
        }
    }
}



void xRotationMatrix(float rotationMatrix[3][3],float newToStandard[3][3], float angle)
{
    float c = cosf(angle);
    float s = sinf(angle);
    float standardToNew[3][3];

    for(int i = 0; i<3; i++)
    {
        for (int j = 0; j<3; j++)
        {
            standardToNew[i][j] = newToStandard[j][i];
        }
    }


    float xRotation[3][3] = {
        {1, 0, 0},
        {0, c, -s},
        {0, s, c},
    };
    float temp[3][3];
    matmul3x3(temp, xRotation, standardToNew);
    matmul3x3(rotationMatrix, newToStandard, temp);
}

void vecsFromTriangle(GLfloat vec1[3], GLfloat vec2[3], const GLfloat triangle[9])
{
    GLfloat startPoint[3] = {triangle[0], triangle[1], triangle[2]};
    for (int i = 0; i<3; i++)
    {
        GLfloat value = startPoint[i];
        vec1[i] = triangle[3 + i] - value;
        vec2[i] = triangle[6 + i] - value;
    }
}


// Skapar kuben korrekt men jag måste lägga till normalen på något smart sätt
void CreateCube(GLfloat vertices[216], GLfloat corners[24])
{

    // For further information on exactly how I chose these indices, check CreateCubeMaths.pdf in the mathematics directory
    GLuint indices[36] = {
        0,2,1,      0,3,2,
        0,1,5,      0,5,4,
        0,4,7,      0,7,3,
        6,1,2,      6,5,1,
        6,2,3,      6,3,7,
        6,7,4,      6,4,5,
    };
    for (int i =0; i<12; i++) // Two triangles on 6 sides
    {
        GLfloat trianglePoints[9];
        GLfloat vec1[3];
        GLfloat vec2[3];
        GLfloat normal[3];
        for  (int j = 0; j<3; j++) // each triangle consist of three points
        {
            for (int k = 0; k<3; k++) // each point consists of three scalars
            {
                vertices[i*18 + j*6 + k] = corners[indices[i*3+j]*3 + k]; // we use j * 6 instead of j * 3 to save space for the normals
                trianglePoints[j*3 + k] = corners[indices[i*3+j]*3 + k];
            }
        }
        vecsFromTriangle(vec1, vec2, trianglePoints);
        CrossProduct(normal, vec1, vec2);
        GLfloat normalLen = normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2];
        for (int j = 0; j<3; j++)
        {
            for (int k = 0; k<3; k++){
                vertices[i*18 + j*6 + 3 + k] = normal[k]/normalLen;
            }
        }

    }
}

int main() {

    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


    GLfloat vertices[216];
    GLfloat r = 0.5;
    GLfloat corners[24] = {
        -r,r,-r,     r,r,-r,
        r,-r,-r,     -r,-r,-r,
        -r,r,r,     r,r,r,
        r,-r,r,     -r,-r,r,
    };
    CreateCube(vertices, corners);
//    GLfloat vertices[] = {
//        // --- Befintliga sidor ---
//        // Baksida (z = -0.5f, normal: 0, 0, -1)
//        -0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f,
//         0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f,
//        -0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f,
//
//        -0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f,
//         0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f,
//         0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f,
//
//        // Framsida (z = 0.5f, normal: 0, 0, 1)
//        -0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f,
//         0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f,
//        -0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f,
//
//        -0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f,
//         0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f,
//         0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f,
//
//        // Högersida (x = 0.5f, normal: 1, 0, 0)
//         0.5f, -0.5f,  0.5f,    1.0f,  0.0f,  0.0f,
//         0.5f,  0.5f,  0.5f,    1.0f,  0.0f,  0.0f,
//         0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  0.0f,
//
//         0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  0.0f,
//         0.5f,  0.5f,  0.5f,    1.0f,  0.0f,  0.0f,
//         0.5f,  0.5f, -0.5f,    1.0f,  0.0f,  0.0f,
//
//        // --- Resterande sidor ---
//        // Vänstersida (x = -0.5f, normal: -1, 0, 0)
//        -0.5f,  0.5f,  0.5f,   -1.0f,  0.0f,  0.0f,
//        -0.5f,  0.5f, -0.5f,   -1.0f,  0.0f,  0.0f,
//        -0.5f, -0.5f, -0.5f,   -1.0f,  0.0f,  0.0f,
//
//        -0.5f, -0.5f, -0.5f,   -1.0f,  0.0f,  0.0f,
//        -0.5f, -0.5f,  0.5f,   -1.0f,  0.0f,  0.0f,
//        -0.5f,  0.5f,  0.5f,   -1.0f,  0.0f,  0.0f,
//
//        // Ovansida / topp (y = 0.5f, normal: 0, 1, 0)
//        -0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,
//        -0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,
//         0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,
//
//         0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,
//         0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,
//        -0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,
//
//        // Undersida / botten (y = -0.5f, normal: 0, -1, 0)
//        -0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f,
//        -0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,
//         0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,
//
//         0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,
//         0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f,
//        -0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f
//    };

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
    glfwSwapInterval(1);

    // För att kunna använda alla OpenGL funktioner?
    gladLoadGL();


    // Denna fukntion används för att kunna skippa att rendera objekt som är bakom andra objekt.
    glEnable(GL_DEPTH_TEST);


    // Denna definierar koordinaterna i fönstret. Detta kommer bli vikigt för att inte stretcha våra bilder.
    glViewport(0,0,800,800);

    //============SHADERS============================================

    GLuint VAO, VBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);


    ShaderProgramSource source = ParseShader("build/res/shaders/lambertian_reflectance.shader");

    unsigned int shader = CreateShader(source.VertexSource, source.FragmentSource);
    glUseProgram(shader);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    //===============================================================
    
    // Ändrar bakgrundsfärg
    glClearColor(0.07f, 0.13f, 0.17f, 1.0f);

    
    int timeLoc  = glGetUniformLocation(shader, "uTime");
    int colorLoc = glGetUniformLocation(shader, "uColor");
    int rotLoc = glGetUniformLocation(shader, "uRotation");

    float axis[3] = {0.08,1,0.08};
    float newToStandard[3][3];
    ONBasis(newToStandard, axis);



    while (!glfwWindowShouldClose(window))
    {

        // Clearar med filter för depth så vi inte målar saker som är bakom annat.
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        float timeValue = static_cast<float>(glfwGetTime());
        float rotationMatrix[3][3];
        xRotationMatrix(rotationMatrix, newToStandard, timeValue);
        if (rotLoc != -1)
            glUniformMatrix3fv(rotLoc, 1, GL_TRUE, &rotationMatrix[0][0]);
            
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);    

        glfwSwapBuffers(window);

        glfwPollEvents();
    }

    glfwDestroyWindow(window);

    glfwTerminate();

    return 0;
}

