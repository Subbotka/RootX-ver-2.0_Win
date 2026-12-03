#include "rootpropertyextractor.h"

#include <TObject.h>
#include <TNamed.h>
#include <TAttLine.h>
#include <TAttFill.h>
#include <TAttText.h>
#include <TPad.h>
#include <TH1.h>
#include <TAxis.h>

#include <TAttMarker.h>
#include <TGraph.h>
#include <TGraph2D.h>
#include <TScatter.h>
#include <TH2F.h>


void RootPropertyExtractor::extract(TObject* obj){
    m_properties.clear();
    if(!obj){
        return;
    }

    extractNamed(obj);
    extractLineAttributes(obj);
    extractFillAttributes(obj);
    extractTextAttributes(obj);
    extractPadSpecifics(obj);
    extractHistogramSpecifics(obj);
    // my method
    extractMarkerAttributes(obj);
    extractTGraphAttributes(obj);
    extractTGraph2DAttributes(obj);
    extractTScatterAttributes(obj);

    if(auto* axis = dynamic_cast<TAxis*>(obj)){
        extractAxis(axis,"Axis");
    }
}


const QList<PropertyItem>& RootPropertyExtractor::getProperties() const {
    return m_properties;
}
void RootPropertyExtractor::extractNamed(TObject* obj) {
    if (auto* named = dynamic_cast<TNamed*>(obj)){
        m_properties.append({"Name","General",QString::fromUtf8(named->GetName())});
        m_properties.append({"Title","General",QString::fromUtf8(named->GetTitle())});
    }
}
void RootPropertyExtractor::extractLineAttributes(TObject*obj){
    if(auto* line= dynamic_cast<TAttLine*>(obj)){
        m_properties.append({"Line Color","Line Attributes",static_cast<int>(line->GetLineColor())});
        m_properties.append({"Line Width","Line Attributes",static_cast<int>(line->GetLineWidth())});
        m_properties.append({"Line Style","Line Attributes",static_cast<int>(line->GetLineStyle())});
    }
}
void RootPropertyExtractor::extractFillAttributes(TObject* obj){
    if (auto* fill = dynamic_cast<TAttFill*>(obj)){
        m_properties.append({"Fill Color","Fill Attributes",static_cast<int>(fill->GetFillColor())});
        m_properties.append({"Fill Style","Fill Attributes",static_cast<int>(fill->GetFillStyle())});
    }
}
void RootPropertyExtractor::extractTextAttributes(TObject* obj){
    if(auto* text = dynamic_cast<TAttText*>(obj)){
        m_properties.append({"Text Color", "Text Attributes", static_cast<int>(text->GetTextColor())});
        m_properties.append({"Text Size", "Text Attributes", static_cast<double>(text->GetTextSize())});
        m_properties.append({"Text Font", "Text Attributes", static_cast<int>(text->GetTextFont())});
    }
}
void RootPropertyExtractor::extractPadSpecifics(TObject* obj) {
    if (auto* pad = dynamic_cast<TPad*>(obj)) {
        m_properties.append({"Grid X", "Canvas / Pad", static_cast<bool>(pad->GetGridx())});
        m_properties.append({"Grid Y", "Canvas / Pad", static_cast<bool>(pad->GetGridy())});
        m_properties.append({"Log Scale X", "Canvas / Pad", static_cast<bool>(pad->GetLogx())});
        m_properties.append({"Log Scale Y", "Canvas / Pad", static_cast<bool>(pad->GetLogy())});
        m_properties.append({"Ticks X", "Canvas / Pad", static_cast<int>(pad->GetTickx())});
        m_properties.append({"Ticks Y", "Canvas / Pad", static_cast<int>(pad->GetTicky())});
    }
}
void RootPropertyExtractor::extractHistogramSpecifics(TObject* obj){
    if (auto* hist = dynamic_cast<TH1*>(obj)){
        m_properties.append({"Show StatBox", "Histogram", !hist->TestBit(TH1::kNoStats)});
        m_properties.append({"Entries", "Histogram", static_cast<double>(hist->GetEntries())});

        if (TAxis* xAxis = hist->GetXaxis()) {
            extractAxis(xAxis, "X Axis");
        }
        if (TAxis* yAxis = hist->GetYaxis()) {
            extractAxis(yAxis, "Y Axis");
        }
    }
}
void RootPropertyExtractor::extractAxis(TAxis* axis, const QString& categoryName) {
    if (!axis) {
        return;
    }

    m_properties.append({"Axis Title", categoryName, QString::fromUtf8(axis->GetTitle())});
    m_properties.append({"Divisions", categoryName, static_cast<int>(axis->GetNdivisions())});
    m_properties.append({"Min Range", categoryName, static_cast<double>(axis->GetXmin())});
    m_properties.append({"Max Range", categoryName, static_cast<double>(axis->GetXmax())});
}

