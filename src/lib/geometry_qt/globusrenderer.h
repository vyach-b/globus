#pragma once
#include <QOpenGLBuffer>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLTexture>
#include <QString>
#include "glbase.h"

class GlobusRenderer : public GLBase {
public:
    GlobusRenderer();
    ~GlobusRenderer();
    bool initialize();
    void cleanup();
    void resize(int w, int h);
    void render(const Mat4& view, const Mat4& projection);
    void setRotation(float yawDeg, float pitchDeg);
    void setUseTexture(bool use);
    void setUseLighting(bool use);
    void setTextureFile(const QString& path);
private:
    void uploadGeometry();
    void createTexture();
    QOpenGLShaderProgram* m_program = nullptr;
    QOpenGLVertexArrayObject m_vao;
    QOpenGLBuffer m_vbo, m_ebo;
    QOpenGLTexture* m_texture = nullptr;
    QString m_texturePath;
    int m_indexCount = 0;
    Mat4 m_model = identity4();
    bool m_useTexture = true, m_useLighting = true, m_initialized = false;
};
