#include "GLNeuralNetWidget.h"
#include <QPainter>
#include <QFontMetrics>
#include <cmath>
#include <algorithm>

GLNeuralNetWidget::GLNeuralNetWidget(QWidget *parent)
    : QOpenGLWidget(parent)
{
    setMouseTracking(true);
    resetView();
}

void GLNeuralNetWidget::setModel(const NeuralNetModel *model)
{
    m_model = model;
    computeNodeLayout();
    update();
}

void GLNeuralNetWidget::setActivations(const std::vector<std::vector<double>> &activations)
{
    m_activations = activations;
    update();
}

void GLNeuralNetWidget::setWeightThreshold(double thresh)
{
    m_weightThreshold = thresh;
    update();
}

void GLNeuralNetWidget::resetView()
{
    m_rotX = 15.0f;
    m_rotY = -15.0f;
    m_rotZ = 0.0f;
    m_panX = 0.0f;
    m_panY = 0.0f;
    m_zoom = 1.0f;
    update();
}

void GLNeuralNetWidget::zoomIn()
{
    m_zoom *= 1.15f;
    update();
}

void GLNeuralNetWidget::zoomOut()
{
    m_zoom /= 1.15f;
    if (m_zoom < 0.1f) m_zoom = 0.1f;
    update();
}

void GLNeuralNetWidget::set3DMode(bool enable3D)
{
    m_mode3D = enable3D;
    if (!m_mode3D) {
        m_rotX = 0.0f;
        m_rotY = 0.0f;
        m_rotZ = 0.0f;
    }
    update();
}

void GLNeuralNetWidget::computeNodeLayout()
{
    m_nodeLayout.clear();
    if (!m_model || m_model->layers().empty()) return;

    int numLayers = m_model->numLayers() + 1; // input + hidden + output
    m_nodeLayout.resize(numLayers);

    float xSpan = 2.4f;
    float xStart = -xSpan * 0.5f;
    float xStep = (numLayers > 1) ? (xSpan / (numLayers - 1)) : 0.0f;

    // Layer 0: Inputs
    int inCount = m_model->numInputs();
    m_nodeLayout[0].resize(inCount);
    float ySpanIn = std::min(1.8f, 0.15f * inCount);
    float yStepIn = (inCount > 1) ? (ySpanIn / (inCount - 1)) : 0.0f;

    for (int i = 0; i < inCount; ++i) {
        auto &n = m_nodeLayout[0][i];
        n.layer = 0;
        n.index = i;
        n.x = xStart;
        n.y = (inCount > 1) ? (ySpanIn * 0.5f - i * yStepIn) : 0.0f;
        n.z = 0.0f;
        n.radius = (inCount > 15) ? 0.035f : 0.055f;
        n.name = (i < static_cast<int>(m_model->inputNames().size()))
                     ? m_model->inputNames()[i] : QString("In_%1").arg(i + 1);
        n.bias = 0.0;
    }

    // Hidden and Output Layers
    for (int l = 0; l < m_model->numLayers(); ++l) {
        const auto &layer = m_model->layers()[l];
        int outCount = layer.outSize;
        int layerIdx = l + 1;
        m_nodeLayout[layerIdx].resize(outCount);

        float ySpan = std::min(1.8f, 0.12f * outCount);
        float yStep = (outCount > 1) ? (ySpan / (outCount - 1)) : 0.0f;
        float xPos = xStart + layerIdx * xStep;

        for (int i = 0; i < outCount; ++i) {
            auto &n = m_nodeLayout[layerIdx][i];
            n.layer = layerIdx;
            n.index = i;
            n.x = xPos;
            n.y = (outCount > 1) ? (ySpan * 0.5f - i * yStep) : 0.0f;
            n.z = 0.0f;
            n.radius = (outCount > 15) ? 0.035f : 0.055f;

            if (l == m_model->numLayers() - 1) { // Output layer
                n.name = (i < static_cast<int>(m_model->outputNames().size()))
                             ? m_model->outputNames()[i] : QString("Out_%1").arg(i + 1);
            } else {
                n.name = QString("H%1_%2").arg(layerIdx).arg(i + 1);
            }
            n.bias = (i < static_cast<int>(layer.biases.size())) ? layer.biases[i] : 0.0;
        }
    }
}

