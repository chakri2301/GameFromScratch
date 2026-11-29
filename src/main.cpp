#include "../include/glad/glad.h"
#include "shader.h"
#include <GLFW/glfw3.h>
#include <cmath>
#include <cstddef>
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

  GLfloat vertices[] = {
      // 3- vertices 3 - colors 2- texture
      0.5f,  -0.433f, 0.0f, /*  */ 1.0f, 0.0f, 0.0f, /*  */ 1.0, 0.0, //
      0.0f,  0.433f,  0.0f, /*  */ 0.0f, 1.0f, 0.0f, /*  */ 0.5, 1.0, //
      -0.5f, -0.433f, 0.0f, /*  */ 0.0f, 0.0f, 1.0f, /*  */ 0.0, 0.0  //
  }; //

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
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
                        (void *)(3 * sizeof(float)));
  glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
                        (void *)(6 * sizeof(float)));
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glEnableVertexAttribArray(2);
  shader shaderProgram("src/vertex.vs", "src/fragment.glsl");
  shaderProgram.use();
  shaderProgram.setInt("ourTexture1", 0);
  shaderProgram.setInt("ourTexture2", 1);
  unsigned int uniformLoc =
      glGetUniformLocation(shaderProgram.getID(), "offset");

  glm::mat4 trans = glm::mat4(1.0f);
  trans = glm::rotate(trans, glm::radians(45.0f), glm::vec3(0.0, 0.0, 1.0));
  trans = glm::translate(trans, glm::vec3(0.5f, 0.0f, 0.0f));

  glm::mat4 trans2 = glm::mat4(1.0f);
  trans2 = glm::rotate(trans2, glm::radians(-45.0f), glm::vec3(0.0, 0.0, 1.0));
  trans2 = glm::translate(trans2, glm::vec3(-0.5f, 0.0f, 0.0f));

  unsigned int transformUniformLoc =
      glGetUniformLocation(shaderProgram.getID(), "transform");

  // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  while (!glfwWindowShouldClose(window)) {
    processInput(window);
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    float time = glfwGetTime();
    float val = sin(time);
    // system("clear");
    // std::cout << val << "\n";
    // glActiveTexture(GL_TEXTURE0);
    // glBindTexture(GL_TEXTURE_2D, texture);
    // glActiveTexture(GL_TEXTURE1);
    // glBindTexture(GL_TEXTURE_2D, texture2);
    shaderProgram.use();
    glUniform1f(uniformLoc, val);
    glUniformMatrix4fv(transformUniformLoc, 1, GL_FALSE, glm::value_ptr(trans));
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glUniformMatrix4fv(transformUniformLoc, 1, GL_FALSE, glm::value_ptr(trans2));
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glfwSwapBuffers(window);
    glfwPollEvents();
  }
  glfwTerminate();
  return 0;
}
void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
  glViewport(0, 0, width, height);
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