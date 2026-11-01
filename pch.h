#pragma once

// ---------------------------------------------------------------------
// Qt: Core
// ---------------------------------------------------------------------
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QDir>
#include <QtCore/QDebug>
#include <QtCore/QProcess>
#include <QtCore/QSet>
#include <QtCore/QList>
#include <QtCore/QMap>
#include <QtCore/QUrl>
#include <QtCore/QUrlQuery>
#include <QtCore/QVariant>

// ---------------------------------------------------------------------
// Qt: Widgets
// ---------------------------------------------------------------------
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QLayout>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QMenu>
#include <QtGui/QAction>          
#include <QtGui/QMouseEvent>
#include <QtGui/QPainter>

// ---------------------------------------------------------------------
// Qt: WebEngine (используется в нескольких вкладках)
// ---------------------------------------------------------------------
#include <QtWebEngineWidgets/QWebEngineView>
#include <QtWebEngineCore/QWebEnginePage>

// ---------------------------------------------------------------------
// ROOT: базовые и наиболее часто включаемые заголовки
// ---------------------------------------------------------------------
#include "RConfigure.h"
#include "Rtypes.h"
#include "TROOT.h"
#include "TFile.h"
#include "TKey.h"
#include "TTree.h"
#include "TBranch.h"
#include "TLeaf.h"
#include "TH1.h"
#include "TH2.h"
#include "TF1.h"
#include "TGraph.h"
#include "TCanvas.h"
#include "TPaveText.h"
