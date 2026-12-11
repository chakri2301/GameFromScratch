#include "../include/glad/glad.h"
#include "shader.h"
#include <GLFW/glfw3.h>
#include <cstddef>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/ext/vector_float4.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/trigonometric.hpp>
#include <iostream>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

glm::vec3 cameraPos = glm::vec3(0, 0, 6);
glm::vec3 cameraFront = glm::vec3(0, 0, -1);
// glm::vec3 lookAtPoint = glm::vec3(0, 0, 0);
glm::vec3 cameraUp = glm::vec3(0, 1, 0);
glm::mat4 rotationRightMat = glm::mat4(1.0);
glm::mat4 rotationLeftMat = glm::mat4(1.0);

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void processInput(GLFWwindow *window);
void getInfo();
int main() {
  glfwInit();
  // getInfo();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  // glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
  GLFWwindow *window = glfwCreateWindow(800, 800, "LearnOpenGL", NULL, NULL);
  if (window == NULL) {
    std::cout << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }
  glViewport(0, 0, 800, 800);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
  // Camera init
  rotationRightMat = glm::rotate(rotationRightMat, glm::radians(10.0f), glm::vec3(0, -1, 0));
  rotationLeftMat = glm::rotate(rotationLeftMat, glm::radians(10.0f), glm::vec3(0, 1, 0));
  float vertices[] = {
      -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f,
      0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f,
      0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f,
      0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f,
      -0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f,

      -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
      0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
      0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
      0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
      -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
      -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f,

      -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f,
      -0.5f, 0.5f, -0.5f, -1.0f, 0.0f, 0.0f,
      -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f,
      -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f,
      -0.5f, -0.5f, 0.5f, -1.0f, 0.0f, 0.0f,
      -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f,

      0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f,
      0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
      0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
      0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
      0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f,

      -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f,
      0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f,
      0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f,
      0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f,
      -0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f,

      -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
      0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
      0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f,
      0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f,
      -0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f,
      -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f};
  unsigned int VBO;
  glGenBuffers(1, &VBO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);                                        // Bind buffer
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); // Copydata

  unsigned int VAO;
  glGenVertexArrays(1, &VAO);
  glBindVertexArray(VAO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO); // Bind buffer
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);

  unsigned int lightVAO;
  glGenVertexArrays(1, &lightVAO);
  glBindVertexArray(lightVAO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO); // Bind buffer
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
  // glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(0);
  // glEnableVertexAttribArray(1);
  shader shaderProgram("src/vertex.vs", "src/fragment.glsl");
  shader shaderProgram2("src/vertex.vs", "src/lightFrag.glsl");

  glm::mat4 model = glm::mat4(1.0f);
  model = glm::translate(model, glm::vec3(-1, -1, 0));
  // model = glm::rotate(model, glm::radians(45.0f), glm::vec3(1, 0, 0));

  glm::mat4 lightModel = glm::mat4(1.0f);
  lightModel = glm::scale(lightModel, glm::vec3(0.1, 0.1, 0.1));
  lightModel = glm::rotate(lightModel, glm::radians(45.0f), glm::vec3(1, 1, 0));
  lightModel = glm::translate(lightModel, glm::vec3(10, 10, 0));

  glm::mat4 view = glm::mat4(1.0f);
  view = glm::lookAt(cameraPos, cameraFront + cameraPos, cameraUp);
  glm::mat4 projection = glm::mat4(1.0f);
  projection = glm::perspective(glm::radians(45.0f), 800.0f / 800.0f, 0.1f, 100.0f);

  unsigned int projectionUni = glGetUniformLocation(shaderProgram.getID(), "projection");
  unsigned int viewUni = glGetUniformLocation(shaderProgram.getID(), "view");
  unsigned int modelUni = glGetUniformLocation(shaderProgram.getID(), "model");

  unsigned int lightProjectionUni = glGetUniformLocation(shaderProgram2.getID(), "projection");
  unsigned int lightViewUni = glGetUniformLocation(shaderProgram2.getID(), "view");
  unsigned int lightModelUni = glGetUniformLocation(shaderProgram2.getID(), "model");

  shaderProgram.use();
  shaderProgram.setVec3("lightPos", 0, 0, 0);
  shaderProgram2.use();
  glUniformMatrix4fv(lightModelUni, 1, GL_FALSE, glm::value_ptr(lightModel));
  glUniformMatrix4fv(glGetUniformLocation(shaderProgram2.getID(), "projection"), 1, GL_FALSE, glm::value_ptr(projection));
  glUniformMatrix4fv(glGetUniformLocation(shaderProgram2.getID(), "view"), 1, GL_FALSE, glm::value_ptr(view));

  glEnable(GL_DEPTH_TEST);
  glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

  shaderProgram.use();

  std::cout << "\'Q\' To Quit\n";
  while (!glfwWindowShouldClose(window)) {
    processInput(window);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    shaderProgram.use();
    glBindVertexArray(VAO);
    model = glm::rotate(model, (float)glm::radians(1.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
    glUniformMatrix4fv(viewUni, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(projectionUni, 1, GL_FALSE, glm::value_ptr(projection));

    shaderProgram.setVec3("objColor", 1.0f, 0.5f, 0.31f);
    shaderProgram.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
    glBindVertexArray(VAO);
    glUniformMatrix4fv(modelUni, 1, GL_FALSE, glm::value_ptr(model));
    glDrawArrays(GL_TRIANGLES, 0, 36);

    shaderProgram2.use();
    glBindVertexArray(lightVAO);
    glUniformMatrix4fv(lightViewUni, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(lightProjectionUni, 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(lightModelUni, 1, GL_FALSE, glm::value_ptr(lightModel));
    glDrawArrays(GL_TRIANGLES, 0, 36);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }
  glfwTerminate();
  return 0;
}
void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
  // glViewport(0, 0, width, height);
}
bool leftPressed = false;
bool rightPressed = false;
void processInput(GLFWwindow *window) {
  const float cameraSpeed = 0.1f;
  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
    cameraPos += cameraSpeed * cameraFront;
  } else if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
    cameraPos -= cameraSpeed * cameraFront;
  } else if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
    cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
  } else if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
    cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
  } else if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, GLFW_TRUE);
  } else if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
    cameraPos += cameraUp * cameraSpeed;
  } else if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
    cameraPos -= cameraUp * cameraSpeed;
  } else if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
    leftPressed = true;
  } else if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
    rightPressed = true;
  } else if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_RELEASE && leftPressed) {
    cameraFront = glm::vec3(rotationLeftMat * glm::vec4(cameraFront, 1.0f));
    leftPressed = false;
  } else if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_RELEASE && rightPressed) {
    cameraFront = glm::vec3(rotationRightMat * glm::vec4(cameraFront, 1.0f));
    rightPressed = false;
  }
}

void getInfo() {
  int nAttributes;
  glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &nAttributes);
  std::cout << "Max GL attributes " << nAttributes << "\n";
}
