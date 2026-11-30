////////////////////////////////////////////////////////////////////////////////
//
// Assignment A3 - Pickagram (Group 3)
//
// Built on the lecture code: hello-3d-world (camera) and mesh-loader (Mesh).
//
// Controls:
//   LEFT / RIGHT arrow (hold)  animate to the box / to the shark
//   Left mouse drag            move the table (and everything on it)
//   Right mouse drag           orbit the camera
//   Scroll wheel               camera closer / further
//   C                          switch camera
//   P                          perspective / orthographic
//
// Units: 89 = the side of the Tangram square (the meshes are made this size).
//
////////////////////////////////////////////////////////////////////////////////

#include <cmath>
#include <memory>
#include <string>
#include <vector>

#include "../mgl/mgl.hpp" // IWYU pragma: keep

////////////////////////////////////////////////////////////////////// SETTINGS

const float SIZE = 89.0f;               // side of the Tangram square
const float Q = 1.41421356f / 4.0f;     // short side of a small triangle (square = 1)
const float PEAK = 27.5f;               // half the depth at the centre of the box
const float ANIMATION_SPEED = 0.5f;     // full animation takes 2 seconds

const std::string ASSETS = "../assets/"; // F5 runs from src\

const glm::vec3 X_AXIS(1.0f, 0.0f, 0.0f);
const glm::vec3 Y_AXIS(0.0f, 1.0f, 0.0f);
const glm::vec3 Z_AXIS(0.0f, 0.0f, 1.0f);

/////////////////////////////////////////////////////////////////// SCENE GRAPH
//
// Each node: a mesh, a shader and a ModelMatrix relative to its parent.
// Drawing a node: world = parentWorld * ModelMatrix, then draw the children
// with that world matrix. So moving a node moves all its children.
//
//   Root
//   └── Table           (moved with the left mouse button)
//       ├── TableTop    (the table mesh)
//       └── 7 pieces    (animated between the box and the shark)

class SceneNode {
public:
  mgl::Mesh *Mesh = nullptr;            // nullptr = only moves its children
  mgl::ShaderProgram *Shader = nullptr;
  glm::mat4 ModelMatrix = glm::mat4(1.0f);
  glm::vec3 Color = glm::vec3(1.0f);
  std::vector<SceneNode *> Children;

  void addChild(SceneNode *child);
  void draw(glm::mat4 parentWorld);
};

void SceneNode::addChild(SceneNode *child) {
  Children.push_back(child);
}

void SceneNode::draw(glm::mat4 parentWorld) {
  glm::mat4 world = parentWorld * ModelMatrix;

  if (Mesh != nullptr) {
    Shader->bind();
    glUniformMatrix4fv(Shader->Uniforms[mgl::MODEL_MATRIX].index, 1, GL_FALSE,
                       glm::value_ptr(world));
    glUniform3fv(Shader->Uniforms["Color"].index, 1, glm::value_ptr(Color));
    Mesh->draw();
    Shader->unbind();
  }

  for (int i = 0; i < (int)Children.size(); i++) {
    Children[i]->draw(world);
  }
}

////////////////////////////////////////////////////////////////// ORBIT CAMERA
//
// The camera sits on a sphere around Center and always looks at it.
// Orientation (a quaternion) says where on the sphere it is:
//   eye = Center + Orientation * (0, 0, Distance)
// The orientation is only ever a quaternion (no stored angles), so there is
// no gimbal lock, even when going over the top.

class OrbitCamera {
public:
  glm::vec3 Center = glm::vec3(0.0f);
  float Distance = 500.0f;
  glm::quat Orientation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f); // no turn
  bool Perspective = true;

  glm::vec3 eye();
  glm::vec3 up();
  glm::vec3 right();
  glm::vec3 front();
  void orbit(float dx, float dy);
  void zoom(float steps);
  glm::mat4 viewMatrix();
  glm::mat4 projectionMatrix(float aspect);
};

glm::vec3 OrbitCamera::eye() {
  return Center + Orientation * glm::vec3(0.0f, 0.0f, Distance);
}