void GLNeuralNetWidget::initializeGL()
{
    initializeOpenGLFunctions();
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // Pure white background matching Reason VCL
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
}

void GLNeuralNetWidget::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

void GLNeuralNetWidget::drawCircle3D(float cx, float cy, float cz, float r, int segments)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(cx, cy, cz);
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * 3.14159265f * i / segments;
        glVertex3f(cx + r * std::cos(angle), cy + r * std::sin(angle), cz);
    }
    glEnd();

    // Dark border ring
    glColor3f(0.1f, 0.1f, 0.1f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * 3.14159265f * i / segments;
        glVertex3f(cx + r * std::cos(angle), cy + r * std::sin(angle), cz);
    }
    glEnd();
}

void GLNeuralNetWidget::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    int w = width();
    int h = height();
    if (w <= 0 || h <= 0) return;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float aspect = static_cast<float>(w) / std::max(1, h);

    if (m_mode3D) {
        // Perspective 3D
        float fov = 45.0f;
        float nearZ = 0.5f;
        float farZ = 50.0f;
        float top = nearZ * std::tan(fov * 3.14159265f / 360.0f);
        float right = top * aspect;
        glFrustum(-right, right, -top, top, nearZ, farZ);
    } else {
        // Orthographic 2D
        float oW = 1.6f * aspect / m_zoom;
        float oH = 1.6f / m_zoom;
        glOrtho(-oW, oW, -oH, oH, -10.0, 10.0);
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (m_mode3D) {
        glTranslatef(m_panX, m_panY, -3.2f / m_zoom);
        glRotatef(m_rotX, 1.0f, 0.0f, 0.0f);
        glRotatef(m_rotY, 0.0f, 1.0f, 0.0f);
        glRotatef(m_rotZ, 0.0f, 0.0f, 1.0f);
    } else {
        glTranslatef(m_panX, m_panY, 0.0f);
    }

    glGetDoublev(GL_MODELVIEW_MATRIX, m_cachedModelMat);
    glGetDoublev(GL_PROJECTION_MATRIX, m_cachedProjMat);

    if (!m_model || m_nodeLayout.empty()) {
        // Draw placeholder text if no model is loaded
        drawTextGL(w / 2 - 120, h / 2, "No Neural Network trained yet.", QFont("Segoe UI", 12, QFont::Bold), Qt::gray);
        drawTextGL(w / 2 - 140, h / 2 + 25, "Click 'Auto Train' to train from loaded data.", QFont("Segoe UI", 10), Qt::darkGray);
        return;
    }

    // 1. Find max weight for normalization
    double maxWeight = 1e-6;
    for (const auto &layer : m_model->layers()) {
        for (const auto &row : layer.weights) {
            for (double wVal : row) {
                double absW = std::abs(wVal);
                if (absW > maxWeight) maxWeight = absW;
            }
        }
    }

    // 2. Draw Synaptic Connections (Weights)
    for (size_t l = 0; l < m_model->layers().size(); ++l) {
        const auto &layer = m_model->layers()[l];
        int lSrc = static_cast<int>(l);
        int lDst = static_cast<int>(l) + 1;

        if (lSrc >= static_cast<int>(m_nodeLayout.size()) || lDst >= static_cast<int>(m_nodeLayout.size())) {
            continue;
        }

        for (int i = 0; i < layer.outSize; ++i) {
            for (int j = 0; j < layer.inSize; ++j) {
                double weight = layer.weights[i][j];
                double absW = std::abs(weight);

                if (absW < m_weightThreshold) continue;

                const auto &pSrc = m_nodeLayout[lSrc][j];
                const auto &pDst = m_nodeLayout[lDst][i];

                bool isHovered = (m_hoveredLayer == lSrc && m_hoveredNode == j) ||
                                 (m_hoveredLayer == lDst && m_hoveredNode == i);

                float normW = static_cast<float>(absW / maxWeight);
                normW = std::clamp(normW, 0.05f, 1.0f);

                if (isHovered) {
                    glLineWidth(3.0f * normW + 1.5f);
                    if (weight >= 0.0) {
                        glColor4f(0.0f, 0.7f, 1.0f, 1.0f); // Bright blue
                    } else {
                        glColor4f(1.0f, 0.1f, 0.2f, 1.0f); // Bright red
                    }
                } else if (m_hoveredLayer >= 0) {
                    // Dim non-hovered lines
                    glLineWidth(1.0f);
                    glColor4f(0.85f, 0.85f, 0.85f, 0.15f);
                } else {
                    float alpha = std::clamp(normW * 0.7f + 0.15f, 0.1f, 0.85f);
                    glLineWidth(std::clamp(normW * 2.5f, 0.8f, 2.5f));
                    if (weight >= 0.0) {
                        glColor4f(0.12f, 0.45f, 0.90f, alpha); // Royal blue for positive
                    } else {
                        glColor4f(0.85f, 0.15f, 0.15f, alpha); // Red for negative
                    }
                }

                glBegin(GL_LINES);
                glVertex3f(pSrc.x, pSrc.y, pSrc.z);
                glVertex3f(pDst.x, pDst.y, pDst.z);
                glEnd();
            }
        }
    }

    // 3. Draw Neuron Nodes
    for (size_t l = 0; l < m_nodeLayout.size(); ++l) {
        for (size_t n = 0; n < m_nodeLayout[l].size(); ++n) {
            const auto &node = m_nodeLayout[l][n];

            // Node Color based on activation or layer type
            bool isNodeHovered = (m_hoveredLayer == static_cast<int>(l) && m_hoveredNode == static_cast<int>(n));

            float r = 0.95f, g = 0.95f, b = 0.95f;
            if (l == 0) {
                // Input nodes: soft light blue
                r = 0.85f; g = 0.92f; b = 1.0f;
            } else if (l == m_nodeLayout.size() - 1) {
                // Output nodes: soft gold / amber
                r = 1.0f; g = 0.92f; b = 0.80f;
            } else {
                // Hidden nodes: clean light green
                r = 0.88f; g = 0.96f; b = 0.88f;
            }

            // If activations are provided, modulate color
            if (l < m_activations.size() && n < m_activations[l].size()) {
                double act = m_activations[l][n];
                float normAct = static_cast<float>(std::clamp(act, 0.0, 1.0));
                r = 0.9f - 0.4f * normAct;
                g = 0.9f + 0.1f * normAct;
                b = 0.9f - 0.4f * normAct;
            }

            if (isNodeHovered) {
                r = 1.0f; g = 0.85f; b = 0.2f; // Gold highlight
            }

            glColor4f(r, g, b, 1.0f);
            drawCircle3D(node.x, node.y, node.z, node.radius);

            if (isNodeHovered) {
                glColor3f(0.8f, 0.5f, 0.0f);
                glLineWidth(2.5f);
                glBegin(GL_LINE_LOOP);
                for (int s = 0; s <= 24; ++s) {
                    float a = 2.0f * 3.14159265f * s / 24;
                    glVertex3f(node.x + (node.radius + 0.015f) * std::cos(a),
                               node.y + (node.radius + 0.015f) * std::sin(a),
                               node.z);
                }
                glEnd();
            }
        }
    }

    // 4. Render 2D Text Labels (Layer Titles, Input/Output names)
    // Switch to 2D Orthographic overlay
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0.0, static_cast<double>(w), static_cast<double>(h), 0.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);

    QFont titleFont("Segoe UI", 9, QFont::Bold);
    QFont labelFont("Segoe UI", 8, QFont::Bold);

    // Layer Headers
    for (size_t l = 0; l < m_nodeLayout.size(); ++l) {
        if (m_nodeLayout[l].empty()) continue;
        float midX = m_nodeLayout[l].front().x;
        float topY = 0.0f;
        for (const auto &n : m_nodeLayout[l]) {
            if (n.y > topY) topY = n.y;
        }

        QPointF pt2D = projectPoint(midX, topY + 0.16f, 0.0f, w, h);

        QString title;
        if (l == 0) title = QString("Input (%1)").arg(m_nodeLayout[l].size());
        else if (l == m_nodeLayout.size() - 1) title = QString("Output (%1)").arg(m_nodeLayout[l].size());
        else title = QString("Hidden %1 (%2)").arg(l).arg(m_nodeLayout[l].size());

        QFontMetrics titleFm(titleFont);
        int tw = titleFm.horizontalAdvance(title);
        drawTextGL(pt2D.x() - tw * 0.5f, pt2D.y() - 12, title, titleFont, QColor(40, 40, 40));
    }

    // Input Labels (left side)
    if (!m_nodeLayout.empty()) {
        QFontMetrics fm(labelFont);
        for (const auto &node : m_nodeLayout[0]) {
            QPointF pt2D = projectPoint(node.x, node.y, node.z, w, h);
            if (pt2D.x() > 10 && pt2D.x() < w - 10 && pt2D.y() > 10 && pt2D.y() < h - 10) {
                int tw = fm.horizontalAdvance(node.name);
                drawTextGL(pt2D.x() - tw - 14, pt2D.y() - 6, node.name, labelFont, Qt::black);
            }
        }
    }

    // Output Labels (right side)
    if (m_nodeLayout.size() > 1) {
        size_t lastL = m_nodeLayout.size() - 1;
        for (const auto &node : m_nodeLayout[lastL]) {
            QPointF pt2D = projectPoint(node.x, node.y, node.z, w, h);
            if (pt2D.x() > 10 && pt2D.x() < w - 10 && pt2D.y() > 10 && pt2D.y() < h - 10) {
                drawTextGL(pt2D.x() + 14, pt2D.y() - 6, node.name, labelFont, QColor(0, 0, 180));
            }
        }
    }

    // Hover Tooltip / Info Banner at bottom left
    if (m_hoveredLayer >= 0 && m_hoveredNode >= 0 &&
        m_hoveredLayer < static_cast<int>(m_nodeLayout.size()) &&
        m_hoveredNode < static_cast<int>(m_nodeLayout[m_hoveredLayer].size()))
    {
        const auto &node = m_nodeLayout[m_hoveredLayer][m_hoveredNode];
        QString info = QString("Neuron: %1 | Layer: %2, Index: %3 | Bias: %4")
                           .arg(node.name)
                           .arg(m_hoveredLayer)
                           .arg(m_hoveredNode)
                           .arg(node.bias, 0, 'f', 4);
        if (m_hoveredLayer < static_cast<int>(m_activations.size()) &&
            m_hoveredNode < static_cast<int>(m_activations[m_hoveredLayer].size()))
        {
            info += QString(" | Activation: %1").arg(m_activations[m_hoveredLayer][m_hoveredNode], 0, 'f', 4);
        }

        drawTextGL(12, h - 16, info, QFont("Segoe UI", 9, QFont::Bold), QColor(0, 80, 0));
    }

    glEnable(GL_DEPTH_TEST);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void GLNeuralNetWidget::drawTextGL(float x, float y, const QString &text, const QFont &font, const QColor &color)
{
    if (text.isEmpty()) return;

    QFontMetrics fm(font);
    int tw = fm.horizontalAdvance(text) + 6;
    int th = fm.height() + 4;
    if (tw <= 0 || th <= 0) return;

    QImage img(tw, th, QImage::Format_RGBA8888);
    img.fill(Qt::transparent);

    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::TextAntialiasing);
    p.setFont(font);
    p.setPen(color);
    p.drawText(2, fm.ascent() + 2, text);
    p.end();

    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, tw, th, 0, GL_RGBA, GL_UNSIGNED_BYTE, img.bits());

    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex2f(x, y);
    glTexCoord2f(1.0f, 0.0f); glVertex2f(x + tw, y);
    glTexCoord2f(1.0f, 1.0f); glVertex2f(x + tw, y + th);
    glTexCoord2f(0.0f, 1.0f); glVertex2f(x, y + th);
    glEnd();

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);
    glDeleteTextures(1, &tex);
}

