////////////////////////////////////////////////////////////////////////////////
//
// Basic Shaders
//
// Copyright (c) 2013-26 by Carlos Martinho
//
// INTRODUCES:
// Basic shader
//
////////////////////////////////////////////////////////////////////////////////

#include <iomanip>
#include <iostream>

#include "../mgl/mgl.hpp" // IWYU pragma: keep

/////////////////////////////////////////////////////////////////////////// BASE

class MyApp_Base : public mgl::ViewerApp {
private:
  void createScenegraph() override;
};

void MyApp_Base::createScenegraph() {
  mgl::SceneNode *obj = Scene->createNode();
  obj->setMesh(mgl::MeshManager::getInstance().get("model"));
  obj->setMatrix(glm::scale(glm::mat4(1.0f), glm::vec3(3.0f)));
  obj->setShaderProgram(mgl::ShaderProgramManager::getInstance().get("shader"));
}

//////////////////////////////////////////////////////////////////////// MINIMUM

class MyApp_Minimum : public MyApp_Base {
private:
  void createMeshes() override;
  void createShaderPrograms() override;
};

void MyApp_Minimum::createMeshes() {
  auto mesh = std::make_unique<mgl::Mesh>();
  mesh->create("../../assets/models/torus-vtn-flat.obj");
  mgl::MeshManager::getInstance().add("model", std::move(mesh));
}

void MyApp_Minimum::createShaderPrograms() {
  auto program = std::make_unique<mgl::ShaderProgram>();
  program->addShader(GL_VERTEX_SHADER, "basic-minimum-vs.glsl");
  program->addShader(GL_FRAGMENT_SHADER, "basic-minimum-fs.glsl");
  program->addAttribute(mgl::POSITION_ATTRIBUTE, mgl::Mesh::POSITION);
  program->addUniform(mgl::MODEL_MATRIX);
  program->addUniformBlock(mgl::CAMERA_BLOCK, UBO_BP);
  program->create();
  mgl::ShaderProgramManager::getInstance().add("shader", std::move(program));
}

///////////////////////////////////////////////////////////////////// PROJECTION

class MyApp_Projection : public MyApp_Base {
private:
  void createMeshes() override;
  void createShaderPrograms() override;
};

void MyApp_Projection::createMeshes() {
  auto mesh = std::make_unique<mgl::Mesh>();
  mesh->create("../../assets/models/torus-vtn-flat.obj");
  mgl::MeshManager::getInstance().add("model", std::move(mesh));
}

void MyApp_Projection::createShaderPrograms() {
  auto program = std::make_unique<mgl::ShaderProgram>();
  program->addShader(GL_VERTEX_SHADER, "basic-projection-vs.glsl");
  program->addShader(GL_FRAGMENT_SHADER, "basic-projection-fs.glsl");
  program->addAttribute(mgl::POSITION_ATTRIBUTE, mgl::Mesh::POSITION);
  program->addUniform(mgl::MODEL_MATRIX);
  program->addUniformBlock(mgl::CAMERA_BLOCK, UBO_BP);
  program->create();
  mgl::ShaderProgramManager::getInstance().add("shader", std::move(program));
}
/////////////////////////////////////////////////////////////////////// VSPARAMS

class MyApp_VSParams : public MyApp_Base {
private:
  void createMeshes() override;
  void createShaderPrograms() override;
  void updateScenegraph(double elapsed) override;

  float ModelScale = 1.0f;
  const float ModelScaleDelta = 1.0f;
};

void MyApp_VSParams::createMeshes() {
  auto mesh = std::make_unique<mgl::Mesh>();
  mesh->create("../../assets/models/torus-vtn-flat.obj");
  mgl::MeshManager::getInstance().add("model", std::move(mesh));
}

