#include <stdint.h>

enum Language_Type {
    LANG_ENGLISH = 0,
    LANG_CHINESE = 1,
    LANG_GERMAN = 2,
    LANG_KOREAN = 3,
    LANG_JAPANESE = 4,
    LANG_FRENCH = 5,
    LANG_SPANISH = 6,
    LANG_ITALIANO = 8,
    LANG_PORTUGUESE = 9,
    LANG_TURKISH = 10,
    LANG_RUSSIAN = 11,
    LANG_CHINESE_TRA = 12,
    LANG_POLISH = 13
};

enum Filament_Type {
    FILAMENT_PLA = 1,
    FILAMENT_PLA_CF = 2,
    FILAMENT_ABS = 3,
    FILAMENT_PETG = 4,
    FILAMENT_PETG_CF = 5,
    FILAMENT_PA = 6,
    FILAMENT_TPU = 7,
    FILAMENT_PC = 8
};

class QWidget {
public:
    bool close();
};

class Language : public QWidget {
public:
    void confirmLanguage(Language_Type lang);

    void on_btnPortuguese_clicked();
    void on_btnItaliano_clicked();
    void on_btnChinese_clicked();
    void on_btnEnglish_clicked();
    void on_btnJapanese_clicked();
    void on_btnGerman_clicked();
    void on_btnFrence_clicked();
    void on_btnSpanish_clicked();
    void on_btnKorean_clicked();
    void on_btnTurkish_clicked();
    void on_btnRussian_clicked();
    void on_btnChineseTra_clicked();
    void on_btnPolish_clicked();
    void on_toolButton_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00126e88
// SYMBOL: _ZN8Language24on_btnPortuguese_clickedEv
void Language::on_btnPortuguese_clicked()
{
    confirmLanguage(LANG_PORTUGUESE);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126e9c
// SYMBOL: _ZN8Language22on_btnItaliano_clickedEv
void Language::on_btnItaliano_clicked()
{
    confirmLanguage(LANG_ITALIANO);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126eb0
// SYMBOL: _ZN8Language21on_btnChinese_clickedEv
void Language::on_btnChinese_clicked()
{
    confirmLanguage(LANG_CHINESE);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126ec4
// SYMBOL: _ZN8Language21on_btnEnglish_clickedEv
void Language::on_btnEnglish_clicked()
{
    confirmLanguage(LANG_ENGLISH);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126ed8
// SYMBOL: _ZN8Language22on_btnJapanese_clickedEv
void Language::on_btnJapanese_clicked()
{
    confirmLanguage(LANG_JAPANESE);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126eec
// SYMBOL: _ZN8Language20on_btnGerman_clickedEv
void Language::on_btnGerman_clicked()
{
    confirmLanguage(LANG_GERMAN);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f00
// SYMBOL: _ZN8Language20on_btnFrence_clickedEv
void Language::on_btnFrence_clicked()
{
    confirmLanguage(LANG_FRENCH);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f14
// SYMBOL: _ZN8Language21on_btnSpanish_clickedEv
void Language::on_btnSpanish_clicked()
{
    confirmLanguage(LANG_SPANISH);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f28
// SYMBOL: _ZN8Language20on_btnKorean_clickedEv
void Language::on_btnKorean_clicked()
{
    confirmLanguage(LANG_KOREAN);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f3c
// SYMBOL: _ZN8Language21on_btnTurkish_clickedEv
void Language::on_btnTurkish_clicked()
{
    confirmLanguage(LANG_TURKISH);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f50
// SYMBOL: _ZN8Language21on_btnRussian_clickedEv
void Language::on_btnRussian_clicked()
{
    confirmLanguage(LANG_RUSSIAN);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f64
// SYMBOL: _ZN8Language24on_btnChineseTra_clickedEv
void Language::on_btnChineseTra_clicked()
{
    confirmLanguage(LANG_CHINESE_TRA);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f78
// SYMBOL: _ZN8Language20on_btnPolish_clickedEv
void Language::on_btnPolish_clicked()
{
    confirmLanguage(LANG_POLISH);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f8c
// SYMBOL: _ZN8Language21on_toolButton_clickedEv
void Language::on_toolButton_clicked()
{
    close();
}

class SelectFilament : public QWidget {
public:
    uint8_t pad0[0x18];
    int m_temp;            // +0x18
    Filament_Type m_type;  // +0x1c

    void confirmType(Filament_Type type, int temp);
    void chooseFilamentFinished(Filament_Type type);

    void on_btnPLA_clicked();
    void on_btnPLA_CF_clicked();
    void on_btnABS_clicked();
    void on_btnPETG_clicked();
    void on_btnPETG_CF_clicked();
    void on_btnTPU_clicked();
    void on_btnPC_clicked();
    void on_btnPA_clicked();
    void on_toolButton_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001195d8
// SYMBOL: _ZN14SelectFilament22chooseFilamentFinishedE13Filament_Type
void SelectFilament::chooseFilamentFinished(Filament_Type type)
{
    confirmType(type, m_temp);
    close();
}

// ADDRESS: FIRMWAREEXE 0x001195ec
// SYMBOL: _ZN14SelectFilament17on_btnPLA_clickedEv
void SelectFilament::on_btnPLA_clicked()
{
    m_temp = 220;
    m_type = FILAMENT_PLA;
    chooseFilamentFinished(FILAMENT_PLA);
}

// ADDRESS: FIRMWAREEXE 0x001195f8
// SYMBOL: _ZN14SelectFilament20on_btnPLA_CF_clickedEv
void SelectFilament::on_btnPLA_CF_clicked()
{
    m_temp = 230;
    m_type = FILAMENT_PLA_CF;
    chooseFilamentFinished(FILAMENT_PLA_CF);
}

// ADDRESS: FIRMWAREEXE 0x00119604
// SYMBOL: _ZN14SelectFilament17on_btnABS_clickedEv
void SelectFilament::on_btnABS_clicked()
{
    m_temp = 240;
    m_type = FILAMENT_ABS;
    chooseFilamentFinished(FILAMENT_ABS);
}

// ADDRESS: FIRMWAREEXE 0x00119610
// SYMBOL: _ZN14SelectFilament18on_btnPETG_clickedEv
void SelectFilament::on_btnPETG_clicked()
{
    m_temp = 240;
    m_type = FILAMENT_PETG;
    chooseFilamentFinished(FILAMENT_PETG);
}

// ADDRESS: FIRMWAREEXE 0x0011961c
// SYMBOL: _ZN14SelectFilament21on_btnPETG_CF_clickedEv
void SelectFilament::on_btnPETG_CF_clicked()
{
    m_temp = 250;
    m_type = FILAMENT_PETG_CF;
    chooseFilamentFinished(FILAMENT_PETG_CF);
}

// ADDRESS: FIRMWAREEXE 0x00119628
// SYMBOL: _ZN14SelectFilament17on_btnTPU_clickedEv
void SelectFilament::on_btnTPU_clicked()
{
    m_temp = 230;
    m_type = FILAMENT_TPU;
    chooseFilamentFinished(FILAMENT_TPU);
}

// ADDRESS: FIRMWAREEXE 0x00119634
// SYMBOL: _ZN14SelectFilament16on_btnPC_clickedEv
void SelectFilament::on_btnPC_clicked()
{
    m_temp = 270;
    m_type = FILAMENT_PC;
    chooseFilamentFinished(FILAMENT_PC);
}

// ADDRESS: FIRMWAREEXE 0x00119644
// SYMBOL: _ZN14SelectFilament16on_btnPA_clickedEv
void SelectFilament::on_btnPA_clicked()
{
    m_temp = 270;
    m_type = FILAMENT_PA;
    chooseFilamentFinished(FILAMENT_PA);
}

// ADDRESS: FIRMWAREEXE 0x001196e4
// SYMBOL: _ZN14SelectFilament21on_toolButton_clickedEv
void SelectFilament::on_toolButton_clicked()
{
    close();
}
