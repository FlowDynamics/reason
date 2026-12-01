#ifndef QTCHARTSCOMPAT_H
#define QTCHARTSCOMPAT_H

#include <QObject>
#include <QWidget>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QFont>
#include <QFontMetrics>
#include <QMargins>
#include <QPointF>
#include <QRectF>
#include <QStringList>
#include <QList>
#include <cmath>
#include <algorithm>

class QAbstractAxis : public QObject {
    Q_OBJECT
public:
    explicit QAbstractAxis(QObject *parent = nullptr) : QObject(parent) {}
    virtual ~QAbstractAxis() = default;

    void setTitleText(const QString &t) { m_title = t; emit changed(); }
    QString titleText() const { return m_title; }

    void setTitleFont(const QFont &f) { m_titleFont = f; emit changed(); }
    QFont titleFont() const { return m_titleFont; }

    void setLabelsFont(const QFont &f) { m_labelsFont = f; emit changed(); }
    QFont labelsFont() const { return m_labelsFont; }

    void setLabelsColor(const QColor &c) { m_labelsColor = c; emit changed(); }
    QColor labelsColor() const { return m_labelsColor; }

    void setLinePen(const QPen &p) { m_linePen = p; emit changed(); }
    QPen linePen() const { return m_linePen; }

    void setGridLineVisible(bool v) { m_gridVisible = v; emit changed(); }
    bool isGridLineVisible() const { return m_gridVisible; }

    void setGridLinePen(const QPen &p) { m_gridPen = p; emit changed(); }
    QPen gridLinePen() const { return m_gridPen; }

    virtual void setRange(double minV, double maxV) {
        m_min = minV;
        m_max = (maxV > minV) ? maxV : (minV + 1.0);
        m_explicitRange = true;
        emit changed();
    }
    double min() const { return m_min; }
    double max() const { return m_max; }
    bool hasExplicitRange() const { return m_explicitRange; }
    void setAutoRange(double minV, double maxV) {
        m_min = minV;
        m_max = (maxV > minV) ? maxV : (minV + 1.0);
        emit changed();
    }

signals:
    void changed();

protected:
    QString m_title;
    QFont m_titleFont{"Segoe UI", 9, QFont::Bold};
    QFont m_labelsFont{"Segoe UI", 8};
    QColor m_labelsColor{Qt::black};
    QPen m_linePen{Qt::black, 1};
    bool m_gridVisible = true;
    QPen m_gridPen{QColor(210, 210, 210), 1, Qt::DotLine};
    double m_min = 0.0;
    double m_max = 1.0;
    bool m_explicitRange = false;
};

class QValueAxis : public QAbstractAxis {
    Q_OBJECT
public:
    explicit QValueAxis(QObject *parent = nullptr) : QAbstractAxis(parent) {}

    void setLabelFormat(const QString &fmt) { m_format = fmt; emit changed(); }
    QString labelFormat() const { return m_format; }

    void setTickCount(int c) { m_tickCount = std::max(2, c); emit changed(); }
    int tickCount() const { return m_tickCount; }

    QString formatValue(double v) const {
        if (m_format == "%d") {
            return QString::number(static_cast<int>(std::round(v)));
        }
        if (std::abs(v) < 1e-12) v = 0.0;
        return QString::number(v, 'g', 4);
    }

private:
    QString m_format;
    int m_tickCount = 5;
};

class QBarCategoryAxis : public QAbstractAxis {
    Q_OBJECT
public:
    explicit QBarCategoryAxis(QObject *parent = nullptr) : QAbstractAxis(parent) {}

    void append(const QStringList &cats) {
        m_categories.append(cats);
        m_min = -0.5;
        m_max = std::max(0.5, static_cast<double>(m_categories.size()) - 0.5);
        m_explicitRange = true;
        emit changed();
    }
    QStringList categories() const { return m_categories; }

private:
    QStringList m_categories;
};

class QAbstractSeries : public QObject {
    Q_OBJECT
public:
    explicit QAbstractSeries(QObject *parent = nullptr) : QObject(parent) {}
    virtual ~QAbstractSeries() = default;

    void attachAxis(QAbstractAxis *axis) {
        if (axis && !m_axes.contains(axis)) m_axes.append(axis);
        emit changed();
    }
    QList<QAbstractAxis*> attachedAxes() const { return m_axes; }

signals:
    void changed();

protected:
    QList<QAbstractAxis*> m_axes;
};