//my methods
void RootPropertyExtractor::extractMarkerAttributes(TObject* obj){
    if(auto* markerAttributes = dynamic_cast<TAttMarker*>(obj)){
        m_properties.append({"Marker Color", "Marker Attributes", static_cast<int>(markerAttributes->GetMarkerColor())});
        m_properties.append({"Marker Style", "Marker Attributes", static_cast<int>(markerAttributes->GetMarkerStyle())});
        m_properties.append({"Marker Size", "Marker Attributes", static_cast<double>(markerAttributes->GetMarkerSize())});
    }
}
void RootPropertyExtractor::extractTGraphAttributes(TObject* obj){
    if(auto* tgraph = dynamic_cast<TGraph*>(obj)){
        m_properties.append({"Number of points", "Graph", static_cast<int>(tgraph->GetN())});
        m_properties.append({"Type", "Graph", QString::fromUtf8(obj->ClassName())});
        //Axis
        if(tgraph->GetN() > 0){
            if (TAxis* xAxis = tgraph->GetXaxis()){
                extractAxis(xAxis, "X Axis");
            }
            if (TAxis* yAxis = tgraph->GetYaxis()){
                extractAxis(yAxis, "Y Axis");
            }
        }
    }
}
void RootPropertyExtractor::extractTGraph2DAttributes(TObject* obj){
    if(auto* tgraph2d = dynamic_cast<TGraph2D*>(obj)){
        m_properties.append({"Number of points", "TGraph2D", static_cast<int>(tgraph2d->GetN())});
        m_properties.append({"Grid X", "TGraph2D", static_cast<int>(tgraph2d->GetNpx())});
        m_properties.append({"Grid Y", "TGraph2D", static_cast<int>(tgraph2d->GetNpy())});
        if(tgraph2d->GetN() > 0){
            if (TAxis* xAxis = tgraph2d->GetXaxis()){
                extractAxis(xAxis, "X Axis");
            }
            if (TAxis* yAxis = tgraph2d->GetYaxis()){
                extractAxis(yAxis, "Y Axis");
            }
            if (TAxis* zAxis = tgraph2d->GetZaxis()){
                extractAxis(zAxis, "Z Axis");
            }
        }
    }
}
void RootPropertyExtractor::extractTScatterAttributes(TObject* obj){
    if(auto* tscatter = dynamic_cast<TScatter*>(obj)){
        m_properties.append({"Min Marker Size", "TScatter", static_cast<double>(tscatter->GetMinMarkerSize())});
        m_properties.append({"Max Marker Size", "TScatter", static_cast<double>(tscatter->GetMaxMarkerSize())});
        m_properties.append({"Margin", "TScatter", static_cast<double>(tscatter->GetMargin())});

        if (TGraph* tg = tscatter->GetGraph()){
            m_properties.append({"Number of points", "TScatter", static_cast<int>(tg->GetN())});
        }
        if (TH2F* th2d = tscatter->GetHistogram()){
            if (TAxis* xAxis = th2d->GetXaxis()){
                extractAxis(xAxis, "X Axis");
            }
            if (TAxis* yAxis = th2d->GetYaxis()){
                  extractAxis(yAxis, "Y Axis");
            }
            if (TAxis* zAxis = th2d->GetZaxis()){
                extractAxis(zAxis, "Z Axis");
            }
            }
        }
    }

