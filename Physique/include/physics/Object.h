#pragma once

#include <string>
#include <utility>

#include "framework.h"
#include "raylib.h"

enum Shape {
    CIRCLE,
    SPHERE,
    SQUARE,
    CUBE,

    COUNT,
};

class Object {
public:
    Object(const char* name, Shape shape, int drawLayer = 0) : m_shape(shape), m_id(name),m_drawingLayer(drawLayer){};
    Object(Shape shape, int drawLayer = 0) : m_shape(shape), m_id(std::to_string(GlobalId++)), m_drawingLayer(drawLayer) {};
    virtual ~Object() = default;

    virtual void Update();

    ////////// SETTER ///////////
    void SetPosition(glm::vec3 const& position);
    void SetExtend(glm::vec3 const& extend);
    void SetRotation(glm::vec3 const& rotation); /* Angle de rotation sur l'Axe associé en DEGREE */
    void AddRotation(glm::vec3 const& rotation); /* Angle de rotation sur l'Axe associé en DEGREE */

    void SetColor(glm::u8vec4 const& color);
    void SetMesh(Mesh* mesh) { m_mesh = mesh; };

    void Destroy() { m_isDestroyed = true; }

    ////////// GETTER ///////////
    glm::vec3 const& GetPosition();
    glm::vec3 const& GetExtend();
    inline bool const& IsDirty() const { return m_dirty; };

    [[nodiscard]] glm::vec3 const&   GetForward() const { return m_forward; }
    [[nodiscard]] glm::vec3 const&   GetUp()      const { return m_up;      }
    [[nodiscard]] glm::vec3 const&   GetRight()   const { return m_right;   }

    glm::vec3 const& GetRotation();
    glm::mat4x4 const& GetTransformation();
    glm::mat4x4 const& GetRotationMatrix();

    Shape const& GetShape();
    Mesh* GetMesh() { return m_mesh; };

    glm::u8vec4 const& GetColor() const { return m_color; }
    bool const& HasColor() const { return m_hasColor; }

    std::string const& GetName() { return m_id; }
    int const& GetDrawingLayer() { return m_drawingLayer; }

    bool const& IsDestroyed() const { return m_isDestroyed; }

protected:
    inline static int GlobalId = 0;
    std::string m_id;
    bool m_isDestroyed = false;

    glm::vec3   m_position          = glm::vec3(0.0f);

    glm::vec3   m_forward           = glm::vec3( 1.0f, 0.0f, 0.0f );
    glm::vec3   m_up                = glm::vec3( 0.0f, 1.0f, 0.0f );
    glm::vec3   m_right             = glm::vec3( 0.0f, 0.0f, 1.0f );

    glm::vec3   m_extend            = glm::vec3(1.0f); // or size
    bool        m_dirty             = { false };

    glm::vec3   m_rotation          = glm::vec3(0.0f);

    glm::mat4x4 m_rotationMatrix    = glm::mat4x4(1.0f);
    glm::mat4x4 m_matrix            = glm::mat4x4(1.0f);
    Shape       m_shape;

    glm::u8vec4       m_color       = { 100,100,100,255 };
    bool        m_hasColor          = false;

    Mesh* m_mesh = nullptr;
    int m_drawingLayer = 0;
};