class QLineSeries : public QAbstractSeries {
    Q_OBJECT
public:
    explicit QLineSeries(QObject *parent = nullptr) : QAbstractSeries(parent) {}

    void append(double x, double y) { m_pts.append(QPointF(x, y)); emit changed(); }
    void clear() { m_pts.clear(); emit changed(); }
    const QList<QPointF> &points() const { return m_pts; }

    void setPen(const QPen &p) { m_pen = p; emit changed(); }
    QPen pen() const { return m_pen; }

private:
    QList<QPointF> m_pts;
    QPen m_pen{Qt::blue, 1.5};
};

class QScatterSeries : public QAbstractSeries {
    Q_OBJECT
public:
    enum MarkerShape {
        MarkerShapeCircle,
        MarkerShapeRectangle
    };

    explicit QScatterSeries(QObject *parent = nullptr) : QAbstractSeries(parent) {}

    void append(double x, double y) { m_pts.append(QPointF(x, y)); emit changed(); }
    void clear() { m_pts.clear(); emit changed(); }
    const QList<QPointF> &points() const { return m_pts; }

    void setMarkerShape(MarkerShape s) { m_shape = s; emit changed(); }
    MarkerShape markerShape() const { return m_shape; }

    void setMarkerSize(double sz) { m_size = sz; emit changed(); }
    double markerSize() const { return m_size; }

    void setColor(const QColor &c) { m_color = c; emit changed(); }
    QColor color() const { return m_color; }

    void setBorderColor(const QColor &c) { m_borderColor = c; emit changed(); }
    QColor borderColor() const { return m_borderColor; }

private:
    QList<QPointF> m_pts;
    MarkerShape m_shape = MarkerShapeCircle;
    double m_size = 6.0;
    QColor m_color{Qt::red};
    QColor m_borderColor{Qt::red};
};

class QAreaSeries : public QAbstractSeries {
    Q_OBJECT
public:
    explicit QAreaSeries(QLineSeries *upper, QLineSeries *lower = nullptr, QObject *parent = nullptr)
        : QAbstractSeries(parent), m_upper(upper), m_lower(lower)
    {
        if (m_upper) m_upper->setParent(this);
        if (m_lower) m_lower->setParent(this);
    }

    QLineSeries *upperSeries() const { return m_upper; }
    QLineSeries *lowerSeries() const { return m_lower; }

    void setColor(const QColor &c) { m_color = c; emit changed(); }
    QColor color() const { return m_color; }

    void setBorderColor(const QColor &c) { m_borderColor = c; emit changed(); }
    QColor borderColor() const { return m_borderColor; }

private:
    QLineSeries *m_upper = nullptr;
    QLineSeries *m_lower = nullptr;
    QColor m_color{230, 0, 0};
    QColor m_borderColor{200, 0, 0};
};

class QBarSet : public QObject {
    Q_OBJECT
public:
    explicit QBarSet(const QString &label, QObject *parent = nullptr)
        : QObject(parent), m_label(label) {}

    QBarSet &operator<<(double v) { m_vals.append(v); return *this; }
    int count() const { return m_vals.size(); }
    double at(int i) const { return m_vals.value(i, 0.0); }
    QString label() const { return m_label; }

    void setColor(const QColor &c) { m_color = c; }
    QColor color() const { return m_color; }

    void setBorderColor(const QColor &c) { m_borderColor = c; }
    QColor borderColor() const { return m_borderColor; }

private:
    QString m_label;
    QList<double> m_vals;
    QColor m_color{Qt::blue};
    QColor m_borderColor{Qt::black};
};

class QBarSeries : public QAbstractSeries {
    Q_OBJECT
public:
    explicit QBarSeries(QObject *parent = nullptr) : QAbstractSeries(parent) {}

    void append(QBarSet *set) {
        if (set) {
            set->setParent(this);
            m_sets.append(set);
            emit changed();
        }
    }
    const QList<QBarSet*> &barSets() const { return m_sets; }

    void setBarWidth(double w) { m_barWidth = w; emit changed(); }
    double barWidth() const { return m_barWidth; }

private:
    QList<QBarSet*> m_sets;
    double m_barWidth = 0.5;
};

class QLegend : public QObject {
    Q_OBJECT
public:
    explicit QLegend(QObject *parent = nullptr) : QObject(parent) {}

    void setVisible(bool v) { m_visible = v; emit changed(); }
    bool isVisible() const { return m_visible; }