glm::vec3 OrbitCamera::up() { return Orientation * Y_AXIS; }

glm::vec3 OrbitCamera::right() { return Orientation * X_AXIS; }

glm::vec3 OrbitCamera::front() { return Orientation * -Z_AXIS; }

// dx, dy: mouse movement in pixels.
// Left/right: turn around the camera's OWN up axis.
// Up/down:    turn around the camera's OWN right axis.
// The turns go on the right of Orientation, so they use the camera's own axes
// (lecture 3). No fixed world axis is used, so nothing can line up and lock:
// no gimbal lock, even over the top.
void OrbitCamera::orbit(float dx, float dy) {
  glm::quat turnAroundUp = glm::angleAxis(glm::radians(-0.3f * dx), Y_AXIS);
  glm::quat turnAroundRight = glm::angleAxis(glm::radians(-0.3f * dy), X_AXIS);
  Orientation = glm::normalize(Orientation * turnAroundUp * turnAroundRight);
}

// steps: wheel notches (+1 = closer).
void OrbitCamera::zoom(float steps) {
  Distance = Distance * (1.0f - 0.1f * steps);
  if (Distance < SIZE) Distance = SIZE;
  if (Distance > 30.0f * SIZE) Distance = 30.0f * SIZE;
}

glm::mat4 OrbitCamera::viewMatrix() {
  return glm::lookAt(eye(), Center, up());
}

// aspect = window width / height, so the scene is not stretched.
glm::mat4 OrbitCamera::projectionMatrix(float aspect) {
  float fovy = glm::radians(30.0f);
  float nearZ = 1.0f;
  float farZ = 100.0f * SIZE;
  if (Perspective) {
    return glm::perspective(fovy, aspect, nearZ, farZ);
  }
  // Ortho box as big as what the perspective camera sees at the centre.
  float h = Distance * std::tan(fovy / 2.0f);
  return glm::ortho(-h * aspect, h * aspect, -h, h, nearZ, farZ);
}

//////////////////////////////////////////////////////////////////// THE PIECES
//
// A placement is written as in A2, in the flat 2D picture (square = 1):
//   x, y = where corner 0 goes, angle = turn around corner 0 (degrees).
// SHARK: the A2 shark, standing up in the x-y plane.
// BOX:   the closed square, then laid flat on the table (turned -90 around x).

const int NUMBER_OF_PIECES = 7;
const int NUMBER_OF_MESHES = 6;

// Each mesh is loaded once (lecture 6: reuse the same geometry).
const std::string MESH_FILE[NUMBER_OF_MESHES] = {
    "large.obj",         // 0
    "small-center.obj",  // 1
    "small-corner.obj",  // 2
    "square.obj",        // 3
    "parallelogram.obj", // 4
    "medium.obj"};       // 5

// Which mesh each piece uses. The 2 large triangles share mesh 0.
const int PIECE_MESH[NUMBER_OF_PIECES] = {
    0,  // head, blue
    0,  // body, magenta
    1,  // top fin, teal
    2,  // lower fin, red
    3,  // body, green
    4,  // tail stalk, orange
    5}; // tail, purple

const glm::vec3 COLOR[NUMBER_OF_PIECES] = {
    {0.07f, 0.51f, 0.94f},  // blue
    {0.80f, 0.06f, 0.39f},  // magenta
    {0.00f, 0.61f, 0.65f},  // teal
    {0.92f, 0.27f, 0.16f},  // red
    {0.14f, 0.67f, 0.14f},  // green
    {1.00f, 0.55f, 0.00f},  // orange
    {0.43f, 0.23f, 0.75f}}; // purple

const float SHARK[NUMBER_OF_PIECES][3] = {
    // x               y          angle
    {-1.0f,            0.0f,       0.0f},  // blue
    {-Q,               Q,        -45.0f},  // magenta
    {Q,                2.0f * Q, -135.0f}, // teal
    {0.0f,             0.0f,     180.0f},  // red
    {2.0f * Q,         0.0f,      45.0f},  // green
    {2.0f * Q,         0.0f,      45.0f},  // orange
    {3.0f * Q + 0.5f,  Q,        135.0f}}; // purple (tail as in A2)

