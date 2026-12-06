#pragma once
// Minimal UI translation layer (like ZeenkoVNA / WebVNA): every widget keeps its English source
// text in an "enText" property, so switching the language re-applies the dictionary (no tr()
// wrappers at every string). Unknown strings fall back to English.
#include <QHash>
#include <QString>
#include <QStringList>
#include <QVector>

class QWidget;

// Languages shipped by the app (same set as ZeenkoVNA / WebVNA).
enum class Lang { En, Zh, Es, Fr, Pt, Ru, Ja, Ko, De, Pl, Uk, Nl };

struct LangDef {
    Lang id;
    const char *code;     // "en", "zh", "de", ...
    const char *native;   // "English", "中文", "Deutsch", ...
};

const QVector<LangDef> &languages();
Lang language();
void setLanguage(Lang lang);
QString languageCode(Lang lang);            // "en" / "zh" / ...
Lang languageFromCode(const QString &code); // unknown codes fall back to English
Lang systemLanguage();                      // OS locale
QStringList languageLabels();               // native names, same order as languages()
const QHash<QString, QString> &dictionary(Lang lang);

// Translate one English source string into the current language.
QString trx(const QString &en);
// Same, then substitute {0}, {1} … placeholders (for composed sentences).
QString trArgs(const QString &en, const QStringList &args);

// Walk a widget tree and (re)apply the translation to static texts: widget texts, group-box
// titles, tab labels, combo items, table headers, menu actions, tooltips and window titles.
void retranslateWidgets(QWidget *root);