    void setAlignment(Qt::Alignment a) { m_align = a; emit changed(); }
    Qt::Alignment alignment() const { return m_align; }

    void setBackgroundVisible(bool v) { m_bgVisible = v; emit changed(); }
    bool isBackgroundVisible() const { return m_bgVisible; }

    void setBrush(const QBrush &b) { m_brush = b; emit changed(); }
    QBrush brush() const { return m_brush; }

    void setPen(const QPen &p) { m_pen = p; emit changed(); }
    QPen pen() const { return m_pen; }

signals:
    void changed();

private:
    bool m_visible = true;
    Qt::Alignment m_align = Qt::AlignTop;
    bool m_bgVisible = false;
    QBrush m_brush{Qt::white};
    QPen m_pen{Qt::black, 1};
};

class QChart : public QObject {
    Q_OBJECT
public:
    explicit QChart(QObject *parent = nullptr) : QObject(parent), m_legend(new QLegend(this)) {
        connect(m_legend, &QLegend::changed, this, &QChart::changed);
    }

    QLegend *legend() const { return m_legend; }

    void setTitle(const QString &t) { m_title = t; emit changed(); }
    QString title() const { return m_title; }

    void setBackgroundBrush(const QBrush &b) { m_bgBrush = b; emit changed(); }
    QBrush backgroundBrush() const { return m_bgBrush; }

    void setPlotAreaBackgroundVisible(bool v) { m_plotBgVisible = v; emit changed(); }
    bool isPlotAreaBackgroundVisible() const { return m_plotBgVisible; }

    void setPlotAreaBackgroundBrush(const QBrush &b) { m_plotBgBrush = b; emit changed(); }
    QBrush plotAreaBackgroundBrush() const { return m_plotBgBrush; }

    void setPlotAreaBackgroundPen(const QPen &p) { m_plotBgPen = p; emit changed(); }
    QPen plotAreaBackgroundPen() const { return m_plotBgPen; }

    void setMargins(const QMargins &m) { m_margins = m; emit changed(); }
    QMargins margins() const { return m_margins; }

    void addSeries(QAbstractSeries *s) {
        if (s && !m_series.contains(s)) {
            s->setParent(this);
            m_series.append(s);
            connect(s, &QAbstractSeries::changed, this, &QChart::changed);
            emit changed();
        }
    }

    void removeAllSeries() {
        for (auto *s : m_series) delete s;
        m_series.clear();
        for (auto *a : m_axesH) delete a;
        for (auto *a : m_axesV) delete a;
        m_axesH.clear();
        m_axesV.clear();
        emit changed();
    }

    const QList<QAbstractSeries*> &series() const { return m_series; }

    void addAxis(QAbstractAxis *axis, Qt::Alignment align) {
        if (!axis) return;
        axis->setParent(this);
        connect(axis, &QAbstractAxis::changed, this, &QChart::changed);
        if (align & (Qt::AlignBottom | Qt::AlignTop)) {
            if (!m_axesH.contains(axis)) m_axesH.append(axis);
        } else {
            if (!m_axesV.contains(axis)) m_axesV.append(axis);
        }
        emit changed();
    }

    QList<QAbstractAxis*> axes(Qt::Orientations orient = Qt::Horizontal | Qt::Vertical) const {
        QList<QAbstractAxis*> res;
        if (orient & Qt::Horizontal) res.append(m_axesH);
        if (orient & Qt::Vertical) res.append(m_axesV);
        return res;
    }