const float BOX[NUMBER_OF_PIECES][3] = {
    // x      y      angle
    {1.0f,    1.0f,  180.0f},  // blue:    top
    {0.0f,    1.0f,  -90.0f},  // magenta: left
    {0.25f,   0.25f,   0.0f},  // teal:    under the centre
    {1.0f,    0.5f,   90.0f},  // red:     top right
    {0.5f,    0.5f,  -90.0f},  // green:   corner 0 (the peak) at the centre
    {0.0f,    0.0f,    0.0f},  // orange:  bottom left
    {1.0f,    0.5f,  225.0f}}; // purple:  bottom right

// Where each picture sits on the table (table top at y = 0).
// Shark: its lowest point (y = -Q) touches the table.
// Box: rests on the peak of its back side, so it is lifted by PEAK.
const glm::vec3 SHARK_OFFSET(1.2f * SIZE, Q * SIZE, 0.0f);
const glm::vec3 BOX_OFFSET(-2.5f * SIZE, PEAK, 0.5f * SIZE);

const glm::vec3 TABLE_COLOR(0.60f, 0.45f, 0.30f); // wood

///////////////////////////////////////////////////////////////////////// MYAPP

class MyApp : public mgl::App {
public:
  void initCallback(GLFWwindow *win) override;
  void displayCallback(GLFWwindow *win, double elapsed) override;
  void windowSizeCallback(GLFWwindow *win, int width, int height) override;
  void cursorCallback(GLFWwindow *win, double xpos, double ypos) override;
  void keyCallback(GLFWwindow *win, int key, int scancode, int action,
                   int mods) override;
  void scrollCallback(GLFWwindow *win, double xoffset, double yoffset) override;

private:
  const GLuint UBO_BP = 0;

  // Meshes and shader
  std::unique_ptr<mgl::Mesh> Meshes[NUMBER_OF_MESHES];
  std::unique_ptr<mgl::Mesh> TableMesh = nullptr;
  std::unique_ptr<mgl::ShaderProgram> Shaders = nullptr;

  // Cameras: mgl::Camera holds the matrices for the shader,
  // our 2 orbit cameras say what goes in it.
  std::unique_ptr<mgl::Camera> Camera = nullptr;
  OrbitCamera Cameras[2];
  int ActiveCamera = 0;
  int WindowWidth = 800;
  int WindowHeight = 600;

  // Scene graph
  SceneNode Root;
  SceneNode Table;
  SceneNode TableTop;
  SceneNode Pieces[NUMBER_OF_PIECES];
  glm::vec3 TablePosition = glm::vec3(0.0f);

  // Each piece in the 2 configurations
  glm::vec3 SharkPosition[NUMBER_OF_PIECES];
  glm::vec3 BoxPosition[NUMBER_OF_PIECES];
  glm::quat SharkTurn[NUMBER_OF_PIECES];
  glm::quat BoxTurn[NUMBER_OF_PIECES];
  float Progress = 1.0f; // 0 = box, 1 = shark

  // Last mouse position
  double LastX = 0.0;
  double LastY = 0.0;

  void createMeshes();
  void createShaderProgram();
  void createCameras();
  void createConfigurations();
  void createSceneGraph();
  void animate(GLFWwindow *win, float elapsed);
  void moveTable(float dx, float dy);
  void drawScene();
};

//////////////////////////////////////////////////////////////////////// MESHES

void MyApp::createMeshes() {
  for (int i = 0; i < NUMBER_OF_MESHES; i++) {
    Meshes[i] = std::make_unique<mgl::Mesh>();
    Meshes[i]->joinIdenticalVertices();
    Meshes[i]->create(ASSETS + MESH_FILE[i]);
  }

  TableMesh = std::make_unique<mgl::Mesh>();
  TableMesh->joinIdenticalVertices();
  TableMesh->create(ASSETS + "table.obj");
}

//////////////////////////////////////////////////////////////////////// SHADER

