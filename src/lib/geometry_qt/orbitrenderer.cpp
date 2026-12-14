#include "orbitrenderer.h"
#include "orbitgenerator.h"
#include <QDebug>

OrbitRenderer::OrbitRenderer() : m_vbo(QOpenGLBuffer::VertexBuffer) {}
OrbitRenderer::~OrbitRenderer() = default;

bool OrbitRenderer::initialize() {
    if (m_initialized) return true;
    if (!initializeOpenGLFunctions()) return false;

    m_program = new QOpenGLShaderProgram;
    if (!m_program->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/line.vert") ||
        !m_program->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/line.frag") ||
        !m_program->link()) return false;

    const LineGeometry geo = OrbitGenerator::generate(2.0f, 128);
    m_vertexCount = static_cast<int>(geo.points.size());

    m_vao.create();
    QOpenGLVertexArrayObject::Binder binder(&m_vao);
    m_vbo.create(); m_vbo.bind();
    m_vbo.allocate(geo.points.data(), static_cast<int>(geo.points.size() * sizeof(Vec3)));

    m_program->enableAttributeArray(0);
    m_program->setAttributeBuffer(0, GL_FLOAT, 0, 3, sizeof(Vec3));

    m_initialized = true;
    return true;
}

void OrbitRenderer::cleanup() {
    if (!m_initialized) return;
    m_vao.destroy(); m_vbo.destroy();
    delete m_program; m_program = nullptr;
    m_initialized = false;
}

void OrbitRenderer::render(const Mat4& view, const Mat4& projection) {
    if (!m_initialized) return;
    constexpr float kDegToRad = 3.14159265358979323846f / 180.0f;
    Mat4 model = identity4();
    model = multiply(model, rotation(20.0f * kDegToRad, Vec3{1.0f, 0.0f, 0.0f}));
    model = multiply(model, rotation(15.0f * kDegToRad, Vec3{0.0f, 0.0f, 1.0f}));

    m_program->bind();
    setUniform(m_program, "model", model);
    setUniform(m_program, "view", view);
    setUniform(m_program, "projection", projection);
    setUniform(m_program, "color", Vec3{1.0f, 0.7f, 0.2f});

    glLineWidth(2.0f);
    QOpenGLVertexArrayObject::Binder binder(&m_vao);
    glDrawArrays(GL_LINE_STRIP, 0, m_vertexCount);
    glLineWidth(1.0f);
    m_program->release();
}
