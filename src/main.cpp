#include "appsettings.h"
#include "autotest.h"
#include "mainwindow.h"
#include "ui/i18n.h"
#include <QApplication>
#include <QCommandLineParser>
#include <QSettings>

#ifndef APP_VERSION  // set by CMakeLists.txt from git
#define APP_VERSION "2.0.0"
#endif

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    app.setApplicationName("tinySA-App");
    app.setApplicationVersion(APP_VERSION);

    QCommandLineParser cli;
    cli.addHelpOption();
    cli.addVersionOption();
    cli.addOptions({
        {"sim", "Offer simulated tinySA units in the port list."},
        {"port", "Connect to this port at start (COMx, sim:basic, sim:ultra).", "port"},
        {"ini", "Settings file (default: next to the exe, else AppData).", "file"},
        {"script", "Run an autotest script, then exit with the number of failures.", "file"},
        {"out", "Autotest output directory.", "dir", "test/out"},
        {"lang", "Interface language (en, zh, de, es, fr, pt, ru, ja, ko, pl, uk, nl).", "lang"},
    });
    cli.process(app);

    const QString ini = cli.isSet("ini") ? cli.value("ini") : AppSettings::defaultPath();

    // Interface language: --lang, else the saved setting, else the system locale.
    Lang lang = Lang::En;
    if (cli.isSet("lang")) {
        lang = languageFromCode(cli.value("lang"));
    } else {
        QSettings qs(ini, QSettings::IniFormat);
        const QString code = qs.value("app/language").toString();
        lang = code.isEmpty() ? systemLanguage() : languageFromCode(code);
    }
    setLanguage(lang);

    MainWindow win(cli.isSet("sim") || cli.value("port").startsWith("sim:"), ini);
    retranslateWidgets(&win);
    win.show();
    if (cli.isSet("port"))
        win.connectTo(cli.value("port"));
    if (cli.isSet("script")) {
        auto *t = new AutoTest(&win, cli.value("script"), cli.value("out"), &app);
        t->start();
    }
    return app.exec();
}