void MyApp::createShaderProgram() {
  Shaders = std::make_unique<mgl::ShaderProgram>();
  Shaders->addShader(GL_VERTEX_SHADER, "color-vs.glsl");
  Shaders->addShader(GL_FRAGMENT_SHADER, "color-fs.glsl");

  Shaders->addAttribute(mgl::POSITION_ATTRIBUTE, mgl::Mesh::POSITION);
  Shaders->addAttribute(mgl::NORMAL_ATTRIBUTE, mgl::Mesh::NORMAL);

  Shaders->addUniform(mgl::MODEL_MATRIX);
  Shaders->addUniform("Color");
  Shaders->addUniformBlock(mgl::CAMERA_BLOCK, UBO_BP);

  Shaders->create();
}

/////////////////////////////////////////////////////////////////////// CAMERAS

// Camera 0 looks at the shark, camera 1 looks down at the box.
void MyApp::createCameras() {
  Camera = std::make_unique<mgl::Camera>(UBO_BP);

  Cameras[0].Center = SHARK_OFFSET + glm::vec3(0.28f * SIZE, 0.25f * SIZE, 0.0f);
  Cameras[0].Distance = 7.0f * SIZE;
  Cameras[0].Orientation = glm::angleAxis(glm::radians(20.0f), Y_AXIS) *
                           glm::angleAxis(glm::radians(-15.0f), X_AXIS);

  Cameras[1].Center = BOX_OFFSET + glm::vec3(0.5f * SIZE, 0.0f, -0.5f * SIZE);
  Cameras[1].Distance = 4.0f * SIZE;
  Cameras[1].Orientation = glm::angleAxis(glm::radians(-55.0f), X_AXIS);
}

//////////////////////////////////////////////////////////////// CONFIGURATIONS

// Turns the 2D tables into 3D positions and turns (quaternions).
void MyApp::createConfigurations() {
  glm::quat layFlat = glm::angleAxis(glm::radians(-90.0f), X_AXIS);

  for (int i = 0; i < NUMBER_OF_PIECES; i++) {
    // Shark: standing up, turned around z.
    SharkPosition[i] = SHARK_OFFSET + SIZE * glm::vec3(SHARK[i][0], SHARK[i][1], 0.0f);
    SharkTurn[i] = glm::angleAxis(glm::radians(SHARK[i][2]), Z_AXIS);

    // Box: same 2D placement, then laid flat. 2D (x, y) -> 3D (x, 0, -y).
    BoxPosition[i] = BOX_OFFSET + SIZE * glm::vec3(BOX[i][0], 0.0f, -BOX[i][1]);
    BoxTurn[i] = layFlat * glm::angleAxis(glm::radians(BOX[i][2]), Z_AXIS);
  }
}

/////////////////////////////////////////////////////////////////// SCENE GRAPH

void MyApp::createSceneGraph() {
  Root.addChild(&Table);

  TableTop.Mesh = TableMesh.get();
  TableTop.Shader = Shaders.get();
  TableTop.Color = TABLE_COLOR;
  Table.addChild(&TableTop);

  for (int i = 0; i < NUMBER_OF_PIECES; i++) {
    Pieces[i].Mesh = Meshes[PIECE_MESH[i]].get();
    Pieces[i].Shader = Shaders.get();
    Pieces[i].Color = COLOR[i];
    Table.addChild(&Pieces[i]);
  }
}

///////////////////////////////////////////////////////////////////// ANIMATION

// Hold LEFT: towards the box. Hold RIGHT: towards the shark.
// Nothing pressed: the pieces stay where they are.
void MyApp::animate(GLFWwindow *win, float elapsed) {
  if (glfwGetKey(win, GLFW_KEY_LEFT) == GLFW_PRESS) {
    Progress = Progress - ANIMATION_SPEED * elapsed;
  }
  if (glfwGetKey(win, GLFW_KEY_RIGHT) == GLFW_PRESS) {
    Progress = Progress + ANIMATION_SPEED * elapsed;
  }
  if (Progress < 0.0f) Progress = 0.0f;
  if (Progress > 1.0f) Progress = 1.0f;

  // Position: straight line (mix). Turn: SLERP.
  for (int i = 0; i < NUMBER_OF_PIECES; i++) {
    glm::vec3 position = glm::mix(BoxPosition[i], SharkPosition[i], Progress);
    glm::quat turn = glm::slerp(BoxTurn[i], SharkTurn[i], Progress);

    glm::mat4 T = glm::translate(glm::mat4(1.0f), position);
    glm::mat4 R = glm::mat4_cast(turn);
    Pieces[i].ModelMatrix = T * R;
  }
}

