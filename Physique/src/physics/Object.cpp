#include "physics/Object.h"

#include "external/glfw/include/GLFW/glfw3.h"

void Object::Update()
{

    if (IsDirty()) {

        m_matrix = glm::mat4x4(1.0f);

        m_matrix = glm::translate(m_matrix, m_position);

        m_matrix *= m_rotationMatrix;

        m_right   = glm::normalize(glm::vec3(m_rotationMatrix[0]));
        m_up      = glm::normalize(glm::vec3(m_rotationMatrix[1]));
        m_forward = glm::normalize(glm::vec3(m_rotationMatrix[2]));
        m_matrix = glm::scale(m_matrix, m_extend * 2.f);

        m_dirty = true;

    }

}

void Object::SetPosition(glm::vec3 const &position) {
    m_position = position;
    m_dirty = true;
}

void Object::SetExtend(glm::vec3 const &extend) {
    m_extend = extend;
    m_dirty = true;
}

void Object::SetRotation(glm::vec3 const &rotation) {
    m_rotation.x = rotation.x;
    m_rotation.y = rotation.y;
    m_rotation.z = rotation.z;

    m_rotationMatrix = glm::mat4x4(1.0f);
    m_rotationMatrix = glm::rotate(m_rotationMatrix, m_rotation.x, glm::vec3(1.0f, 0.0f, 0.0f));
    m_rotationMatrix = glm::rotate(m_rotationMatrix, m_rotation.y, glm::vec3(0.0f, 1.0f, 0.0f));
    m_rotationMatrix = glm::rotate(m_rotationMatrix, m_rotation.z, glm::vec3(0.0f, 0.0f, 1.0f));
    m_dirty = true;
}

void Object::SetColor(glm::u8vec4 const& color)
{
    m_hasColor = true;
    m_color = color;
}

void Object::AddRotation(glm::vec3 const &rotation) {
    m_rotation += rotation;
    m_dirty = true;
}

glm::vec3 const & Object::GetPosition() {
    return m_position;
}

glm::vec3 const & Object::GetExtend() {
    return m_extend;
}

glm::vec3 const & Object::GetRotation() {
    return m_rotation;
}

glm::mat4x4 const & Object::GetTransformation() {
    return m_matrix;
}

glm::mat4x4 const & Object::GetRotationMatrix() {
    return m_rotationMatrix;
}

Shape const & Object::GetShape() {
    return m_shape;
}
