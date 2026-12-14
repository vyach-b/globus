#include "globusrenderer.h"
#include "spheregenerator.h"
#include <QOpenGLContext>
#include <QImage>
#include <QDebug>

GlobusRenderer::GlobusRenderer()
    : m_vbo(QOpenGLBuffer::VertexBuffer)
    , m_ebo(QOpenGLBuffer::IndexBuffer) {}

GlobusRenderer::~GlobusRenderer() = default;

bool GlobusRenderer::initialize() {
    if (m_initialized) return true;
    if (!initializeOpenGLFunctions()) return false;

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    m_program = new QOpenGLShaderProgram;
    if (!m_program->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/globus.vert") ||
        !m_program->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/globus.frag") ||
        !m_program->link()) {
        qWarning() << "Globus shader error:" << m_program->log();
        return false;
    }
    uploadGeometry();
    if (!m_texturePath.isEmpty()) createTexture();
    m_initialized = true;
    return true;
}

void GlobusRenderer::uploadGeometry() {
    const SphereGeometry geo = SphereGenerator::generate(1.0f, 64, 128);
    m_indexCount = static_cast<int>(geo.indices.size());

    m_vao.create();
    QOpenGLVertexArrayObject::Binder binder(&m_vao);

    m_vbo.create(); m_vbo.bind();
    m_vbo.allocate(geo.vertices.data(), static_cast<int>(geo.vertices.size() * sizeof(Vertex)));

    m_program->enableAttributeArray(0);
    m_program->setAttributeBuffer(0, GL_FLOAT, 0, 3, sizeof(Vertex));
    m_program->enableAttributeArray(1);
    m_program->setAttributeBuffer(1, GL_FLOAT, 12, 3, sizeof(Vertex));
    m_program->enableAttributeArray(2);
    m_program->setAttributeBuffer(2, GL_FLOAT, 24, 2, sizeof(Vertex));

    m_ebo.create(); m_ebo.bind();
    m_ebo.allocate(geo.indices.data(), static_cast<int>(geo.indices.size() * sizeof(unsigned int)));
}

void GlobusRenderer::render(const Mat4& view, const Mat4& projection) {
    if (!m_initialized) return;
    m_program->bind();
    setUniform(m_program, "model", m_model);
    setUniform(m_program, "view", view);
    setUniform(m_program, "projection", projection);
    setUniform(m_program, "normalMatrix", normalMatrix(m_model));
    setUniform(m_program, "useTexture", static_cast<int>(m_useTexture && m_texture));
    setUniform(m_program, "useLighting", static_cast<int>(m_useLighting));
    setUniform(m_program, "lightDir", normalize(Vec3{1.0f, 1.0f, 0.5f}));
    setUniform(m_program, "baseColor", Vec3{0.2f, 0.5f, 0.9f});

    if (m_texture) { m_texture->bind(0); setUniform(m_program, "earthTexture", 0); }

    QOpenGLVertexArrayObject::Binder binder(&m_vao);
    glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, nullptr);
    m_program->release();
}

void GlobusRenderer::setRotation(float yawDeg, float pitchDeg) {
    constexpr float kDegToRad = 3.14159265358979323846f / 180.0f;
    m_model = identity4();
    m_model = multiply(m_model, rotation(pitchDeg * kDegToRad, Vec3{1.0f, 0.0f, 0.0f}));
    m_model = multiply(m_model, rotation(yawDeg   * kDegToRad, Vec3{0.0f, 1.0f, 0.0f}));
}

void GlobusRenderer::createTexture() {
    QImage img(m_texturePath);
    if (img.isNull()) return;
    img = img.convertToFormat(QImage::Format_RGBA8888).flipped(Qt::Vertical);

    delete m_texture;
    m_texture = new QOpenGLTexture(QOpenGLTexture::Target2D);
    m_texture->setSize(img.width(), img.height());
    m_texture->setFormat(QOpenGLTexture::RGBA8_UNorm);
    m_texture->setMipLevels(m_texture->maximumMipLevels());
    m_texture->allocateStorage();
    m_texture->setData(QOpenGLTexture::RGBA, QOpenGLTexture::UInt8, img.constBits());

    m_texture->setWrapMode(QOpenGLTexture::DirectionS, QOpenGLTexture::Repeat);
    m_texture->setWrapMode(QOpenGLTexture::DirectionT, QOpenGLTexture::ClampToEdge);
    m_texture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    m_texture->setMagnificationFilter(QOpenGLTexture::Linear);
}

void GlobusRenderer::cleanup() {
    if (!m_initialized) return;
    m_vao.destroy(); m_vbo.destroy(); m_ebo.destroy();
    delete m_texture; m_texture = nullptr;
    delete m_program; m_program = nullptr;
    m_initialized = false;
}

void GlobusRenderer::resize(int w, int h) { glViewport(0, 0, w, h); }
void GlobusRenderer::setUseTexture(bool use) { m_useTexture = use; }
void GlobusRenderer::setUseLighting(bool use) { m_useLighting = use; }
void GlobusRenderer::setTextureFile(const QString& path) {
    m_texturePath = path;
    if (m_initialized) createTexture();
}
