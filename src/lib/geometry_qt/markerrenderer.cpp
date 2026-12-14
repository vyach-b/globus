#include "markerrenderer.h"
#include "markergenerator.h"
#include <QDebug>

MarkerRenderer::MarkerRenderer() : m_vbo(QOpenGLBuffer::VertexBuffer) {}
MarkerRenderer::~MarkerRenderer() = default;

bool MarkerRenderer::initialize() {
    if (m_initialized) return true;
    if (!initializeOpenGLFunctions()) return false;

    m_program = new QOpenGLShaderProgram;
    if (!m_program->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/point.vert") ||
        !m_program->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/point.frag") ||
        !m_program->link()) return false;

    const std::vector<std::pair<float, float>> cities = {
        { 55.75f,  37.62f}, { 40.71f, -74.01f}, { 35.68f, 139.69f},
        {-33.87f, 151.21f}, {-22.91f, -43.17f}
    };

    const MarkerGeometry geo = MarkerGenerator::generate(cities, 1.01f);
    m_vertexCount = static_cast<int>(geo.positions.size());

    m_vao.create();
    QOpenGLVertexArrayObject::Binder binder(&m_vao);
    m_vbo.create(); m_vbo.bind();
    m_vbo.allocate(geo.positions.data(), static_cast<int>(geo.positions.size() * sizeof(Vec3)));

    m_program->enableAttributeArray(0);
    m_program->setAttributeBuffer(0, GL_FLOAT, 0, 3, sizeof(Vec3));

    m_initialized = true;
    return true;
}

void MarkerRenderer::cleanup() {
    if (!m_initialized) return;
    m_vao.destroy(); m_vbo.destroy();
    delete m_program; m_program = nullptr;
    m_initialized = false;
}

void MarkerRenderer::render(const Mat4& view, const Mat4& projection, float yawDeg, float pitchDeg) {
    if (!m_initialized) return;
    constexpr float kDegToRad = 3.14159265358979323846f / 180.0f;
    Mat4 model = identity4();
    model = multiply(model, rotation(pitchDeg * kDegToRad, Vec3{1.0f, 0.0f, 0.0f}));
    model = multiply(model, rotation(yawDeg   * kDegToRad, Vec3{0.0f, 1.0f, 0.0f}));

    m_program->bind();
    setUniform(m_program, "model", model);
    setUniform(m_program, "view", view);
    setUniform(m_program, "projection", projection);
    setUniform(m_program, "color", Vec3{1.0f, 0.25f, 0.25f});
    setUniform(m_program, "pointSize", 8.0f);

    glEnable(GL_PROGRAM_POINT_SIZE);
    QOpenGLVertexArrayObject::Binder binder(&m_vao);
    glDrawArrays(GL_POINTS, 0, m_vertexCount);
    glDisable(GL_PROGRAM_POINT_SIZE);
    m_program->release();
}