QPointF GLNeuralNetWidget::projectPoint(float objX, float objY, float objZ, int w, int h)
{
    int viewport[4] = {0, 0, w, h};

    // Standard manual 4x4 matrix multiplication and projection using cached 3D matrices
    double in[4] = {objX, objY, objZ, 1.0};
    double eye[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; ++i) {
        eye[i] = m_cachedModelMat[i] * in[0] + m_cachedModelMat[i + 4] * in[1] + m_cachedModelMat[i + 8] * in[2] + m_cachedModelMat[i + 12] * in[3];
    }
    double clip[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; ++i) {
        clip[i] = m_cachedProjMat[i] * eye[0] + m_cachedProjMat[i + 4] * eye[1] + m_cachedProjMat[i + 8] * eye[2] + m_cachedProjMat[i + 12] * eye[3];
    }
    if (std::abs(clip[3]) > 1e-9) {
        double ndcX = clip[0] / clip[3];
        double ndcY = clip[1] / clip[3];
        double winX = viewport[0] + (1.0 + ndcX) * viewport[2] / 2.0;
        double winY = viewport[1] + (1.0 + ndcY) * viewport[3] / 2.0;
        return QPointF(winX, h - winY);
    }
    return QPointF(w * 0.5, h * 0.5);
}

int GLNeuralNetWidget::findHoveredNode(const QPoint &pos)
{
    int w = width();
    int h = height();
    float minDist = 18.0f; // pixel radius tolerance
    int bestL = -1;
    int bestN = -1;

    for (size_t l = 0; l < m_nodeLayout.size(); ++l) {
        for (size_t n = 0; n < m_nodeLayout[l].size(); ++n) {
            const auto &node = m_nodeLayout[l][n];
            QPointF pt2D = projectPoint(node.x, node.y, node.z, w, h);
            float dx = static_cast<float>(pt2D.x() - pos.x());
            float dy = static_cast<float>(pt2D.y() - pos.y());
            float dist = std::sqrt(dx * dx + dy * dy);
            if (dist < minDist) {
                minDist = dist;
                bestL = static_cast<int>(l);
                bestN = static_cast<int>(n);
            }
        }
    }

    if (bestL != m_hoveredLayer || bestN != m_hoveredNode) {
        m_hoveredLayer = bestL;
        m_hoveredNode = bestN;
        if (m_hoveredLayer >= 0) {
            const auto &n = m_nodeLayout[m_hoveredLayer][m_hoveredNode];
            emit nodeHovered(m_hoveredLayer, m_hoveredNode,
                             QString("%1 (Bias: %2)").arg(n.name).arg(n.bias, 0, 'f', 4));
        } else {
            emit nodeHovered(-1, -1, QString());
        }
        update();
    }
    return bestL;
}

