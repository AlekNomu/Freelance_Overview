#include "md_user_infos.h"
#include <QSettings>
#include <QDir>
#include "Utils/text_utils.h"

MD_User_Infos::MD_User_Infos()
{

}

MD_User_Infos::~MD_User_Infos()
{

}

void MD_User_Infos::saveUserData(QString _sName, const QVariant& _vValue)
{
    QSettings settings("Alek's", "helpAE");
    settings.setValue(_sName, _vValue);
}

bool MD_User_Infos::loadUserData(QString _sName,  QVariant& _vValue)
{
    QSettings settings("Alek's", "helpAE");

    if (settings.contains(_sName))
    {
        _vValue = settings.value(_sName);
        return true;
    }

    return false;
}

void MD_User_Infos::saveFolderPath(QString _sFolderPath)
{
    QSettings settings("Alek's", "helpAE");
    settings.setValue(TEXT_FOLDERPATH, _sFolderPath);
}

QString MD_User_Infos::loadFolderPath(void)
{
    QSettings settings("Alek's", "helpAE");
    QString _sFolderPath = settings.value(TEXT_FOLDERPATH, QDir::homePath()).toString();

    QDir _qDir(_sFolderPath);

    // Verify is the folder exists
    if (!_qDir.exists())
    {
        // Use the default folder if it does not exist
        _sFolderPath = QDir::homePath();
        saveFolderPath(_sFolderPath); // Enregistrer le nouveau chemin par défaut
    }

    return _sFolderPath;
}
