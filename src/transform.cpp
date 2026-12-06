#include "transform.h"
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/quaternion_trigonometric.hpp>
#include <glm/trigonometric.hpp>
#include <iostream>

Transform::Transform() : position(0.0f), rotation(1.0f, 0.0f, 0.0f, 0.0f), scale(1.0f) {
  model_matrix_update_flag = true;
}

void Transform::set_position(Vector3 position) {
  this->position = position;
  model_matrix_update_flag = true;
}

void Transform::set_rotation(Quaternion rotation) {
  this->rotation = rotation;
  model_matrix_update_flag = true;
}

void Transform::set_scale(Vector3 scale) {
  this->scale = scale;
  model_matrix_update_flag = true;
}

void Transform::update_model_matrix() {
  model_matrix = glm::scale(Matrix4(1.0f), scale);
  model_matrix = glm::rotate(model_matrix, glm::angle(rotation), glm::axis(rotation));
  model_matrix = glm::translate(model_matrix, position);
}

Matrix4 Transform::get_model_matrix() {
  if (model_matrix_update_flag) {
    model_matrix_update_flag = false;
    update_model_matrix();
  }
  return model_matrix;
}
