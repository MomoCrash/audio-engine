#pragma once

#include "framework.h"
#include <array>

struct Simplex {
private:
    std::array<glm::vec3, 4> m_points;

    int m_size;

public:
    Simplex()
        : m_size (0)
    {}

    std::array<glm::vec3, 4> SupportA {glm::vec3(0.f)};
    std::array<glm::vec3, 4> SupportB {glm::vec3(0.f)};

    Simplex& operator=(std::initializer_list<glm::vec3> list)
    {
        m_size = 0;

        for (glm::vec3 point : list)
            m_points[m_size++] = point;

        return *this;
    }

    [[nodiscard]] glm::vec3 const& GetPoint(int i) const { return m_points[i]; }

    void push_supportA(glm::vec3 point)
    {
        SupportA = { point, SupportA[0], SupportA[1], SupportA[2] };
        m_size = std::min(m_size + 1, 4);
    }

    void push_supportB(glm::vec3 point)
    {
        SupportB = { point, SupportB[0], SupportB[1], SupportB[2] };
        m_size = std::min(m_size + 1, 4);
    }

    void push_front(glm::vec3 point)
    {
        m_points = { point, m_points[0], m_points[1], m_points[2] };
        m_size = std::min(m_size + 1, 4);
    }

    glm::vec3& operator[](int i) { return m_points[i]; }
    size_t size() const { return m_size; }

    auto begin() const { return m_points.begin(); }
    auto end() const { return m_points.end() - (4 - m_size); }
};
