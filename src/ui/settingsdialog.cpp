#include "settingsdialog.h"
#include "ui_settingsdialog.h"
#include "i18n.h"
#include <QColorDialog>
#include <QComboBox>
#include <QDateTime>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QVBoxLayout>

SettingsDialog::SettingsDialog(QWidget *parent) : QDialog(parent), ui(new Ui::SettingsDialog)
{
    ui->setupUi(this);
    ui->buttonBox->button(QDialogButtonBox::Ok)->setObjectName("settingsOk");
    m_colours = {
        {ui->backgroundColour, [](Theme &t) -> QColor & { return t.background; }},
        {ui->gridColour, [](Theme &t) -> QColor & { return t.grid; }},
        {ui->textColour, [](Theme &t) -> QColor & { return t.text; }},
        {ui->liveColour, [](Theme &t) -> QColor & { return t.trace[0]; }},
        {ui->m1Colour, [](Theme &t) -> QColor & { return t.trace[1]; }},
        {ui->m2Colour, [](Theme &t) -> QColor & { return t.trace[2]; }},
        {ui->m3Colour, [](Theme &t) -> QColor & { return t.trace[3]; }},
        {ui->markerColour, [](Theme &t) -> QColor & { return t.marker; }},
        {ui->selectedColour, [](Theme &t) -> QColor & { return t.selected; }},
    };
    for (auto &[button, field] : m_colours)
        connect(button, &QPushButton::clicked, this, [this, button = button, field = field] {
            const QColor c = QColorDialog::getColor(field(m_theme), this, button->text(),
                                                    QColorDialog::ShowAlphaChannel);
            if (c.isValid()) {
                field(m_theme) = c;
                showTheme();
            }
        });
    connect(ui->darkPresetButton, &QPushButton::clicked, this, [this] {
        m_theme = Theme::dark();  // colours only; width and text size stay
        showTheme();
    });
    connect(ui->lightPresetButton, &QPushButton::clicked, this, [this] {
        m_theme = Theme::light();  // colours only; width and text size stay
        showTheme();
    });
    connect(ui->browseFolderButton, &QPushButton::clicked, this, [this] {
        const QString dir = QFileDialog::getExistingDirectory(this, "Record / save folder", ui->recordFolderEdit->text());
        if (!dir.isEmpty())
            ui->recordFolderEdit->setText(dir);
    });
    connect(ui->mhzCsvCheck, &QCheckBox::toggled, this, [this](bool mhz) {  // fixed comma and decimal point
        ui->csvSeparatorCombo->setEnabled(!mhz);
        ui->decimalCommaCheck->setEnabled(!mhz);
    });

    connect(ui->vbatOffsetButton, &QPushButton::clicked, this, [this] {
        emit commandRequested(QString("vbat_offset %1").arg(ui->vbatOffsetSpin->value()));
    });
    connect(ui->setTimeButton, &QPushButton::clicked, this, [this] {
        const QDateTime now = QDateTime::currentDateTime();
        emit commandRequested(QString("time b 0x%1 0x%2").arg(now.toString("yyMMdd"), now.toString("hhmmss")));
    });
    connect(ui->saveConfigButton, &QPushButton::clicked, this, [this] { emit commandRequested("saveconfig"); });
    connect(ui->clearConfigButton, &QPushButton::clicked, this, [this] {
        const auto ask = [this](const QString &text) {
            return QMessageBox::warning(this, "Clear config", text, QMessageBox::Yes | QMessageBox::No,
                                        QMessageBox::No) == QMessageBox::Yes;
        };
        if (ask("Reset the tinySA configuration to factory defaults?")
            && ask("This erases the calibration and all settings stored in the tinySA. Really clear?"))
            emit commandRequested("clearconfig 1234");
    });

    // --- Language tab ---
    m_languageCombo = new QComboBox(this);
    m_languageCombo->setProperty("noTranslate", true);  // native names, never translated
    m_languageCombo->addItems(languageLabels());
    auto *langTab = new QWidget(this);
    auto *langLayout = new QVBoxLayout(langTab);
    auto *langRow = new QHBoxLayout();
    langRow->addWidget(new QLabel("Language", langTab));
    langRow->addWidget(m_languageCombo, 1);
    langLayout->addLayout(langRow);
    langLayout->addStretch(1);
    ui->settingsTabs->addTab(langTab, "Language");
}

SettingsDialog::~SettingsDialog() = default;

void SettingsDialog::load(const AppSettings &s, const DeviceInfo &info, bool connected)
{
    ui->infoText->setPlainText(connected ? info.title() + "\n\n" + info.info : QString());
    ui->vbatOffsetSpin->setValue(info.vbatOffset);
    for (QWidget *w : {static_cast<QWidget *>(ui->vbatOffsetSpin), static_cast<QWidget *>(ui->vbatOffsetButton),
                       static_cast<QWidget *>(ui->setTimeButton), static_cast<QWidget *>(ui->saveConfigButton),
                       static_cast<QWidget *>(ui->clearConfigButton)})
        w->setEnabled(connected);
    ui->schemeCombo->setCurrentIndex(std::clamp(s.colorScheme, 0, 2));
    m_theme = s.theme;
    ui->lineWidthSpin->setValue(s.theme.lineWidth);
    ui->fontSizeSpin->setValue(s.theme.fontPt);
    showTheme();
    ui->recordFolderEdit->setText(s.recordFolder);
    ui->csvSeparatorCombo->setCurrentIndex(s.csv.separator == ',' ? 1 : s.csv.separator == '\t' ? 2 : 0);
    ui->decimalCommaCheck->setChecked(s.csv.decimalComma);
    ui->mhzCsvCheck->setChecked(s.csv.mhz);
    ui->screenOffCheck->setChecked(s.screenOffScanning);
    ui->trackSettleSpin->setValue(s.track.settleMs);

    const Lang cur = s.language.isEmpty() ? systemLanguage() : languageFromCode(s.language);
    for (int i = 0; i < languages().size(); ++i) {
        if (languages()[i].id == cur) {
            m_languageCombo->setCurrentIndex(i);
            break;
        }
    }
}

void SettingsDialog::store(AppSettings &s) const
{
    s.colorScheme = ui->schemeCombo->currentIndex();
    s.theme = m_theme;
    s.theme.lineWidth = ui->lineWidthSpin->value();
    s.theme.fontPt = ui->fontSizeSpin->value();
    s.recordFolder = ui->recordFolderEdit->text();
    s.csv.separator = QList<QChar>{';', ',', '\t'}.value(ui->csvSeparatorCombo->currentIndex(), ';');
    s.csv.decimalComma = ui->decimalCommaCheck->isChecked();
    s.csv.mhz = ui->mhzCsvCheck->isChecked();
    s.screenOffScanning = ui->screenOffCheck->isChecked();
    s.track.settleMs = ui->trackSettleSpin->value();
    const int li = std::clamp(m_languageCombo->currentIndex(), 0, int(languages().size()) - 1);
    s.language = languageCode(languages()[li].id);
}

void SettingsDialog::showTheme()
{
    for (auto &[button, field] : m_colours) {
        QPixmap swatch(16, 16);
        swatch.fill(field(m_theme));
        button->setIcon(swatch);
    }
}