void MyApp_VSParams::createShaderPrograms() {
  auto program = std::make_unique<mgl::ShaderProgram>();
  program->addShader(GL_VERTEX_SHADER, "basic-vsparams-vs.glsl");
  program->addShader(GL_FRAGMENT_SHADER, "basic-vsparams-fs.glsl");
  program->addAttribute(mgl::POSITION_ATTRIBUTE, mgl::Mesh::POSITION);
  program->addUniform(mgl::MODEL_MATRIX);
  program->addUniform("ModelScale");
  program->addUniformBlock(mgl::CAMERA_BLOCK, UBO_BP);
  program->create();

  program->bind();
  glUniform1f(program->Uniforms["ModelScale"].index, ModelScale);
  program->unbind();
  mgl::ShaderProgramManager::getInstance().add("shader", std::move(program));
}

void MyApp_VSParams::updateScenegraph(double elapsed) {
  const float dt = static_cast<float>(elapsed);
  bool model_scale_changed = false;
  if (mgl::KeyBuffer::getInstance().isKeyDown(GLFW_KEY_W)) {
    ModelScale += ModelScaleDelta * dt;
    model_scale_changed = true;
  }
  if (mgl::KeyBuffer::getInstance().isKeyDown(GLFW_KEY_S)) {
    ModelScale -= ModelScaleDelta * dt;
    model_scale_changed = true;
  }
  if (model_scale_changed) {
    auto program = mgl::ShaderProgramManager::getInstance().get("shader");
    program->bind();
    glUniform1f(program->Uniforms["ModelScale"].index, ModelScale);
    program->unbind();
  }
}

//////////////////////////////////////////////////////////////////////// DYNAMIC

class MyApp_Dynamic : public MyApp_Base {
private:
  void createMeshes() override;
  void createShaderPrograms() override;
  void updateScenegraph(double elapsed) override;
};

void MyApp_Dynamic::createMeshes() {
  auto mesh = std::make_unique<mgl::Mesh>();
  mesh->create("../../assets/models/torus-vtn-flat.obj");
  mgl::MeshManager::getInstance().add("model", std::move(mesh));
}

void MyApp_Dynamic::createShaderPrograms() {
  auto program = std::make_unique<mgl::ShaderProgram>();
  program->addShader(GL_VERTEX_SHADER, "basic-dynamic-vs.glsl");
  program->addShader(GL_FRAGMENT_SHADER, "basic-dynamic-fs.glsl");
  program->addAttribute(mgl::POSITION_ATTRIBUTE, mgl::Mesh::POSITION);
  program->addUniform(mgl::MODEL_MATRIX);
  program->addUniform("Time0_1");
  program->addUniformBlock(mgl::CAMERA_BLOCK, UBO_BP);
  program->create();
  mgl::ShaderProgramManager::getInstance().add("shader", std::move(program));
}

void MyApp_Dynamic::updateScenegraph(double elapsed [[maybe_unused]]) {
  constexpr float FREQUENCY = 1.0f;
  float k = static_cast<float>(
      fmod(mgl::Simulation::getInstance().Time * FREQUENCY, 1.0));

  mgl::ShaderProgram *program =
      mgl::ShaderProgramManager::getInstance().get("shader");
  program->bind();
  glUniform1f(program->Uniforms["Time0_1"].index, k);
  program->unbind();
}

/////////////////////////////////////////////////////////////////////// FSPARAMS

class MyApp_FsParams : public MyApp_Base {
private:
  void createMeshes() override;
  void createShaderPrograms() override;
  void updateScenegraph(double elapsed) override;
  float Red = 0.0f, Green = 0.0f, Blue = 0.0f;
  const float ColorDelta = 1.0f;
};

void MyApp_FsParams::createMeshes() {
  auto mesh = std::make_unique<mgl::Mesh>();
  mesh->create("../../assets/models/torus-vtn-flat.obj");
  mgl::MeshManager::getInstance().add("model", std::move(mesh));
}

