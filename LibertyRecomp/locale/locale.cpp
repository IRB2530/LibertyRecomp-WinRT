#include <user/config.h>
#include <locale/locale.h>

/*
    !!!!!!!!!!!!!!!!!!!!!!!!!!!!!! LOCALISATION NOTES !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

    - Ensure brand names are always presented on the same line.

      Correct:
      This is a string that contains a brand name like
      Xbox 360, which is one of the two consoles to have a port of
      GRAND THEFT AUTO IV.

      Incorrect:
      This is a string that contains a brand name like Xbox
      360, which is one of the two consoles to have a port of SONIC THE
      HEDGEHOG.

    - Ensure your locale is added in the correct order following the language enum.

      Correct:
      {
          { ELanguage::English,  "Example" },
          { ELanguage::Japanese, "Example" },
          { ELanguage::German,   "Example" },
          { ELanguage::French,   "Example" },
          { ELanguage::Spanish,  "Example" },
          { ELanguage::Italian,  "Example" }
      }

      Incorrect:
      {
          { ELanguage::English,  "Example" },
          { ELanguage::French,   "Example" },
          { ELanguage::Spanish,  "Example" },
          { ELanguage::German,   "Example" },
          { ELanguage::Italian,  "Example" },
          { ELanguage::Japanese, "Example" }
      }

    !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
*/

