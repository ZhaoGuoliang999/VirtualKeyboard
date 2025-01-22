#include "platforminputcontextplugin.h"
#include "inputcontext.h"
#include <QDebug>

QPlatformInputContext *PlatformInputContextPlugin::create(const QString &key, const QStringList &paramList)
{
    Q_UNUSED(paramList);

    if (key.compare(key, QStringLiteral("Qt5Input"), Qt::CaseInsensitive) == 0)
    {
        qDebug() << "call virtual keyboard success!";
        // 返回一个InputContext对象
        return new InputContext;
    }
    return NULL;
}
