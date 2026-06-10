#ifndef HOTKEYFILTER_H
#define HOTKEYFILTER_H

#include <QAbstractNativeEventFilter>
#include <QObject>
#include <QWidget>

// Forward-declare so we don't leak X11 macros (None, KeyPress, Bool, ...) into
// every translation unit that includes this header (e.g. mainwindow.cpp).
struct _XDisplay;
typedef struct _XDisplay Display;

class HotKeyFilter : public QObject, public QAbstractNativeEventFilter
{
    Q_OBJECT
public:
    explicit HotKeyFilter(QObject *parent = nullptr);
    ~HotKeyFilter();

    void registerGlobalHotkey(WId windowId);

signals:
    void playPausePressed();

protected:
    bool nativeEventFilter(const QByteArray &eventType, void *message, qint64 *result) override;

private:
    Display       *m_display = nullptr;
    unsigned long  m_root    = 0;   // X Window (XID)
    int            m_keycode = 0;
};

#endif // HOTKEYFILTER_H