void GLNeuralNetWidget::mousePressEvent(QMouseEvent *event)
{
    m_lastMousePos = event->pos();
}

void GLNeuralNetWidget::mouseMoveEvent(QMouseEvent *event)
{
    int dx = event->pos().x() - m_lastMousePos.x();
    int dy = event->pos().y() - m_lastMousePos.y();

    if (event->buttons() & Qt::LeftButton) {
        if (m_mode3D) {
            m_rotX += dy * 0.5f;
            m_rotY += dx * 0.5f;
            update();
        } else {
            m_panX += dx * 0.005f / m_zoom;
            m_panY -= dy * 0.005f / m_zoom;
            update();
        }
    } else if ((event->buttons() & Qt::RightButton) || (event->buttons() & Qt::MiddleButton)) {
        m_panX += dx * 0.005f / m_zoom;
        m_panY -= dy * 0.005f / m_zoom;
        update();
    } else {
        // Hover detection
        findHoveredNode(event->pos());
    }

    m_lastMousePos = event->pos();
}

void GLNeuralNetWidget::mouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
}

void GLNeuralNetWidget::wheelEvent(QWheelEvent *event)
{
    int delta = event->angleDelta().y();
    if (delta > 0) {
        m_zoom *= 1.1f;
    } else if (delta < 0) {
        m_zoom /= 1.1f;
        if (m_zoom < 0.05f) m_zoom = 0.05f;
    }
    update();
}