    void createDefaultAxes() {
        for (auto *a : m_axesH) delete a;
        for (auto *a : m_axesV) delete a;
        m_axesH.clear();
        m_axesV.clear();

        auto *axX = new QValueAxis(this);
        auto *axY = new QValueAxis(this);
        addAxis(axX, Qt::AlignBottom);
        addAxis(axY, Qt::AlignLeft);

        double minX = 1e30, maxX = -1e30, minY = 1e30, maxY = -1e30;
        bool hasPts = false;
        auto scanPts = [&](const QList<QPointF> &pts) {
            for (const auto &pt : pts) {
                minX = std::min(minX, pt.x());
                maxX = std::max(maxX, pt.x());
                minY = std::min(minY, pt.y());
                maxY = std::max(maxY, pt.y());
                hasPts = true;
            }
        };

        for (auto *s : m_series) {
            s->attachAxis(axX);
            s->attachAxis(axY);
            if (auto *ls = qobject_cast<QLineSeries*>(s)) scanPts(ls->points());
            else if (auto *ss = qobject_cast<QScatterSeries*>(s)) scanPts(ss->points());
            else if (auto *as = qobject_cast<QAreaSeries*>(s)) {
                if (as->upperSeries()) scanPts(as->upperSeries()->points());
                if (as->lowerSeries()) scanPts(as->lowerSeries()->points());
            }
        }

        if (hasPts) {
            if (std::abs(maxX - minX) < 1e-9) { minX -= 0.5; maxX += 0.5; }
            if (std::abs(maxY - minY) < 1e-9) { minY -= 0.5; maxY += 0.5; }
            axX->setRange(minX, maxX);
            axY->setRange(minY, maxY);
        } else {
            axX->setRange(0.0, 1.0);
            axY->setRange(0.0, 1.0);
        }
        emit changed();
    }

signals:
    void changed();

private:
    QLegend *m_legend = nullptr;
    QString m_title;
    QBrush m_bgBrush{Qt::white};
    bool m_plotBgVisible = true;
    QBrush m_plotBgBrush{Qt::white};
    QPen m_plotBgPen{Qt::black, 1};
    QMargins m_margins{6, 6, 6, 6};
    QList<QAbstractSeries*> m_series;
    QList<QAbstractAxis*> m_axesH;
    QList<QAbstractAxis*> m_axesV;
};

class QChartView : public QWidget {
    Q_OBJECT
public:
    explicit QChartView(QChart *chart, QWidget *parent = nullptr)
        : QWidget(parent), m_chart(chart)
    {
        if (m_chart) {
            m_chart->setParent(this);
            connect(m_chart, &QChart::changed, this, QOverload<>::of(&QWidget::update));
        }
        setMinimumSize(60, 50);
    }

