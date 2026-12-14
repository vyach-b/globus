#pragma once
#include <QOpenGLBuffer>
#include <QOpenGLVertexArrayObject>
#include "glbase.h"

class MarkerRenderer : public GLBase {
public:
    MarkerRenderer();
    ~MarkerRenderer();
    bool initialize();
    void cleanup();
    void render(const Mat4& view, const Mat4& projection, float yawDeg, float pitchDeg);
private:
    QOpenGLShaderProgram* m_program = nullptr;
    QOpenGLVertexArrayObject m_vao;
    QOpenGLBuffer m_vbo;
    int m_vertexCount = 0;
    bool m_initialized = false;
};
