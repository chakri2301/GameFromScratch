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

  float vertices[] = {-0.5f, -0.5f, -0.5f, 0.0f, 0.0f, //
                      0.5f,  -0.5f, -0.5f, 1.0f, 0.0f, //
                      0.5f,  0.5f,  -0.5f, 1.0f, 1.0f, //
                      0.5f,  0.5f,  -0.5f, 1.0f, 1.0f, //
                      -0.5f, 0.5f,  -0.5f, 0.0f, 1.0f, //
                      -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, //

                      -0.5f, -0.5f, 0.5f,  0.0f, 0.0f, //
                      0.5f,  -0.5f, 0.5f,  1.0f, 0.0f, //
                      0.5f,  0.5f,  0.5f,  1.0f, 1.0f, //
                      0.5f,  0.5f,  0.5f,  1.0f, 1.0f, //
                      -0.5f, 0.5f,  0.5f,  0.0f, 1.0f, //
                      -0.5f, -0.5f, 0.5f,  0.0f, 0.0f, //

                      -0.5f, 0.5f,  0.5f,  1.0f, 0.0f, //
                      -0.5f, 0.5f,  -0.5f, 1.0f, 1.0f, //
                      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f, //
                      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f, //
                      -0.5f, -0.5f, 0.5f,  0.0f, 0.0f, //
                      -0.5f, 0.5f,  0.5f,  1.0f, 0.0f, //

                      0.5f,  0.5f,  0.5f,  1.0f, 0.0f, //
                      0.5f,  0.5f,  -0.5f, 1.0f, 1.0f, //
                      0.5f,  -0.5f, -0.5f, 0.0f, 1.0f, //
                      0.5f,  -0.5f, -0.5f, 0.0f, 1.0f, //
                      0.5f,  -0.5f, 0.5f,  0.0f, 0.0f, //
                      0.5f,  0.5f,  0.5f,  1.0f, 0.0f, //

                      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f, //
                      0.5f,  -0.5f, -0.5f, 1.0f, 1.0f, //
                      0.5f,  -0.5f, 0.5f,  1.0f, 0.0f, //
                      0.5f,  -0.5f, 0.5f,  1.0f, 0.0f, //
                      -0.5f, -0.5f, 0.5f,  0.0f, 0.0f, //
                      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f, //

                      -0.5f, 0.5f,  -0.5f, 0.0f, 1.0f, //
                      0.5f,  0.5f,  -0.5f, 1.0f, 1.0f, //
                      0.5f,  0.5f,  0.5f,  1.0f, 0.0f, //
                      0.5f,  0.5f,  0.5f,  1.0f, 0.0f, //
                      -0.5f, 0.5f,  0.5f,  0.0f, 0.0f, //
                      -0.5f, 0.5f,  -0.5f, 0.0f, 1.0f};

  unsigned int texture;
  glGenTextures(1, &texture);
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, texture);
  int tWidth, tHeight, nrChannels;
  stbi_set_flip_vertically_on_load(true);
  unsigned char *data =
      stbi_load("textures/tiger.jpg", &tWidth, &tHeight, &nrChannels, 0);
  if (data) {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, tWidth, tHeight, 0, GL_RGB,
                 GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
  } else {
    std::cout << "Error loading image data\n";
    return -1;
  }
  unsigned int texture2;
  glGenTextures(1, &texture2);
  glActiveTexture(GL_TEXTURE1);
  glBindTexture(GL_TEXTURE_2D, texture2);
  unsigned char *data2 =
      stbi_load("textures/tiger2.jpg", &tWidth, &tHeight, &nrChannels, 0);
  if (data2) {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, tWidth, tHeight, 0, GL_RGB,
                 GL_UNSIGNED_BYTE, data2);
    glGenerateMipmap(GL_TEXTURE_2D);
  } else {
    std::cout << "Error loading image data\n";
    return 0;
  }
  stbi_image_free(data);
  stbi_image_free(data2);

  unsigned int VBO;
  glGenBuffers(1, &VBO);
  unsigned int VAO;
  glGenVertexArrays(1, &VAO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO); // Bind buffer
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices,
               GL_STATIC_DRAW); // Copydata
  glBindVertexArray(VAO);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
                        (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glEnableVertexAttribArray(2);
  shader shaderProgram("src/vertex.vs", "src/fragment.glsl");
  shaderProgram.use();
  shaderProgram.setInt("ourTexture1", 0);
  shaderProgram.setInt("ourTexture2", 1);

  glm::mat4 model = glm::mat4(1.0f);
  model = glm::translate(model, glm::vec3(-1.5, 0, 0));
  model = glm::rotate(model, glm::radians(45.0f), glm::vec3(1, 0, 0));
  glm::mat4 model2 = glm::mat4(1.0f);
  model2 = glm::translate(model2, glm::vec3(+1.5, 0, -1.5));
  model2 = glm::rotate(model2, glm::radians(45.0f), glm::vec3(1, 1, 0));
  glm::mat4 view = glm::mat4(1.0f);
  view = glm::translate(view, glm::vec3(0.0f, 0.0f, -6.0f));
  glm::mat4 projection = glm::mat4(1.0f);
  projection =
      glm::perspective(glm::radians(45.0f), 800.0f / 800.0f, 0.1f, 100.0f);

  unsigned int projectionUni =
      glGetUniformLocation(shaderProgram.getID(), "projection");
  unsigned int viewUni = glGetUniformLocation(shaderProgram.getID(), "view");
  unsigned int modelUni = glGetUniformLocation(shaderProgram.getID(), "model");

  // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  glActiveTexture(GL_TEXTURE0);
  glEnable(GL_DEPTH_TEST);
  glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
  while (!glfwWindowShouldClose(window)) {
    processInput(window);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    shaderProgram.use();
    glBindVertexArray(VAO);

    model = glm::rotate(model, (float)glm::radians(1.0f),
                        glm::vec3(0.5f, 1.0f, 0.0f));
    model2 = glm::rotate(model2, (float)glfwGetTime() * glm::radians(0.1f),
                         glm::vec3(0.0f, -1.0f, 0.5f));

    glUniformMatrix4fv(modelUni, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(viewUni, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(projectionUni, 1, GL_FALSE, glm::value_ptr(projection));
    glBindTexture(GL_TEXTURE_2D, texture);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    glBindTexture(GL_TEXTURE_2D, texture2);
    glUniformMatrix4fv(modelUni, 1, GL_FALSE, glm::value_ptr(model2));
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
void processInput(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, GLFW_TRUE);
  }
}
void getInfo() {
  int nAttributes;
  glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &nAttributes);
  std::cout << "Max GL attributes " << nAttributes << "\n";
}