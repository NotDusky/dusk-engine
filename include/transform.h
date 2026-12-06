#pragma once

#include <glm/fwd.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>

#define GLFW_INCLUDE_NONE
#include <glad/gl.h>
#include <GLFW/glfw3.h>

typedef glm::vec3 Vector3;
typedef glm::quat Quaternion;
typedef glm::mat4 Matrix4;

class Transform {
public:
  Transform();

  void set_position(Vector3 position);

  void set_rotation(Quaternion rotation);

  void set_scale(Vector3 scale);

  Matrix4 get_model_matrix();

private:
  Quaternion  rotation;
  Vector3     position;
  Vector3     scale;
  Matrix4     model_matrix;

  bool model_matrix_update_flag = false;

  void update_model_matrix();
};
