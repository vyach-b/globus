#include "globuswidget.h"
#include <QMouseEvent>
#include <QWheelEvent>
#include <QOpenGLContext>
#include <algorithm>

namespace {
constexpr float kPi = 3.14159265358979323846f;
constexpr float kDegToRad = kPi / 180.0f;
}

GlobusWidget::GlobusWidget(QWidget* parent) : QOpenGLWidget(parent) {
    setFocusPolicy(Qt::StrongFocus);
}

GlobusWidget::~GlobusWidget() {
    if (context()) {
        makeCurrent();
        m_renderer.cleanup();
        m_orbitRenderer.cleanup();
        m_markerRenderer.cleanup();
        doneCurrent();
    }
}

void GlobusWidget::initializeGL() {
    initializeOpenGLFunctions();
    m_renderer.initialize();
    m_orbitRenderer.initialize();
    m_markerRenderer.initialize();

    connect(context(), &QOpenGLContext::aboutToBeDestroyed, this, [this]{
        m_renderer.cleanup();
        m_orbitRenderer.cleanup();
        m_markerRenderer.cleanup();
    });

    m_renderer.setTextureFile(":/textures/earth.jpg");
}

void GlobusWidget::resizeGL(int w, int h) {
    m_renderer.resize(int(w * devicePixelRatioF()), int(h * devicePixelRatioF()));
    const float aspect = h > 0 ? float(w) / float(h) : 1.0f;
    m_projection = perspective(45.0f * kDegToRad, aspect, 0.1f, 100.0f);
}

void GlobusWidget::paintGL() {
    glClearColor(0.05f, 0.07f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    const Mat4 view = m_camera.viewMatrix();

    m_renderer.setRotation(m_globusYawDeg, m_globusPitchDeg);
    m_renderer.render(view, m_projection);

    m_orbitRenderer.render(view, m_projection);

    m_markerRenderer.render(view, m_projection, m_globusYawDeg, m_globusPitchDeg);
}

void GlobusWidget::mousePressEvent(QMouseEvent* e) {
    m_lastPos = { e->pos().x(), e->pos().y() };
}

void GlobusWidget::mouseMoveEvent(QMouseEvent* e) {
    const int dx = e->pos().x() - m_lastPos.first;
    const int dy = e->pos().y() - m_lastPos.second;
    m_lastPos = { e->pos().x(), e->pos().y() };

    if (e->buttons() & Qt::LeftButton) {
        m_globusYawDeg += float(dx) * 0.5f;
        m_globusPitchDeg = std::clamp(m_globusPitchDeg + float(dy) * 0.5f, -89.0f, 89.0f);
        update();
    } else if (e->buttons() & Qt::RightButton) {
        m_camera.orbit(float(dx), float(dy));
        update();
    }
}

void GlobusWidget::wheelEvent(QWheelEvent* e) {
    m_camera.zoom(float(e->angleDelta().y()));
    update();
}

void GlobusWidget::setUseTexture(bool use) { m_renderer.setUseTexture(use); update(); }
void GlobusWidget::setUseLighting(bool use) { m_renderer.setUseLighting(use); update(); }
