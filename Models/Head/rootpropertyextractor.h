#pragma once
#include <QString>
#include <QVariant>
#include <QList>

class TObject;
class TAxis;

struct PropertyItem {
    QString name;
    QString category;
    QVariant value;
};
class RootPropertyExtractor {
public:
    RootPropertyExtractor() = default;

    void extract(TObject* obj);
    const QList<PropertyItem>& getProperties() const;

private:
    QList<PropertyItem> m_properties;

    void extractNamed(TObject* obj);
    void extractLineAttributes(TObject* obj);
    void extractFillAttributes(TObject* obj);
    void extractTextAttributes(TObject* obj);
    void extractPadSpecifics(TObject* obj);
    void extractHistogramSpecifics(TObject* obj);
    void extractAxis(TAxis* axis, const QString& categoryName);
    // my method
    void extractMarkerAttributes(TObject* obj);
    void extractTGraphAttributes(TObject* obj);
    void extractTGraph2DAttributes(TObject* obj);
    void extractTScatterAttributes(TObject* obj);

};