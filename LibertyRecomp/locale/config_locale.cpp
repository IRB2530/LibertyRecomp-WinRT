#include <user/config.h>

/*
    !!!!!!!!!!!!!!!!!!!!!!!!!!!!!! LOCALISATION NOTES !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

    - Ensure brand names are always presented on the same line.

      Correct:
      This is a string that contains a brand name like
      Xbox 360, which is one of the two consoles to have a port of
      SONIC THE HEDGEHOG.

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

#define CONFIG_DEFINE_LOCALE(name) \
    CONFIG_LOCALE g_##name##_locale =

#define CONFIG_DEFINE_ENUM_LOCALE(type) \
    CONFIG_ENUM_LOCALE(type) g_##type##_locale =

CONFIG_DEFINE_LOCALE(Language)
{
    { ELanguage::English,  { "Language", "Change the language used for text." } },
    { ELanguage::Japanese, { "è¨€èªž", "ã‚²ãƒ¼ãƒ å†…ã®è¡¨ç¤ºè¨€èªžã‚’å¤‰æ›´ã§ãã¾ã™" } },
    { ELanguage::German,   { "Sprache", "Ã„ndere die Textsprache." } },
    { ELanguage::French,   { "Langue", "Modifier la langue utilisÃ©e pour le texte." } },
    { ELanguage::Spanish,  { "Idioma", "Cambia el idioma utilizado para los textos." } },
    { ELanguage::Italian,  { "Lingua", "Cambia la lingua utilizzata per il testo." } }
};

// Notes: do not localise this.
CONFIG_DEFINE_ENUM_LOCALE(ELanguage)
{
    {
        ELanguage::English,
        {
            { ELanguage::English,  { "English", "" } },
            { ELanguage::Japanese, { "æ—¥æœ¬èªž", "" } },
            { ELanguage::German,   { "Deutsch", "" } },
            { ELanguage::French,   { "FranÃ§ais", "" } },
            { ELanguage::Spanish,  { "EspaÃ±ol", "" } },
            { ELanguage::Italian,  { "Italiano", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(VoiceLanguage)
{
    { ELanguage::English, { "Voice Language", "Change the language used for character voices." } },
    { ELanguage::Japanese, { "éŸ³å£°è¨€èªž", "ã‚²ãƒ¼ãƒ å†…ã®éŸ³å£°è¨€èªžã‚’å¤‰æ›´ã§ãã¾ã™" } },
    { ELanguage::German,   { "Stimmeinstellung", "Ã„ndere die Sprache, die fÃ¼r Charakterstimmen benutzt wird." } },
    { ELanguage::French,   { "Langue de doublage", "Modifie la langue utilisÃ©e pour la voix des personnages." } },
    { ELanguage::Spanish,  { "Idioma de voz", "Cambia el idioma utilizado para las voces de los personajes." } },
    { ELanguage::Italian,  { "Lingua delle voci", "Modifica la lingua utilizzata per le voci dei personaggi." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EVoiceLanguage)
{
    {
        ELanguage::English,
        {
            { EVoiceLanguage::English,  { "English", "" } },
            { EVoiceLanguage::Japanese, { "Japanese", "" } }
        }
    },
    {
        ELanguage::Japanese,
        {
            { EVoiceLanguage::English,  { "è‹±èªž", "" } },
            { EVoiceLanguage::Japanese, { "æ—¥æœ¬èªž", "" } }
        }
    },
    {
        ELanguage::German,
        {
            { EVoiceLanguage::English,  { "Englisch", "" } },
            { EVoiceLanguage::Japanese, { "Japanisch", "" } }
        }
    },
    {
        ELanguage::French,
        {
            { EVoiceLanguage::English,  { "Anglais", "" } },
            { EVoiceLanguage::Japanese, { "Japonais", "" } }
        }
    },
    {
        ELanguage::Spanish,
        {
            { EVoiceLanguage::English,  { "InglÃ©s", "" } },
            { EVoiceLanguage::Japanese, { "JaponÃ©s", "" } }
        }
    },
    {
        ELanguage::Italian,
        {
            { EVoiceLanguage::English,  { "Inglese", "" } },
            { EVoiceLanguage::Japanese, { "Giapponese", "" } }
        }
    },
};

CONFIG_DEFINE_LOCALE(Subtitles)
{
    { ELanguage::English,  { "Subtitles", "Show subtitles during dialogue." } },
    { ELanguage::Japanese, { "å­—å¹•", "å­—å¹•ã®è¡¨ç¤ºã‚’é¸æŠžã§ãã¾ã™" } },
    { ELanguage::German,   { "Untertitel", "Zeige Untertitel bei Dialogen." } },
    { ELanguage::French,   { "Sous-titres", "Affiche les sous-titres pendant les dialogues." } },
    { ELanguage::Spanish,  { "SubtÃ­tulos", "Muestra subtÃ­tulos durante los diÃ¡logos." } },
    { ELanguage::Italian,  { "Sottotitoli", "Mostra i sottotitoli durante i dialoghi." } }
};

CONFIG_DEFINE_LOCALE(Hints)
{
    { ELanguage::English,  { "Hints", "Show hints during gameplay." } },
    { ELanguage::Japanese, { "ãƒ’ãƒ³ãƒˆãƒªãƒ³ã‚°", "ã‚²ãƒ¼ãƒ å†…ã«ãƒ’ãƒ³ãƒˆãƒªãƒ³ã‚°ã‚’è¡¨ç¤ºã™ã‚‹ã‹é¸æŠžã§ãã¾ã™" } },
    { ELanguage::German,   { "Hinweise", "Zeige Hinweise wÃ¤hrend des Spiels." } },
    { ELanguage::French,   { "Indices", "Affiche les indices pendant le jeu." } },
    { ELanguage::Spanish,  { "Pistas", "Muestra pistas durante el juego." } },
    { ELanguage::Italian,  { "Indizi", "Mostra degli indizzi durante il gioco." } }
};

CONFIG_DEFINE_LOCALE(ControlTutorial)
{
    { ELanguage::English,  { "Control Tutorial", "Show controller hints during gameplay." } },
    { ELanguage::Japanese, { "ã‚¢ã‚¯ã‚·ãƒ§ãƒ³ãƒŠãƒ“", "ã‚²ãƒ¼ãƒ å†…ã«ã‚¢ã‚¯ã‚·ãƒ§ãƒ³ãƒŠãƒ“ã‚’è¡¨ç¤ºã™ã‚‹ã‹é¸æŠžã§ãã¾ã™" } },
    { ELanguage::German,   { "Steuerungsanleitung", "Zeige Steuerungshinweise wÃ¤hrend des Spiels." } },
    { ELanguage::French,   { "Indication des commandes", "Affiche les indications des commandes pendant le jeu." } },
    { ELanguage::Spanish,  { "Tutorial de controles", "Muestra pistas de controles durante el juego." } },
    { ELanguage::Italian,  { "Tutorial dei comandi", "Mostra i tutorial dei comandi durante il gioco." } }
};

CONFIG_DEFINE_LOCALE(Autosave)
{
    { ELanguage::English,  { "Autosave", "Save the game automatically at manual save points." } },
    { ELanguage::Japanese, { "ã‚ªãƒ¼ãƒˆã‚»ãƒ¼ãƒ–", "æ‰‹å‹•ã‚»ãƒ¼ãƒ–ãƒã‚¤ãƒ³ãƒˆã§ã‚²ãƒ¼ãƒ ã‚’è‡ªå‹•çš„ã«ã‚»ãƒ¼ãƒ–ã—ã¾ã™" } },
    { ELanguage::German,   { "Automatisches Speichern", "Speichert das Spiel automatisch an manuellen Speicherpunkten." } },
    { ELanguage::French,   { "Sauvegarde Auto", "Sauvegarder automatiquement la partie lorsque le jeu propose une sauvegarde." } },
    { ELanguage::Spanish,  { "Autoguardado", "Guarda el juego automÃ¡ticamente en los puntos de guardado manuales." } },
    { ELanguage::Italian,  { "Salvataggio automatico", "Salva automaticamente il gioco nei punti di salvataggio manuali." } }
};

CONFIG_DEFINE_LOCALE(AchievementNotifications)
{
    { ELanguage::English,  { "Achievement Notifications", "Show notifications for unlocking achievements. Achievements will still be rewarded with notifications disabled." } },
    { ELanguage::Japanese, { "å®Ÿç¸¾é€šçŸ¥", "å®Ÿç¸¾é€šçŸ¥ã®æœ‰ç„¡ã‚’é¸æŠžã§ãã¾ã™ ã‚ªãƒ•ã«ã—ã¦ã‚‚å®Ÿç¸¾ã¯ä»˜ä¸Žã•ã‚Œã¾ã™" } },
    { ELanguage::German,   { "Erfolgsbenachrichtigungen", "Zeige Benachrichtigungen fÃ¼r das Freischalten von Erfolgen. Erfolge werden weiterhin freigeschaltet, auch wenn die Benachrichtigungen ausgeschaltet sind." } },
    { ELanguage::French,   { "Notification des succÃ¨s", "Affiche les notifications pour le dÃ©verrouillage des succÃ¨s. Les succÃ¨s seront toujours obtenus mÃªme si les notifications sont dÃ©sactivÃ©es." } },
    { ELanguage::Spanish,  { "Notificaciones de logros", "Muestra notificaciones al desbloquear logros. Los logros se seguirÃ¡n obteniendo aunque las notificaciones estÃ©n desactivadas." } },
    { ELanguage::Italian,  { "Notifiche obiettivi", "Mostra delle notifiche quando sblocchi degli obiettivi. Gli obiettivi verranno comunque assegnati anche con le notifiche disattivate." } }
};

CONFIG_DEFINE_LOCALE(HorizontalCamera)
{
    { ELanguage::English,  { "Horizontal Camera", "Change how the camera moves left and right." } },
    { ELanguage::Japanese, { "ã‚«ãƒ¡ãƒ©ã®å·¦å³", "ã‚«ãƒ¡ãƒ©å·¦å³ã®å‹•ãæ–¹å‘ã‚’é¸æŠžã§ãã¾ã™" } },
    { ELanguage::German,   { "Horizontale Kamera", "Ã„ndere wie sich die Kamera nach links und rechts bewegt." } },
    { ELanguage::French,   { "CamÃ©ra horizontale", "Modifie la rotation horizontale de la camÃ©ra." } },
    { ELanguage::Spanish,  { "CÃ¡mara horizontal", "Cambia cÃ³mo se mueve la camara hacia la izquierda y la derecha." } },
    { ELanguage::Italian,  { "Telecamera orizzontale", "Modifica come la telecamera si muove da sinistra a destra." } }
};

CONFIG_DEFINE_LOCALE(VerticalCamera)
{
    { ELanguage::English,  { "Vertical Camera", "Change how the camera moves up and down." } },
    { ELanguage::Japanese, { "ã‚«ãƒ¡ãƒ©ã®ä¸Šä¸‹", "ã‚«ãƒ¡ãƒ©ä¸Šä¸‹ã®å‹•ãæ–¹å‘ã‚’é¸æŠžã§ãã¾ã™" } },
    { ELanguage::German,   { "Vertikale Kamera", "Ã„ndere wie sich die Kamera nach oben und unten bewegt." } },
    { ELanguage::French,   { "CamÃ©ra verticale", "Modifie la rotation verticale de la camÃ©ra." } },
    { ELanguage::Spanish,  { "CÃ¡mara vertical", "Cambia cÃ³mo se mueve la camara hacia arriba y abajo." } },
    { ELanguage::Italian,  { "Telecamera verticale", "Modifica come la telecamera si muove su e giÃ¹." } }
};

CONFIG_DEFINE_ENUM_LOCALE(ECameraRotationMode)
{
    {
        ELanguage::English,
        {
            { ECameraRotationMode::Normal,  { "Normal", "" } },
            { ECameraRotationMode::Reverse, { "Reverse", "" } }
        }
    },
    {
        ELanguage::Japanese,
        {
            { ECameraRotationMode::Normal,  { "ãƒŽãƒ¼ãƒžãƒ«", "" } },
            { ECameraRotationMode::Reverse, { "ãƒªãƒãƒ¼ã‚¹", "" } }
        }
    },
    {
        ELanguage::German,
        {
            { ECameraRotationMode::Normal,  { "Normal", "" } },
            { ECameraRotationMode::Reverse, { "Invertiert", "" } }
        }
    },
    {
        ELanguage::French,
        {
            { ECameraRotationMode::Normal,  { "Normale", "" } },
            { ECameraRotationMode::Reverse, { "InversÃ©e", "" } }
        }
    },
    {
        ELanguage::Spanish,
        {
            { ECameraRotationMode::Normal,  { "Normal", "" } },
            { ECameraRotationMode::Reverse, { "Invertido", "" } }
        }
    },
    {
        ELanguage::Italian,
        {
            { ECameraRotationMode::Normal,  { "Normale", "" } },
            { ECameraRotationMode::Reverse, { "Invertita", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(AllowBackgroundInput)
{
    { ELanguage::English,  { "Allow Background Input", "Allow controller input whilst the game window is unfocused." } },
    { ELanguage::Japanese, { "ãƒãƒƒã‚¯ã‚°ãƒ©ã‚¦ãƒ³ãƒ‰å…¥åŠ›", "ãƒ•ã‚©ãƒ¼ã‚«ã‚¹ã•ã‚Œã¦ã„ãªã„ã‚²ãƒ¼ãƒ ã«å…¥åŠ›ã§ãã‚‹ã‹é¸æŠžã§ãã¾ã™" } },
    { ELanguage::German,   { "Erlaube Hintergrundeingaben", "Erlaube Eingaben deines Controllers auch wenn das Spielfenster nicht fokussiert ist." } },
    { ELanguage::French,   { "Manette en arriÃ¨re plan", "Permet d'utiliser la manette dans le jeu lorsque qu'il n'est pas au premier plan." } },
    { ELanguage::Spanish,  { "Control en segundo plano", "Permite controlar el juego con un mando mientras la ventana estÃ© en segundo plano." } },
    { ELanguage::Italian,  { "Input con la finestra inattiva", "Attiva/disattiva i tasti del controller mentre la finestra Ã¨ inattiva." } }
};

CONFIG_DEFINE_LOCALE(MouseSensitivityX)
{
    { ELanguage::English,  { "Mouse Sensitivity X", "Adjust horizontal mouse sensitivity." } },
    { ELanguage::Japanese, { "ãƒžã‚¦ã‚¹æ„Ÿåº¦ X", "æ°´å¹³ãƒžã‚¦ã‚¹æ„Ÿåº¦ã‚’èª¿æ•´ã—ã¾ã™" } },
    { ELanguage::German,   { "Mausempfindlichkeit X", "Passe die horizontale Mausempfindlichkeit an." } },
    { ELanguage::French,   { "SensibilitÃ© souris X", "Ajuste la sensibilitÃ© horizontale de la souris." } },
    { ELanguage::Spanish,  { "Sensibilidad del ratÃ³n X", "Ajusta la sensibilidad horizontal del ratÃ³n." } },
    { ELanguage::Italian,  { "SensibilitÃ  mouse X", "Regola la sensibilitÃ  orizzontale del mouse." } }
};

CONFIG_DEFINE_LOCALE(MouseSensitivityY)
{
    { ELanguage::English,  { "Mouse Sensitivity Y", "Adjust vertical mouse sensitivity." } },
    { ELanguage::Japanese, { "ãƒžã‚¦ã‚¹æ„Ÿåº¦ Y", "åž‚ç›´ãƒžã‚¦ã‚¹æ„Ÿåº¦ã‚’èª¿æ•´ã—ã¾ã™" } },
    { ELanguage::German,   { "Mausempfindlichkeit Y", "Passe die vertikale Mausempfindlichkeit an." } },
    { ELanguage::French,   { "SensibilitÃ© souris Y", "Ajuste la sensibilitÃ© verticale de la souris." } },
    { ELanguage::Spanish,  { "Sensibilidad del ratÃ³n Y", "Ajusta la sensibilidad vertical del ratÃ³n." } },
    { ELanguage::Italian,  { "SensibilitÃ  mouse Y", "Regola la sensibilitÃ  verticale del mouse." } }
};

CONFIG_DEFINE_LOCALE(MouseInvertY)
{
    { ELanguage::English,  { "Invert Mouse Y", "Invert vertical mouse movement." } },
    { ELanguage::Japanese, { "ãƒžã‚¦ã‚¹ Y åè»¢", "åž‚ç›´ãƒžã‚¦ã‚¹ç§»å‹•ã‚’åè»¢ã—ã¾ã™" } },
    { ELanguage::German,   { "Maus Y invertieren", "Invertiere die vertikale Mausbewegung." } },
    { ELanguage::French,   { "Inverser souris Y", "Inverse le mouvement vertical de la souris." } },
    { ELanguage::Spanish,  { "Invertir ratÃ³n Y", "Invierte el movimiento vertical del ratÃ³n." } },
    { ELanguage::Italian,  { "Inverti mouse Y", "Inverti il movimento verticale del mouse." } }
};

CONFIG_DEFINE_LOCALE(MouseSmoothing)
{
    { ELanguage::English,  { "Mouse Smoothing", "Adjust mouse smoothing amount." } },
    { ELanguage::Japanese, { "ãƒžã‚¦ã‚¹ã‚¹ãƒ ãƒ¼ã‚¸ãƒ³ã‚°", "ãƒžã‚¦ã‚¹ã‚¹ãƒ ãƒ¼ã‚¸ãƒ³ã‚°é‡ã‚’èª¿æ•´ã—ã¾ã™" } },
    { ELanguage::German,   { "MausglÃ¤ttung", "Passe die MausglÃ¤ttung an." } },
    { ELanguage::French,   { "Lissage souris", "Ajuste le lissage de la souris." } },
    { ELanguage::Spanish,  { "Suavizado del ratÃ³n", "Ajusta el suavizado del ratÃ³n." } },
    { ELanguage::Italian,  { "Smoothing mouse", "Regola lo smoothing del mouse." } }
};

CONFIG_DEFINE_LOCALE(ControllerIcons)
{
    { ELanguage::English,  { "Controller Icons", "Change the icons to match your controller." } },
    { ELanguage::Japanese, { "ã‚³ãƒ³ãƒˆãƒ­ãƒ¼ãƒ©ãƒ¼ã‚¢ã‚¤ã‚³ãƒ³", "ã‚²ãƒ¼ãƒ å†…ã®ã‚³ãƒ³ãƒˆãƒ­ãƒ¼ãƒ©ãƒ¼ã‚¢ã‚¤ã‚³ãƒ³ã‚’å¤‰æ›´ã§ãã¾ã™" } },
    { ELanguage::German,   { "Controllersymbole", "Ã„ndere die Controllersymbole, um sie auf dein Modell anzupassen." } },
    { ELanguage::French,   { "IcÃ´ne des boutons", "Modifie les icÃ´nes pour les faire correspondre Ã  votre manette." } },
    { ELanguage::Spanish,  { "Iconos del mando", "Cambia los iconos para que coincidan con tu mando." } },
    { ELanguage::Italian,  { "Icone dei tasti", "Modifica le icone per farle corrispondere con il tuo controller." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EControllerIcons)
{
    {
        ELanguage::English,
        {
            { EControllerIcons::Auto,            { "Auto", "Auto: the game will determine which icons to use based on the current input device." } },
            { EControllerIcons::Xbox360,         { "Xbox 360", "" } },
            { EControllerIcons::XboxOne,         { "Xbox One", "" } },
            { EControllerIcons::XboxSeriesX,     { "Xbox Series X", "" } },
            { EControllerIcons::PlayStation3,    { "PlayStation 3", "" } },
            { EControllerIcons::PlayStation4,    { "PlayStation 4", "" } },
            { EControllerIcons::PlayStation5,    { "PlayStation 5", "" } },
            { EControllerIcons::NintendoSwitch,  { "Nintendo Switch", "" } },
            { EControllerIcons::SteamDeck,       { "Steam Deck", "" } },
            { EControllerIcons::SteamController, { "Steam Controller", "" } }
        }
    },
    {
        ELanguage::Japanese,
        {
            { EControllerIcons::Auto,            { "è‡ªå‹•æ¤œå‡º", "è‡ªå‹•æ¤œå‡º: ã‚³ãƒ³ãƒˆãƒ­ãƒ¼ãƒ©ãƒ¼ã‚¢ã‚¤ã‚³ãƒ³ã‚’ä½¿ç”¨ã—ã¦ã„ã‚‹å…¥åŠ›ãƒ‡ãƒã‚¤ã‚¹ã«å¿œã˜ã¦è‡ªå‹•çš„ã«æ±ºå®šã—ã¾ã™" } },
            { EControllerIcons::Xbox360,         { "Xbox 360", "" } },
            { EControllerIcons::XboxOne,         { "Xbox One", "" } },
            { EControllerIcons::XboxSeriesX,     { "Xbox Series X", "" } },
            { EControllerIcons::PlayStation3,    { "PlayStation 3", "" } },
            { EControllerIcons::PlayStation4,    { "PlayStation 4", "" } },
            { EControllerIcons::PlayStation5,    { "PlayStation 5", "" } },
            { EControllerIcons::NintendoSwitch,  { "Nintendo Switch", "" } },
            { EControllerIcons::SteamDeck,       { "Steam Deck", "" } },
            { EControllerIcons::SteamController, { "Steam Controller", "" } }
        }
    },
    {
        ELanguage::German,
        {
            { EControllerIcons::Auto,            { "Auto", "Auto: Das Spiel erkennt automatisch deinen Controller um die Symbole dementsprechend anzupassen." } },
            { EControllerIcons::Xbox360,         { "Xbox 360", "" } },
            { EControllerIcons::XboxOne,         { "Xbox One", "" } },
            { EControllerIcons::XboxSeriesX,     { "Xbox Series X", "" } },
            { EControllerIcons::PlayStation3,    { "PlayStation 3", "" } },
            { EControllerIcons::PlayStation4,    { "PlayStation 4", "" } },
            { EControllerIcons::PlayStation5,    { "PlayStation 5", "" } },
            { EControllerIcons::NintendoSwitch,  { "Nintendo Switch", "" } },
            { EControllerIcons::SteamDeck,       { "Steam Deck", "" } },
            { EControllerIcons::SteamController, { "Steam Controller", "" } }
        }
    },
    {
        ELanguage::French,
        {
            { EControllerIcons::Auto,            { "Auto", "Auto : le jeu dÃ©terminera automatiquement quelles icÃ´nes utiliser en fonction du pÃ©riphÃ©rique d'entrÃ©e." } },
            { EControllerIcons::Xbox360,         { "Xbox 360", "" } },
            { EControllerIcons::XboxOne,         { "Xbox One", "" } },
            { EControllerIcons::XboxSeriesX,     { "Xbox Series X", "" } },
            { EControllerIcons::PlayStation3,    { "PlayStation 3", "" } },
            { EControllerIcons::PlayStation4,    { "PlayStation 4", "" } },
            { EControllerIcons::PlayStation5,    { "PlayStation 5", "" } },
            { EControllerIcons::NintendoSwitch,  { "Nintendo Switch", "" } },
            { EControllerIcons::SteamDeck,       { "Steam Deck", "" } },
            { EControllerIcons::SteamController, { "Steam Controller", "" } }
        }
    },
    {
        ELanguage::Spanish,
        {
            { EControllerIcons::Auto,            { "Auto", "Auto: el juego determinarÃ¡ de forma automÃ¡tica quÃ© iconos utilizar dependiendo del dispositivo de entrada actual." } },
            { EControllerIcons::Xbox360,         { "Xbox 360", "" } },
            { EControllerIcons::XboxOne,         { "Xbox One", "" } },
            { EControllerIcons::XboxSeriesX,     { "Xbox Series X", "" } },
            { EControllerIcons::PlayStation3,    { "PlayStation 3", "" } },
            { EControllerIcons::PlayStation4,    { "PlayStation 4", "" } },
            { EControllerIcons::PlayStation5,    { "PlayStation 5", "" } },
            { EControllerIcons::NintendoSwitch,  { "Nintendo Switch", "" } },
            { EControllerIcons::SteamDeck,       { "Steam Deck", "" } },
            { EControllerIcons::SteamController, { "Steam Controller", "" } }
        }
    },
    {
        ELanguage::Italian,
        {
            { EControllerIcons::Auto,            { "Auto", "Auto: il gioco determinerÃ  quali icone da utilizzare in base al dispositivo di input attuale." } },
            { EControllerIcons::Xbox360,         { "Xbox 360", "" } },
            { EControllerIcons::XboxOne,         { "Xbox One", "" } },
            { EControllerIcons::XboxSeriesX,     { "Xbox Series X", "" } },
            { EControllerIcons::PlayStation3,    { "PlayStation 3", "" } },
            { EControllerIcons::PlayStation4,    { "PlayStation 4", "" } },
            { EControllerIcons::PlayStation5,    { "PlayStation 5", "" } },
            { EControllerIcons::NintendoSwitch,  { "Nintendo Switch", "" } },
            { EControllerIcons::SteamDeck,       { "Steam Deck", "" } },
            { EControllerIcons::SteamController, { "Steam Controller", "" } }
        }
    }
};

// Motion Control Settings (PlayStation controllers with gyro/accelerometer)
CONFIG_DEFINE_LOCALE(MotionControlsEnabled)
{
    { ELanguage::English,  { "Motion Controls", "Enable gyroscope and accelerometer features on supported controllers." } },
    { ELanguage::Japanese, { "ãƒ¢ãƒ¼ã‚·ãƒ§ãƒ³ã‚³ãƒ³ãƒˆãƒ­ãƒ¼ãƒ«", "å¯¾å¿œã‚³ãƒ³ãƒˆãƒ­ãƒ¼ãƒ©ãƒ¼ã§ã‚¸ãƒ£ã‚¤ãƒ­ã‚¹ã‚³ãƒ¼ãƒ—ã¨åŠ é€Ÿåº¦ã‚»ãƒ³ã‚µãƒ¼ã‚’æœ‰åŠ¹ã«ã—ã¾ã™" } },
    { ELanguage::German,   { "Bewegungssteuerung", "Aktiviere Gyroskop und Beschleunigungssensor fÃ¼r unterstÃ¼tzte Controller." } },
    { ELanguage::French,   { "ContrÃ´les de mouvement", "Active le gyroscope et l'accÃ©lÃ©romÃ¨tre sur les manettes compatibles." } },
    { ELanguage::Spanish,  { "Controles de movimiento", "Habilita el giroscopio y el acelerÃ³metro en mandos compatibles." } },
    { ELanguage::Italian,  { "Controlli di movimento", "Abilita giroscopio e accelerometro sui controller supportati." } }
};

CONFIG_DEFINE_LOCALE(MotionSensitivity)
{
    { ELanguage::English,  { "Motion Sensitivity", "Adjust the sensitivity of motion controls." } },
    { ELanguage::Japanese, { "ãƒ¢ãƒ¼ã‚·ãƒ§ãƒ³æ„Ÿåº¦", "ãƒ¢ãƒ¼ã‚·ãƒ§ãƒ³ã‚³ãƒ³ãƒˆãƒ­ãƒ¼ãƒ«ã®æ„Ÿåº¦ã‚’èª¿æ•´ã—ã¾ã™" } },
    { ELanguage::German,   { "Bewegungsempfindlichkeit", "Passe die Empfindlichkeit der Bewegungssteuerung an." } },
    { ELanguage::French,   { "SensibilitÃ© de mouvement", "Ajuste la sensibilitÃ© des contrÃ´les de mouvement." } },
    { ELanguage::Spanish,  { "Sensibilidad de movimiento", "Ajusta la sensibilidad de los controles de movimiento." } },
    { ELanguage::Italian,  { "SensibilitÃ  del movimento", "Regola la sensibilitÃ  dei controlli di movimento." } }
};

CONFIG_DEFINE_LOCALE(MotionAiming)
{
    { ELanguage::English,  { "Motion Aiming", "Use gyroscope for precise aiming adjustments." } },
    { ELanguage::Japanese, { "ãƒ¢ãƒ¼ã‚·ãƒ§ãƒ³ã‚¨ã‚¤ãƒ ", "ã‚¸ãƒ£ã‚¤ãƒ­ã‚¹ã‚³ãƒ¼ãƒ—ã‚’ä½¿ç”¨ã—ã¦ç²¾å¯†ãªã‚¨ã‚¤ãƒ èª¿æ•´ã‚’è¡Œã„ã¾ã™" } },
    { ELanguage::German,   { "Bewegungszielen", "Nutze das Gyroskop fÃ¼r prÃ¤zise Zielanpassungen." } },
    { ELanguage::French,   { "VisÃ©e de mouvement", "Utilise le gyroscope pour des ajustements de visÃ©e prÃ©cis." } },
    { ELanguage::Spanish,  { "Apuntado con movimiento", "Usa el giroscopio para ajustes precisos de punterÃ­a." } },
    { ELanguage::Italian,  { "Mira con movimento", "Usa il giroscopio per regolazioni precise della mira." } }
};

CONFIG_DEFINE_LOCALE(MotionSteering)
{
    { ELanguage::English,  { "Motion Steering", "Tilt controller to steer vehicles." } },
    { ELanguage::Japanese, { "ãƒ¢ãƒ¼ã‚·ãƒ§ãƒ³ã‚¹ãƒ†ã‚¢ãƒªãƒ³ã‚°", "ã‚³ãƒ³ãƒˆãƒ­ãƒ¼ãƒ©ãƒ¼ã‚’å‚¾ã‘ã¦è»Šä¸¡ã‚’æ“ç¸¦ã—ã¾ã™" } },
    { ELanguage::German,   { "Bewegungslenkung", "Kippe den Controller um Fahrzeuge zu lenken." } },
    { ELanguage::French,   { "Direction de mouvement", "Inclinez la manette pour diriger les vÃ©hicules." } },
    { ELanguage::Spanish,  { "DirecciÃ³n con movimiento", "Inclina el mando para conducir vehÃ­culos." } },
    { ELanguage::Italian,  { "Sterzo con movimento", "Inclina il controller per sterzare i veicoli." } }
};

CONFIG_DEFINE_LOCALE(MotionReload)
{
    { ELanguage::English,  { "Motion Reload", "Shake controller to reload weapons (like PS3 version)." } },
    { ELanguage::Japanese, { "ãƒ¢ãƒ¼ã‚·ãƒ§ãƒ³ãƒªãƒ­ãƒ¼ãƒ‰", "ã‚³ãƒ³ãƒˆãƒ­ãƒ¼ãƒ©ãƒ¼ã‚’æŒ¯ã£ã¦æ­¦å™¨ã‚’ãƒªãƒ­ãƒ¼ãƒ‰ã—ã¾ã™ï¼ˆPS3ç‰ˆã¨åŒæ§˜ï¼‰" } },
    { ELanguage::German,   { "Bewegungsnachladen", "SchÃ¼ttle den Controller um Waffen nachzuladen (wie bei der PS3 Version)." } },
    { ELanguage::French,   { "Rechargement de mouvement", "Secouez la manette pour recharger les armes (comme sur PS3)." } },
    { ELanguage::Spanish,  { "Recarga con movimiento", "Agita el mando para recargar armas (como en PS3)." } },
    { ELanguage::Italian,  { "Ricarica con movimento", "Scuoti il controller per ricaricare le armi (come su PS3)." } }
};

CONFIG_DEFINE_LOCALE(MotionHelicopter)
{
    { ELanguage::English,  { "Motion Helicopter", "Tilt controller to control helicopters." } },
    { ELanguage::Japanese, { "ãƒ¢ãƒ¼ã‚·ãƒ§ãƒ³ãƒ˜ãƒªã‚³ãƒ—ã‚¿ãƒ¼", "ã‚³ãƒ³ãƒˆãƒ­ãƒ¼ãƒ©ãƒ¼ã‚’å‚¾ã‘ã¦ãƒ˜ãƒªã‚³ãƒ—ã‚¿ãƒ¼ã‚’æ“ç¸¦ã—ã¾ã™" } },
    { ELanguage::German,   { "Bewegungshelikopter", "Kippe den Controller um Helikopter zu steuern." } },
    { ELanguage::French,   { "HÃ©licoptÃ¨re de mouvement", "Inclinez la manette pour contrÃ´ler les hÃ©licoptÃ¨res." } },
    { ELanguage::Spanish,  { "HelicÃ³ptero con movimiento", "Inclina el mando para controlar helicÃ³pteros." } },
    { ELanguage::Italian,  { "Elicottero con movimento", "Inclina il controller per controllare gli elicotteri." } }
};

CONFIG_DEFINE_LOCALE(LightDash)
{
    { ELanguage::English,  { "Light Dash", "Change how Light Dash is activated for Sonic and Shadow." } },
    { ELanguage::Japanese, { "ãƒ©ã‚¤ãƒˆãƒ€ãƒƒã‚·ãƒ¥", "ã‚½ãƒ‹ãƒƒã‚¯ã¨ã‚·ãƒ£ãƒ‰ã‚¦ã®ãƒ©ã‚¤ãƒˆãƒ€ãƒƒã‚·ãƒ¥ã®ç™ºå‹•æ–¹æ³•ã‚’å¤‰æ›´ã—ã¾ã™" } },
    { ELanguage::German,   { "Lichtsprint", "Ã„ndere wie der Lichtsprint von Sonic und Shadow aktiviert wird." } },
    { ELanguage::French,   { "Course Ã©clair", "Modifier la faÃ§on dont Course Ã©clair est activÃ©e pour Sonic et Shadow." } },
    { ELanguage::Spanish,  { "AcelerÃ³n ligero", "Cambia cÃ³mo se activa el acelerÃ³n ligero para Sonic y Shadow." } },
    { ELanguage::Italian,  { "Super spinta", "Cambia il modo in cui viene attivata la Super spinta per Sonic e Shadow." } }
};

CONFIG_DEFINE_ENUM_LOCALE(ELightDash)
{
    {
        ELanguage::English,
        {
            { ELightDash::X, { "Press ${picture(button_x)}", "" } },
            { ELightDash::Y, { "Press ${picture(button_y)}", "" } }
        }
    },
    {
        ELanguage::Japanese,
        {
            { ELightDash::X, { "${picture(button_x)}ã‚’æŠ¼ã™", "" } },
            { ELightDash::Y, { "${picture(button_y)}ã‚’æŠ¼ã™", "" } }
        }
    },
    {
        ELanguage::German,
        {
            { ELightDash::X, { "DrÃ¼cke ${picture(button_x)}", "" } },
            { ELightDash::Y, { "DrÃ¼cke ${picture(button_y)}", "" } }
        }
    },
    {
        ELanguage::French,
        {
            { ELightDash::X, { "Appuyer sur ${picture(button_x)}", "" } },
            { ELightDash::Y, { "Appuyer sur ${picture(button_y)}", "" } }
        }
    },
    {
        ELanguage::Spanish,
        {
            { ELightDash::X, { "Pulsar ${picture(button_x)}", "" } },
            { ELightDash::Y, { "Pulsar ${picture(button_y)}", "" } }
        }
    },
    {
        ELanguage::Italian,
        {
            { ELightDash::X, { "Premi ${picture(button_x)}", "" } },
            { ELightDash::Y, { "Premi ${picture(button_y)}", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(SlidingAttack)
{
    { ELanguage::English,  { "Sliding Attack", "Change how the Sliding Attack is activated for Sonic." } },
    { ELanguage::Japanese, { "ã‚¹ãƒ©ã‚¤ãƒ‡ã‚£ãƒ³ã‚°ã‚¢ã‚¿ãƒƒã‚¯", "ã‚½ãƒ‹ãƒƒã‚¯ã®ã‚¹ãƒ©ã‚¤ãƒ‡ã‚£ãƒ³ã‚°ã‚¢ã‚¿ãƒƒã‚¯ã®ç™ºå‹•æ–¹æ³•ã‚’å¤‰æ›´ã—ã¾ã™" } },
    { ELanguage::German,   { "Schlitterangriff", "Ã„ndere wie der Schlitterangriff von Sonic aktiviert wird." } },
    { ELanguage::French,   { "Attaque-dÃ©rapage", "Modifier la faÃ§on dont l'Attaque-dÃ©rapage est activÃ©e pour Sonic." } },
    { ELanguage::Spanish,  { "Ataque derrape", "Cambia cÃ³mo se activa el ataque derrape para Sonic." } },
    { ELanguage::Italian,  { "Scivolata", "Cambia il modo in cui viene attivata la Scivolata per Sonic." } }
};

CONFIG_DEFINE_ENUM_LOCALE(ESlidingAttack)
{
    {
        ELanguage::English,
        {
            { ESlidingAttack::B, { "Hold ${picture(button_b)}", "" } },
            { ESlidingAttack::X, { "Release ${picture(button_x)}", "" } }
        }
    },
    {
        ELanguage::Japanese,
        {
            { ESlidingAttack::B, { "${picture(button_b)}ã‚’æŠ¼ã—ç¶šã‘ã‚‹", "" } },
            { ESlidingAttack::X, { "${picture(button_x)}ã‚’é›¢ã™", "" } }
        }
    },
    {
        ELanguage::German,
        {
            { ESlidingAttack::B, { "Halte ${picture(button_b)} gedrÃ¼ckt", "" } },
            { ESlidingAttack::X, { "Lasse ${picture(button_x)} los", "" } }
        }
    },
    {
        ELanguage::French,
        {
            { ESlidingAttack::B, { "Maintenir ${picture(button_b)}", "" } },
            { ESlidingAttack::X, { "RelÃ¢cher ${picture(button_x)}", "" } }
        }
    },
    {
        ELanguage::Spanish,
        {
            { ESlidingAttack::B, { "Mantener ${picture(button_b)}", "" } },
            { ESlidingAttack::X, { "Soltar ${picture(button_x)}", "" } }
        }
    },
    {
        ELanguage::Italian,
        {
            { ESlidingAttack::B, { "Tieni premuto ${picture(button_b)}", "" } },
            { ESlidingAttack::X, { "Rilascia ${picture(button_x)}", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(MasterVolume)
{
    { ELanguage::English,  { "Master Volume", "Adjust the overall volume." } },
    { ELanguage::Japanese, { "ãƒžã‚¹ã‚¿ãƒ¼ãƒœãƒªãƒ¥ãƒ¼ãƒ ", "å…¨ä½“ãƒœãƒªãƒ¥ãƒ¼ãƒ ã®å¤§ãã•ã‚’èª¿æ•´ã§ãã¾ã™" } },
    { ELanguage::German,   { "GesamtlautstÃ¤rke", "Passe die GesamtlautstÃ¤rke an." } },
    { ELanguage::French,   { "Volume gÃ©nÃ©ral", "RÃ©glage du volume gÃ©nÃ©ral." } },
    { ELanguage::Spanish,  { "Volumen maestro", "Ajusta el volumen general." } },
    { ELanguage::Italian,  { "Volume principale", "Regola il volume principale" } }
};

CONFIG_DEFINE_LOCALE(MusicVolume)
{
    { ELanguage::English,  { "Music Volume", "Adjust the volume for the music." } },
    { ELanguage::Japanese, { "BGMãƒœãƒªãƒ¥ãƒ¼ãƒ ", "BGMãƒœãƒªãƒ¥ãƒ¼ãƒ ã®å¤§ãã•ã‚’èª¿æ•´ã§ãã¾ã™" } },
    { ELanguage::German,   { "MusiklautstÃ¤rke", "Passe die LautstÃ¤rke der Musik an." } },
    { ELanguage::French,   { "Volume de la musique", "RÃ©glage du volume de la musique." } },
    { ELanguage::Spanish,  { "Volumen de la mÃºsica", "Ajusta el volumen de la mÃºsica." } },
    { ELanguage::Italian,  { "Volume musica di sottofondo", "Regola il volume della musica di sottofondo." } }
};

CONFIG_DEFINE_LOCALE(EffectsVolume)
{
    { ELanguage::English,  { "Effects Volume", "Adjust the volume for sound effects." } },
    { ELanguage::Japanese, { "SEãƒœãƒªãƒ¥ãƒ¼ãƒ ", "SEãƒœãƒªãƒ¥ãƒ¼ãƒ ã®å¤§ãã•ã‚’èª¿æ•´ã§ãã¾ã™" } },
    { ELanguage::German,   { "SoundeffektlautstÃ¤rke", "Passe die LautstÃ¤rke der Soundeffekte an." } },
    { ELanguage::French,   { "Volume des effets sonores", "RÃ©glage du volume des effets sonores." } },
    { ELanguage::Spanish,  { "Volumen de efectos", "Ajusta el volumen de los efectos de sonido." } },
    { ELanguage::Italian,  { "Volume effetti sonori", "Regola il volume degli effetti sonori." } }
};

CONFIG_DEFINE_LOCALE(ChannelConfiguration)
{
    { ELanguage::English,  { "Channel Configuration", "Change the output mode for your audio device." } },
    { ELanguage::Japanese, { "ãƒãƒ£ãƒ³ãƒãƒ«è¨­å®š", "ã‚ªãƒ¼ãƒ‡ã‚£ã‚ªãƒ‡ãƒã‚¤ã‚¹ã®å‡ºåŠ›ãƒ¢ãƒ¼ãƒ‰ã‚’å¤‰æ›´ã§ãã¾ã™" } },
    { ELanguage::German,   { "Kanalkonfiguration", "Ã„ndere den Ausgabemodus fÃ¼r dein AudioausgabegerÃ¤t." } },
    { ELanguage::French,   { "Configuration sortie audio", "Modifie le mode de sortie pour votre pÃ©riphÃ©rique audio." } },
    { ELanguage::Spanish,  { "ConfiguraciÃ³n de canales", "Cambia el modo de salida para tu dispositivo de audio." } },
    { ELanguage::Italian,  { "Configurazione canali audio", "Modifica la modalitÃ  di output per il tuo dispositivo audio." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EChannelConfiguration)
{
    {
        ELanguage::English,
        {
            { EChannelConfiguration::Stereo,   { "Stereo", "" } },
            { EChannelConfiguration::Surround, { "Surround", "" } }
        }
    },
    {
        ELanguage::Japanese,
        {
            { EChannelConfiguration::Stereo,   { "ã‚¹ãƒ†ãƒ¬ã‚ª", "" } },
            { EChannelConfiguration::Surround, { "ã‚µãƒ©ã‚¦ãƒ³ãƒ‰", "" } }
        }
    },
    {
        ELanguage::German,
        {
            { EChannelConfiguration::Stereo,   { "Stereo", "" } },
            { EChannelConfiguration::Surround, { "Surround", "" } }
        }
    },
    {
        ELanguage::French,
        {
            { EChannelConfiguration::Stereo,   { "StÃ©rÃ©o", "" } },
            { EChannelConfiguration::Surround, { "Surround", "" } }
        }
    },
    {
        ELanguage::Spanish,
        {
            { EChannelConfiguration::Stereo,   { "EstÃ©reo", "" } },
            { EChannelConfiguration::Surround, { "Envolvente", "" } }
        }
    },
    {
        ELanguage::Italian,
        {
            { EChannelConfiguration::Stereo,   { "Stereo", "" } },
            { EChannelConfiguration::Surround, { "Surround", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(MuteOnFocusLost)
{
    { ELanguage::English,  { "Mute on Focus Lost", "Mute the game's audio when the window is not in focus." } },
    { ELanguage::Japanese, { "ãƒ•ã‚©ãƒ¼ã‚«ã‚¹ãƒ­ã‚¹ãƒˆãƒŸãƒ¥ãƒ¼ãƒˆ", "ã‚¦ã‚£ãƒ³ãƒ‰ã‚¦ãŒãƒ•ã‚©ãƒ¼ã‚«ã‚¹ã•ã‚Œã¦ã„ãªã„ã¨ãã«ã‚²ãƒ¼ãƒ ã®ã‚ªãƒ¼ãƒ‡ã‚£ã‚ªã‚’ãƒŸãƒ¥ãƒ¼ãƒˆã—ã¾ã™" } },
    { ELanguage::German,   { "Stummstellen wenn nicht fokussiert", "Stellt das Audio des Spiels stumm solange das Fenster nicht im Fokus ist." } },
    { ELanguage::French,   { "Muet si fenÃªtre inactive", "Coupe le son du jeu lorsque la fenÃªtre n'est pas active." } },
    { ELanguage::Spanish,  { "Silenciar al perder el foco", "Silencia el audio del juego cuando la ventana no estÃ© en primer plano." } },
    { ELanguage::Italian,  { "Audio muto con finestra inattiva", "Disattiva l'audio del gioco quando la finestra non Ã¨ attiva." } }
};

CONFIG_DEFINE_LOCALE(MusicAttenuation)
{
    { ELanguage::English,  { "Music Attenuation", "Fade out the game's music when external media is playing." } },
    { ELanguage::Japanese, { "BGMæ¸›è¡°", "å¤–éƒ¨ãƒ¡ãƒ‡ã‚£ã‚¢ã‚’å†ç”Ÿã™ã‚‹ã¨ã‚²ãƒ¼ãƒ ã®éŸ³æ¥½ã‚’ãƒ•ã‚§ãƒ¼ãƒ‰ã‚¢ã‚¦ãƒˆã—ã¾ã™" } },
    { ELanguage::German,   { "MusikdÃ¤mpfung", "Stelle die Musik des Spiels stumm wÃ¤hrend externe Medien abgespielt werden." } },
    { ELanguage::French,   { "AttÃ©nuation audio", "Abaisse le volume des musiques du jeu lorsqu'un mÃ©dia externe est en cours de lecture." } },
    { ELanguage::Spanish,  { "AtenuaciÃ³n de mÃºsica", "AtenÃºa la mÃºsica del juego cuando un reproductor multimedia se encuentra activo." } },
    { ELanguage::Italian,  { "Attenuazione musica", "Abbassa il volume della musica di sottofondo quando un'altra applicazione riproduce dei suoni." } }
};

CONFIG_DEFINE_LOCALE(WindowSize)
{
    { ELanguage::English,  { "Window Size", "Adjust the size of the game window in windowed mode." } },
    { ELanguage::Japanese, { "ã‚¦ã‚£ãƒ³ãƒ‰ã‚¦ã‚µã‚¤ã‚º", "ã‚¦ã‚£ãƒ³ãƒ‰ã‚¦ãƒ¢ãƒ¼ãƒ‰ã§ã®ã‚²ãƒ¼ãƒ ã®ã‚¦ã‚£ãƒ³ãƒ‰ã‚¦ã‚µã‚¤ã‚ºã‚’èª¿æ•´ã§ãã¾ã™" } },
    { ELanguage::German,   { "FenstergrÃ¶ÃŸe", "Ã„ndere die GrÃ¶ÃŸe des Spielfensters im Fenstermodus." } },
    { ELanguage::French,   { "Taille de la fenÃªtre", "Modifie la taille de la fenÃªtre de jeu en mode fenÃªtrÃ©." } },
    { ELanguage::Spanish,  { "TamaÃ±o de ventana", "Ajusta el tamaÃ±o de la ventana de juego." } },
    { ELanguage::Italian,  { "Dimensioni finestra", "Regola le dimensioni della finestra del gioco in modalitÃ  finestra." } }
};

CONFIG_DEFINE_LOCALE(Monitor)
{
    { ELanguage::English,  { "Monitor", "Change which monitor to display the game on." } },
    { ELanguage::Japanese, { "ãƒ¢ãƒ‹ã‚¿ãƒ¼é¸æŠž", "ã‚²ãƒ¼ãƒ ã‚’è¡¨ç¤ºã™ã‚‹ãƒ¢ãƒ‹ã‚¿ãƒ¼ã‚’å¤‰æ›´ã§ãã¾ã™" } },
    { ELanguage::German,   { "Monitor", "Ã„ndere auf welchem Monitor das Spiel angezeigt wird." } },
    { ELanguage::French,   { "Moniteur", "Change le moniteur sur lequel le jeu sera affichÃ©." } },
    { ELanguage::Spanish,  { "Pantalla", "Cambia la pantalla en la cuÃ¡l se muestra el juego." } },
    { ELanguage::Italian,  { "Schermo", "Cambia lo schermo su cui visualizzare il gioco." } }
};

CONFIG_DEFINE_LOCALE(AspectRatio)
{
    { ELanguage::English,  { "Aspect Ratio", "Change the aspect ratio." } },
    { ELanguage::Japanese, { "ã‚¢ã‚¹ãƒšã‚¯ãƒˆæ¯”", "ã‚¢ã‚¹ãƒšã‚¯ãƒˆæ¯”ã‚’å¤‰æ›´ã§ãã¾ã™" } },
    { ELanguage::German,   { "SeitenverhÃ¤ltnis", "VerÃ¤ndere das SeitenverhÃ¤ltnis." } },
    { ELanguage::French,   { "Format d'image", "Modifie le format d'image." } },
    { ELanguage::Spanish,  { "RelaciÃ³n de aspecto", "Cambia la relaciÃ³n de aspecto." } },
    { ELanguage::Italian,  { "Rapporto d'aspetto", "Modifica il rapporto d'aspetto." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EAspectRatio)
{
    {
        ELanguage::English,
        {
            { EAspectRatio::Auto,     { "Auto", "Auto: the aspect ratio will dynamically adjust to the window size." } },
            { EAspectRatio::Original, { "Original", "Original: locks the game to a widescreen aspect ratio." } }
        }
    },
    {
        ELanguage::Japanese,
        {
            { EAspectRatio::Auto,     { "è‡ªå‹•", "è‡ªå‹•: ã‚¢ã‚¹ãƒšã‚¯ãƒˆæ¯”ã¯ã‚¦ã‚£ãƒ³ãƒ‰ã‚¦ã‚µã‚¤ã‚ºã«åˆã‚ã›ã¦èª¿æ•´ã•ã‚Œã¾ã™" } },
            { EAspectRatio::Original, { "ã‚ªãƒªã‚¸ãƒŠãƒ«", "ã‚ªãƒªã‚¸ãƒŠãƒ«: ãƒ¯ã‚¤ãƒ‰ã‚¹ã‚¯ãƒªãƒ¼ãƒ³ã®ã‚¢ã‚¹ãƒšã‚¯ãƒˆæ¯”ã«å›ºå®šã•ã‚Œã¾ã™" } }
        }
    },
    {
        ELanguage::German,
        {
            { EAspectRatio::Auto,     { "Auto", "Auto: Das SeitenverhÃ¤ltnis passt sich automatisch der FenstergrÃ¶ÃŸe an." } },
            { EAspectRatio::Original, { "Original", "Original: Stellt das Spiel in einem Breitbildschirm-Format dar." } }
        }
    },
    {
        ELanguage::French,
        {
            { EAspectRatio::Auto,     { "Auto", "Auto : le format d'image s'adapte automatiquement Ã  la taille de la fenÃªtre." } },
            { EAspectRatio::Original, { "Original", "Original : force le jeu sur un format d'image large." } }
        }
    },
    {
        ELanguage::Spanish,
        {
            { EAspectRatio::Auto,     { "Auto", "Auto: la relaciÃ³n de aspecto se ajusta de forma dinÃ¡mica al tamaÃ±o de la ventana." } },
            { EAspectRatio::Original, { "Original", "Original: muestra el juego en relaciÃ³n de aspecto de pantalla ancha." } }
        }
    },
    {
        ELanguage::Italian,
        {
            { EAspectRatio::Auto,     { "Auto", "Auto: il rapporto d'aspetto verra cambiato automaticamente in base alle dimensioni della finestra." } },
            { EAspectRatio::Original, { "Originale", "Originale: blocca il gioco a un rapporto d'aspetto widescreen." } }
        }
    }
};

CONFIG_DEFINE_LOCALE(ResolutionScale)
{
    { ELanguage::English,  { "Resolution Scale", "Adjust the internal resolution of the game." } },
    { ELanguage::Japanese, { "è§£åƒåº¦ã‚¹ã‚±ãƒ¼ãƒ«", "ã‚²ãƒ¼ãƒ ã®å†…éƒ¨è§£åƒåº¦ã‚’èª¿æ•´ã§ãã¾ã™" } },
    { ELanguage::German,   { "Rendering-AuflÃ¶sung", "Passe die AuflÃ¶sung der internen Darstellung an." } },
    { ELanguage::French,   { "Ã‰chelle de rendu", "Modifie la rÃ©solution interne du jeu." } },
    { ELanguage::Spanish,  { "Escala de resoluciÃ³n", "Ajusta la resoluciÃ³n interna del juego." } },
    { ELanguage::Italian,  { "Scala risoluzione", "Regola la risoluzione interna del gioco." } }
};

CONFIG_DEFINE_LOCALE(Fullscreen)
{
    { ELanguage::English,  { "Fullscreen", "Toggle between borderless fullscreen or windowed mode." } },
    { ELanguage::Japanese, { "ãƒ•ãƒ«ã‚¹ã‚¯ãƒªãƒ¼ãƒ³", "ãƒœãƒ¼ãƒ€ãƒ¼ãƒ¬ã‚¹ãƒ•ãƒ«ã‚¹ã‚¯ãƒªãƒ¼ãƒ³ã‹ã‚¦ã‚£ãƒ³ãƒ‰ã‚¦ãƒ¢ãƒ¼ãƒ‰ã‚’é¸æŠžã§ãã¾ã™" } },
    { ELanguage::German,   { "Vollbild", "Wechsle zwischen dem randlosen Vollbildmodus und dem Fenstermodus." } },
    { ELanguage::French,   { "Plein Ã©cran", "Alterne entre le mode plein Ã©cran sans bordures et le mode fenÃªtrÃ©." } },
    { ELanguage::Spanish,  { "Pantalla completa", "Cambia entre modo de pantalla completa o ventana." } },
    { ELanguage::Italian,  { "Schermo pieno", "Attiva/disattiva tra modalitÃ  finestra senza cornice e modalitÃ  finestra." } }
};

CONFIG_DEFINE_LOCALE(VSync)
{
    { ELanguage::English,  { "V-Sync", "Synchronize the game to the refresh rate of the display to prevent screen tearing." } },
    { ELanguage::Japanese, { "åž‚ç›´åŒæœŸ", "åž‚ç›´åŒæœŸã®è¨­å®šã‚’å¤‰æ›´ã§ãã¾ã™" } },
    { ELanguage::German,   { "V-Sync", "Synchronisiere das Spiel mit der Bildwiederholrate deines Bildschirms um Bildverzerrungen zu vermeiden." } },
    { ELanguage::French,   { "V-Sync", "Synchronise le jeu avec la frÃ©quence de rafraÃ®chissement de l'Ã©cran pour Ã©viter le screen tearing." } },
    { ELanguage::Spanish,  { "V-Sync", "Sincroniza el juego a la tasa de refresco de la pantalla para prevenir el rasgado de la imagen." } },
    { ELanguage::Italian,  { "V-Sync", "Sincronizza il gioco con la frequenza d'aggiornamento del display per evitare lo screen tearing." } }
};

CONFIG_DEFINE_LOCALE(FPS)
{
    { ELanguage::English,  { "FPS", "Set the max frame rate the game can run at. WARNING: this may introduce glitches at frame rates other than 60 FPS." } },
    { ELanguage::Japanese, { "ãƒ•ãƒ¬ãƒ¼ãƒ ãƒ¬ãƒ¼ãƒˆä¸Šé™", "ã‚²ãƒ¼ãƒ ãŒå®Ÿè¡Œã§ãã‚‹æœ€å¤§ãƒ•ãƒ¬ãƒ¼ãƒ ãƒ¬ãƒ¼ãƒˆã‚’è¨­å®šã—ã¾ã™ã€€è­¦å‘Š:60FPSä»¥å¤–ã®ãƒ•ãƒ¬ãƒ¼ãƒ ãƒ¬ãƒ¼ãƒˆã§ã¯ä¸å…·åˆãŒç™ºç”Ÿã™ã‚‹å¯èƒ½æ€§ãŒã‚ã‚Šã¾ã™" } },
    { ELanguage::German,   { "FPS", "Bestimmt die maximale Bildwiederholrate. WARNUNG: es kÃ¶nnen Fehler bei einer Bildwiederholrate Ã¼ber 60 FPS auftreten." } },
    { ELanguage::French,   { "IPS", "Limiter le nombre d'images par seconde. ATTENTION : Cela peut provoquer des bugs Ã  des frÃ©quences autres que 60 IPS." } },
    { ELanguage::Spanish,  { "FPS", "Establece la tasa mÃ¡xima de fotogramas a la que puede ejecutarse el juego. ADVERTENCIA: esto puede provocar fallos en velocidades distintas a 60 FPS." } },
    { ELanguage::Italian,  { "FPS", "Imposta il framerate massimo del gioco. ATTENZIONE: questa opzione puÃ² causare problemi con dei framerate rate superiori a 60 FPS." } }
};

CONFIG_DEFINE_LOCALE(Brightness)
{
    { ELanguage::English,  { "Brightness", "Adjust the brightness level." } },
    { ELanguage::Japanese, { "æ˜Žã‚‹ã•ã®è¨­å®š", "æ˜Žã‚‹ã•ãƒ¬ãƒ™ãƒ«ã‚’èª¿æ•´ã—ã¾ã™" } },
    { ELanguage::German,   { "Helligkeit", "Stelle die Helligkeit ein." } },
    { ELanguage::French,   { "LuminositÃ©", "Modifier le niveau de luminositÃ©." } },
    { ELanguage::Spanish,  { "Brillo", "Ajusta el nivel de brillo." } },
    { ELanguage::Italian,  { "LuminositÃ ", "Regola il livello di luminositÃ ." } }
};

CONFIG_DEFINE_LOCALE(HDRMode)
{
    { ELanguage::English,  { "HDR Mode", "Enable HDR output for compatible displays. scRGB for Windows HDR, HDR10 for TVs." } },
    { ELanguage::Japanese, { "HDRãƒ¢ãƒ¼ãƒ‰", "å¯¾å¿œãƒ‡ã‚£ã‚¹ãƒ—ãƒ¬ã‚¤ã§HDRå‡ºåŠ›ã‚’æœ‰åŠ¹ã«ã—ã¾ã™" } },
    { ELanguage::German,   { "HDR-Modus", "HDR-Ausgabe fÃ¼r kompatible Displays aktivieren." } },
    { ELanguage::French,   { "Mode HDR", "Activer la sortie HDR pour les Ã©crans compatibles." } },
    { ELanguage::Spanish,  { "Modo HDR", "Habilitar salida HDR para pantallas compatibles." } },
    { ELanguage::Italian,  { "ModalitÃ  HDR", "Abilita l'output HDR per display compatibili." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EHDRMode)
{
    {
        ELanguage::English,
        {
            { EHDRMode::Off,   { "Off", "" } },
            { EHDRMode::scRGB, { "scRGB", "" } },
            { EHDRMode::HDR10, { "HDR10", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(HDRPaperWhite)
{
    { ELanguage::English,  { "Paper White", "HDR brightness for standard content (nits). Default: 200." } },
    { ELanguage::Japanese, { "ãƒšãƒ¼ãƒ‘ãƒ¼ãƒ›ãƒ¯ã‚¤ãƒˆ", "æ¨™æº–ã‚³ãƒ³ãƒ†ãƒ³ãƒ„ã®HDRè¼åº¦ï¼ˆãƒ‹ãƒˆï¼‰" } },
    { ELanguage::German,   { "Papierweiss", "HDR-Helligkeit fÃ¼r Standardinhalte (Nits)." } },
    { ELanguage::French,   { "Blanc papier", "LuminositÃ© HDR pour le contenu standard (nits)." } },
    { ELanguage::Spanish,  { "Blanco papel", "Brillo HDR para contenido estÃ¡ndar (nits)." } },
    { ELanguage::Italian,  { "Bianco carta", "LuminositÃ  HDR per contenuti standard (nits)." } }
};

CONFIG_DEFINE_LOCALE(HDRMaxLuminance)
{
    { ELanguage::English,  { "Max Luminance", "Maximum HDR brightness for highlights (nits). Default: 1000." } },
    { ELanguage::Japanese, { "æœ€å¤§è¼åº¦", "ãƒã‚¤ãƒ©ã‚¤ãƒˆã®æœ€å¤§HDRè¼åº¦ï¼ˆãƒ‹ãƒˆï¼‰" } },
    { ELanguage::German,   { "Max. Helligkeit", "Maximale HDR-Helligkeit fÃ¼r Highlights (Nits)." } },
    { ELanguage::French,   { "Luminance max", "LuminositÃ© HDR maximale pour les reflets (nits)." } },
    { ELanguage::Spanish,  { "Luminancia mÃ¡x", "Brillo HDR mÃ¡ximo para reflejos (nits)." } },
    { ELanguage::Italian,  { "Luminanza max", "LuminositÃ  HDR massima per highlights (nits)." } }
};

CONFIG_DEFINE_LOCALE(ModernAA)
{
    { ELanguage::English,  { "Modern AA", "Select modern anti-aliasing technique. TAA for temporal, SMAA for morphological, FSR1 for AMD upscaling as AA." } },
    { ELanguage::Japanese, { "ãƒ¢ãƒ€ãƒ³AA", "æœ€æ–°ã®ã‚¢ãƒ³ãƒã‚¨ã‚¤ãƒªã‚¢ã‚¹æŠ€è¡“ã‚’é¸æŠžã—ã¾ã™" } },
    { ELanguage::German,   { "Modernes AA", "WÃ¤hle moderne Anti-Aliasing-Technik." } },
    { ELanguage::French,   { "AA Moderne", "SÃ©lectionner une technique d'anticrÃ©nelage moderne." } },
    { ELanguage::Spanish,  { "AA Moderno", "Seleccionar tÃ©cnica de anti-aliasing moderna." } },
    { ELanguage::Italian,  { "AA Moderno", "Seleziona tecnica di anti-aliasing moderna." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EModernAA)
{
    {
        ELanguage::English,
        {
            { EModernAA::Off,  { "Off", "" } },
            { EModernAA::TAA,  { "TAA", "" } },
            { EModernAA::SMAA, { "SMAA", "" } },
            { EModernAA::FSR1, { "FSR 1.0", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(DynamicResolution)
{
    { ELanguage::English,  { "Dynamic Resolution", "Automatically adjust internal resolution to maintain target framerate." } },
    { ELanguage::Japanese, { "å‹•çš„è§£åƒåº¦", "ç›®æ¨™ãƒ•ãƒ¬ãƒ¼ãƒ ãƒ¬ãƒ¼ãƒˆã‚’ç¶­æŒã™ã‚‹ãŸã‚ã«å†…éƒ¨è§£åƒåº¦ã‚’è‡ªå‹•èª¿æ•´ã—ã¾ã™" } },
    { ELanguage::German,   { "Dynamische AuflÃ¶sung", "Interne AuflÃ¶sung automatisch anpassen." } },
    { ELanguage::French,   { "RÃ©solution Dynamique", "Ajuster automatiquement la rÃ©solution interne." } },
    { ELanguage::Spanish,  { "ResoluciÃ³n DinÃ¡mica", "Ajustar automÃ¡ticamente la resoluciÃ³n interna." } },
    { ELanguage::Italian,  { "Risoluzione Dinamica", "Regola automaticamente la risoluzione interna." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EDynamicResolution)
{
    {
        ELanguage::English,
        {
            { EDynamicResolution::Off,         { "Off", "" } },
            { EDynamicResolution::Quality,     { "Quality", "" } },
            { EDynamicResolution::Balanced,    { "Balanced", "" } },
            { EDynamicResolution::Performance, { "Performance", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(MinResolutionScale)
{
    { ELanguage::English,  { "Min Resolution Scale", "Minimum resolution scale for dynamic resolution (0.5 = 50%)." } },
    { ELanguage::Japanese, { "æœ€å°è§£åƒåº¦ã‚¹ã‚±ãƒ¼ãƒ«", "å‹•çš„è§£åƒåº¦ã®æœ€å°ã‚¹ã‚±ãƒ¼ãƒ«" } },
    { ELanguage::German,   { "Min. AuflÃ¶sungsskala", "Minimale AuflÃ¶sungsskalierung fÃ¼r dynamische AuflÃ¶sung." } },
    { ELanguage::French,   { "Ã‰chelle Min", "Ã‰chelle minimale pour la rÃ©solution dynamique." } },
    { ELanguage::Spanish,  { "Escala MÃ­n", "Escala mÃ­nima para resoluciÃ³n dinÃ¡mica." } },
    { ELanguage::Italian,  { "Scala Min", "Scala minima per risoluzione dinamica." } }
};

CONFIG_DEFINE_LOCALE(TargetFrameTime)
{
    { ELanguage::English,  { "Target Frame Time", "Target frame time in milliseconds for dynamic resolution (16.67ms = 60fps)." } },
    { ELanguage::Japanese, { "ç›®æ¨™ãƒ•ãƒ¬ãƒ¼ãƒ æ™‚é–“", "å‹•çš„è§£åƒåº¦ã®ç›®æ¨™ãƒ•ãƒ¬ãƒ¼ãƒ æ™‚é–“ï¼ˆãƒŸãƒªç§’ï¼‰" } },
    { ELanguage::German,   { "Ziel-Framezeit", "Ziel-Framezeit in Millisekunden fÃ¼r dynamische AuflÃ¶sung." } },
    { ELanguage::French,   { "Temps Cible", "Temps de frame cible en millisecondes." } },
    { ELanguage::Spanish,  { "Tiempo Objetivo", "Tiempo de frame objetivo en milisegundos." } },
    { ELanguage::Italian,  { "Tempo Target", "Tempo di frame target in millisecondi." } }
};

CONFIG_DEFINE_LOCALE(MotionBlur)
{
    { ELanguage::English,  { "Motion Blur", "Modern per-pixel motion blur using velocity buffers." } },
    { ELanguage::Japanese, { "ãƒ¢ãƒ¼ã‚·ãƒ§ãƒ³ãƒ–ãƒ©ãƒ¼", "é€Ÿåº¦ãƒãƒƒãƒ•ã‚¡ã‚’ä½¿ç”¨ã—ãŸãƒ¢ãƒ€ãƒ³ãªãƒ¢ãƒ¼ã‚·ãƒ§ãƒ³ãƒ–ãƒ©ãƒ¼" } },
    { ELanguage::German,   { "BewegungsunschÃ¤rfe", "Moderne BewegungsunschÃ¤rfe mit Geschwindigkeitspuffer." } },
    { ELanguage::French,   { "Flou de Mouvement", "Flou de mouvement moderne avec buffer de vÃ©locitÃ©." } },
    { ELanguage::Spanish,  { "Desenfoque de Movimiento", "Desenfoque de movimiento moderno con buffer de velocidad." } },
    { ELanguage::Italian,  { "Motion Blur", "Motion blur moderno con buffer di velocitÃ ." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EMotionBlur)
{
    {
        ELanguage::English,
        {
            { EMotionBlur::Off,      { "Off", "" } },
            { EMotionBlur::Camera,   { "Camera Only", "" } },
            { EMotionBlur::Enhanced, { "Enhanced", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(MotionBlurStrength)
{
    { ELanguage::English,  { "Motion Blur Strength", "Intensity of the motion blur effect (0.0-2.0)." } },
    { ELanguage::Japanese, { "ãƒ¢ãƒ¼ã‚·ãƒ§ãƒ³ãƒ–ãƒ©ãƒ¼å¼·åº¦", "ãƒ¢ãƒ¼ã‚·ãƒ§ãƒ³ãƒ–ãƒ©ãƒ¼ã®å¼·åº¦" } },
    { ELanguage::German,   { "BewegungsunschÃ¤rfe-StÃ¤rke", "IntensitÃ¤t der BewegungsunschÃ¤rfe." } },
    { ELanguage::French,   { "IntensitÃ© du Flou", "IntensitÃ© de l'effet de flou de mouvement." } },
    { ELanguage::Spanish,  { "Intensidad del Desenfoque", "Intensidad del efecto de desenfoque." } },
    { ELanguage::Italian,  { "IntensitÃ  Motion Blur", "IntensitÃ  dell'effetto motion blur." } }
};

CONFIG_DEFINE_LOCALE(SSAA)
{
    { ELanguage::English,  { "Super-Sampling", "Render at higher resolution and downsample for best quality AA. Very demanding." } },
    { ELanguage::Japanese, { "ã‚¹ãƒ¼ãƒ‘ãƒ¼ã‚µãƒ³ãƒ—ãƒªãƒ³ã‚°", "é«˜è§£åƒåº¦ã§ãƒ¬ãƒ³ãƒ€ãƒªãƒ³ã‚°ã—ã€ãƒ€ã‚¦ãƒ³ã‚µãƒ³ãƒ—ãƒªãƒ³ã‚°ã§æœ€é«˜å“è³ªã®AAã€‚éžå¸¸ã«è² è·ãŒé«˜ã„ã€‚" } },
    { ELanguage::German,   { "Super-Sampling", "Rendert in hÃ¶herer AuflÃ¶sung fÃ¼r beste AA-QualitÃ¤t. Sehr anspruchsvoll." } },
    { ELanguage::French,   { "Super-Ã‰chantillonnage", "Rendu en haute rÃ©solution pour la meilleure qualitÃ© AA. TrÃ¨s exigeant." } },
    { ELanguage::Spanish,  { "Super-Muestreo", "Renderiza a mayor resoluciÃ³n para la mejor calidad AA. Muy exigente." } },
    { ELanguage::Italian,  { "Super-Sampling", "Rendering a risoluzione maggiore per la migliore qualitÃ  AA. Molto esigente." } }
};

CONFIG_DEFINE_ENUM_LOCALE(ESSAA)
{
    {
        ELanguage::English,
        {
            { ESSAA::Off,  { "Off", "" } },
            { ESSAA::x1_5, { "1.5x", "" } },
            { ESSAA::x2,   { "2x", "" } },
            { ESSAA::x4,   { "4x", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(DepthOfField)
{
    { ELanguage::English,  { "Depth of Field", "Blur objects based on distance from focus point." } },
    { ELanguage::Japanese, { "è¢«å†™ç•Œæ·±åº¦", "ãƒ•ã‚©ãƒ¼ã‚«ã‚¹ãƒã‚¤ãƒ³ãƒˆã‹ã‚‰ã®è·é›¢ã«åŸºã¥ã„ã¦ã‚ªãƒ–ã‚¸ã‚§ã‚¯ãƒˆã‚’ã¼ã‹ã—ã¾ã™ã€‚" } },
    { ELanguage::German,   { "TiefenschÃ¤rfe", "Objekte basierend auf Entfernung zum Fokuspunkt weichzeichnen." } },
    { ELanguage::French,   { "Profondeur de Champ", "Flouter les objets selon la distance au point focal." } },
    { ELanguage::Spanish,  { "Profundidad de Campo", "Desenfocar objetos segÃºn distancia al punto focal." } },
    { ELanguage::Italian,  { "ProfonditÃ  di Campo", "Sfoca gli oggetti in base alla distanza dal punto focale." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EDepthOfField)
{
    {
        ELanguage::English,
        {
            { EDepthOfField::Off,    { "Off", "" } },
            { EDepthOfField::Low,    { "Low", "" } },
            { EDepthOfField::Medium, { "Medium", "" } },
            { EDepthOfField::High,   { "High", "" } },
            { EDepthOfField::Ultra,  { "Ultra", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(DOFFocusDistance)
{
    { ELanguage::English,  { "Focus Distance", "Distance to the focus plane in meters." } },
    { ELanguage::Japanese, { "ãƒ•ã‚©ãƒ¼ã‚«ã‚¹è·é›¢", "ãƒ•ã‚©ãƒ¼ã‚«ã‚¹é¢ã¾ã§ã®è·é›¢ï¼ˆãƒ¡ãƒ¼ãƒˆãƒ«ï¼‰" } },
    { ELanguage::German,   { "Fokusabstand", "Abstand zur Fokusebene in Metern." } },
    { ELanguage::French,   { "Distance Focale", "Distance au plan focal en mÃ¨tres." } },
    { ELanguage::Spanish,  { "Distancia Focal", "Distancia al plano de enfoque en metros." } },
    { ELanguage::Italian,  { "Distanza Focale", "Distanza dal piano focale in metri." } }
};

CONFIG_DEFINE_LOCALE(DOFApertureSize)
{
    { ELanguage::English,  { "Aperture Size", "Size of the lens aperture (smaller = sharper, larger = more blur)." } },
    { ELanguage::Japanese, { "çµžã‚Šã‚µã‚¤ã‚º", "ãƒ¬ãƒ³ã‚ºçµžã‚Šã®ã‚µã‚¤ã‚ºï¼ˆå°=ã‚·ãƒ£ãƒ¼ãƒ—ã€å¤§=ã¼ã‹ã—ï¼‰" } },
    { ELanguage::German,   { "BlendengrÃ¶ÃŸe", "GrÃ¶ÃŸe der Linsenblende (kleiner = schÃ¤rfer)." } },
    { ELanguage::French,   { "Ouverture", "Taille de l'ouverture (petit = net, grand = flou)." } },
    { ELanguage::Spanish,  { "Apertura", "TamaÃ±o de la apertura (pequeÃ±o = nÃ­tido, grande = borroso)." } },
    { ELanguage::Italian,  { "Apertura", "Dimensione dell'apertura (piccolo = nitido, grande = sfocato)." } }
};

CONFIG_DEFINE_LOCALE(SSAO)
{
    { ELanguage::English,  { "SSAO", "Screen-Space Ambient Occlusion adds realistic shadows in corners and crevices." } },
    { ELanguage::Japanese, { "SSAO", "ã‚¹ã‚¯ãƒªãƒ¼ãƒ³ã‚¹ãƒšãƒ¼ã‚¹ã‚¢ãƒ³ãƒ“ã‚¨ãƒ³ãƒˆã‚ªã‚¯ãƒ«ãƒ¼ã‚¸ãƒ§ãƒ³ã€‚è§’ã‚„éš™é–“ã«ãƒªã‚¢ãƒ«ãªå½±ã‚’è¿½åŠ ã—ã¾ã™ã€‚" } },
    { ELanguage::German,   { "SSAO", "Bildschirmbasierte Umgebungsverdeckung fÃ¼r realistische Schatten." } },
    { ELanguage::French,   { "SSAO", "Occlusion ambiante en espace Ã©cran pour des ombres rÃ©alistes." } },
    { ELanguage::Spanish,  { "SSAO", "OclusiÃ³n ambiental en espacio de pantalla para sombras realistas." } },
    { ELanguage::Italian,  { "SSAO", "Occlusione ambientale nello spazio dello schermo per ombre realistiche." } }
};

CONFIG_DEFINE_ENUM_LOCALE(ESSAO)
{
    {
        ELanguage::English,
        {
            { ESSAO::Off,    { "Off", "" } },
            { ESSAO::Low,    { "Low", "" } },
            { ESSAO::Medium, { "Medium", "" } },
            { ESSAO::High,   { "High", "" } },
            { ESSAO::Ultra,  { "Ultra", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(SSAORadius)
{
    { ELanguage::English,  { "SSAO Radius", "World-space radius for ambient occlusion sampling." } }
};

CONFIG_DEFINE_LOCALE(SSAOIntensity)
{
    { ELanguage::English,  { "SSAO Intensity", "Strength of the ambient occlusion effect." } }
};

CONFIG_DEFINE_LOCALE(SSAOBias)
{
    { ELanguage::English,  { "SSAO Bias", "Depth comparison bias to prevent self-occlusion artifacts." } }
};

CONFIG_DEFINE_LOCALE(SSAOFalloffDistance)
{
    { ELanguage::English,  { "SSAO Falloff", "Distance at which ambient occlusion fades out." } }
};

CONFIG_DEFINE_LOCALE(FilmGrain)
{
    { ELanguage::English,  { "Film Grain", "Add cinematic film grain noise to the image." } },
    { ELanguage::Japanese, { "ãƒ•ã‚£ãƒ«ãƒ ã‚°ãƒ¬ã‚¤ãƒ³", "æ˜ ç”»é¢¨ã®ãƒŽã‚¤ã‚ºã‚’è¿½åŠ ã—ã¾ã™ã€‚" } },
    { ELanguage::German,   { "FilmkÃ¶rnung", "Kinematisches Filmkorn zum Bild hinzufÃ¼gen." } },
    { ELanguage::French,   { "Grain de Film", "Ajouter du grain cinÃ©matographique Ã  l'image." } },
    { ELanguage::Spanish,  { "Grano de PelÃ­cula", "AÃ±adir grano cinematogrÃ¡fico a la imagen." } },
    { ELanguage::Italian,  { "Grana Pellicola", "Aggiungi grana cinematografica all'immagine." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EFilmGrain)
{
    {
        ELanguage::English,
        {
            { EFilmGrain::Off,    { "Off", "" } },
            { EFilmGrain::Light,  { "Light", "" } },
            { EFilmGrain::Medium, { "Medium", "" } },
            { EFilmGrain::Heavy,  { "Heavy", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(FilmGrainIntensity)
{
    { ELanguage::English,  { "Grain Intensity", "Intensity of the film grain effect (0.0-1.0)." } },
    { ELanguage::Japanese, { "ã‚°ãƒ¬ã‚¤ãƒ³å¼·åº¦", "ãƒ•ã‚£ãƒ«ãƒ ã‚°ãƒ¬ã‚¤ãƒ³ã®å¼·åº¦" } },
    { ELanguage::German,   { "KÃ¶rnung IntensitÃ¤t", "IntensitÃ¤t der FilmkÃ¶rnung." } },
    { ELanguage::French,   { "IntensitÃ© du Grain", "IntensitÃ© de l'effet de grain." } },
    { ELanguage::Spanish,  { "Intensidad del Grano", "Intensidad del efecto de grano." } },
    { ELanguage::Italian,  { "IntensitÃ  Grana", "IntensitÃ  dell'effetto grana." } }
};

CONFIG_DEFINE_LOCALE(ChromaticAberration)
{
    { ELanguage::English,  { "Chromatic Aberration", "Simulate lens color fringing effect." } },
    { ELanguage::Japanese, { "è‰²åŽå·®", "ãƒ¬ãƒ³ã‚ºã®è‰²ãšã‚ŒåŠ¹æžœã‚’ã‚·ãƒŸãƒ¥ãƒ¬ãƒ¼ãƒˆã—ã¾ã™ã€‚" } },
    { ELanguage::German,   { "Chromatische Aberration", "Linsen-Farbsaum-Effekt simulieren." } },
    { ELanguage::French,   { "Aberration Chromatique", "Simuler l'effet de frange colorÃ©e." } },
    { ELanguage::Spanish,  { "AberraciÃ³n CromÃ¡tica", "Simular efecto de franja de color." } },
    { ELanguage::Italian,  { "Aberrazione Cromatica", "Simula l'effetto di frangia colorata." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EChromaticAberration)
{
    {
        ELanguage::English,
        {
            { EChromaticAberration::Off,    { "Off", "" } },
            { EChromaticAberration::Subtle, { "Subtle", "" } },
            { EChromaticAberration::Normal, { "Normal", "" } },
            { EChromaticAberration::Strong, { "Strong", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(ChromaticAberrationIntensity)
{
    { ELanguage::English,  { "CA Intensity", "Intensity of the chromatic aberration effect." } },
    { ELanguage::Japanese, { "è‰²åŽå·®å¼·åº¦", "è‰²åŽå·®åŠ¹æžœã®å¼·åº¦" } },
    { ELanguage::German,   { "CA IntensitÃ¤t", "IntensitÃ¤t der chromatischen Aberration." } },
    { ELanguage::French,   { "IntensitÃ© CA", "IntensitÃ© de l'aberration chromatique." } },
    { ELanguage::Spanish,  { "Intensidad CA", "Intensidad de la aberraciÃ³n cromÃ¡tica." } },
    { ELanguage::Italian,  { "IntensitÃ  AC", "IntensitÃ  dell'aberrazione cromatica." } }
};

CONFIG_DEFINE_LOCALE(Upscaler)
{
    { ELanguage::English,  { "Upscaler", "AI/algorithmic upscaling technology (FSR 3, DLSS, XeSS)." } },
    { ELanguage::Japanese, { "ã‚¢ãƒƒãƒ—ã‚¹ã‚±ãƒ¼ãƒ©ãƒ¼", "AI/ã‚¢ãƒ«ã‚´ãƒªã‚ºãƒ ã‚¢ãƒƒãƒ—ã‚¹ã‚±ãƒ¼ãƒªãƒ³ã‚°æŠ€è¡“" } },
    { ELanguage::German,   { "Upscaler", "KI/algorithmische Upscaling-Technologie." } },
    { ELanguage::French,   { "Upscaler", "Technologie d'upscaling IA/algorithmique." } },
    { ELanguage::Spanish,  { "Upscaler", "TecnologÃ­a de escalado IA/algorÃ­tmica." } },
    { ELanguage::Italian,  { "Upscaler", "Tecnologia di upscaling IA/algoritmica." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EUpscaler)
{
    {
        ELanguage::English,
        {
            { EUpscaler::Off,     { "Off", "" } },
            { EUpscaler::FSR1,    { "FSR 1.0", "" } },
            { EUpscaler::FSR3,    { "FSR 3.0", "" } },
            { EUpscaler::DLSS,    { "DLSS", "" } },
            { EUpscaler::XeSS,    { "XeSS", "" } },
            { EUpscaler::MetalFX, { "MetalFX", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(UpscaleQuality)
{
    { ELanguage::English,  { "Upscale Quality", "Quality preset for upscaling (affects render resolution)." } },
    { ELanguage::Japanese, { "ã‚¢ãƒƒãƒ—ã‚¹ã‚±ãƒ¼ãƒ«å“è³ª", "ã‚¢ãƒƒãƒ—ã‚¹ã‚±ãƒ¼ãƒªãƒ³ã‚°ã®å“è³ªãƒ—ãƒªã‚»ãƒƒãƒˆ" } },
    { ELanguage::German,   { "Upscale-QualitÃ¤t", "QualitÃ¤tsvoreinstellung fÃ¼r Upscaling." } },
    { ELanguage::French,   { "QualitÃ© Upscale", "PrÃ©rÃ©glage de qualitÃ© d'upscaling." } },
    { ELanguage::Spanish,  { "Calidad Upscale", "Preajuste de calidad de escalado." } },
    { ELanguage::Italian,  { "QualitÃ  Upscale", "Preimpostazione qualitÃ  upscaling." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EUpscaleQuality)
{
    {
        ELanguage::English,
        {
            { EUpscaleQuality::UltraQuality,     { "Ultra Quality", "" } },
            { EUpscaleQuality::Quality,          { "Quality", "" } },
            { EUpscaleQuality::Balanced,         { "Balanced", "" } },
            { EUpscaleQuality::Performance,      { "Performance", "" } },
            { EUpscaleQuality::UltraPerformance, { "Ultra Performance", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(FrameGeneration)
{
    { ELanguage::English,  { "Frame Generation", "Generate interpolated frames for higher FPS (requires FSR 3 or DLSS 3)." } },
    { ELanguage::Japanese, { "ãƒ•ãƒ¬ãƒ¼ãƒ ç”Ÿæˆ", "ãƒ•ãƒ¬ãƒ¼ãƒ ã‚’è£œé–“ã—ã¦é«˜FPSã‚’å®Ÿç¾ï¼ˆFSR 3ã¾ãŸã¯DLSS 3ãŒå¿…è¦ï¼‰" } },
    { ELanguage::German,   { "Frame-Generierung", "Generiert interpolierte Frames fÃ¼r hÃ¶here FPS." } },
    { ELanguage::French,   { "GÃ©nÃ©ration de Frames", "GÃ©nÃ¨re des frames interpolÃ©es pour un FPS plus Ã©levÃ©." } },
    { ELanguage::Spanish,  { "GeneraciÃ³n de Frames", "Genera frames interpolados para mayor FPS." } },
    { ELanguage::Italian,  { "Generazione Frame", "Genera frame interpolati per FPS piÃ¹ alti." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EFrameGeneration)
{
    {
        ELanguage::English,
        {
            { EFrameGeneration::Off,    { "Off", "" } },
            { EFrameGeneration::FSR3FG, { "FSR 3 Frame Gen", "" } },
            { EFrameGeneration::DLSSFG, { "DLSS Frame Gen", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(UpscaleSharpness)
{
    { ELanguage::English,  { "Upscale Sharpness", "Sharpening intensity for upscaled image (0.0-1.0)." } },
    { ELanguage::Japanese, { "ã‚¢ãƒƒãƒ—ã‚¹ã‚±ãƒ¼ãƒ«ã‚·ãƒ£ãƒ¼ãƒ—ãƒã‚¹", "ã‚¢ãƒƒãƒ—ã‚¹ã‚±ãƒ¼ãƒ«å¾Œã®ã‚·ãƒ£ãƒ¼ãƒ—ãƒã‚¹å¼·åº¦" } },
    { ELanguage::German,   { "Upscale-SchÃ¤rfe", "SchÃ¤rfungsintensitÃ¤t fÃ¼r hochskaliertes Bild." } },
    { ELanguage::French,   { "NettetÃ© Upscale", "IntensitÃ© de nettetÃ© pour l'image mise Ã  l'Ã©chelle." } },
    { ELanguage::Spanish,  { "Nitidez Upscale", "Intensidad de nitidez para imagen escalada." } },
    { ELanguage::Italian,  { "Nitidezza Upscale", "IntensitÃ  nitidezza per immagine upscalata." } }
};

CONFIG_DEFINE_LOCALE(AntiAliasing)
{
    { ELanguage::English,  { "Anti-Aliasing", "Adjust the amount of smoothing applied to jagged edges." } },
    { ELanguage::Japanese, { "ã‚¢ãƒ³ãƒã‚¨ã‚¤ãƒªã‚¢ã‚¹", "ã‚¢ãƒ³ãƒã‚¨ã‚¤ãƒªã‚¢ã‚¹ã®ç¨®é¡žã‚’é¸æŠžã§ãã¾ã™" } },
    { ELanguage::German,   { "KantenglÃ¤ttung", "Passe die Menge an KantenglÃ¤ttung an." } },
    { ELanguage::French,   { "AnticrÃ©nelage", "Ajuste le niveau d'anticrÃ©nelage appliquÃ© aux bords des objets." } },
    { ELanguage::Spanish,  { "Anti-Aliasing", "Ajusta el nivel de suavizado aplicado a los dientes de sierra." } },
    { ELanguage::Italian,  { "Anti-Aliasing", "Regola la quantitÃ  di smussamento applicata ai bordi." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EAntiAliasing)
{
    {
        ELanguage::English,
        {
            { EAntiAliasing::Off, { "Off", "" } }
        }
    },
    {
        ELanguage::Japanese,
        {
            { EAntiAliasing::Off, { "ã‚ªãƒ•", "" } },
        }
    },
    {
        ELanguage::German,
        {
            { EAntiAliasing::Off, { "Aus", "" } }
        }
    },
    {
        ELanguage::French,
        {
            { EAntiAliasing::Off, { "Non", "" } }
        }
    },
    {
        ELanguage::Spanish,
        {
            { EAntiAliasing::Off, { "No", "" } },
        }
    },
    {
        ELanguage::Italian,
        {
            { EAntiAliasing::Off, { "No", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(TransparencyAntiAliasing)
{
    { ELanguage::English,  { "Transparency Anti-Aliasing", "Apply anti-aliasing to alpha transparent textures." } },
    { ELanguage::Japanese, { "é€æ˜Žåº¦ã®ã‚¢ãƒ³ãƒã‚¨ã‚¤ãƒªã‚¢ã‚¹", "é€éŽãƒ†ã‚¯ã‚¹ãƒãƒ£ã«ã‚¢ãƒ³ãƒã‚¨ã‚¤ãƒªã‚¢ã‚¹ã‚’é©ç”¨ã—ã¾ã™" } },
    { ELanguage::German,   { "Transparenz-KantenglÃ¤ttung", "Wende KantenglÃ¤ttung auf Alpha-Transparenz-Texturen an." } },
    { ELanguage::French,   { "AnticrÃ©nelage de transparence", "Applique l'anticrÃ©nelage sur les textures transparentes." } },
    { ELanguage::Spanish,  { "Anti-Aliasing de transparencias", "Aplica antialiasing a las texturas transparentes." } },
    { ELanguage::Italian,  { "Anti-Aliasing su texture trasparenti", "Applica l'anti-aliasing alle texture trasparenti." } }
};

CONFIG_DEFINE_LOCALE(ShadowResolution)
{
    { ELanguage::English,  { "Shadow Resolution", "Set the resolution of real-time shadows." } },
    { ELanguage::Japanese, { "å½±ã®è§£åƒåº¦", "å½±ã®è§£åƒåº¦ã‚’è¨­å®šã§ãã¾ã™" } },
    { ELanguage::German,   { "SchattenauflÃ¶sung", "Stelle die AuflÃ¶sung der Echtzeit-Schatten ein." } },
    { ELanguage::French,   { "RÃ©solution des ombres", "DÃ©finit la rÃ©solution des ombres en temps rÃ©el." } },
    { ELanguage::Spanish,  { "ResoluciÃ³n de sombras", "Establece la resoluciÃ³n de las sombras en tiempo real." } },
    { ELanguage::Italian,  { "Risoluzione ombre", "Imposta la risoluzioni delle ombre in tempo reale." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EShadowResolution)
{
    {
        ELanguage::English,
        {
            { EShadowResolution::Original, { "Original", "" } },
            { EShadowResolution::x512,     { "512x512", "" } },
            { EShadowResolution::x1024,    { "1024x1024", "" } },
            { EShadowResolution::x2048,    { "2048x2048", "" } },
            { EShadowResolution::x4096,    { "4096x4096", "" } },
            { EShadowResolution::x8192,    { "8192x8192", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(ShadowFilter)
{
    { ELanguage::English,  { "Shadow Filter", "Shadow filtering quality (PCF = softer edges, PCSS = contact hardening)." } },
    { ELanguage::Japanese, { "ã‚·ãƒ£ãƒ‰ã‚¦ãƒ•ã‚£ãƒ«ã‚¿ãƒ¼", "å½±ã®ãƒ•ã‚£ãƒ«ã‚¿ãƒªãƒ³ã‚°å“è³ª" } },
    { ELanguage::German,   { "Schatten-Filter", "SchattenfilterqualitÃ¤t." } },
    { ELanguage::French,   { "Filtre d'ombre", "QualitÃ© de filtrage des ombres." } },
    { ELanguage::Spanish,  { "Filtro de sombras", "Calidad del filtrado de sombras." } },
    { ELanguage::Italian,  { "Filtro ombre", "QualitÃ  del filtraggio delle ombre." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EShadowFilter)
{
    {
        ELanguage::English,
        {
            { EShadowFilter::Off,    { "Off (Hard)", "" } },
            { EShadowFilter::PCF3x3, { "PCF 3x3", "" } },
            { EShadowFilter::PCF5x5, { "PCF 5x5", "" } },
            { EShadowFilter::PCF7x7, { "PCF 7x7", "" } },
            { EShadowFilter::PCSS,   { "PCSS (Soft)", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(ReflectionResolution)
{
    { ELanguage::English,  { "Reflection Resolution", "Set the resolution of real-time reflections." } },
    { ELanguage::Japanese, { "åå°„è§£åƒåº¦", "ãƒªã‚¢ãƒ«ã‚¿ã‚¤ãƒ åå°„ã®è§£åƒåº¦ã‚’è¨­å®šã—ã¾ã™" } },
    { ELanguage::German,   { "ReflektionsauflÃ¶sung", "Bestimmt die AuflÃ¶sung der Echtzeitreflektionen." } },
    { ELanguage::French,   { "RÃ©solution des reflets", "DÃ©finir la rÃ©solution des reflets en temps rÃ©el." } },
    { ELanguage::Spanish,  { "ResoluciÃ³n de reflejos", "Establece la resoluciÃ³n de los reflejos en tiempo real." } },
    { ELanguage::Italian,  { "Risoluzione riflessi", "Imposta la risoluzione dei riflessi in tempo reale." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EReflectionResolution)
{
    {
        ELanguage::English,
        {
            { EReflectionResolution::Eighth, { "12.5%", "" } },
            { EReflectionResolution::Quarter, { "25%", "" } },
            { EReflectionResolution::Half, { "50%", "" } },
            { EReflectionResolution::Full, { "100%", "" } }
        }
    }
};

CONFIG_DEFINE_LOCALE(RadialBlur)
{
    { ELanguage::English,  { "Radial Blur", "Change the quality of the radial blur." } },
    { ELanguage::Japanese, { "æ”¾å°„çŠ¶ã¼ã‹ã—", "æ”¾å°„çŠ¶ã¼ã‹ã—ã®å“è³ªã‚’å¤‰æ›´ã—ã¾ã™" } },
    { ELanguage::German,   { "Radiale UnschÃ¤rfe", "VerÃ¤ndere die QualitÃ¤t der radialen UnschÃ¤rfe." } },
    { ELanguage::French,   { "Flou Radial", "Modifier la qualitÃ© du flou radial." } },
    { ELanguage::Spanish,  { "Desenfoque radial", "Cambia la calidad del desenfoque radial." } },
    { ELanguage::Italian,  { "Sfocatura radiale", "Modifica la qualitÃ  della sfocatura radiale." } }
};

CONFIG_DEFINE_ENUM_LOCALE(ERadialBlur)
{
    {
        ELanguage::English,
        {
            { ERadialBlur::Off,      { "Off", "" } },
            { ERadialBlur::Original, { "Original", "" } },
            { ERadialBlur::Enhanced, { "Enhanced", "Enhanced: uses more samples for smoother radial blur." } }
        }
    },
    {
        ELanguage::Japanese,
        {
            { ERadialBlur::Off,      { "ã‚ªãƒ•", "" } },
            { ERadialBlur::Original, { "ã‚ªãƒªã‚¸ãƒŠãƒ«", "" } },
            { ERadialBlur::Enhanced, { "ã‚¨ãƒ³ãƒãƒ³ã‚¹ãƒ‰", "ã‚¨ãƒ³ãƒãƒ³ã‚¹ãƒ‰ï¼šã‚ˆã‚Šå¤šãã®ã‚µãƒ³ãƒ—ãƒ«ã‚’ä½¿ç”¨ã—ã¦ã‚ˆã‚Šã‚¹ãƒ ãƒ¼ã‚ºãªæ”¾å°„çŠ¶ã¼ã‹ã—ã‚’å®Ÿç¾ã—ã¾ã™" } }
        }
    },
    {
        ELanguage::German,
        {
            { ERadialBlur::Off,      { "Aus", "" } },
            { ERadialBlur::Original, { "Original", "" } },
            { ERadialBlur::Enhanced, { "Verbessert", "Verbessert: Benutzt mehr Samples um eine weichere radiale UnschÃ¤rfe zu erzeugen." } }
        }
    },
    {
        ELanguage::French,
        {
            { ERadialBlur::Off,      { "Non", "" } },
            { ERadialBlur::Original, { "Original", "" } },
            { ERadialBlur::Enhanced, { "AmÃ©liorÃ©", "AmÃ©liorÃ© : utilise plus d'Ã©chantillons pour un flou radial plus lisse." } }
        }
    },
    {
        ELanguage::Spanish,
        {
            { ERadialBlur::Off,      { "No", "" } },
            { ERadialBlur::Original, { "Original", "" } },
            { ERadialBlur::Enhanced, { "Mejorado", "Mejorado: utiliza mÃ¡s muestras para un desenfoque radial mÃ¡s suave." } }
        }
    },
    {
        ELanguage::Italian,
        {
            { ERadialBlur::Off,      { "No", "" } },
            { ERadialBlur::Original, { "Originale", "" } },
            { ERadialBlur::Enhanced, { "Migliorato", "Migliorato: utilizza piÃ¹ campioni per una sfocatura radiale piÃ¹ uniforme." } }
        }
    }
};

CONFIG_DEFINE_LOCALE(CutsceneAspectRatio)
{
    { ELanguage::English,  { "Cutscene Aspect Ratio", "Change the aspect ratio of the real-time cutscenes." } },
    { ELanguage::Japanese, { "ã‚¢ã‚¹ãƒšã‚¯ãƒˆæ¯”ã®ã‚«ãƒƒãƒˆã‚·ãƒ¼ãƒ³", "ãƒªã‚¢ãƒ«ã‚¿ã‚¤ãƒ ã‚«ãƒƒãƒˆã‚·ãƒ¼ãƒ³ã®ã‚¢ã‚¹ãƒšã‚¯ãƒˆæ¯”ã‚’å¤‰æ›´ã§ãã¾ã™" } },
    { ELanguage::German,   { "Zwischensequenz-SeitenverhÃ¤ltnis", "VerÃ¤ndere das SeitenverhÃ¤ltnis der Echtzeit-Zwischensequenzen." } },
    { ELanguage::French,   { "Format des cinÃ©matiques", "Modifie le format d'image des cinÃ©matiques en temps rÃ©el." } },
    { ELanguage::Spanish,  { "RelaciÃ³n de aspecto de cinemÃ¡ticas", "Cambia la relaciÃ³n de aspecto de las cinemÃ¡ticas en tiempo real." } },
    { ELanguage::Italian,  { "Rapporto d'aspetto dei filmati", "Cambia il rapporto d'aspetto dei filmati in tempo reale." } }
};

CONFIG_DEFINE_ENUM_LOCALE(ECutsceneAspectRatio)
{
    {
        ELanguage::English,
        {
            { ECutsceneAspectRatio::Original, { "Original", "Original: locks cutscenes to their original 16:9 aspect ratio." } },
            { ECutsceneAspectRatio::Unlocked, { "Unlocked", "Unlocked: allows cutscenes to adjust their aspect ratio to the window size. WARNING: this will introduce visual oddities past the original 16:9 aspect ratio." } }
        }
    },
    {
        ELanguage::Japanese,
        {
            { ECutsceneAspectRatio::Original, { "ã‚ªãƒªã‚¸ãƒŠãƒ«", "ã‚ªãƒªã‚¸ãƒŠãƒ«: ã‚«ãƒƒãƒˆã‚·ãƒ¼ãƒ³ã‚’å…ƒã®16:9ã®ã‚¢ã‚¹ãƒšã‚¯ãƒˆæ¯”ã«å›ºå®šã—ã¾ã™" } },
            { ECutsceneAspectRatio::Unlocked, { "è§£é™¤", "è§£é™¤: ã‚«ãƒƒãƒˆã‚·ãƒ¼ãƒ³ã®ã‚¢ã‚¹ãƒšã‚¯ãƒˆæ¯”ã‚’ã‚¦ã‚£ãƒ³ãƒ‰ã‚¦ã‚µã‚¤ã‚ºã«åˆã‚ã›ã¦èª¿æ•´ã—ã¾ã™ è­¦å‘Š: å…ƒã®16:9ã®ã‚¢ã‚¹ãƒšã‚¯ãƒˆæ¯”ã‚’è¶…ãˆã‚‹ã¨è¦–è¦šçš„ãªç•°å¸¸ãŒç™ºç”Ÿã—ã¾ã™" } },
        }
    },
    {
        ELanguage::German,
        {
            { ECutsceneAspectRatio::Original, { "Original", "Original: BehÃ¤lt die Zwischensequenzen in ihrem originalen 16:9 SeitenverhÃ¤ltnis." } },
            { ECutsceneAspectRatio::Unlocked, { "Entsperrt", "Entsperrt: Erlaubt Zwischensequenzen ihr SeitenverhÃ¤ltnis der FenstergrÃ¶ÃŸe anzupassen. WARNUNG: Diese Option kann zu visuellen Fehlern auÃŸerhalb der Grenzen des ursprÃ¼nglichen SeitenverhÃ¤ltnisses fÃ¼hren." } }
        }
    },
    {
        ELanguage::French,
        {
            { ECutsceneAspectRatio::Original, { "Original", "Original : force les cinÃ©matiques dans leur format 16:9 d'origine." } },
            { ECutsceneAspectRatio::Unlocked, { "Libre", "Libre : permet aux cinÃ©matiques d'adapter leur format d'image Ã  la taille de la fenÃªtre. ATTENTION : au delÃ  du format 16:9 d'origine, des bugs visuels apparaitront." } },
        }
    },
    {
        ELanguage::Spanish,
        {
            { ECutsceneAspectRatio::Original, { "Original", "Original: muestra las cinemÃ¡ticas en su relaciÃ³n de aspecto original de 16:9." } },
            { ECutsceneAspectRatio::Unlocked, { "Desbloqueado", "Desbloqueado: permite que las cinemÃ¡ticas ajusten su relaciÃ³n de aspecto al tamaÃ±o de la ventana. ADVERTENCIA: esto introducirÃ¡ rarezas visuales mÃ¡s allÃ¡ de la relaciÃ³n de aspecto original de 16:9." } },
        }
    },
    {
        ELanguage::Italian,
        {
            { ECutsceneAspectRatio::Original, { "Originale", "Originale: blocca il rapporto d'aspetto dei filmati a 16:9." } },
            { ECutsceneAspectRatio::Unlocked, { "Sbloccato", "Sbloccato: il rapporto d'aspetto verrÃ  regolato in base alle dimensioni della finestra. ATTENZIONE: questa opzione potrebbe causare dei problemi visivi se il rapporto d'aspetto Ã¨ oltre 16:9." } }
        }
    }
};

CONFIG_DEFINE_LOCALE(UIAlignmentMode)
{
    { ELanguage::English,  { "UI Alignment Mode", "Change how the UI aligns with the display." } },
    { ELanguage::Japanese, { "UIã‚¢ãƒ©ã‚¤ãƒ¡ãƒ³ãƒˆãƒ¢ãƒ¼ãƒ‰", "UIã¨ãƒ‡ã‚£ã‚¹ãƒ—ãƒ¬ã‚¤ã®é…ç½®ã‚’å¤‰æ›´ã§ãã¾ã™" } },
    { ELanguage::German,   { "BenutzeroberflÃ¤chenausrichtung", "VerÃ¤ndere wie die BenutzeroberflÃ¤che sich mit dem Bildschirm ausrichtet." } },
    { ELanguage::French,   { "Alignement de l'IU", "Modifie l'alignement de l'interface utilisateur sur l'Ã©cran." } },
    { ELanguage::Spanish,  { "Modo de alineamiento de UI", "Cambia la alineaciÃ³n de la interfaz de usuario con la pantalla." } },
    { ELanguage::Italian,  { "ModalitÃ  allineamento interfaccia", "Modifica come l'interfaccia si allinea con lo schermo." } }
};

CONFIG_DEFINE_ENUM_LOCALE(EUIAlignmentMode)
{
    {
        ELanguage::English,
        {
            { EUIAlignmentMode::Edge,    { "Edge", "Edge: the UI will align with the edges of the display." } },
            { EUIAlignmentMode::Centre,  { "Center", "Center: the UI will align with the center of the display." } }
        }
    },
    {
        ELanguage::Japanese,
        {
            { EUIAlignmentMode::Edge,    { "ã‚¨ãƒƒã‚¸", "ã‚¨ãƒƒã‚¸: UIãŒãƒ‡ã‚£ã‚¹ãƒ—ãƒ¬ã‚¤ã®ç«¯ã«æƒã„ã¾ã™" } },
            { EUIAlignmentMode::Centre,  { "ã‚»ãƒ³ã‚¿ãƒ¼", "ã‚»ãƒ³ã‚¿ãƒ¼: UIãŒãƒ‡ã‚£ã‚¹ãƒ—ãƒ¬ã‚¤ã®ä¸­å¤®ã«æƒã„ã¾ã™" } },
        }
    },
    {
        ELanguage::German,
        {
            { EUIAlignmentMode::Edge,    { "Rand", "Rand: Die BenutzeroberflÃ¤che richtet sich zum Rand des Bildschirms aus." } },
            { EUIAlignmentMode::Centre,  { "Mitte", "Mitte: Die BenutzeroberflÃ¤che richtet sich zur Mitte des Bildschirms aus." } }
        }
    },
    {
        ELanguage::French,
        {
            { EUIAlignmentMode::Edge,    { "Bord", "Bord : l'interface utilisateur sera alignÃ©e sur les bords de l'Ã©cran." } },
            { EUIAlignmentMode::Centre,  { "CentrÃ©e", "CentrÃ©e : l'interface utilisateur sera alignÃ©e sur le centre de l'Ã©cran." } },
        }
    },
    {
        ELanguage::Spanish,
        {
            { EUIAlignmentMode::Edge,    { "Borde", "Borde: la interfaz de usuario se alinearÃ¡ con los bordes de la pantalla." } },
            { EUIAlignmentMode::Centre,  { "Centro", "Centro: la interfaz de usuario se alinearÃ¡ con el centro de la pantalla." } },
        }
    },
    {
        ELanguage::Italian,
        {
            { EUIAlignmentMode::Edge,    { "Bordi", "Bordi: l'interfaccia si allineerÃ  con i bordi dello schermo." } },
            { EUIAlignmentMode::Centre,  { "Centro", "Centro: l'interfaccia si allineerÃ  con il centro dello schermo." } }
        }
    }
};

// Post-Processing Effect Locales
CONFIG_DEFINE_LOCALE(VignetteEnabled)
{
    { ELanguage::English,  { "Vignette", "Enable screen edge darkening vignette effect." } },
    { ELanguage::Japanese, { "ãƒ“ãƒãƒƒãƒˆ", "ç”»é¢ç«¯ã‚’æš—ãã™ã‚‹ãƒ“ãƒãƒƒãƒˆåŠ¹æžœã‚’æœ‰åŠ¹ã«ã—ã¾ã™" } },
    { ELanguage::German,   { "Vignette", "Bildschirmrand-Verdunkelungseffekt aktivieren." } },
    { ELanguage::French,   { "Vignettage", "Activer l'effet d'assombrissement des bords." } },
    { ELanguage::Spanish,  { "ViÃ±eta", "Habilitar efecto de oscurecimiento de bordes." } },
    { ELanguage::Italian,  { "Vignettatura", "Abilita effetto di oscuramento dei bordi." } }
};

CONFIG_DEFINE_LOCALE(VignetteIntensity)
{
    { ELanguage::English,  { "Vignette Intensity", "Strength of the vignette darkening effect (0-1)." } },
    { ELanguage::Japanese, { "ãƒ“ãƒãƒƒãƒˆå¼·åº¦", "ãƒ“ãƒãƒƒãƒˆåŠ¹æžœã®å¼·ã•ï¼ˆ0ã€œ1ï¼‰" } },
    { ELanguage::German,   { "Vignette IntensitÃ¤t", "StÃ¤rke des Vignetten-Effekts (0-1)." } },
    { ELanguage::French,   { "IntensitÃ© Vignette", "Force de l'effet de vignettage (0-1)." } },
    { ELanguage::Spanish,  { "Intensidad ViÃ±eta", "Fuerza del efecto de viÃ±eta (0-1)." } },
    { ELanguage::Italian,  { "IntensitÃ  Vignettatura", "Forza dell'effetto vignettatura (0-1)." } }
};

CONFIG_DEFINE_LOCALE(VignetteRadius)
{
    { ELanguage::English,  { "Vignette Radius", "Inner radius where vignette effect begins (0-1)." } },
    { ELanguage::Japanese, { "ãƒ“ãƒãƒƒãƒˆåŠå¾„", "ãƒ“ãƒãƒƒãƒˆåŠ¹æžœãŒå§‹ã¾ã‚‹å†…å´ã®åŠå¾„ï¼ˆ0ã€œ1ï¼‰" } },
    { ELanguage::German,   { "Vignette Radius", "Innerer Radius wo der Vignetten-Effekt beginnt (0-1)." } },
    { ELanguage::French,   { "Rayon Vignette", "Rayon intÃ©rieur oÃ¹ l'effet commence (0-1)." } },
    { ELanguage::Spanish,  { "Radio ViÃ±eta", "Radio interior donde comienza el efecto (0-1)." } },
    { ELanguage::Italian,  { "Raggio Vignettatura", "Raggio interno dove inizia l'effetto (0-1)." } }
};

CONFIG_DEFINE_LOCALE(VignetteSoftness)
{
    { ELanguage::English,  { "Vignette Softness", "Falloff softness of the vignette edge (higher = softer)." } },
    { ELanguage::Japanese, { "ãƒ“ãƒãƒƒãƒˆã‚½ãƒ•ãƒˆãƒã‚¹", "ãƒ“ãƒãƒƒãƒˆã‚¨ãƒƒã‚¸ã®æ¸›è¡°ã®æŸ”ã‚‰ã‹ã•" } },
    { ELanguage::German,   { "Vignette Weichheit", "Weichheit des Vignetten-Rands." } },
    { ELanguage::French,   { "Douceur Vignette", "Douceur du dÃ©gradÃ© du vignettage." } },
    { ELanguage::Spanish,  { "Suavidad ViÃ±eta", "Suavidad del borde de la viÃ±eta." } },
    { ELanguage::Italian,  { "Morbidezza Vignettatura", "Morbidezza del bordo della vignettatura." } }
};

CONFIG_DEFINE_LOCALE(VignetteRoundness)
{
    { ELanguage::English,  { "Vignette Roundness", "Shape of vignette (0 = follows aspect ratio, 1 = circular)." } },
    { ELanguage::Japanese, { "ãƒ“ãƒãƒƒãƒˆä¸¸ã¿", "ãƒ“ãƒãƒƒãƒˆã®å½¢çŠ¶ï¼ˆ0=ã‚¢ã‚¹ãƒšã‚¯ãƒˆæ¯”ã«å¾“ã†ã€1=å††å½¢ï¼‰" } },
    { ELanguage::German,   { "Vignette Rundheit", "Form der Vignette (0 = SeitenverhÃ¤ltnis, 1 = KreisfÃ¶rmig)." } },
    { ELanguage::French,   { "Rondeur Vignette", "Forme du vignettage (0 = ratio, 1 = circulaire)." } },
    { ELanguage::Spanish,  { "Redondez ViÃ±eta", "Forma de la viÃ±eta (0 = ratio, 1 = circular)." } },
    { ELanguage::Italian,  { "RotonditÃ  Vignettatura", "Forma della vignettatura (0 = ratio, 1 = circolare)." } }
};

CONFIG_DEFINE_LOCALE(TAABlendFactor)
{
    { ELanguage::English,  { "TAA Blend Factor", "TAA temporal blending strength (0.05-0.2 typical)." } },
    { ELanguage::Japanese, { "TAAãƒ–ãƒ¬ãƒ³ãƒ‰ä¿‚æ•°", "TAAã®æ™‚é–“çš„ãƒ–ãƒ¬ãƒ³ãƒ‰ã®å¼·ã•" } },
    { ELanguage::German,   { "TAA Mischfaktor", "TAA temporale MischstÃ¤rke." } },
    { ELanguage::French,   { "Facteur TAA", "Force du mÃ©lange temporel TAA." } },
    { ELanguage::Spanish,  { "Factor TAA", "Fuerza de mezcla temporal TAA." } },
    { ELanguage::Italian,  { "Fattore TAA", "Forza miscelazione temporale TAA." } }
};

CONFIG_DEFINE_LOCALE(TAAMotionScale)
{
    { ELanguage::English,  { "TAA Motion Scale", "Scale factor for motion vector influence in TAA." } },
    { ELanguage::Japanese, { "TAAãƒ¢ãƒ¼ã‚·ãƒ§ãƒ³ã‚¹ã‚±ãƒ¼ãƒ«", "TAAã§ã®ãƒ¢ãƒ¼ã‚·ãƒ§ãƒ³ãƒ™ã‚¯ãƒˆãƒ«ã®å½±éŸ¿åº¦" } },
    { ELanguage::German,   { "TAA Bewegungsskala", "Skalierungsfaktor fÃ¼r Bewegungsvektoren." } },
    { ELanguage::French,   { "Ã‰chelle Mouvement TAA", "Facteur d'Ã©chelle pour les vecteurs de mouvement." } },
    { ELanguage::Spanish,  { "Escala Movimiento TAA", "Factor de escala para vectores de movimiento." } },
    { ELanguage::Italian,  { "Scala Movimento TAA", "Fattore di scala per vettori di movimento." } }
};

CONFIG_DEFINE_LOCALE(SMAAEdgeThreshold)
{
    { ELanguage::English,  { "SMAA Edge Threshold", "Edge detection sensitivity for SMAA (lower = more edges)." } },
    { ELanguage::Japanese, { "SMAAã‚¨ãƒƒã‚¸é–¾å€¤", "SMAAã®ã‚¨ãƒƒã‚¸æ¤œå‡ºæ„Ÿåº¦" } },
    { ELanguage::German,   { "SMAA Kantenschwelle", "Kantenerkennungsempfindlichkeit fÃ¼r SMAA." } },
    { ELanguage::French,   { "Seuil Bords SMAA", "SensibilitÃ© de dÃ©tection des bords SMAA." } },
    { ELanguage::Spanish,  { "Umbral Bordes SMAA", "Sensibilidad de detecciÃ³n de bordes SMAA." } },
    { ELanguage::Italian,  { "Soglia Bordi SMAA", "SensibilitÃ  rilevamento bordi SMAA." } }
};

CONFIG_DEFINE_LOCALE(FSR1Sharpness)
{
    { ELanguage::English,  { "FSR 1.0 Sharpness", "Sharpening strength for FSR 1.0 RCAS pass (0-1)." } },
    { ELanguage::Japanese, { "FSR 1.0ã‚·ãƒ£ãƒ¼ãƒ—ãƒã‚¹", "FSR 1.0 RCASãƒ‘ã‚¹ã®ã‚·ãƒ£ãƒ¼ãƒ—åŒ–ã®å¼·ã•" } },
    { ELanguage::German,   { "FSR 1.0 SchÃ¤rfe", "SchÃ¤rfestÃ¤rke fÃ¼r FSR 1.0 RCAS." } },
    { ELanguage::French,   { "NettetÃ© FSR 1.0", "Force de nettetÃ© pour FSR 1.0 RCAS." } },
    { ELanguage::Spanish,  { "Nitidez FSR 1.0", "Fuerza de nitidez para FSR 1.0 RCAS." } },
    { ELanguage::Italian,  { "Nitidezza FSR 1.0", "Forza nitidezza per FSR 1.0 RCAS." } }
};

// LOD and Render Distance Settings
CONFIG_DEFINE_LOCALE(RenderDistanceMultiplier)
{
    { ELanguage::English,  { "Render Distance", "Multiplier for all render distances (1.0 = default, higher = farther)." } },
    { ELanguage::Japanese, { "æç”»è·é›¢", "å…¨ã¦ã®æç”»è·é›¢ã®ä¹—æ•°ï¼ˆ1.0=ãƒ‡ãƒ•ã‚©ãƒ«ãƒˆï¼‰" } },
    { ELanguage::German,   { "Renderdistanz", "Multiplikator fÃ¼r alle Renderdistanzen (1.0 = Standard)." } },
    { ELanguage::French,   { "Distance de rendu", "Multiplicateur pour toutes les distances de rendu (1.0 = dÃ©faut)." } },
    { ELanguage::Spanish,  { "Distancia de renderizado", "Multiplicador para todas las distancias de renderizado (1.0 = defecto)." } },
    { ELanguage::Italian,  { "Distanza di rendering", "Moltiplicatore per tutte le distanze di rendering (1.0 = default)." } }
};

CONFIG_DEFINE_LOCALE(LODDistanceMultiplier)
{
    { ELanguage::English,  { "LOD Distance", "Multiplier for LOD switch thresholds (higher = more detail at distance)." } },
    { ELanguage::Japanese, { "LODè·é›¢", "LODåˆ‡ã‚Šæ›¿ãˆé–¾å€¤ã®ä¹—æ•°ï¼ˆé«˜ã„=é ãã§ã‚‚é«˜å“è³ªï¼‰" } },
    { ELanguage::German,   { "LOD-Distanz", "Multiplikator fÃ¼r LOD-Schwellenwerte (hÃ¶her = mehr Detail)." } },
    { ELanguage::French,   { "Distance LOD", "Multiplicateur pour les seuils LOD (plus haut = plus de dÃ©tails)." } },
    { ELanguage::Spanish,  { "Distancia LOD", "Multiplicador para umbrales LOD (mayor = mÃ¡s detalle)." } },
    { ELanguage::Italian,  { "Distanza LOD", "Moltiplicatore per soglie LOD (maggiore = piÃ¹ dettagli)." } }
};

CONFIG_DEFINE_LOCALE(StreamingDistanceMultiplier)
{
    { ELanguage::English,  { "Streaming Distance", "Multiplier for asset streaming distances." } },
    { ELanguage::Japanese, { "ã‚¹ãƒˆãƒªãƒ¼ãƒŸãƒ³ã‚°è·é›¢", "ã‚¢ã‚»ãƒƒãƒˆã‚¹ãƒˆãƒªãƒ¼ãƒŸãƒ³ã‚°è·é›¢ã®ä¹—æ•°" } },
    { ELanguage::German,   { "Streaming-Distanz", "Multiplikator fÃ¼r Asset-Streaming-Distanzen." } },
    { ELanguage::French,   { "Distance de streaming", "Multiplicateur pour les distances de streaming." } },
    { ELanguage::Spanish,  { "Distancia de streaming", "Multiplicador para distancias de streaming." } },
    { ELanguage::Italian,  { "Distanza di streaming", "Moltiplicatore per distanze di streaming." } }
};

CONFIG_DEFINE_LOCALE(FarClipMultiplier)
{
    { ELanguage::English,  { "Far Clip Distance", "Multiplier for the far clipping plane distance." } },
    { ELanguage::Japanese, { "é ã‚¯ãƒªãƒƒãƒ—è·é›¢", "é ã‚¯ãƒªãƒƒãƒ”ãƒ³ã‚°é¢è·é›¢ã®ä¹—æ•°" } },
    { ELanguage::German,   { "Entfernte Clipping-Distanz", "Multiplikator fÃ¼r die entfernte Clipping-Ebene." } },
    { ELanguage::French,   { "Distance de clipping lointain", "Multiplicateur pour la distance de clipping lointain." } },
    { ELanguage::Spanish,  { "Distancia de recorte lejano", "Multiplicador para la distancia de recorte lejano." } },
    { ELanguage::Italian,  { "Distanza di clipping lontano", "Moltiplicatore per la distanza di clipping lontano." } }
};

CONFIG_DEFINE_LOCALE(DisableLOD)
{
    { ELanguage::English,  { "Disable LOD", "Completely disable LOD switching (always use highest detail models)." } },
    { ELanguage::Japanese, { "LODç„¡åŠ¹", "LODåˆ‡ã‚Šæ›¿ãˆã‚’å®Œå…¨ã«ç„¡åŠ¹ã«ã™ã‚‹ï¼ˆå¸¸ã«æœ€é«˜å“è³ªãƒ¢ãƒ‡ãƒ«ã‚’ä½¿ç”¨ï¼‰" } },
    { ELanguage::German,   { "LOD deaktivieren", "LOD-Umschaltung komplett deaktivieren (immer hÃ¶chste Detailstufe)." } },
    { ELanguage::French,   { "DÃ©sactiver LOD", "DÃ©sactiver complÃ¨tement le LOD (toujours les modÃ¨les les plus dÃ©taillÃ©s)." } },
    { ELanguage::Spanish,  { "Desactivar LOD", "Desactivar completamente el cambio de LOD (siempre mÃ¡ximo detalle)." } },
    { ELanguage::Italian,  { "Disabilita LOD", "Disabilita completamente il cambio LOD (sempre massimo dettaglio)." } }
};

CONFIG_DEFINE_LOCALE(EnableBloom)
{
    { ELanguage::English,  { "Bloom", "Enable bloom post-processing effect." } },
    { ELanguage::Japanese, { "ãƒ–ãƒ«ãƒ¼ãƒ ", "ãƒ–ãƒ«ãƒ¼ãƒ ãƒã‚¹ãƒˆãƒ—ãƒ­ã‚»ã‚¹åŠ¹æžœã‚’æœ‰åŠ¹ã«ã™ã‚‹" } },
    { ELanguage::German,   { "Bloom", "Bloom-Nachbearbeitungseffekt aktivieren." } },
    { ELanguage::French,   { "Bloom", "Activer l'effet de post-traitement bloom." } },
    { ELanguage::Spanish,  { "Bloom", "Activar el efecto de post-procesado bloom." } },
    { ELanguage::Italian,  { "Bloom", "Abilita l'effetto post-processing bloom." } }
};

CONFIG_DEFINE_LOCALE(BloomThreshold)
{
    { ELanguage::English,  { "Bloom Threshold", "Brightness threshold for bloom extraction." } },
    { ELanguage::Japanese, { "ãƒ–ãƒ«ãƒ¼ãƒ é–¾å€¤", "ãƒ–ãƒ«ãƒ¼ãƒ æŠ½å‡ºã®æ˜Žã‚‹ã•é–¾å€¤" } },
    { ELanguage::German,   { "Bloom-Schwellenwert", "Helligkeitsschwelle fÃ¼r Bloom-Extraktion." } },
    { ELanguage::French,   { "Seuil de bloom", "Seuil de luminositÃ© pour l'extraction du bloom." } },
    { ELanguage::Spanish,  { "Umbral de bloom", "Umbral de brillo para la extracciÃ³n de bloom." } },
    { ELanguage::Italian,  { "Soglia bloom", "Soglia di luminositÃ  per l'estrazione del bloom." } }
};

CONFIG_DEFINE_LOCALE(BloomIntensity)
{
    { ELanguage::English,  { "Bloom Intensity", "Intensity of the bloom effect." } },
    { ELanguage::Japanese, { "ãƒ–ãƒ«ãƒ¼ãƒ å¼·åº¦", "ãƒ–ãƒ«ãƒ¼ãƒ åŠ¹æžœã®å¼·åº¦" } },
    { ELanguage::German,   { "Bloom-IntensitÃ¤t", "IntensitÃ¤t des Bloom-Effekts." } },
    { ELanguage::French,   { "IntensitÃ© du bloom", "IntensitÃ© de l'effet bloom." } },
    { ELanguage::Spanish,  { "Intensidad de bloom", "Intensidad del efecto bloom." } },
    { ELanguage::Italian,  { "IntensitÃ  bloom", "IntensitÃ  dell'effetto bloom." } }
};

CONFIG_DEFINE_LOCALE(EnableSunShafts)
{
    { ELanguage::English,  { "Sun Shafts", "Enable volumetric light scattering (god rays)." } },
    { ELanguage::Japanese, { "ã‚µãƒ³ã‚·ãƒ£ãƒ•ãƒˆ", "ãƒœãƒªãƒ¥ãƒ¼ãƒ¡ãƒˆãƒªãƒƒã‚¯ãƒ©ã‚¤ãƒˆã‚¹ã‚­ãƒ£ã‚¿ãƒªãƒ³ã‚°ï¼ˆã‚´ãƒƒãƒ‰ãƒ¬ã‚¤ï¼‰ã‚’æœ‰åŠ¹ã«ã™ã‚‹" } },
    { ELanguage::German,   { "Sonnenstrahlen", "Volumetrische Lichtstreuung (Gottstrahlen) aktivieren." } },
    { ELanguage::French,   { "Rayons du soleil", "Activer la diffusion de lumiÃ¨re volumÃ©trique." } },
    { ELanguage::Spanish,  { "Rayos de sol", "Activar la dispersiÃ³n de luz volumÃ©trica." } },
    { ELanguage::Italian,  { "Raggi solari", "Abilita lo scattering volumetrico della luce." } }
};

CONFIG_DEFINE_LOCALE(SunShaftsDensity)
{
    { ELanguage::English,  { "Sun Shafts Density", "Density of the sun shaft rays." } },
    { ELanguage::Japanese, { "ã‚µãƒ³ã‚·ãƒ£ãƒ•ãƒˆå¯†åº¦", "ã‚µãƒ³ã‚·ãƒ£ãƒ•ãƒˆå…‰ç·šã®å¯†åº¦" } },
    { ELanguage::German,   { "Sonnenstrahlen-Dichte", "Dichte der Sonnenstrahlen." } },
    { ELanguage::French,   { "DensitÃ© des rayons", "DensitÃ© des rayons du soleil." } },
    { ELanguage::Spanish,  { "Densidad de rayos", "Densidad de los rayos de sol." } },
    { ELanguage::Italian,  { "DensitÃ  raggi", "DensitÃ  dei raggi solari." } }
};

CONFIG_DEFINE_LOCALE(SunShaftsWeight)
{
    { ELanguage::English,  { "Sun Shafts Weight", "Weight of each sample in sun shaft calculation." } },
    { ELanguage::Japanese, { "ã‚µãƒ³ã‚·ãƒ£ãƒ•ãƒˆé‡ã¿", "ã‚µãƒ³ã‚·ãƒ£ãƒ•ãƒˆè¨ˆç®—ã«ãŠã‘ã‚‹å„ã‚µãƒ³ãƒ—ãƒ«ã®é‡ã¿" } },
    { ELanguage::German,   { "Sonnenstrahlen-Gewicht", "Gewicht jeder Probe in der Berechnung." } },
    { ELanguage::French,   { "Poids des rayons", "Poids de chaque Ã©chantillon dans le calcul." } },
    { ELanguage::Spanish,  { "Peso de rayos", "Peso de cada muestra en el cÃ¡lculo." } },
    { ELanguage::Italian,  { "Peso raggi", "Peso di ogni campione nel calcolo." } }
};

CONFIG_DEFINE_LOCALE(SunShaftsDecay)
{
    { ELanguage::English,  { "Sun Shafts Decay", "How quickly sun shafts fade with distance." } },
    { ELanguage::Japanese, { "ã‚µãƒ³ã‚·ãƒ£ãƒ•ãƒˆæ¸›è¡°", "ã‚µãƒ³ã‚·ãƒ£ãƒ•ãƒˆãŒè·é›¢ã«å¿œã˜ã¦ã©ã‚Œã ã‘æ—©ãæ¸›è¡°ã™ã‚‹ã‹" } },
    { ELanguage::German,   { "Sonnenstrahlen-Abklingen", "Wie schnell Sonnenstrahlen mit Entfernung verblassen." } },
    { ELanguage::French,   { "DÃ©clin des rayons", "Vitesse de disparition des rayons avec la distance." } },
    { ELanguage::Spanish,  { "Decaimiento de rayos", "QuÃ© tan rÃ¡pido se desvanecen los rayos con la distancia." } },
    { ELanguage::Italian,  { "Decadimento raggi", "Quanto velocemente i raggi svaniscono con la distanza." } }
};

CONFIG_DEFINE_LOCALE(SunShaftsExposure)
{
    { ELanguage::English,  { "Sun Shafts Exposure", "Exposure/brightness of the sun shaft effect." } },
    { ELanguage::Japanese, { "ã‚µãƒ³ã‚·ãƒ£ãƒ•ãƒˆéœ²å‡º", "ã‚µãƒ³ã‚·ãƒ£ãƒ•ãƒˆåŠ¹æžœã®éœ²å‡º/æ˜Žã‚‹ã•" } },
    { ELanguage::German,   { "Sonnenstrahlen-Belichtung", "Belichtung/Helligkeit des Effekts." } },
    { ELanguage::French,   { "Exposition des rayons", "Exposition/luminositÃ© de l'effet." } },
    { ELanguage::Spanish,  { "ExposiciÃ³n de rayos", "ExposiciÃ³n/brillo del efecto." } },
    { ELanguage::Italian,  { "Esposizione raggi", "Esposizione/luminositÃ  dell'effetto." } }
};
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
