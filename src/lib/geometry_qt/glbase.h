#pragma once
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLShaderProgram>
#include "matrices.h"

class GLBase : protected QOpenGLFunctions_3_3_Core {
protected:
    void setUniform(QOpenGLShaderProgram* prog, const char* name, const Mat4& m) {
        const GLint loc = prog->uniformLocation(name);
        if (loc >= 0) glUniformMatrix4fv(loc, 1, GL_FALSE, m.data());
    }
    void setUniform(QOpenGLShaderProgram* prog, const char* name, const Mat3& m) {
        const GLint loc = prog->uniformLocation(name);
        if (loc >= 0) glUniformMatrix3fv(loc, 1, GL_FALSE, m.data());
    }
    void setUniform(QOpenGLShaderProgram* prog, const char* name, const Vec3& v) {
        const GLint loc = prog->uniformLocation(name);
        if (loc >= 0) glUniform3fv(loc, 1, v.data());
    }
    void setUniform(QOpenGLShaderProgram* prog, const char* name, float v) {
        prog->setUniformValue(name, v);
    }
    void setUniform(QOpenGLShaderProgram* prog, const char* name, int v) {
        prog->setUniformValue(name, v);
    }
};