    void setRenderHint(QPainter::RenderHint) {}
    QChart *chart() const { return m_chart; }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);
        p.setRenderHint(QPainter::TextAntialiasing, true);

        if (!m_chart) {
            p.fillRect(rect(), Qt::white);
            return;
        }

        p.fillRect(rect(), m_chart->backgroundBrush());

        QAbstractAxis *axX = m_chart->axes(Qt::Horizontal).isEmpty() ? nullptr : m_chart->axes(Qt::Horizontal).first();
        QAbstractAxis *axY = m_chart->axes(Qt::Vertical).isEmpty() ? nullptr : m_chart->axes(Qt::Vertical).first();

        QMargins m = m_chart->margins();
        int topPad = m.top() + 6;
        if (!m_chart->title().isEmpty()) topPad += 20;
        if (m_chart->legend()->isVisible() && !m_chart->series().isEmpty()) {
            bool hasBar = false;
            for (auto *s : m_chart->series()) if (qobject_cast<QBarSeries*>(s)) hasBar = true;
            if (hasBar) topPad += 24;
        }

        int bottomPad = m.bottom() + 18;
        if (axX && !axX->titleText().isEmpty()) {
            QFontMetrics fmT(axX->titleFont());
            bottomPad += fmT.height() + 4;
        }

        int leftPad = m.left() + 36;
        if (axY && !axY->titleText().isEmpty()) {
            QFontMetrics fmT(axY->titleFont());
            leftPad += fmT.height() + 4;
        }
        int rightPad = m.right() + 10;

        if (width() < 160 || height() < 110) {
            // Compact mini-plot padding
            leftPad = std::min(leftPad, 28);
            bottomPad = std::min(bottomPad, 22);
            topPad = std::min(topPad, 8);
            rightPad = std::min(rightPad, 6);
        }

        QRectF plotRect(leftPad, topPad,
                        std::max(10.0, static_cast<double>(width() - leftPad - rightPad)),
                        std::max(10.0, static_cast<double>(height() - topPad - bottomPad)));

        // Chart Title
        if (!m_chart->title().isEmpty()) {
            p.setFont(QFont("Segoe UI", 10, QFont::Bold));
            p.setPen(Qt::black);
            p.drawText(QRectF(0, 2, width(), 20), Qt::AlignCenter, m_chart->title());
        }

        // Plot area background
        if (m_chart->isPlotAreaBackgroundVisible()) {
            p.fillRect(plotRect, m_chart->plotAreaBackgroundBrush());
        }

        // Determine axis ranges
        double xMin = axX ? axX->min() : 0.0;
        double xMax = axX ? axX->max() : 1.0;
        double yMin = axY ? axY->min() : 0.0;
        double yMax = axY ? axY->max() : 1.0;
        if (xMax <= xMin) xMax = xMin + 1.0;
        if (yMax <= yMin) yMax = yMin + 1.0;

        auto mapX = [&](double x) {
            return plotRect.left() + ((x - xMin) / (xMax - xMin)) * plotRect.width();
        };
        auto mapY = [&](double y) {
            return plotRect.bottom() - ((y - yMin) / (yMax - yMin)) * plotRect.height();
        };

        // Draw gridlines & ticks
        auto *catX = qobject_cast<QBarCategoryAxis*>(axX);
        auto *valX = qobject_cast<QValueAxis*>(axX);
        auto *valY = qobject_cast<QValueAxis*>(axY);

        if (valY) {
            int nY = (height() < 130) ? 3 : valY->tickCount();
            p.setFont(valY->labelsFont());
            for (int i = 0; i < nY; ++i) {
                double frac = (nY > 1) ? static_cast<double>(i) / (nY - 1) : 0.0;
                double v = yMin + frac * (yMax - yMin);
                double py = mapY(v);
                if (valY->isGridLineVisible() && i > 0 && i < nY - 1) {
                    p.setPen(valY->gridLinePen());
                    p.drawLine(QPointF(plotRect.left(), py), QPointF(plotRect.right(), py));
                }
                p.setPen(valY->linePen());
                p.drawLine(QPointF(plotRect.left() - 3, py), QPointF(plotRect.left(), py));
                p.setPen(valY->labelsColor());
                p.drawText(QRectF(2, py - 8, plotRect.left() - 6, 16),
                           Qt::AlignRight | Qt::AlignVCenter, valY->formatValue(v));
            }
            if (!valY->titleText().isEmpty() && width() >= 150) {
                p.save();
                p.setFont(valY->titleFont());
                p.setPen(valY->labelsColor());
                p.translate(12, plotRect.center().y());
                p.rotate(-90);
                p.drawText(QRectF(-plotRect.height() * 0.5, -10, plotRect.height(), 20),
                           Qt::AlignCenter, valY->titleText());
                p.restore();
            }
        }

        if (catX) {
            QStringList cats = catX->categories();
            p.setFont(catX->labelsFont());
            for (int i = 0; i < cats.size(); ++i) {
                double px = mapX(i);
                p.setPen(catX->linePen());
                p.drawLine(QPointF(px, plotRect.bottom()), QPointF(px, plotRect.bottom() + 3));
                p.setPen(catX->labelsColor());
                p.drawText(QRectF(px - 25, plotRect.bottom() + 3, 50, 16), Qt::AlignCenter, cats[i]);
            }
        } else if (valX) {
            int nX = (width() < 200) ? 3 : valX->tickCount();
            p.setFont(valX->labelsFont());
            for (int i = 0; i < nX; ++i) {
                double frac = (nX > 1) ? static_cast<double>(i) / (nX - 1) : 0.0;
                double v = xMin + frac * (xMax - xMin);
                double px = mapX(v);
                if (valX->isGridLineVisible() && i > 0 && i < nX - 1) {
                    p.setPen(valX->gridLinePen());
                    p.drawLine(QPointF(px, plotRect.top()), QPointF(px, plotRect.bottom()));
                }
                p.setPen(valX->linePen());
                p.drawLine(QPointF(px, plotRect.bottom()), QPointF(px, plotRect.bottom() + 3));
                p.setPen(valX->labelsColor());
                p.drawText(QRectF(px - 24, plotRect.bottom() + 2, 48, 14),
                           Qt::AlignCenter, valX->formatValue(v));
            }
            if (!valX->titleText().isEmpty()) {
                p.setFont(valX->titleFont());
                p.setPen(valX->labelsColor());
                p.drawText(QRectF(plotRect.left(), height() - 16, plotRect.width(), 15),
                           Qt::AlignCenter, valX->titleText());
            }
        }

        // Clip series inside plotRect
        p.save();
        p.setClipRect(plotRect.adjusted(-1, -1, 1, 1));

        for (auto *s : m_chart->series()) {
            if (auto *as = qobject_cast<QAreaSeries*>(s)) {
                if (as->upperSeries() && !as->upperSeries()->points().isEmpty()) {
                    const auto &up = as->upperSeries()->points();
                    QPainterPath path;
                    path.moveTo(mapX(up.first().x()), mapY(0.0));
                    for (const auto &pt : up) path.lineTo(mapX(pt.x()), mapY(pt.y()));
                    path.lineTo(mapX(up.last().x()), mapY(0.0));
                    path.closeSubpath();
                    p.fillPath(path, as->color());
                    p.setPen(QPen(as->borderColor(), 1.5));
                    for (int i = 0; i + 1 < up.size(); ++i) {
                        p.drawLine(QPointF(mapX(up[i].x()), mapY(up[i].y())),
                                   QPointF(mapX(up[i+1].x()), mapY(up[i+1].y())));
                    }
                }
            } else if (auto *bs = qobject_cast<QBarSeries*>(s)) {
                const auto &sets = bs->barSets();
                if (!sets.isEmpty()) {
                    int nSets = sets.size();
                    int nCats = sets.first()->count();
                    double catPixelW = plotRect.width() / std::max(1, nCats);
                    double groupW = catPixelW * bs->barWidth();
                    double singleW = groupW / nSets;
                    double yZero = mapY(0.0);

                    // Zero baseline
                    p.setPen(QPen(QColor(150, 150, 150), 1));
                    p.drawLine(QPointF(plotRect.left(), yZero), QPointF(plotRect.right(), yZero));

                    for (int c = 0; c < nCats; ++c) {
                        double cx = mapX(c);
                        double startX = cx - groupW * 0.5;
                        for (int si = 0; si < nSets; ++si) {
                            double val = sets[si]->at(c);
                            double py = mapY(val);
                            QRectF barRect(startX + si * singleW, std::min(yZero, py),
                                           singleW, std::max(1.0, std::abs(py - yZero)));
                            p.fillRect(barRect, sets[si]->color());
                            p.setPen(QPen(sets[si]->borderColor(), 1));
                            p.drawRect(barRect);
                        }
                    }
                }
            } else if (auto *ls = qobject_cast<QLineSeries*>(s)) {
                const auto &pts = ls->points();
                p.setPen(ls->pen());
                for (int i = 0; i + 1 < pts.size(); ++i) {
                    p.drawLine(QPointF(mapX(pts[i].x()), mapY(pts[i].y())),
                               QPointF(mapX(pts[i+1].x()), mapY(pts[i+1].y())));
                }
            } else if (auto *ss = qobject_cast<QScatterSeries*>(s)) {
                const auto &pts = ss->points();
                double r = ss->markerSize() * 0.5;
                p.setBrush(ss->color());
                p.setPen(QPen(ss->borderColor(), 1));
                for (const auto &pt : pts) {
                    QPointF c(mapX(pt.x()), mapY(pt.y()));
                    if (ss->markerShape() == QScatterSeries::MarkerShapeRectangle) {
                        p.drawRect(QRectF(c.x() - r, c.y() - r, 2 * r, 2 * r));
                    } else {
                        p.drawEllipse(c, r, r);
                    }
                }
            }
        }
        p.restore();

        // Plot border frame on top
        p.setBrush(Qt::NoBrush);
        p.setPen(m_chart->plotAreaBackgroundPen());
        p.drawRect(plotRect);

        // Bar legend at top if enabled
        if (m_chart->legend()->isVisible()) {
            for (auto *s : m_chart->series()) {
                if (auto *bs = qobject_cast<QBarSeries*>(s)) {
                    const auto &sets = bs->barSets();
                    if (!sets.isEmpty()) {
                        QRectF legRect(plotRect.center().x() - 95, 4, 190, 20);
                        if (m_chart->legend()->isBackgroundVisible()) {
                            p.fillRect(legRect, m_chart->legend()->brush());
                            p.setPen(m_chart->legend()->pen());
                            p.drawRect(legRect);
                        }
                        p.setFont(QFont("Segoe UI", 8, QFont::Bold));
                        double lx = legRect.left() + 10;
                        for (auto *st : sets) {
                            p.fillRect(QRectF(lx, legRect.top() + 5, 10, 10), st->color());
                            p.setPen(Qt::black);
                            p.drawRect(QRectF(lx, legRect.top() + 5, 10, 10));
                            p.drawText(QRectF(lx + 14, legRect.top(), 75, 20), Qt::AlignVCenter | Qt::AlignLeft, st->label());
                            lx += 92;
                        }
                    }
                }
            }
        }
    }

private:
    QChart *m_chart = nullptr;
};

#endif // QTCHARTSCOMPAT_H
