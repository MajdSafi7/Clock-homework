// GLProject.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <learnopengl/shader_m.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include "Polygon.cpp"

using namespace glm;

int width = 800;
int height = 600;

vec3 cameraPos = vec3(0.0f, 0.0f, 4.0f);
vec3 cameraFront = vec3(0.0f, 0.0f, -1.0f);
vec3 cameraUp = vec3(0.0f, 1.0f, 0.0f);

void processInput(GLFWwindow *window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
    const float cameraSpeed = 0.001f; 
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= normalize(cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += normalize(cross(cameraFront, cameraUp)) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
		cameraPos -= cross(cameraFront,normalize(cross(cameraFront, cameraUp))) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
		cameraPos += cross(cameraFront, normalize(cross(cameraFront, cameraUp))) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
		mat4 rotationMatrix = glm::rotate(mat4(1.0f), 0.001f, vec3(0.0f, 1.0f, 0.0f));
		vec4 rotatedVectorHomogeneous = rotationMatrix * vec4(cameraFront, 1.0f);
		cameraFront = vec3(rotatedVectorHomogeneous);
	}
	if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
		mat4 rotationMatrix = glm::rotate(mat4(1.0f), 0.001f, vec3(0.0f, -1.0f, 0.0f));
		vec4 rotatedVectorHomogeneous = rotationMatrix * vec4(cameraFront, 1.0f);
		cameraFront = vec3(rotatedVectorHomogeneous);
	}
}

std::vector<glm::vec3> makeDisk(float radius, int segments, glm::vec3 center)
{
	std::vector<glm::vec3> verts;
	float angleStep = 2.0f * 3.141592 / segments;

	verts.push_back(center);

	for (int i = 0; i <= segments; i++)
	{
		float angle = i * angleStep;
		float x = center.x+radius * cos(angle);
		float y = center.y+radius * sin(angle);
		float z = center.z;
		verts.push_back(glm::vec3(x, y, z));

	}

	return verts;
}