void MyApp_FsParams::createShaderPrograms() {
  auto program = std::make_unique<mgl::ShaderProgram>();
  program->addShader(GL_VERTEX_SHADER, "basic-fsparams-vs.glsl");
  program->addShader(GL_FRAGMENT_SHADER, "basic-fsparams-fs.glsl");
  program->addAttribute(mgl::POSITION_ATTRIBUTE, mgl::Mesh::POSITION);
  program->addUniform(mgl::MODEL_MATRIX);
  program->addUniformBlock(mgl::CAMERA_BLOCK, UBO_BP);
  program->addUniform("Color");
  program->create();

  Red = 1.0f;
  Green = 0.5f;
  Blue = 0.7f;
  program->bind();
  glUniform4f(program->Uniforms["Color"].index, Red, Green, Blue, 1.0f);
  program->unbind();

  mgl::ShaderProgramManager::getInstance().add("shader", std::move(program));
}

void MyApp_FsParams::updateScenegraph(double elapsed) {
  const float dt = static_cast<float>(elapsed);
  bool color_changed = false;
  if (mgl::KeyBuffer::getInstance().isKeyDown(GLFW_KEY_Q)) {
    Red += ColorDelta * dt;
    color_changed = true;
  }
  if (mgl::KeyBuffer::getInstance().isKeyDown(GLFW_KEY_A)) {
    Red -= ColorDelta * dt;
    color_changed = true;
  }
  if (mgl::KeyBuffer::getInstance().isKeyDown(GLFW_KEY_W)) {
    Green += ColorDelta * dt;
    color_changed = true;
  }
  if (mgl::KeyBuffer::getInstance().isKeyDown(GLFW_KEY_S)) {
    Green -= ColorDelta * dt;
    color_changed = true;
  }
  if (mgl::KeyBuffer::getInstance().isKeyDown(GLFW_KEY_E)) {
    Blue += ColorDelta * dt;
    color_changed = true;
  }
  if (mgl::KeyBuffer::getInstance().isKeyDown(GLFW_KEY_D)) {
    Blue -= ColorDelta * dt;
    color_changed = true;
  }
  if (color_changed) {
    Red = std::clamp(Red, 0.0f, 1.0f);
    Green = std::clamp(Green, 0.0f, 1.0f);
    Blue = std::clamp(Blue, 0.0f, 1.0f);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\r(" << Red << "," << Green << "," << Blue << ")"
              << std::flush;

    auto program = mgl::ShaderProgramManager::getInstance().get("shader");
    program->bind();
    glUniform4f(program->Uniforms["Color"].index, Red, Green, Blue, 1.0f);
    program->unbind();
  }
}

//////////////////////////////////////////////////////////////////// VS2FSPARAMS

class MyApp_Vs2FsParams : public MyApp_Base {
private:
  void createMeshes() override;
  void createShaderPrograms() override;
};

void MyApp_Vs2FsParams::createMeshes() {
  auto mesh = std::make_unique<mgl::Mesh>();
  mesh->create("../../assets/models/cube-vtn-flat.obj");
  // mesh->create("../../assets/models/sphere-vtn-flat.obj");
  mgl::MeshManager::getInstance().add("model", std::move(mesh));
}

void MyApp_Vs2FsParams::createShaderPrograms() {
  auto program = std::make_unique<mgl::ShaderProgram>();
  program->addShader(GL_VERTEX_SHADER, "basic-vs2fsparams-vs.glsl");
  program->addShader(GL_FRAGMENT_SHADER, "basic-vs2fsparams-fs.glsl");
  program->addAttribute(mgl::POSITION_ATTRIBUTE, mgl::Mesh::POSITION);
  program->addUniform(mgl::MODEL_MATRIX);
  program->addUniformBlock(mgl::CAMERA_BLOCK, UBO_BP);
  program->addUniform("Width");
  program->create();

  program->bind();
  glUniform1i(program->Uniforms["Width"].index, 800);
  program->unbind();

  mgl::ShaderProgramManager::getInstance().add("shader", std::move(program));
}

///////////////////////////////////////////////////////////////////////// NCOLOR

class MyApp_NColor : public MyApp_Base {
private:
  void createMeshes() override;
  void createShaderPrograms() override;
};