///////////////////////////////////////////////////////////////////////// TABLE

// As the assignment says:
// Left/right: along the camera's right vector.
// Up/down: along the camera's front vector (up = away from the camera).
void MyApp::moveTable(float dx, float dy) {
  OrbitCamera &camera = Cameras[ActiveCamera];
  float step = 0.002f * camera.Distance; // further away = bigger steps

  // Mouse right = +dx. Mouse up = -dy (screen y grows downwards).
  TablePosition = TablePosition + camera.right() * (dx * step);
  TablePosition = TablePosition + camera.front() * (-dy * step);

  Table.ModelMatrix = glm::translate(glm::mat4(1.0f), TablePosition);
}

////////////////////////////////////////////////////////////////////////// DRAW

void MyApp::drawScene() {
  OrbitCamera &camera = Cameras[ActiveCamera];
  float aspect = (float)WindowWidth / (float)WindowHeight;

  Camera->setViewMatrix(camera.viewMatrix());
  Camera->setProjectionMatrix(camera.projectionMatrix(aspect));

  Root.draw(glm::mat4(1.0f));
}

///////////////////////////////////////////////////////////////////// CALLBACKS

void MyApp::initCallback(GLFWwindow *win [[maybe_unused]]) {
  glClearColor(0.12f, 0.13f, 0.16f, 1.0f); // dark background
  createMeshes();
  createShaderProgram(); // after the meshes, as in mesh-loader
  createCameras();
  createConfigurations();
  createSceneGraph();
}

void MyApp::displayCallback(GLFWwindow *win, double elapsed) {
  animate(win, (float)elapsed);
  drawScene();
}

// mgl already sets the viewport. We keep the size for the aspect ratio.
void MyApp::windowSizeCallback(GLFWwindow *win [[maybe_unused]], int width,
                               int height) {
  if (width > 0 && height > 0) { // 0 when minimised
    WindowWidth = width;
    WindowHeight = height;
  }
}

void MyApp::cursorCallback(GLFWwindow *win, double xpos, double ypos) {
  float dx = (float)(xpos - LastX);
  float dy = (float)(ypos - LastY);
  LastX = xpos;
  LastY = ypos;

  if (glfwGetMouseButton(win, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
    Cameras[ActiveCamera].orbit(dx, dy);
  }
  if (glfwGetMouseButton(win, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
    moveTable(dx, dy);
  }
}

void MyApp::keyCallback(GLFWwindow *win [[maybe_unused]], int key,
                        int scancode [[maybe_unused]], int action,
                        int mods [[maybe_unused]]) {
  if (action != GLFW_PRESS) {
    return;
  }
  if (key == GLFW_KEY_C) {
    ActiveCamera = 1 - ActiveCamera; // each camera keeps its own state
  }
  if (key == GLFW_KEY_P) {
    Cameras[ActiveCamera].Perspective = !Cameras[ActiveCamera].Perspective;
  }
}

void MyApp::scrollCallback(GLFWwindow *win [[maybe_unused]],
                           double xoffset [[maybe_unused]], double yoffset) {
  Cameras[ActiveCamera].zoom((float)yoffset);
}

////////////////////////////////////////////////////////////////////////// MAIN

int main() {
  mgl::Engine &engine = mgl::Engine::getInstance();
  engine.setApp(std::make_unique<MyApp>());
  engine.setOpenGL(4, 6);
  engine.setWindow(800, 600, "A3 - Pickagram - Group 3", 0, 1);
  engine.init();
  engine.run();
  return EXIT_SUCCESS;
}

////////////////////////////////////////////////////////////////////////////////