int main()
{
	glfwInit();
	GLFWwindow* window = glfwCreateWindow(width, height, "Lecture 3", NULL, NULL);
	glfwMakeContextCurrent(window);
	gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

	glEnable(GL_DEPTH_TEST);

	Shader ourShader("./shaders/vs/L3.vs", "./shaders/fs/L3.fs");

	std::vector<vec3> vertices1 = {};
	vertices1.push_back(vec3(0.75f, 0.99f, 0.25f));
	vertices1.push_back(vec3(0.75f, 0.99f, -0.25f));
	vertices1.push_back(vec3(0.75f, 0.28f, -0.25f));
	vertices1.push_back(vec3(0.75f, 0.28f, 0.25f));
	Polygon Polygon1 = Polygon(vertices1, vec3(0.55f, 0.27f, 0.07f));

	std::vector<vec3> vertices2 = {};
	vertices2.push_back(vec3(-0.05f, 0.99f, 0.25f));
	vertices2.push_back(vec3(-0.05f, 0.99f, -0.25f));
	vertices2.push_back(vec3(0.75f, 0.99f, -0.25f));
	vertices2.push_back(vec3(0.75f, 0.99f, 0.25f));
	Polygon Polygon2 = Polygon(vertices2, vec3(0.63f, 0.32f, 0.18f));

	std::vector<vec3> vertices3 = {};
	vertices3.push_back(vec3(-0.05f, 0.28f, 0.25f));
	vertices3.push_back(vec3(-0.05f, 0.28f, -0.25f));
	vertices3.push_back(vec3(0.75f, 0.28f, -0.25f));
	vertices3.push_back(vec3(0.75f, 0.28f, 0.25f));
	Polygon Polygon3 = Polygon(vertices3, vec3(0.63f, 0.32f, 0.18f));

	std::vector<vec3> vertices4 = {};
	vertices4.push_back(vec3(-0.05f, 0.28f, 0.25f));
	vertices4.push_back(vec3(0.75f, 0.28f, 0.25f));
	vertices4.push_back(vec3(0.75f, 0.99f, 0.25f));
	vertices4.push_back(vec3(-0.05f, 0.99f, 0.25f));
	Polygon Polygon4 = Polygon(vertices4, vec3(0.80f, 0.52f, 0.25f));

	std::vector<vec3> vertices5 = {};
	vertices5.push_back(vec3(-0.05f, 0.99f, -0.25f));
	vertices5.push_back(vec3(0.75f, 0.99f, -0.25f));
	vertices5.push_back(vec3(0.75f, 0.28f, -0.25f));
	vertices5.push_back(vec3(-0.05f, 0.28f,- 0.25f));
	Polygon Polygon5 = Polygon(vertices5, vec3(0.80f, 0.52f, 0.25f));

	std::vector<vec3> vertices6 = {};
	vertices6.push_back(vec3(-0.05f, 0.99f, 0.25f));
	vertices6.push_back(vec3(-0.05f, 0.99f, -0.25f));
	vertices6.push_back(vec3(-0.05f, 0.28f, -0.25f));
	vertices6.push_back(vec3(-0.05f, 0.28f, 0.25f));
	Polygon Polygon6 = Polygon(vertices6, vec3(0.55f, 0.27f, 0.07f));

	auto frontDisk = makeDisk(0.35f, 64,glm::vec3(0.35f,0.63f,0.2501f));  

	Polygon diskFront(frontDisk, glm::vec3(1.0f, 1.0f, 1.0f)); 

	std::vector<vec3> vertices7 = {};
	vertices7.push_back(vec3(0.58f, 0.28f, 0.25f));
	vertices7.push_back(vec3(0.58f, 0.28f, -0.25f));
	vertices7.push_back(vec3(0.58f, -0.2f, -0.25f));
	vertices7.push_back(vec3(0.58f, -0.2f, 0.25f));
	Polygon Polygon7 = Polygon(vertices7, vec3(0.55f, 0.27f, 0.07f));

	std::vector<vec3> vertices8 = {};
	vertices8.push_back(vec3(0.12f, -0.2f, 0.25f));
	vertices8.push_back(vec3(0.12f, -0.2f, -0.25f));
	vertices8.push_back(vec3(0.58f, -0.2f, -0.25f));
	vertices8.push_back(vec3(0.58f, -0.2f, 0.25f));
	Polygon Polygon8 = Polygon(vertices8, vec3(0.63f, 0.32f, 0.18f));

	std::vector<vec3> vertices9 = {};
	vertices9.push_back(vec3(0.12f, 0.28f, 0.25f));
	vertices9.push_back(vec3(0.12f, 0.28f, -0.25f));
	vertices9.push_back(vec3(0.12f, -0.2f, -0.25f));
	vertices9.push_back(vec3(0.12f, -0.2f, 0.25f));
	Polygon Polygon9 = Polygon(vertices9, vec3(0.55f, 0.27f, 0.07f));

	std::vector<vec3> vertices11 = {};
	vertices11.push_back(vec3(0.12f, 0.28f, -0.25f));
	vertices11.push_back(vec3(0.58f, 0.28f, -0.25f));
	vertices11.push_back(vec3(0.58f, -0.2f, -0.25f));
	vertices11.push_back(vec3(0.12f, -0.2f, -0.25f));
	Polygon Polygon11= Polygon(vertices11, vec3(0.80f, 0.52f, 0.25f));

	std::vector<vec3> vertices12 = {};
	vertices12.push_back(vec3(0.007f, 0.00f, 0.2505f));
	vertices12.push_back(vec3(-0.007f, 0.00f, 0.2505f));
	vertices12.push_back(vec3(-0.007f,0.32f, 0.2505f));
	vertices12.push_back(vec3(0.007f, 0.32f, 0.2505f));
	Polygon Polygon12 = Polygon(vertices12, vec3(0.0f, 0.0f, 0.0f));

	std::vector<vec3> vertices13 = {};
	vertices13.push_back(vec3(0.007f, 0.00f, 0.2505f));
	vertices13.push_back(vec3(-0.007f, 0.00f, 0.2505f));
	vertices13.push_back(vec3(-0.007f, 0.25f, 0.2505f));
	vertices13.push_back(vec3(0.007f, 0.25f, 0.2505f));
	Polygon Polygon13 = Polygon(vertices13, vec3(0.0f, 0.0f, 0.0f));

	std::vector<vec3> vertices14 = {};
	vertices14.push_back(vec3(0.007f, 0.00f, 0.2505f));
	vertices14.push_back(vec3(-0.007f, 0.00f, 0.2505f));
	vertices14.push_back(vec3(-0.007f, 0.2f, 0.2505f));
	vertices14.push_back(vec3(0.007f, 0.2f, 0.2505f));
	Polygon Polygon14 = Polygon(vertices14, vec3(0.0f, 0.0f, 0.0f));

	std::vector<vec3> vertices15 = {};
	vertices15.push_back(vec3(0.01f, 0.00f, 0.0f));
	vertices15.push_back(vec3(-0.01f, 0.00f, 0.0f));
	vertices15.push_back(vec3(-0.01f, -0.38f, 0.0f));
	vertices15.push_back(vec3(0.01f, -0.38f, 0.0f));
	Polygon Polygon15 = Polygon(vertices15, vec3(0.0f, 0.0f, 0.0f));

	auto pendulum = makeDisk(0.08f, 64, glm::vec3(0.00f, -0.32f, 0.0f));
	Polygon ClockPendulum(pendulum, glm::vec3(0.0f, 0.0f, 0.0f));

	float t = 0.01;

	std::vector<vec3> pointer12 = {};
	pointer12.push_back(vec3(0.35f - t, 0.98f, 0.2502f));
	pointer12.push_back(vec3(0.35f + t, 0.98f, 0.2502f));
	pointer12.push_back(vec3(0.35f + t, 0.93f, 0.2502f));
	pointer12.push_back(vec3(0.35f - t, 0.93f, 0.2502f));
	Polygon Polygonp12 = Polygon(pointer12, vec3(0.0f, 0.0f, 0.0f));

	std::vector<vec3> pointer1 = {};
	pointer1.push_back(vec3(0.526f, 0.932f, 0.2502f));
	pointer1.push_back(vec3(0.5f, 0.89f, 0.2502f));
	pointer1.push_back(vec3(0.488f, 0.897f, 0.2502f));
	pointer1.push_back(vec3(0.513f, 0.94f, 0.2502f));
	Polygon Polygonp1 = Polygon(pointer1, vec3(0.0f, 0.0f, 0.0f));

	std::vector<vec3> pointer2 = {};
	pointer2.push_back(vec3(0.657f, 0.8f, 0.2502f));
	pointer2.push_back(vec3(0.612f, 0.783f, 0.2502f));
	pointer2.push_back(vec3(0.618f, 0.77f, 0.2502f));
	pointer2.push_back(vec3(0.664f, 0.785f, 0.2502f));
	Polygon Polygonp2 = Polygon(pointer2, vec3(0.0f, 0.0f, 0.0f));

	std::vector<vec3> pointer3 = {};
	pointer3.push_back(vec3(0.70f, 0.63f - t, 0.2502f));
	pointer3.push_back(vec3(0.70f, 0.63f + t, 0.2502f));
	pointer3.push_back(vec3(0.65f, 0.63f + t, 0.2502f));
	pointer3.push_back(vec3(0.65f, 0.63f - t, 0.2502f));
	Polygon Polygonp3 = Polygon(pointer3, vec3(0.0f, 0.0f, 0.0f));
	
	std::vector<vec3> pointer4 = {};
	pointer4.push_back(vec3(0.65f, 0.45f, 0.2502f));
	pointer4.push_back(vec3(0.61f, 0.465f, 0.2502f));
	pointer4.push_back(vec3(0.603f, 0.451f, 0.2502f));
	pointer4.push_back(vec3(0.641f, 0.435f, 0.2502f));
	Polygon Polygonp4 = Polygon(pointer4, vec3(0.0f, 0.0f, 0.0f));

	

	std::vector<vec3> pointer6 = {};
	pointer6.push_back(vec3(0.35f - t, 0.28f, 0.2502f));
	pointer6.push_back(vec3(0.35f + t, 0.28f, 0.2502f));
	pointer6.push_back(vec3(0.35f + t, 0.33f, 0.2502f));
	pointer6.push_back(vec3(0.35f - t, 0.33f, 0.2502f));
	Polygon Polygonp6 = Polygon(pointer6, vec3(0.0f, 0.0f, 0.0f));

	std::vector<vec3> pointer9 = {};
	pointer9.push_back(vec3(0.00f, 0.63f - t, 0.2502f));
	pointer9.push_back(vec3(0.00f, 0.63f + t, 0.2502f));
	pointer9.push_back(vec3(0.05f, 0.63f + t, 0.2502f));
	pointer9.push_back(vec3(0.05f, 0.63f-t, 0.2502f));
	Polygon Polygonp9 = Polygon(pointer9, vec3(0.0f, 0.0f, 0.0f));

	ourShader.use();
	
	mat4 projection = mat4(1.0f);
	projection = perspective(radians(45.0f), (float)width / (float)height, 0.1f, 100.0f);
	ourShader.setMat4("projection", projection);

	while (!glfwWindowShouldClose(window))
	{
		processInput(window);

		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		mat4 view = mat4(1.0f);
		view = translate(view, vec3(0.0f, 0.0f, -4.0f));
		view = lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
		ourShader.setMat4("view", view);
		
		mat4 transformation = mat4(1.0f);
		
		Polygon1.transformation(transformation);
		Polygon1.draw(ourShader);

		Polygon2.transformation(transformation);
		Polygon2.draw(ourShader);

		Polygon3.transformation(transformation);
		Polygon3.draw(ourShader);

		Polygon4.transformation(transformation);
		Polygon4.draw(ourShader);

		Polygon5.transformation(transformation);
		Polygon5.draw(ourShader);

		Polygon6.transformation(transformation);
		Polygon6.draw(ourShader);

		diskFront.transformation(transformation);
		diskFront.draw(ourShader);

		Polygon7.transformation(transformation);
		Polygon7.draw(ourShader);

		Polygon8.transformation(transformation);
		Polygon8.draw(ourShader);

		Polygon9.transformation(transformation);
		Polygon9.draw(ourShader);

		Polygon11.transformation(transformation);
		Polygon11.draw(ourShader);

		Polygonp12.transformation(transformation);
		Polygonp12.draw(ourShader);

		Polygonp3.transformation(transformation);
		Polygonp3.draw(ourShader);
        
		Polygonp6.transformation(transformation);
		Polygonp6.draw(ourShader);

		Polygonp9.transformation(transformation);
		Polygonp9.draw(ourShader);

		transformation = translate(transformation, vec3(0.35f, 0.63f, 0.0f));
		transformation = rotate(transformation, (float)glfwGetTime()*0.09f, vec3(0.0f, 0.0f,- 1.0f));

		Polygon12.transformation(transformation);
		Polygon12.draw(ourShader);

		mat4 transformation2 = mat4(1.0f);

		transformation2 = translate(transformation2, vec3(0.35f, 0.63f, 0.0f));
		transformation2 = rotate(transformation2, (float)glfwGetTime() * 0.002f, vec3(0.0f, 0.0f, -1.0f));
		Polygon13.transformation(transformation2);
		Polygon13.draw(ourShader);


		mat4 transformation3 = mat4(1.0f);

		transformation3 = translate(transformation3, vec3(0.35f, 0.63f, 0.0f));
		transformation3 = rotate(transformation3, (float)glfwGetTime() * 0.00005f, vec3(0.0f, 0.0f, -1.0f));
		Polygon14.transformation(transformation3);
		Polygon14.draw(ourShader);

		mat4 transformation4 = mat4(1.0f);

		float maxAngle = 25.0f;      
		float speed = 4.0f;          
		float angle = sin(glfwGetTime() * speed) * maxAngle;


		transformation4 = translate(transformation4, vec3(0.35f, 0.28f, 0.0f));
		transformation4 = rotate(transformation4, glm::radians(angle), vec3(0.0f, 0.0f, -1.0f));
		Polygon15.transformation(transformation4);
		Polygon15.draw(ourShader);

		ClockPendulum.transformation(transformation4);
		ClockPendulum.draw(ourShader);



		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}