void MyApp_NColor::createMeshes() {
  auto mesh = std::make_unique<mgl::Mesh>();
  mesh->generateSmoothNormals();
  mesh->create("../../assets/models/cube-vtn-flat.obj");
  // mesh->create("../../assets/models/sphere-vtn-flat.obj");
  // mesh->create("../../assets/models/sphere-vtn-smooth.obj");
  // mesh->create("../../assets/models/suzanne-vtn-flat.obj");
  // mesh->create("../../assets/models/teapot-vn-smooth.obj");
  // mesh->create("../../assets/models/elephant-flat.obj");
  // mesh->create("../../assets/models/ninja-flat.obj");
  // mesh->create("../../assets/models/bunny-vn-flat.obj");
  mgl::MeshManager::getInstance().add("model", std::move(mesh));
}

void MyApp_NColor::createShaderPrograms() {
  auto program = std::make_unique<mgl::ShaderProgram>();
  program->addShader(GL_VERTEX_SHADER, "basic-ncolor-vs.glsl");
  program->addShader(GL_FRAGMENT_SHADER, "basic-ncolor-fs.glsl");
  program->addAttribute(mgl::POSITION_ATTRIBUTE, mgl::Mesh::POSITION);
  program->addAttribute(mgl::NORMAL_ATTRIBUTE, mgl::Mesh::NORMAL);
  program->addUniform(mgl::MODEL_MATRIX);
  program->addUniform(mgl::NORMAL_MATRIX);
  program->addUniformBlock(mgl::CAMERA_BLOCK, UBO_BP);
  program->create();
  mgl::ShaderProgramManager::getInstance().add("shader", std::move(program));
}

////////////////////////////////////////////////////////////////////////// FINAL

class MyApp_Final : public MyApp_Base {
private:
  void createMeshes() override;
  void createShaderPrograms() override;
  void updateScenegraph(double elapsed) override;
};

void MyApp_Final::createMeshes() {
  auto mesh = std::make_unique<mgl::Mesh>();
  mesh->create("../../assets/models/sphere-vtn-flat.obj");
  mgl::MeshManager::getInstance().add("model", std::move(mesh));
}

void MyApp_Final::createShaderPrograms() {
  auto program = std::make_unique<mgl::ShaderProgram>();
  program->addShader(GL_VERTEX_SHADER, "basic-final-vs.glsl");
  program->addShader(GL_FRAGMENT_SHADER, "basic-final-fs.glsl");
  program->addAttribute(mgl::POSITION_ATTRIBUTE, mgl::Mesh::POSITION);
  program->addAttribute(mgl::NORMAL_ATTRIBUTE, mgl::Mesh::NORMAL);
  program->addUniform(mgl::MODEL_MATRIX);
  program->addUniform("Time0_1");
  program->addUniformBlock(mgl::CAMERA_BLOCK, UBO_BP);
  program->create();
  mgl::ShaderProgramManager::getInstance().add("shader", std::move(program));
}

void MyApp_Final::updateScenegraph(double elapsed [[maybe_unused]]) {
  float k = static_cast<float>(fmod(mgl::Simulation::getInstance().Time, 1.0));

  auto program = mgl::ShaderProgramManager::getInstance().get("shader");
  program->bind();
  glUniform1f(program->Uniforms["Time0_1"].index, k);
  program->unbind();
}

/////////////////////////////////////////////////////////////////////////// MAIN

int main() {
  mgl::Engine &engine = mgl::Engine::getInstance();
  engine.setApp(std::make_unique<MyApp_Minimum>());
  // engine.setApp(std::make_unique<MyApp_Projection>());
  // engine.setApp(std::make_unique<MyApp_VSParams>());
  // engine.setApp(std::make_unique<MyApp_Dynamic>());
  // engine.setApp(std::make_unique<MyApp_FsParams>());
  // engine.setApp(std::make_unique<MyApp_Vs2FsParams>());
  // engine.setApp(std::make_unique<MyApp_NColor>());
  // engine.setApp(std::make_unique<MyApp_Final>());
  engine.setOpenGL(4, 6);
  engine.setWindow(800, 600, "Basic shaders", 0, 1);
  engine.init();
  engine.run();
  return EXIT_SUCCESS;
}

//////////////////////////////////////////////////////////////////////////////