std::unordered_map<std::string_view, std::unordered_map<ELanguage, std::string>> g_locale =
{
    {
        "Options_Header_Name",
        {
            { ELanguage::English,  "OPTIONS" },
            { ELanguage::Japanese, "OPTIONS" },
            { ELanguage::German,   "OPTIONEN" },
            { ELanguage::French,   "OPTIONS" },
            { ELanguage::Spanish,  "OPCIONES" },
            { ELanguage::Italian,  "OPZIONI" }
        }
    },
    {
        "Options_Category_System",
        {
            { ELanguage::English,  "System settings" },
            { ELanguage::Japanese, "ã‚·ã‚¹ãƒ†ãƒ è¨­å®š" },
            { ELanguage::German,   "System-Einstellungen" },
            { ELanguage::French,   "ParamÃ¨tres systÃ¨me" },
            { ELanguage::Spanish,  "ConfiguraciÃ³n del sistema" },
            { ELanguage::Italian,  "Impostazioni sistema" }
        }
    },
    {
        "Options_Desc_Category_System",
        {
            { ELanguage::English,  "Adjust system settings." },
            { ELanguage::Japanese, "ã‚·ã‚¹ãƒ†ãƒ ã®è¨­å®šå¤‰æ›´ã—ã¾ã™" },
            { ELanguage::German,   "VerÃ¤ndere System-Einstellungen." },
            { ELanguage::French,   "Modifier les paramÃ¨tres systÃ¨me." },
            { ELanguage::Spanish,  "Ajustar la configuraciÃ³n del sistema." },
            { ELanguage::Italian,  "Modifica le impostazioni di sistema." }
        }
    },
    {
        "Options_Category_Input",
        {
            { ELanguage::English,  "Input settings" },
            { ELanguage::Japanese, "å…¥åŠ›è¨­å®š" },
            { ELanguage::German,   "Eingabe-Einstellungen" },
            { ELanguage::French,   "ParamÃ¨tres d'entrÃ©e" },
            { ELanguage::Spanish,  "ConfiguraciÃ³n de entrada" },
            { ELanguage::Italian,  "Impostazioni input" }
        }
    },
    {
        "Options_Desc_Category_Input",
        {
            { ELanguage::English,  "Adjust input settings." },
            { ELanguage::Japanese, "å…¥åŠ›ã®è¨­å®šå¤‰æ›´ã—ã¾ã™" },
            { ELanguage::German,   "VerÃ¤ndere Eingabe-Einstellungen." },
            { ELanguage::French,   "Modifier les paramÃ¨tres d'entrÃ©e." },
            { ELanguage::Spanish,  "Ajustar la configuraciÃ³n de entrada." },
            { ELanguage::Italian,  "Modifica le impostazioni input." }
        }
    },
    {
        "Options_Category_Audio",
        {
            { ELanguage::English,  "Audio settings" },
            { ELanguage::Japanese, "ã‚ªãƒ¼ãƒ‡ã‚£ã‚ªè¨­å®š" },
            { ELanguage::German,   "Audio-Einstellungen" },
            { ELanguage::French,   "ParamÃ¨tres audio" },
            { ELanguage::Spanish,  "ConfiguraciÃ³n de audio" },
            { ELanguage::Italian,  "Impostazioni audio" }
        }
    },
    {
        "Options_Desc_Category_Audio",
        {
            { ELanguage::English,  "Adjust audio settings." },
            { ELanguage::Japanese, "ã‚ªãƒ¼ãƒ‡ã‚£ã‚ªã®è¨­å®šã‚’å¤‰æ›´ã—ã¾ã™" },
            { ELanguage::German,   "VerÃ¤ndere Audio-Einstellungen." },
            { ELanguage::French,   "Modifier les paramÃ¨tres audio." },
            { ELanguage::Spanish,  "Ajustar la configuraciÃ³n de audio." },
            { ELanguage::Italian,  "Modifica le impostazioni audio." }
        }
    },
    {
        "Options_Category_Video",
        {
            { ELanguage::English,  "Video settings" },
            { ELanguage::Japanese, "ãƒ“ãƒ‡ã‚ªè¨­å®š" },
            { ELanguage::German,   "Video-Einstellungen" },
            { ELanguage::French,   "ParamÃ¨tres vidÃ©o" },
            { ELanguage::Spanish,  "ConfiguraciÃ³n de vÃ­deo" },
            { ELanguage::Italian,  "Impostazioni video" }
        }
    },
    {
        "Options_Desc_Category_Video",
        {
            { ELanguage::English,  "Adjust video settings." },
            { ELanguage::Japanese, "ãƒ“ãƒ‡ã‚ªã®è¨­å®šã‚’å¤‰æ›´ã—ã¾ã™" },
            { ELanguage::German,   "VerÃ¤ndere Video-Einstellungen." },
            { ELanguage::French,   "Modifier les paramÃ¨tres vidÃ©o." },
            { ELanguage::Spanish,  "Ajustar la configuraciÃ³n de vÃ­deo." },
            { ELanguage::Italian,  "Modifica le impostazioni video." }
        }
    },
    {
        "Options_Category_Debug",
        {
            { ELanguage::English,  "Debug settings" },
            { ELanguage::Japanese, "ãƒ‡ãƒãƒƒã‚°è¨­å®š" },
            { ELanguage::German,   "Debug-Einstellungen" },
            { ELanguage::French,   "ParamÃ¨tres de dÃ©bogage" },
            { ELanguage::Spanish,  "ConfiguraciÃ³n de depuraciÃ³n" },
            { ELanguage::Italian,  "Impostazioni debug" }
        }
    },
    {
        "Options_Desc_Category_Debug",
        {
            { ELanguage::English,  "Adjust debug settings." },
            { ELanguage::Japanese, "ãƒ‡ãƒãƒƒã‚°ã®è¨­å®šã‚’å¤‰æ›´ã—ã¾ã™" },
            { ELanguage::German,   "VerÃ¤ndere Debug-Einstellungen." },
            { ELanguage::French,   "Modifier les paramÃ¨tres de dÃ©bogage." },
            { ELanguage::Spanish,  "Ajustar la configuraciÃ³n de depuraciÃ³n." },
            { ELanguage::Italian,  "Modifica le impostazioni debug." }
        }
    },
    {
        // Notes: integer values in the options menu (e.g. FPS) when at their maximum value.
        "Options_Value_Max",
        {
            { ELanguage::English,  "MAX" },
            { ELanguage::Japanese, "MAX" },
            { ELanguage::German,   "MAX" },
            { ELanguage::French,   "MAX" },
            { ELanguage::Spanish,  "MÃX" },
            { ELanguage::Italian,  "MAX" }
        }
    },
    {
        "Options_Name_WindowSize",
        {
            { ELanguage::English,  "Window Size" },
            { ELanguage::Japanese, "ã‚¦ã‚£ãƒ³ãƒ‰ã‚¦ã‚µã‚¤ã‚º" },
            { ELanguage::German,   "FenstergrÃ¶ÃŸe" },
            { ELanguage::French,   "Taille de la fenÃªtre" },
            { ELanguage::Spanish,  "TamaÃ±o de ventana" },
            { ELanguage::Italian,  "Dimensioni della finestra" }
        }
    },
    {
        "Options_Desc_WindowSize",
        {
            { ELanguage::English,  "Adjust the size of the game window in windowed mode." },
            { ELanguage::Japanese, "ã‚²ãƒ¼ãƒ ã®ã‚¦ã‚£ãƒ³ãƒ‰ã‚¦ã‚µã‚¤ã‚ºã‚’è¨­å®šã§ãã¾ã™" },
            { ELanguage::German,   "Passe die FenstergrÃ¶ÃŸe des Spiels im Fenstermodus an." },
            { ELanguage::French,   "DÃ©finir la rÃ©solution de jeu en mode fenÃªtrÃ©." },
            { ELanguage::Spanish,  "Ajusta el tamaÃ±o de la ventana de juego en modo ventana." },
            { ELanguage::Italian,  "Regola la dimensione della finestra del gioco in modalitÃ  finestra." }
        }
    },
    {
        // Notes: description for options that cannot be accessed during gameplay (e.g. Language).
        "Options_Desc_NotAvailable",
        {
            { ELanguage::English,  "This option is not available during gameplay." },
            { ELanguage::Japanese, "ã“ã®ã‚ªãƒ—ã‚·ãƒ§ãƒ³ã¯ã‚²ãƒ¼ãƒ ãƒ—ãƒ¬ã‚¤ä¸­ã¯ä½¿ç”¨ã§ãã¾ã›ã‚“" },
            { ELanguage::German,   "Diese Einstellung kann wÃ¤hrend des Spiels nicht verÃ¤ndert werden." },
            { ELanguage::French,   "Cette option est indisponible en cours de jeu." },
            { ELanguage::Spanish,  "Esta opciÃ³n no estÃ¡ disponible durante la partida." },
            { ELanguage::Italian,  "Questa opzione non Ã¨ disponibile durante il gioco." }
        }
    },
    {
        // Notes: description for options that are not implemented yet in development builds.
        "Options_Desc_NotImplemented",
        {
            { ELanguage::English,  "This option is not implemented yet." },
            { ELanguage::Japanese, "ã“ã®ã‚ªãƒ—ã‚·ãƒ§ãƒ³ã¯ã¾ã å®Ÿè£…ã•ã‚Œã¦ã„ã¾ã›ã‚“" },
            { ELanguage::German,   "Diese Einstellung wurde noch nicht implementiert." },
            { ELanguage::French,   "Cette option n'est pas encore implÃ©mentÃ©e." },
            { ELanguage::Spanish,  "Esta opciÃ³n aÃºn no estÃ¡ implementada." },
            { ELanguage::Italian,  "Questa opzione non Ã¨ ancora implementata." }
        }
    },
    {
        // Notes: currently the description for Window Size when in fullscreen.
        "Options_Desc_NotAvailableFullscreen",
        {
            { ELanguage::English,  "This option is not available in fullscreen mode." },
            { ELanguage::Japanese, "ã“ã®ã‚ªãƒ—ã‚·ãƒ§ãƒ³ã¯ãƒ•ãƒ«ã‚¹ã‚¯ãƒªãƒ¼ãƒ³ãƒ¢ãƒ¼ãƒ‰ã§ã¯å¤‰æ›´ã§ãã¾ã›ã‚“" },
            { ELanguage::German,   "Diese Option ist im Vollbildmodus nicht verfÃ¼gbar." },
            { ELanguage::French,   "Cette option n'est pas disponible en mode plein Ã©cran." },
            { ELanguage::Spanish,  "Esta opciÃ³n no estÃ¡ disponible en modo pantalla completa." },
            { ELanguage::Italian,  "Questa opzione non Ã¨ disponibile in modalitÃ  schermo pieno." }
        }
    },
    {
        // Notes: currently the description for Monitor when in fullscreen.
        "Options_Desc_NotAvailableWindowed",
        {
            { ELanguage::English,  "This option is not available in windowed mode." },
            { ELanguage::Japanese, "ã“ã®ã‚ªãƒ—ã‚·ãƒ§ãƒ³ã¯ã‚¦ã‚£ãƒ³ãƒ‰ã‚¦ãƒ¢ãƒ¼ãƒ‰ã§ã¯å¤‰æ›´ã§ãã¾ã›ã‚“" },
            { ELanguage::German,   "Diese Option ist im Fenstermodus nicht verfÃ¼gbar." },
            { ELanguage::French,   "Cette option n'est pas disponible en mode fenÃªtrÃ©." },
            { ELanguage::Spanish,  "Esta opciÃ³n no estÃ¡ disponible en modo ventana." },
            { ELanguage::Italian,  "Questa opzione non Ã¨ disponibile in modalitÃ  finestra." }
        }
    },
    {
        // Notes: currently the description for Monitor when the user only has one display connected.
        "Options_Desc_NotAvailableHardware",
        {
            { ELanguage::English,  "This option is not available with your current hardware configuration." },
            { ELanguage::Japanese, "ã“ã®ã‚ªãƒ—ã‚·ãƒ§ãƒ³ã¯ç¾åœ¨ã®ãƒãƒ¼ãƒ‰ã‚¦ã‚§ã‚¢æ§‹æˆã§å¤‰æ›´ã§ãã¾ã›ã‚“" },
            { ELanguage::German,   "Diese Option ist mit der momentanen Hardwarekonfiguration nicht verfÃ¼gbar." },
            { ELanguage::French,   "Cette option n'est pas disponible avec votre configuration matÃ©rielle actuelle." },
            { ELanguage::Spanish,  "Esta opciÃ³n no estÃ¡ disponible con tu configuraciÃ³n actual de hardware." },
            { ELanguage::Italian,  "Questa opzione non Ã¨ disponibile con l'hardware in tuo possesso." }
        }
    },
    {
        // Notes: description for Transparency Anti-Aliasing when MSAA is disabled.
        "Options_Desc_NotAvailableMSAA",
        {
            { ELanguage::English,  "This option is not available without MSAA." },
            { ELanguage::Japanese, "ã“ã®ã‚ªãƒ—ã‚·ãƒ§ãƒ³ã¯MSAAãªã—ã§å¤‰æ›´ã§ãã¾ã›ã‚“" },
            { ELanguage::German,   "Diese Option ist ohne MSAA nicht verfÃ¼gbar." },
            { ELanguage::French,   "Cette option n'est pas disponible sans MSAA." },
            { ELanguage::Spanish,  "Esta opciÃ³n no estÃ¡ disponible sin MSAA." },
            { ELanguage::Italian,  "Questa opzione non Ã¨ disponibile senza MSAA." }
        }
    },
    {
        // Notes: description for Music Attenuation when the user is not running a supported OS.
        "Options_Desc_OSNotSupported",
        {
            { ELanguage::English,  "This option is not supported by your operating system." },
            { ELanguage::Japanese, "ã“ã®ã‚ªãƒ—ã‚·ãƒ§ãƒ³ã¯ç¾åœ¨ã®OSã§å¤‰æ›´ã§ãã¾ã›ã‚“" },
            { ELanguage::German,   "Diese Option wird von diesem Betriebssystem nicht unterstÃ¼tzt." },
            { ELanguage::French,   "Cette option n'est pas prise en charge par votre systÃ¨me d'exploitation." },
            { ELanguage::Spanish,  "Esta opciÃ³n no es compatible con tu sistema operativo." },
            { ELanguage::Italian,  "Questa opzione non Ã¨ disponibile con il tuo sistema operativo." }
        }
    },
    {
        "Options_Message_Restart",
        {
            { ELanguage::English,  "The game needs to restart to apply\nthe following changes. OK?\n" },
            { ELanguage::Japanese, "ä»¥ä¸‹ã®å¤‰æ›´ã‚’é©ç”¨ã™ã‚‹ã«ã¯\nã‚²ãƒ¼ãƒ ã‚’å†èµ·å‹•ã™ã‚‹å¿…è¦ãŒã‚ã‚Šã¾ã™\nã‚ˆã‚ã—ã„ã§ã™ã‹ï¼Ÿ\n" },
            { ELanguage::German,   "Das Spiel muss neu gestartet werden um die\nfolgenden Ã„nderungen zu speichern. OK?\n" },
            { ELanguage::French,   "Le jeu doit redÃ©marrer pour appliquer\nles modifications suivantes. OK ?\n" },
            { ELanguage::Spanish,  "Se necesita reiniciar el juego para\naplicar los siguientes cambios. Â¿OK?\n" },
            { ELanguage::Italian,  "Il gioco deve essere riavviato per\napplicare le seguenti modifiche. OK?\n" }
        }
    },
    {
        // Notes: used for the button guide at the pause menu.
        "Achievements_Name",
        {
            { ELanguage::English,  "Achievements" },
            { ELanguage::Japanese, "å®Ÿç¸¾" },
            { ELanguage::German,   "Erfolge" },
            { ELanguage::French,   "SuccÃ¨s" },
            { ELanguage::Spanish,  "Logros" },
            { ELanguage::Italian,  "Obiettivi" }
        }
    },
    {
        // Notes: used for the header in the achievements menu.
        "Achievements_Name_Uppercase",
        {
            { ELanguage::English,  "ACHIEVEMENTS" },
            { ELanguage::Japanese, "å®Ÿç¸¾" },
            { ELanguage::German,   "ERFOLGE" },
            { ELanguage::French,   "SUCCÃˆS" },
            { ELanguage::Spanish,  "LOGROS" },
            { ELanguage::Italian,  "OBIETTIVI" }
        }
    },
    {
        "Achievements_Unlock",
        {
            { ELanguage::English,  "Achievement Unlocked!" },
            { ELanguage::Japanese, "å®Ÿç¸¾ã®ãƒ­ãƒƒã‚¯ãŒè§£é™¤ã•ã‚Œã¾ã—ãŸ" },
            { ELanguage::German,   "Erfolg Freigeschaltet!" },
            { ELanguage::French,   "SuccÃ¨s dÃ©verrouillÃ© !" },
            { ELanguage::Spanish,  "Â¡Logro desbloqueado!" },
            { ELanguage::Italian,  "Obiettivo sbloccato!" }
        }
    },
    {
        "Installer_Header_Installer",
        {
            { ELanguage::English,  "INSTALLER" },
            { ELanguage::Japanese, "INSTALL" },
            { ELanguage::German,   "INSTALLATION" },
            { ELanguage::French,   "INSTALLATEUR" },
            { ELanguage::Spanish,  "INSTALADOR" },
            { ELanguage::Italian,  "INSTALLATORE" },
        },
    },
    {
        "Installer_Header_Installing",
        {
            { ELanguage::English,  "INSTALLING" },
            { ELanguage::Japanese, "INSTALL" },
            { ELanguage::German,   "INSTALLATION" },
            { ELanguage::French,   "INSTALLATION" },
            { ELanguage::Spanish,  "INSTALANDO" },
            { ELanguage::Italian,  "INSTALLANDO" },
        }
    },
    {
        "Installer_Page_SelectLanguage",
        {
            { ELanguage::English,  "Please select a language." },
            { ELanguage::Japanese, "è¨€èªžã‚’é¸æŠžã—ã¦ãã ã•ã„" },
            { ELanguage::German,   "Bitte eine Sprache auswÃ¤hlen." },
            { ELanguage::French,   "Choisissez une langue." },
            { ELanguage::Spanish,  "Selecciona un idioma." },
            { ELanguage::Italian,  "Seleziona una lingua." }
        }
    },
    {
        "Installer_Page_Introduction",
        {
            { ELanguage::English,  "Welcome to Liberty Recompiled!\n\nYou'll need an Xbox 360 copy of\nGRAND THEFT AUTO IV in order to proceed with the installation." },
            { ELanguage::Japanese, "Liberty Recompiledã¸ã‚ˆã†ã“ãï¼\nã‚¤ãƒ³ã‚¹ãƒˆãƒ¼ãƒ«ã«ã¯Xbox 360ç‰ˆã®\nã€Œã‚°ãƒ©ãƒ³ãƒ‰ãƒ»ã‚»ãƒ•ãƒˆãƒ»ã‚ªãƒ¼ãƒˆIVã€\nãŒå¿…è¦ã§ã™" },
            { ELanguage::German,   "Willkommen zu Liberty Recompiled!\n\nEs wird eine Xbox 360 Kopie von\nGRAND THEFT AUTO IV benÃ¶tigt um mit der Installation fortfahren zu kÃ¶nnen." },
            { ELanguage::French,   "Bienvenue sur Liberty Recompiled !\n\nVous aurez besoin d'une copie de\nGRAND THEFT AUTO IV pour\nXbox 360 pour procÃ©der Ã  l'installation." },
            { ELanguage::Spanish,  "Â¡Bienvenido a Liberty Recompiled!\n\nNecesitas una copia de\nGRAND THEFT AUTO IV de\nXbox 360 para continuar con la instalaciÃ³n." },
            { ELanguage::Italian,  "Benvenuto a Liberty Recompiled!\n\nDovrai avere una copia di\nGRAND THEFT AUTO IV per la\nXbox 360 per proseguire con l'installazione." }
        }
    },
    {
        "Installer_Page_SelectGame",
        {
            { ELanguage::English,  "Add the sources for the game." },
            { ELanguage::Japanese, "ã‚²ãƒ¼ãƒ ã®ã‚½ãƒ¼ã‚¹ã‚’è¿½åŠ " },
            { ELanguage::German,   "FÃ¼ge die Quellen fÃ¼r das Spiel." },
            { ELanguage::French,   "Ajouter les fichiers du jeu." },
            { ELanguage::Spanish,  "AÃ±ade las fuentes para el juego." },
            { ELanguage::Italian,  "Aggiungi le fonti per il gioco." }
        }
    },
    {
        "Installer_Page_SelectTitleUpdate",
        {
            { ELanguage::English,  "Select a Title Update to apply.\nUpdates contain bug fixes and improvements." },
            { ELanguage::Japanese, "é©ç”¨ã™ã‚‹ã‚¿ã‚¤ãƒˆãƒ«ã‚¢ãƒƒãƒ—ãƒ‡ãƒ¼ãƒˆã‚’é¸æŠž\nã‚¢ãƒƒãƒ—ãƒ‡ãƒ¼ãƒˆã«ã¯ãƒã‚°ä¿®æ­£ã¨æ”¹å–„ãŒå«ã¾ã‚Œã¾ã™" },
            { ELanguage::German,   "WÃ¤hle ein Title Update aus.\nUpdates enthalten Fehlerbehebungen und Verbesserungen." },
            { ELanguage::French,   "SÃ©lectionner une mise Ã  jour.\nLes mises Ã  jour contiennent des correctifs." },
            { ELanguage::Spanish,  "Selecciona una actualizaciÃ³n.\nLas actualizaciones contienen correcciones." },
            { ELanguage::Italian,  "Seleziona un aggiornamento.\nGli aggiornamenti contengono correzioni." }
        }
    },
    {
        "Installer_TitleUpdate_None",
        {
            { ELanguage::English,  "No Update (Original v1.0)" },
            { ELanguage::Japanese, "ã‚¢ãƒƒãƒ—ãƒ‡ãƒ¼ãƒˆãªã—ï¼ˆã‚ªãƒªã‚¸ãƒŠãƒ«v1.0ï¼‰" },
            { ELanguage::German,   "Kein Update (Original v1.0)" },
            { ELanguage::French,   "Pas de mise Ã  jour (Original v1.0)" },
            { ELanguage::Spanish,  "Sin actualizaciÃ³n (Original v1.0)" },
            { ELanguage::Italian,  "Nessun aggiornamento (Originale v1.0)" }
        }
    },
    {
        "Installer_Page_SelectDLC",
        {
            { ELanguage::English,  "Add the sources for the DLC." },
            { ELanguage::Japanese, "DLCã®ã‚½ãƒ¼ã‚¹ã‚’è¿½åŠ " },
            { ELanguage::German,   "FÃ¼ge die Quellen fÃ¼r die Erweiterungen des Spiels hinzu." },
            { ELanguage::French,   "Ajouter les fichiers pour les DLCs." },
            { ELanguage::Spanish,  "AÃ±ade las fuentes para el DLC." },
            { ELanguage::Italian,  "Aggiungi le fonti per i DLC." }
        }
    },
    {
        "Installer_Page_CheckSpace",
        {
            { ELanguage::English,  "The content will be installed to the program's folder.\n\n" },
            { ELanguage::Japanese, "ã‚³ãƒ³ãƒ†ãƒ³ãƒ„ã¯ãƒ—ãƒ­ã‚°ãƒ©ãƒ ã®ãƒ•ã‚©ãƒ«ãƒ€ã«\nã‚¤ãƒ³ã‚¹ãƒˆãƒ¼ãƒ«ã•ã‚Œã¾ã™\n" },
            { ELanguage::German,   "Der Inhalt wird in dem Ordner des Programms installiert.\n" },
            { ELanguage::French,   "Le contenu sera installÃ© dans le mÃªme dossier que le programme.\n" },
            { ELanguage::Spanish,  "El contenido serÃ¡ instalado a la carpeta del programa.\n\n" },
            { ELanguage::Italian,  "Il contenuto verrÃ  installato nella cartella di questo programma.\n\n" }
        }
    },
    {
        "Installer_Page_Installing",
        {
            { ELanguage::English,  "Please wait while the content is being installed..." },
            { ELanguage::Japanese, "ã‚³ãƒ³ãƒ†ãƒ³ãƒ„ã®ã‚¤ãƒ³ã‚¹ãƒˆãƒ¼ãƒ«ä¸­ã¯ãŠå¾…ã¡\nãã ã•ã„" },
            { ELanguage::German,   "Bitte warten. Der Inhalt wird installiert..." },
            { ELanguage::French,   "Veuillez patienter pendant l'installation du contenu..." },
            { ELanguage::Spanish,  "Por favor, espera mientras el contenido se instala... " },
            { ELanguage::Italian,  "Attendi mentre il contenuto viene installato... " }
        }
    },
    {
        "Installer_Page_InstallSucceeded",
        {
            { ELanguage::English,  "Installation complete!\nThis project is brought to you by:" },
            { ELanguage::Japanese, "ã‚¤ãƒ³ã‚¹ãƒˆãƒ¼ãƒ«å®Œäº†ï¼\nãƒ—ãƒ­ã‚¸ã‚§ã‚¯ãƒˆåˆ¶ä½œï¼š" },
            { ELanguage::German,   "Installation abgeschlossen!\nDieses Projekt wird prÃ¤sentiert von:" },
            { ELanguage::French,   "Installation terminÃ©e !\nCe projet vous est prÃ©sentÃ©\npar :" },
            { ELanguage::Spanish,  "Â¡InstalaciÃ³n completada!\nEste proyecto ha sido posible gracias a:" },
            { ELanguage::Italian,  "Installazione completata!\nQuesto progetto Ã¨ stato creato da:" }
        }
    },
    {
        "Installer_Page_InstallFailed",
        {
            { ELanguage::English,  "Installation failed.\n\nError: " },
            { ELanguage::Japanese, "ã‚¤ãƒ³ã‚¹ãƒˆãƒ¼ãƒ«ã«å¤±æ•—ã—ã¾ã—ãŸ\n\nã‚¨ãƒ©ãƒ¼ï¼š " },
            { ELanguage::German,   "Installation fehlgeschlagen.\n\nFehler: " },
            { ELanguage::French,   "L'installation a Ã©chouÃ©.\n\nErreur : " },
            { ELanguage::Spanish,  "La instalaciÃ³n fallÃ³.\n\nError: " },
            { ELanguage::Italian,  "Installazione fallita.\n\nErrore: " }
        }
    },
    {
        "Installer_Step_Game",
        {
            { ELanguage::English,  "GAME" },
            { ELanguage::Japanese, "ã‚²ãƒ¼ãƒ " },
            { ELanguage::German,   "SPIEL" },
            { ELanguage::French,   "JEU" },
            { ELanguage::Spanish,  "JUEGO" },
            { ELanguage::Italian,  "GIOCO" }
        }
    },
    {
        "Installer_Step_RequiredSpace",
        {
            { ELanguage::English,  "Required space: %2.2f GiB" },
            { ELanguage::Japanese, "å¿…è¦ãªå®¹é‡: %2.2f GiB" },
            { ELanguage::German,   "BenÃ¶tigter Speicherplatz:\n%2.2f GiB" },
            { ELanguage::French,   "Espace nÃ©cessaire :\n%2.2f Gio" },
            { ELanguage::Spanish,  "Espacio necesario: %2.2f GiB" },
            { ELanguage::Italian,  "Spazio necessario: %2.2f GiB" }
        }
    },
    {
        "Installer_Step_AvailableSpace",
        {
            { ELanguage::English,  "Available space: %2.2f GiB" },
            { ELanguage::Japanese, "ä½¿ç”¨å¯èƒ½ãªå®¹é‡: %2.2f GiB" },
            { ELanguage::German,   "VerfÃ¼gbarer Speicherplatz:\n%2.2f GiB" },
            { ELanguage::French,   "Espace disponible :\n%2.2f Gio" },
            { ELanguage::Spanish,  "Espacio disponible: %2.2f GiB" },
            { ELanguage::Italian,  "Spazio disponibile: %2.2f GiB" }
        }
    },
    {
        "Installer_Button_Next",
        {
            { ELanguage::English,  "NEXT" },
            { ELanguage::Japanese, "æ¬¡ã¸" },
            { ELanguage::German,   "WEITER" },
            { ELanguage::French,   "SUIVANT" },
            { ELanguage::Spanish,  "SIGUIENTE" },
            { ELanguage::Italian,  "CONTINUA" }
        }
    },
    {
        "Installer_Button_Skip",
        {
            { ELanguage::English,  "SKIP" },
            { ELanguage::Japanese, "ã‚¹ã‚­ãƒƒãƒ—" },
            { ELanguage::German,   "ÃœBERSPRINGEN" },
            { ELanguage::French,   "IGNORER" },
            { ELanguage::Spanish,  "SALTAR" },
            { ELanguage::Italian,  "SALTA" }
        }
    },
    {
        "Installer_Button_Retry",
        {
            { ELanguage::English,  "RETRY" },
            { ELanguage::Japanese, "ãƒªãƒˆãƒ©ã‚¤" },
            { ELanguage::German,   "ERNEUT VERSUCHEN" },
            { ELanguage::French,   "RÃ‰ESSAYER" },
            { ELanguage::Spanish,  "REINTENTAR" },
            { ELanguage::Italian,  "RIPROVA" }
        }
    },
    {
        "Installer_Button_AddFiles",
        {
            { ELanguage::English,  "ADD FILES" },
            { ELanguage::Japanese, "ãƒ•ã‚¡ã‚¤ãƒ«ã‚’è¿½åŠ " },
            { ELanguage::German,   "DATEIEN HINZUFÃœGEN" },
            { ELanguage::French,   "AJOUTER DES FICHIERS" },
            { ELanguage::Spanish,  "AÃ‘ADIR ARCHIVOS" },
            { ELanguage::Italian,  "AGGIUNGI FILE" }
        }
    },
    {
        "Installer_Button_AddFolder",
        {
            { ELanguage::English,  "ADD FOLDER" },
            { ELanguage::Japanese, "ãƒ•ã‚©ãƒ«ãƒ€ã‚’è¿½åŠ " },
            { ELanguage::German,   "ORDNER HINZUFÃœGEN" },
            { ELanguage::French,   "AJOUTER UN DOSSIER" },
            { ELanguage::Spanish,  "AÃ‘ADIR CARPETA" },
            { ELanguage::Italian,  "AGGIUNGI CARTELLA" }
        }
    },
    {
        // Notes: message appears when using the "Add Files" option and choosing any file that is not an Xbox 360 game dump.
        "Installer_Message_InvalidFilesList",
        {
            { ELanguage::English,  "The following selected files are invalid:" },
            { ELanguage::Japanese, "é¸æŠžã—ãŸæ¬¡ã®ãƒ•ã‚¡ã‚¤ãƒ«ã¯ç„¡åŠ¹ã§ã™ï¼š" },
            { ELanguage::German,   "Die folgenden Dateien sind ungÃ¼ltig:" },
            { ELanguage::French,   "Les fichiers suivants ne sont pas valides :" },
            { ELanguage::Spanish,  "Los siguientes archivos no son vÃ¡lidos:" },
            { ELanguage::Italian,  "I seguenti file non sono validi:" }
        }
    },
    {
        // Notes: message appears in the event there are some invalid files after adding the DLC and moving onto the next step.
        "Installer_Message_InvalidFiles",
        {
            { ELanguage::English,  "Some of the files that have\nbeen provided are not valid.\n\nPlease make sure all the\nspecified files are correct\nand try again." },
            { ELanguage::Japanese, "æä¾›ã•ã‚ŒãŸãƒ•ã‚¡ã‚¤ãƒ«ã®ä¸€éƒ¨ãŒæœ‰åŠ¹ã§ã¯ã‚ã‚Šã¾ã›ã‚“\næŒ‡å®šã•ã‚ŒãŸãƒ•ã‚¡ã‚¤ãƒ«ãŒã™ã¹ã¦æ­£ã—ã„ã“ã¨ã‚’ç¢ºèªã—ã¦\nã‚‚ã†ä¸€åº¦ãŠè©¦ã—ãã ã•ã„" },
            { ELanguage::German,   "Einige Dateien, die bereitgestellt\nwurden sind ungÃ¼ltig.\n\nBitte stelle sicher, dass\ndie angegebenen Dateien korrekt\nsind und versuche es erneut." },
            { ELanguage::French,   "Certains fichiers fournis ne\nsont pas valides.\n\nVeuillez vous assurer que tous\nles fichiers spÃ©cifiÃ©s sont\ncorrects et rÃ©essayez." },
            { ELanguage::Spanish,  "Algunos de los archivos\nseleccionados no son vÃ¡lidos.\n\nPor favor, asegÃºrate de que\ntodos los archivos son correctos\ne intÃ©ntalo de nuevo.\n" },
            { ELanguage::Italian,  "Alcuni dei file che sono stati\nselezionati non sono validi.\n\nAssicurati che tutti\ni file sono quelli corretti\ne riprova." }
        }
    },
    {
        // Notes: message appears when a wrong game (not GTA IV) is selected
        "Installer_Message_WrongGame",
        {
            { ELanguage::English,  "WRONG GAME DETECTED" },
            { ELanguage::Japanese, "ç•°ãªã‚‹ã‚²ãƒ¼ãƒ ãŒæ¤œå‡ºã•ã‚Œã¾ã—ãŸ" },
            { ELanguage::German,   "FALSCHES SPIEL ERKANNT" },
            { ELanguage::French,   "MAUVAIS JEU DÃ‰TECTÃ‰" },
            { ELanguage::Spanish,  "JUEGO INCORRECTO DETECTADO" },
            { ELanguage::Italian,  "GIOCO SBAGLIATO RILEVATO" }
        }
    },
    {
        // Notes: message appears when correct game but wrong region version is selected
        "Installer_Message_WrongRegion",
        {
            { ELanguage::English,  "WRONG REGION DETECTED\n\nThis version of the game is from\na region that is not supported.\n\nPlease use the NTSC-U (US) version\nof Grand Theft Auto IV." },
            { ELanguage::Japanese, "éžå¯¾å¿œã®åœ°åŸŸç‰ˆã§ã™\n\nã“ã®ã‚²ãƒ¼ãƒ ã®ãƒãƒ¼ã‚¸ãƒ§ãƒ³ã¯\nã‚µãƒãƒ¼ãƒˆã•ã‚Œã¦ã„ãªã„åœ°åŸŸã®ã‚‚ã®ã§ã™\n\nã‚°ãƒ©ãƒ³ãƒ‰ãƒ»ã‚»ãƒ•ãƒˆãƒ»ã‚ªãƒ¼ãƒˆ IV ã®\nNTSC-Uï¼ˆUSï¼‰ç‰ˆã‚’ã”ä½¿ç”¨ãã ã•ã„" },
            { ELanguage::German,   "FALSCHE REGION ERKANNT\n\nDiese Version des Spiels stammt\naus einer nicht unterstÃ¼tzten Region.\n\nBitte verwende die NTSC-U (US)\nVersion von Grand Theft Auto IV." },
            { ELanguage::French,   "MAUVAISE RÃ‰GION DÃ‰TECTÃ‰E\n\nCette version du jeu provient\nd'une rÃ©gion non supportÃ©e.\n\nVeuillez utiliser la version NTSC-U (US)\nde Grand Theft Auto IV." },
            { ELanguage::Spanish,  "REGIÃ“N INCORRECTA DETECTADA\n\nEsta versiÃ³n del juego es de\nuna regiÃ³n no compatible.\n\nPor favor, usa la versiÃ³n NTSC-U (US)\nde Grand Theft Auto IV." },
            { ELanguage::Italian,  "REGIONE SBAGLIATA RILEVATA\n\nQuesta versione del gioco proviene\nda una regione non supportata.\n\nUtilizza la versione NTSC-U (US)\ndi Grand Theft Auto IV." }
        }
    },
    {
        // Notes: label for detected region in version validation dialog
        "Installer_Message_DetectedRegion",
        {
            { ELanguage::English,  "Detected" },
            { ELanguage::Japanese, "æ¤œå‡ºã•ã‚ŒãŸåœ°åŸŸ" },
            { ELanguage::German,   "Erkannt" },
            { ELanguage::French,   "DÃ©tectÃ©e" },
            { ELanguage::Spanish,  "Detectada" },
            { ELanguage::Italian,  "Rilevata" }
        }
    },
    {
        // Notes: label for required region in version validation dialog
        "Installer_Message_RequiredRegion",
        {
            { ELanguage::English,  "Required" },
            { ELanguage::Japanese, "å¿…è¦ãªåœ°åŸŸ" },
            { ELanguage::German,   "Erforderlich" },
            { ELanguage::French,   "Requise" },
            { ELanguage::Spanish,  "Requerida" },
            { ELanguage::Italian,  "Richiesta" }
        }
    },
    {
        // Notes: message appears when clicking the "Add Files" option for the first time.
        "Installer_Message_FilePickerTutorial",
        {
            { ELanguage::English,  "Select a digital dump with\ncontent from the game.\n\nThese files can be obtained from\nyour Xbox 360 hard drive by\nfollowing the instructions on\nthe GitHub page.\n\nFor choosing a folder with extracted\nand unmodified game files, use\nthe \"Add Folder\" option instead." },
            { ELanguage::Japanese, "ã‚²ãƒ¼ãƒ ã®ã‚³ãƒ³ãƒ†ãƒ³ãƒ„ã‚’å«ã‚€ ãƒ‡ã‚¸ã‚¿ãƒ«ãƒ€ãƒ³ãƒ—ã‚’é¸æŠžã—ã¦ãã ã•ã„\n\nã“ã‚Œã‚‰ã®ãƒ•ã‚¡ã‚¤ãƒ«ã¯ GitHubãƒšãƒ¼ã‚¸ã®æŒ‡ç¤ºã«å¾“ã£ã¦\nXbox 360ãƒãƒ¼ãƒ‰ãƒ‰ãƒ©ã‚¤ãƒ–ã‹ã‚‰å–å¾—ã§ãã¾ã™\n\næŠ½å‡ºã•ã‚ŒãŸå¤‰æ›´ã•ã‚Œã¦ã„ãªã„\nã‚²ãƒ¼ãƒ ãƒ•ã‚¡ã‚¤ãƒ«ã‚’å«ã‚€ãƒ•ã‚©ãƒ«ãƒ€ãƒ¼ã‚’é¸æŠžã™ã‚‹ã«ã¯\nä»£ã‚ã‚Šã«ã€Œãƒ•ã‚©ãƒ«ãƒ€ã®è¿½åŠ ã€ã‚ªãƒ—ã‚·ãƒ§ãƒ³ã‚’ä½¿ç”¨ã—ã¦ãã ã•ã„" },
            { ELanguage::German,   "WÃ¤hle einen digitalen Dump von dem Spiel.\n\nDie Dateien kÃ¶nnen Ã¼ber die Festplatte deiner\nXbox 360 erlangt werden.\nFolge hierfÃ¼r den Anweisungen auf der GitHub Seite.\n\nUm einen Ordner mit unmodifizierten Spieldateien auszuwÃ¤hlen, benutze die \"Ordner HinzufÃ¼gen\" Option stattdessen." },
            { ELanguage::French,   "SÃ©lectionnez une copie\ndÃ©matÃ©rialisÃ©e avec le contenu du\njeu de base.\n\nCes fichiers peuvent Ãªtre obtenus\nÃ  partir du disque dur de votre\nXbox 360 en suivant les\ninstructions de la page GitHub.\n\nPour choisir un dossier contenant\nles fichiers de jeu extraits et\nnon modifiÃ©s, utilisez plutÃ´t\nl'option \"Ajouter un dossier\"." },
            { ELanguage::Spanish,  "Selecciona una copia digital\ncon contenido del juego.\n\nPuedes obtener los archivos\nde tu disco duro de Xbox 360\nsiguiendo las instrucciones de\nla pÃ¡gina de GitHub.\n\nPara elegir una carpeta con\narchivos extraÃ­dos sin modificar,\nutiliza la opciÃ³n \"AÃ±adir Carpeta\"." },
            { ELanguage::Italian,  "Seleziona una copia digitale\ncon i contenuti del gioco.\n\nQuesti file possono essere ottenuti\ndall'hard drive della tua Xbox 360\nseguendo le istruzioni\nsulla pagina GitHub.\n\nPer selezionare una cartella\ncon file estratti e non modificati\nusa l'opzione \"Aggiungi cartella\"." }
        }
    },
    {
        // Notes: message appears when clicking the "Add Folder" option for the first time.
        "Installer_Message_FolderPickerTutorial",
        {
            { ELanguage::English,  "Select a folder that contains the\nunmodified files that have been\nextracted from the game.\n\nThese files can be obtained from\nyour Xbox 360 hard drive by\nfollowing the instructions on\nthe GitHub page.\n\nFor choosing a digital dump,\nuse the \"Add Files\" option instead." },
            { ELanguage::Japanese, "ã‚²ãƒ¼ãƒ ã‹ã‚‰æŠ½å‡ºã•ã‚ŒãŸå¤‰æ›´ã•ã‚Œã¦ã„ãªã„\nãƒ•ã‚¡ã‚¤ãƒ«ã‚’å«ã‚€ãƒ•ã‚©ãƒ«ãƒ€ã‚’é¸æŠžã—ã¦ãã ã•ã„\n\nã“ã‚Œã‚‰ã®ãƒ•ã‚¡ã‚¤ãƒ«ã¯ GitHubãƒšãƒ¼ã‚¸ã®æŒ‡ç¤ºã«å¾“ã£ã¦\nXbox 360ãƒãƒ¼ãƒ‰ãƒ‰ãƒ©ã‚¤ãƒ–ã‹ã‚‰å–å¾—ã§ãã¾ã™\n\nãƒ‡ã‚¸ã‚¿ãƒ«ãƒ€ãƒ³ãƒ—ã‚’é¸æŠžã™ã‚‹ã«ã¯\nä»£ã‚ã‚Šã«ã€Œãƒ•ã‚¡ã‚¤ãƒ«ã®è¿½åŠ ã€ã‚ªãƒ—ã‚·ãƒ§ãƒ³ã‚’ä½¿ç”¨ã—ã¦ãã ã•ã„" },
            { ELanguage::German,   "WÃ¤hle einen Ordner, der unmodifizierte Dateien, die vom Spiel extrahiert wurden enthÃ¤lt.\n\nDie Dateien kÃ¶nnen Ã¼ber die Festplatte deiner\nXbox 360 erlangt werden.\nFolge hierfÃ¼r den Anweisungen auf der GitHub Seite.\n\nUm einen digitalen Dump auszuwÃ¤hlen, benutze die \"Datei HinzufÃ¼gen\" Option stattdessen." },
            { ELanguage::French,   "SÃ©lectionnez un dossier contenant\nles fichiers extraits du jeu de\nbase.\n\nCes fichiers peuvent Ãªtre obtenus\nÃ  partir du disque dur de votre\nXbox 360 en suivant les\ninstructions de la page GitHub.\n\nPour choisir une copie\ndÃ©matÃ©rialisÃ©e, utilisez plutÃ´t\nl'option \"Ajouter des fichiers\"." },
            { ELanguage::Spanish,  "Selecciona una carpeta que\ncontenga los archivos sin\nmodificar extraÃ­dos del juego.\n\nPuedes obtener los archivos\nde tu disco duro de Xbox 360\nsiguiendo las instrucciones de\nla pÃ¡gina de GitHub.\n\nPara elegir una copia digital,\nutiliza la opciÃ³n \"AÃ±adir Archivos\"." },
            { ELanguage::Italian,  "Seleziona una cartella che contiene\ni file non modificati che sono stati\nestratti dal gioco.\n\nQuesti file possono essere ottenuti\ndall'hard drive della tua Xbox 360\nseguendo le istruzioni\nsulla pagina GitHub.\n\nPer selezionare una copia digitale\nusa l'opzione \"Aggiungi file\"." }
        }
    },
    {
        // Notes: message appears when choosing the Install option at the title screen when the user is missing DLC content.
        "Installer_Message_TitleMissingDLC",
        {
            { ELanguage::English,  "This will restart the game to\nallow you to install any DLC\nthat you are missing.\n\nWould you like to install missing\ncontent?" },
            { ELanguage::Japanese, "ã“ã‚Œã«ã‚ˆã‚Šã‚²ãƒ¼ãƒ ãŒå†èµ·å‹•ã—ä¸è¶³ã—ã¦ã„ã‚‹DLCã‚’\nã‚¤ãƒ³ã‚¹ãƒˆãƒ¼ãƒ«ã§ãã‚‹ã‚ˆã†ã«ãªã‚Šã¾ã™\n\nä¸è¶³ã—ã¦ã„ã‚‹ã‚³ãƒ³ãƒ†ãƒ³ãƒ„ã‚’\nã‚¤ãƒ³ã‚¹ãƒˆãƒ¼ãƒ«ã—ã¾ã™ã‹ï¼Ÿ" },
            { ELanguage::German,   "Das Spiel wird neu gestartet\num die Installation einer fehlenden\nErweiterung zu ermÃ¶glichen.\n\nMÃ¶chtest du den fehlenden\nInhalt installieren?" },
            { ELanguage::French,   "Cela redÃ©marrera le jeu pour vous\npermettre d'installer les DLC\nmanquants.\n\nSouhaitez-vous installer le\ncontenu manquant ?" },
            { ELanguage::Spanish,  "Esta opciÃ³n reiniciarÃ¡ el juego\npara permitirte instalar los DLC\nque falten.\n\nÂ¿Quieres instalar el contenido\nque falta?" },
            { ELanguage::Italian,  "Questa opzione riavviera il gioco\nper farti installare qualsiasi DLC\nche non hai installato.\n\nVuoi installare i DLC mancanti?" }
        }
    },
    {
        // Notes: message appears when choosing the Install option at the title screen when the user is not missing any content.
        "Installer_Message_Title",
        {
            { ELanguage::English,  "This restarts the game to\nallow you to install any DLC\nthat you may be missing.\n\nYou are not currently\nmissing any DLC.\n\nWould you like to proceed\nanyway?" },
            { ELanguage::Japanese, "ã“ã‚Œã«ã‚ˆã‚Šã‚²ãƒ¼ãƒ ãŒå†èµ·å‹•ã•ã‚Œ\nä¸è¶³ã—ã¦ã„ã‚‹DLCã‚’\nã‚¤ãƒ³ã‚¹ãƒˆãƒ¼ãƒ«ã§ãã‚‹ã‚ˆã†ã«ãªã‚Šã¾ã™\n\nç¾åœ¨ ä¸è¶³ã—ã¦ã„ã‚‹DLCã¯ã‚ã‚Šã¾ã›ã‚“\n\nãã‚Œã§ã‚‚ç¶šè¡Œã—ã¾ã™ã‹ï¼Ÿ" },
            { ELanguage::German,   "Das Spiel wird neu gestartet\num die Installation einer fehlenden\nErweiterung zu ermÃ¶glichen.\n\nEs kann keine weitere Erweiterung\ninstalliert werden.\n\nMÃ¶chtest du trotzdem fortfahren?" },
            { ELanguage::French,   "Cela redÃ©marrera le jeu pour vous\npermettre d'installer les DLC\nmanquants.\n\nIl ne vous manque aucun DLC.\n\nVoulez-vous quand mÃªme continuer ?" },
            { ELanguage::Spanish,  "Esto reiniciarÃ¡ el juego\npara permitirte instalar\nlos DLC que falten.\n\nActualmente, no falta ningÃºn\nDLC por instalarse.\n\nÂ¿Quieres continuar de todos\nmodos?" },
            { ELanguage::Italian,  "Questa opzione riavviera il gioco\nper farti installare qualsiasi DLC\nche non hai installato.\n\nHai giÃ  installato tutti i DLC.\n\nVuoi procedere comunque?" }
        }
    },
    {
        // Notes: message appears when user chooses "Quit" on the first available installation screen.
        "Installer_Message_Quit",
        {
            { ELanguage::English,  "Exit the installer.\nOK?" },
            { ELanguage::Japanese, "ã‚¤ãƒ³ã‚¹ãƒˆãƒ¼ãƒ©ãƒ¼ã‚’çµ‚äº†ã—ã¾ã™\nã‚ˆã‚ã—ã„ã§ã™ã‹ï¼Ÿ" },
            { ELanguage::German,   "Die Installation verlassen.\nOK?" },
            { ELanguage::French,   "Quitter l'installateur.\nOK ?" },
            { ELanguage::Spanish,  "Â¿Salir del instalador?" },
            { ELanguage::Italian,  "Esci dall'installatore.\nOK?" }
        }
    },
    {
        // Notes: message appears when user chooses "Cancel" during installation.
        "Installer_Message_Cancel",
        {
            { ELanguage::English,  "Cancel the installation.\nOK?" },
            { ELanguage::Japanese, "ã‚¤ãƒ³ã‚¹ãƒˆãƒ¼ãƒ«ã‚’ã‚­ãƒ£ãƒ³ã‚»ãƒ«ã—ã¾ã™\nã‚ˆã‚ã—ã„ã§ã™ã‹ï¼Ÿ" },
            { ELanguage::German,   "Die Installation abbrechen.\nOK?" },
            { ELanguage::French,   "Annuler l'installation.\nOK ?" },
            { ELanguage::Spanish,  "Â¿Cancelar la instalaciÃ³n?" },
            { ELanguage::Italian,  "Annulla l'installazione.\nOK?" }
        }
    },
    {
        // Notes: message appears when pressing B at the title screen.
        "Title_Message_Quit",
        {
            { ELanguage::English,  "Exit the game.\nOK?" },
            { ELanguage::Japanese, "ã‚²ãƒ¼ãƒ ã‚’çµ‚äº†ã—ã¾ã™\nã‚ˆã‚ã—ã„ã§ã™ã‹ï¼Ÿ" },
            { ELanguage::German,   "Das Spiel verlassen.\nOK?" },
            { ELanguage::French,   "Quitter le jeu.\nOK ?" },
            { ELanguage::Spanish,  "Â¿Salir del juego?" },
            { ELanguage::Italian,  "Esci dal gioco.\nOK?" }
        }
    },
    {
        // Notes: message appears when ACH-DATA is corrupted (mismatching file size, bad signature, incorrect version or invalid checksum) upon pressing start at the title screen.
        // To make this occur, open the file in any editor and just remove a large chunk of data.
        "Title_Message_AchievementDataCorrupt",
        {
            { ELanguage::English,  "The achievement data appears to be\ncorrupted and cannot be loaded.\n\nProceeding from this point will\nclear your achievement data." },
            { ELanguage::Japanese, "å®Ÿç¸¾ãƒ‡ãƒ¼ã‚¿ãŒç ´æã—ã¦ã„ã‚‹ãŸã‚\nèª­ã¿è¾¼ã‚€ã“ã¨ãŒã§ãã¾ã›ã‚“\n\nã“ã®å…ˆã«é€²ã‚€ã¨å®Ÿç¸¾ãƒ‡ãƒ¼ã‚¿ãŒ\næ¶ˆåŽ»ã•ã‚Œã¾ã™" },
            { ELanguage::German,   "Die Erfolgsdaten sind mÃ¶glicherweise\nfehlerhaft und kÃ¶nnen nicht\ngeladen werden.\n\nDurch das Fortfahren werden\ndeine bisherigen Erfolgsdaten gelÃ¶scht." },
            { ELanguage::French,   "Les donnÃ©es des succÃ¨s semblent Ãªtre\nendommagÃ©es et ne peuvent Ãªtre\nchargÃ©es.\n\nSi vous continuez, vos donnÃ©es\nseront Ã©crasÃ©es." },
            { ELanguage::Spanish,  "Los datos de logros parecen estar\ncorruptos y no pueden cargarse.\n\nContinuar a partir de este punto\neliminarÃ¡ los datos de logros." },
            { ELanguage::Italian,  "I file degli obiettivi sembrano danneggiati\ne non possono essere caricati.\n\nSe prosegui da questo punto\ni tuoi obiettivi verranno cancellati." }
        }
    },
    {
        // Notes: message appears when ACH-DATA cannot be loaded upon pressing start at the title screen.
        // To make this occur, lock the ACH-DATA file using an external program so that it cannot be accessed by the game.
        "Title_Message_AchievementDataIOError",
        {
            { ELanguage::English,  "The achievement data could not be loaded.\nYour achievements will not be saved." },
            { ELanguage::Japanese, "å®Ÿç¸¾ãƒ‡ãƒ¼ã‚¿ã‚’èª­ã¿è¾¼ã‚ã¾ã›ã‚“ã§ã—ãŸ\nå®Ÿç¸¾ã¯ä¿å­˜ã•ã‚Œã¾ã›ã‚“" },
            { ELanguage::German,   "Die Erfolgsdaten konnten nicht geladen werden.\nDeine Erfolge werden nicht gespeichert." },
            { ELanguage::French,   "Les donnÃ©es des succÃ¨s ne\npeuvent Ãªtre chargÃ©es.\nVos succÃ¨s ne seront pas\nsauvegardÃ©s." },
            { ELanguage::Spanish,  "Los datos de logros no pueden cargarse.\nTus logros no serÃ¡n guardados." },
            { ELanguage::Italian,  "I file degli obiettivi non possono essere caricati.\nI tuoi obiettivi non verranno salvati." }
        }
    },
    {
        "Title_Message_UpdateAvailable",
        {
            { ELanguage::English,  "An update is available!\n\nWould you like to visit the\nreleases page to download it?" },
            { ELanguage::Japanese, "ã‚¢ãƒƒãƒ—ãƒ‡ãƒ¼ãƒˆãŒåˆ©ç”¨å¯èƒ½ã§ã™\n\nãƒªãƒªãƒ¼ã‚¹ãƒšãƒ¼ã‚¸ã«ã‚¢ã‚¯ã‚»ã‚¹ã—ã¦\nãƒ€ã‚¦ãƒ³ãƒ­ãƒ¼ãƒ‰ã—ã¾ã™ã‹ï¼Ÿ" },
            { ELanguage::German,   "Ein Update ist verfÃ¼gbar!\n\nMÃ¶chtest du die Release-Seite\nbesuchen um es herunterzuladen?" },
            { ELanguage::French,   "Une mise Ã  jour est disponible !\n\nVoulez-vous visiter la page\ndes mises Ã  jour pour la\ntÃ©lÃ©charger ?" },
            { ELanguage::Spanish,  "Â¡Hay una actualizaciÃ³n disponible!\n\nÂ¿Quieres ir a la pÃ¡gina\npara descargarla?" },
            { ELanguage::Italian,  "Ãˆ disponibile un aggiornamento!\n\nVuoi visitare la pagina releases\nper scaricarlo?" }
        }
    },
    {
        "Video_BackendError",
        {
            { ELanguage::English,  "Unable to create a D3D12 (Windows) or Vulkan backend.\n\nPlease make sure that:\n\n- Your system meets the minimum requirements.\n- Your GPU drivers are up to date.\n- Your operating system is on the latest version available." },
            { ELanguage::Japanese, "D3D12 (Windows)ã¾ãŸã¯\nVulkanãƒãƒƒã‚¯ã‚¨ãƒ³ãƒ‰ã‚’ä½œæˆã§ãã¾ã›ã‚“\n\næ¬¡ã®ç‚¹ã‚’ç¢ºèªã—ã¦ãã ã•ã„ï¼š\n\nâ€»ã‚·ã‚¹ãƒ†ãƒ ãŒæœ€å°è¦ä»¶ã‚’æº€ãŸã—ã¦ã„ã‚‹\nâ€»GPUãƒ‰ãƒ©ã‚¤ãƒãƒ¼ãŒæœ€æ–°ã§ã‚ã‚‹\nâ€»ã‚ªãƒšãƒ¬ãƒ¼ãƒ†ã‚£ãƒ³ã‚°ã‚·ã‚¹ãƒ†ãƒ ãŒæœ€æ–°ãƒãƒ¼ã‚¸ãƒ§ãƒ³ã§ã‚ã‚‹" },
            { ELanguage::German,   "Es ist nicht mÃ¶glich, ein D3D12 (Windows) oder Vulkan-Backend zu erstellen.\n\nBitte stelle sicher, dass:\n\n- Dein System die Mindestanforderungen erfÃ¼llt.\n- Deine GPU-Treiber auf dem neuesten Stand sind.\n- Dein Betriebssystem auf der neuesten verfÃ¼gbaren Version ist." },
            { ELanguage::French,   "Impossible de crÃ©er un backend D3D12 (Windows) ou Vulkan.\n\nVeuillez vous assurer que :\n\n- Votre systÃ¨me rÃ©pond aux critÃ¨res minimums requis.\n- Les pilotes de votre processeur graphique sont Ã  jour.\n- Votre systÃ¨me d'exploitation est Ã  jour." },
            { ELanguage::Spanish,  "No se puede crear un entorno de D3D12 (Windows) o de Vulkan.\n\nPor favor, asegÃºrate de que:\n\n- Tu equipo cumple con los requisitos mÃ­nimos.\n- Los drivers de tu tarjeta grÃ¡fica estÃ¡n actualizados.\n- Tu sistema operativo estÃ¡ actualizado a la Ãºltima versiÃ³n.\n" },
            { ELanguage::Italian,  "Impossibile creare un backend D3D12 (Windows) o Vulkan.\n\nAssicurati che:\n\n- Il tuo sistema soddisfi i requisiti minimi.\n- I driver della scheda grafica siano aggiornati.\n- Il tuo sistema operativo sia aggiornato." }
        }
    },
    {
        "System_Win32_MissingDLLs",
        {
            { ELanguage::English,  "The module \"%s\" could not be found.\n\nPlease make sure that:\n\n- You extracted this copy of Liberty Recompiled fully and not just the *.exe file.\n- You are not running Liberty Recompiled from a *.zip file." },
            { ELanguage::Japanese, "ãƒ¢ã‚¸ãƒ¥ãƒ¼ãƒ«\"%s\"ãŒè¦‹ã¤ã‹ã‚Šã¾ã›ã‚“ã§ã—ãŸ\n\næ¬¡ã®ç‚¹ã‚’ç¢ºèªã—ã¦ãã ã•ã„ï¼š\n\nâ€»Liberty Recompiledã®*.exeãƒ•ã‚¡ã‚¤ãƒ«ã ã‘ã‚’æŠ½å‡ºã—ã¦ã„ãªãã€ ã‚³ãƒ”ãƒ¼ã‚’å®Œå…¨ã«æŠ½å‡ºã—ã¦ã‚‹ã“ã¨\nâ€»Liberty Recompiledã‚’*.zipãƒ•ã‚¡ã‚¤ãƒ«ã‹ã‚‰å®Ÿè¡Œã—ã¦ã„ãªã„ã“ã¨" },
            { ELanguage::German,   "Das Modul \"%s\" konnte nicht gefunden werden.\n\nBitte stelle sicher, dass:\n\n- Diese Kopie von Liberty Recompiled vollstÃ¤ndig entpackt wurde und nicht nur die *.exe-Datei.\n- Liberty Recompiled nicht direkt aus einer *.zip-Datei ausgefÃ¼hrt wird." },
            { ELanguage::French,   "Le module \"%s\" n'a pas pu Ãªtre trouvÃ©.\n\nVeuillez vous assurer que :\n\n- Vous avez extrait Liberty Recompiled dans son entiÃ¨retÃ© et pas seulement le fichier *.exe.\n- Vous n'exÃ©cutez pas Liberty Recompiled Ã  partir d'un fichier *.zip." },
            { ELanguage::Spanish,  "No se pudo encontrar el mÃ³dulo \"%s\".\n\nAsegÃºrese de que:\n\n- Ha extraido esta copia de Liberty Recompiled por completo y no solo el archivo *.exe.\n- No estÃ¡ ejecutando Liberty Recompiled desde un archivo *.zip." },
            { ELanguage::Italian,  "Impossibile trovare il modulo \"%s\".\n\nAssicurati che:\n\n- Hai estratto questa copia di Liberty Recompiled correttamente e non solo il file *.exe.\n- Non stai eseguendo Liberty Recompiled da un file *.zip." }
        }
    },
    {
        "System_MemoryAllocationFailed",
        {
            { ELanguage::English,  "Failed to allocate game memory.\n\nPlease make sure that:\n\n- You meet the minimum system requirements (8 GB).\n- Your page file is configured with at least 4-8 GB of virtual memory." },
            { ELanguage::Japanese, "ã‚²ãƒ¼ãƒ ãƒ¡ãƒ¢ãƒªã®å‰²ã‚Šå½“ã¦ã«å¤±æ•—ã—ã¾ã—ãŸ\n\næ¬¡ã®ç‚¹ã‚’ç¢ºèªã—ã¦ãã ã•ã„ï¼š\n\nâ€»æœ€å°ã‚·ã‚¹ãƒ†ãƒ è¦ä»¶ï¼ˆ8 GBï¼‰ã‚’æº€ãŸã—ã¦ã„ã‚‹ã“ã¨\nâ€»ãƒšãƒ¼ã‚¸ãƒ•ã‚¡ã‚¤ãƒ«ã«å°‘ãªãã¨ã‚‚4ï½ž8 GBã®ä»®æƒ³ãƒ¡ãƒ¢ãƒªãŒè¨­å®šã•ã‚Œã¦ã„ã‚‹ã“ã¨" },
            { ELanguage::German,   "Fehler beim Zuweisen des Spielspeichers.\n\nBitte stelle sicher, dass:\n\n- Die Mindestanforderungen fÃ¼r das System erfÃ¼llt sind (8 GB).\n- Die Auslagerungsdatei mit mindestens 4-8 GB virtuellem Speicher konfiguriert ist." },
            { ELanguage::French,   "Ã‰chec d'allocation de la mÃ©moire du jeu.\n\nVeuillez vous assurer que :\n\n- Vous disposez de la configuration minimale requise (8 Go).\n- Votre fichier d'Ã©change est configurÃ© avec au moins 4 Ã  8 Go de mÃ©moire virtuelle." },
            { ELanguage::Spanish,  "Fallo al asignar memoria del juego.\n\nPor favor, asegÃºrate de que:\n\n- Cumples los requisitos mÃ­nimos del sistema (8 GB).\n- Tu archivo de pÃ¡ginaciÃ³n estÃ¡ configurado con al menos 4 u 8 GB de memoria virtual." },
            { ELanguage::Italian,  "Impossibile allocare la memoria per il gioco.\n\nAssicurati che:\n\n- Soddisfi i requisiti minimi di sistema (8 GB).\n- Il tuo file di paging sia configurato con almeno 4 o 8 GB di memoria virtuale." }
        }
    },
    {
        "IntegrityCheck_Success",
        {
            { ELanguage::English,  "Installation check has finished.\n\nAll files seem to be correct.\n\nThe game will now close. Remove the launch argument to play the game." },
            { ELanguage::Japanese, "ã‚¤ãƒ³ã‚¹ãƒˆãƒ¼ãƒ«ãƒã‚§ãƒƒã‚¯ãŒçµ‚äº†ã—ã¾ã—ãŸ\n\nã™ã¹ã¦ã®ãƒ•ã‚¡ã‚¤ãƒ«ã¯æ­£ã—ã„ã‚ˆã†ã§ã™\n\nã‚²ãƒ¼ãƒ ã¯çµ‚äº†ã—ã¾ã™ã€ã‚²ãƒ¼ãƒ ã‚’ãƒ—ãƒ¬ã‚¤ã™ã‚‹ã«ã¯èµ·å‹•å¼•æ•°ã‚’å‰Šé™¤ã—ã¦ãã ã•ã„" },
            { ELanguage::German,  "Die Installation wurde Ã¼berprÃ¼ft.\n\nAlle Dateien scheinen korrekt zu sein.\n\nDas Spiel wird nun geschlossen. Entferne die Startoption, um das Spiel zu spielen." },
            { ELanguage::French,  "La vÃ©rification de l'installation est terminÃ©e.\n\nTous les fichiers semblent corrects.\n\nL'application va maintenant se fermer. Retirez l'argument de lancement pour pouvoir lancer le jeu." },
            { ELanguage::Spanish,  "La verificaciÃ³n de la instalaciÃ³n ha terminado.\n\nTodos los archivos parecen correctos.\n\nEl juego se cerrarÃ¡ ahora. Elimina el argumento de lanzamiento para jugar al juego." },
            { ELanguage::Italian,  "La verifica dei file d'installazione Ã¨ terminata.\n\nTutti i file sembrano corretti.\n\nIl gioco si chiuderÃ . Rimuovi l'argomento di avvio per poter giocare." }
        }
    },
    {
        "IntegrityCheck_Failed",
        {
            { ELanguage::English,  "Installation check has failed.\n\nError: %s\n\nThe game will now close. Try reinstalling the game by using the --install launch argument." },
            { ELanguage::Japanese, "ã‚¤ãƒ³ã‚¹ãƒˆãƒ¼ãƒ«ãƒã‚§ãƒƒã‚¯ã«å¤±æ•—ã—ã¾ã—ãŸ\n\nã‚¨ãƒ©ãƒ¼ï¼š%s\n\nã‚²ãƒ¼ãƒ ã¯çµ‚äº†ã—ã¾ã™ã€--install èµ·å‹•å¼•æ•°ã‚’ä½¿ç”¨ã—ã¦ã‚²ãƒ¼ãƒ ã‚’å†ã‚¤ãƒ³ã‚¹ãƒˆãƒ¼ãƒ«ã—ã¦ãã ã•ã„" },
            { ELanguage::German,  "Die InstallationsprÃ¼fung ist fehlgeschlagen.\n\nFehler: %s\n\nDas Spiel wird nun geschlossen. Versuche das Spiel durch Verwendung der Startoption --install neu zu installieren." },
            { ELanguage::French,  "La vÃ©rification de l'installation a Ã©chouÃ©.\n\nErreur : %s\n\nL'application va maintenant se fermer. Essayez de rÃ©installer le jeu en utilisant l'argument de lancement --install." },
            { ELanguage::Spanish,  "La verificaciÃ³n de la instalaciÃ³n ha fallado.\n\nError: %s\n\nEl juego se cerrarÃ¡ ahora. Intenta reinstalar el juego utilizando el argumento de lanzamiento --install." },
            { ELanguage::Italian,  "La verifica dei file d'installazione non Ã¨ andata a buon fine.\n\nErrore: %s\n\nIl gioco si chiuderÃ . Prova a reinstallare il gioco utilizzando l'argomento di avvio --install." }
        }
    },
    {
        "Common_OK",
        {
            { ELanguage::English,  "OK" },
            { ELanguage::Japanese, "OK" },
            { ELanguage::German,   "OK" },
            { ELanguage::French,   "OK" },
            { ELanguage::Spanish,  "OK" },
            { ELanguage::Italian,  "OK" }
        }
    },
    {
        "Common_On",
        {
            { ELanguage::English,  "On" },
            { ELanguage::Japanese, "ã‚ªãƒ³" },
            { ELanguage::German,   "An" },
            { ELanguage::French,   "Oui" },
            { ELanguage::Spanish,  "Act." },
            { ELanguage::Italian,  "SÃ¬" }
        }
    },
    {
        "Common_Off",
        {
            { ELanguage::English,  "Off" },
            { ELanguage::Japanese, "ã‚ªãƒ•" },
            { ELanguage::German,   "Aus" },
            { ELanguage::French,   "Non" },
            { ELanguage::Spanish,  "Desact." },
            { ELanguage::Italian,  "No" }
        }
    },
    {
        "Common_Yes",
        {
            { ELanguage::English,  "Yes" },
            { ELanguage::Japanese, "ã¯ã„" },
            { ELanguage::German,   "Ja" },
            { ELanguage::French,   "Oui" },
            { ELanguage::Spanish,  "SÃ­" },
            { ELanguage::Italian,  "SÃ¬" }
        }
    },
    {
        "Common_No",
        {
            { ELanguage::English,  "No" },
            { ELanguage::Japanese, "ã„ã„ãˆ" },
            { ELanguage::German,   "Nein" },
            { ELanguage::French,   "Non" },
            { ELanguage::Spanish,  "No" },
            { ELanguage::Italian,  "No" }
        }
    },
    {
        "Common_Next",
        {
            { ELanguage::English,  "Next" },
            { ELanguage::Japanese, "æ¬¡ã¸" },
            { ELanguage::German,   "Weiter" },
            { ELanguage::French,   "Suivant" },
            { ELanguage::Spanish,  "Siguiente" },
            { ELanguage::Italian,  "Avanti" }
        }
    },
    {
        "Common_Select",
        {
            { ELanguage::English,  "Select" },
            { ELanguage::Japanese, "æ±ºå®š" },
            { ELanguage::German,   "AuswÃ¤hlen" },
            { ELanguage::French,   "SÃ©lectionner" },
            { ELanguage::Spanish,  "Seleccionar" },
            { ELanguage::Italian,  "Seleziona" }
        }
    },
    {
        "Common_Back",
        {
            { ELanguage::English,  "Back" },
            { ELanguage::Japanese, "æˆ»ã‚‹" },
            { ELanguage::German,   "ZurÃ¼ck" },
            { ELanguage::French,   "Retour" },
            { ELanguage::Spanish,  "AtrÃ¡s" },
            { ELanguage::Italian,  "Indietro" }
        }
    },
    {
        "Common_Quit",
        {
            { ELanguage::English,  "Quit" },
            { ELanguage::Japanese, "ã‚„ã‚ã‚‹" },
            { ELanguage::German,   "Abbrechen" },
            { ELanguage::French,   "Annuler" },
            { ELanguage::Spanish,  "Cancelar" },
            { ELanguage::Italian,  "Annulla" }
        }
    },
    {
        "Common_Cancel",
        {
            { ELanguage::English,  "Cancel" },
            { ELanguage::Japanese, "ã‚­ãƒ£ãƒ³ã‚»ãƒ«" },
            { ELanguage::German,   "Abbrechen" },
            { ELanguage::French,   "Annuler" },
            { ELanguage::Spanish,  "Cancelar" },
            { ELanguage::Italian,  "Annulla" }
        }
    },
    {
        "Common_Reset",
        {
            { ELanguage::English,  "Reset" },
            { ELanguage::Japanese, "ãƒªã‚»ãƒƒãƒˆ" },
            { ELanguage::German,   "ZurÃ¼cksetzen" },
            { ELanguage::French,   "Par dÃ©faut" },
            { ELanguage::Spanish,  "Restablecer" },
            { ELanguage::Italian,  "Ripristina" }
        }
    },
    {
        "Common_Switch",
        {
            { ELanguage::English,  "Switch" },
            { ELanguage::Japanese, "ãã‚Šã‹ãˆ" },
            { ELanguage::German,   "Wechseln" },
            { ELanguage::French,   "Changer" },
            { ELanguage::Spanish,  "Cambiar" },
            { ELanguage::Italian,  "Cambia" }
        }
    },
    {
        "Button_Cancel",
        {
            { ELanguage::English, "${picture(button_b)}${locale(Common_Cancel)}" },
            { ELanguage::Spanish, "${picture(button_b)} ${locale(Common_Cancel)}" }
        }
    },
    {
        "Button_Back",
        {
            { ELanguage::English, "${picture(button_b)}${locale(Common_Back)}" },
            { ELanguage::Spanish, "${picture(button_b)} ${locale(Common_Back)}" }
        }
    },
    {
        "Button_Select",
        {
            { ELanguage::English, "${picture(button_a)}${locale(Common_Select)}" },
            { ELanguage::Spanish, "${picture(button_a)} ${locale(Common_Select)}" },
        }
    },
    {
        "Button_SelectQuit",
        {
            { ELanguage::English, "${picture(button_a)}${locale(Common_Select)}  ${picture(button_b)}${locale(Common_Quit)}" },
            { ELanguage::German,  "${picture(button_a)}${locale(Common_Select)}ã€€ã€€${picture(button_b)}${locale(Common_Quit)}" },
            { ELanguage::Spanish, "${picture(button_a)} ${locale(Common_Select)}  ${picture(button_b)} ${locale(Common_Quit)}" },
        }
    },
    {
        "Button_SelectBack",
        {
            { ELanguage::English, "${picture(button_a)}${locale(Common_Select)}  ${picture(button_b)}${locale(Common_Back)}" },
            { ELanguage::German,  "${picture(button_a)}${locale(Common_Select)}ã€€ã€€${picture(button_b)}${locale(Common_Back)}" },
            { ELanguage::Spanish, "${picture(button_a)} ${locale(Common_Select)}  ${picture(button_b)} ${locale(Common_Back)}" },
        }
    },
    {
        "Button_ResetSelectBack",
        {
            { ELanguage::English, "${picture(button_x)}${locale(Common_Reset)}  ${picture(button_a)}${locale(Common_Select)}  ${picture(button_b)}${locale(Common_Back)}" },
            { ELanguage::German,  "${picture(button_x)}${locale(Common_Reset)}ã€€ã€€${picture(button_a)}${locale(Common_Select)}ã€€ã€€${picture(button_b)}${locale(Common_Back)}" },
            { ELanguage::Spanish, "${picture(button_x)} ${locale(Common_Reset)}  ${picture(button_a)} ${locale(Common_Select)}  ${picture(button_b)} ${locale(Common_Back)}" },
        }
    },
};

std::string& Localise(const std::string_view& key)
{
    auto localeFindResult = g_locale.find(key);
    if (localeFindResult != g_locale.end())
    {
        auto languageFindResult = localeFindResult->second.find(Config::Language);
        if (languageFindResult == localeFindResult->second.end())
            languageFindResult = localeFindResult->second.find(ELanguage::English);

        if (languageFindResult != localeFindResult->second.end())
            return languageFindResult->second;
    }

    return g_localeMissing;
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
