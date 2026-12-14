
#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <utility>
#include "camera.h"
#include "globusrenderer.h"
#include "orbitrenderer.h"
#include "markerrenderer.h"
#include "matrices.h"

class GlobusWidget : public QOpenGLWidget, protected QOpenGLFunctions {
    Q_OBJECT
public:
    explicit GlobusWidget(QWidget* parent = nullptr);
    ~GlobusWidget() override;
public slots:
    void setUseTexture(bool use);
    void setUseLighting(bool use);
protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    void mousePressEvent(QMouseEvent* e) override;
    void mouseMoveEvent(QMouseEvent* e) override;
    void wheelEvent(QWheelEvent* e) override;
private:
    Camera m_camera;
    GlobusRenderer m_renderer;
    OrbitRenderer m_orbitRenderer;
    MarkerRenderer m_markerRenderer;
    Mat4 m_projection;
    std::pair<int, int> m_lastPos{0, 0};
    float m_globusYawDeg = 0.0f;
    float m_globusPitchDeg = 0.0f;
};
