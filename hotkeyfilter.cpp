#include "hotkeyfilter.h"

#include <QGuiApplication>
#include <QtGui/qguiapplication_platform.h>   // QNativeInterface::QX11Application

#include <xcb/xcb.h>                            // xcb_generic_event_t, XCB_KEY_PRESS
#include <X11/Xlib.h>                           // XGrabKey, XKeysymToKeycode, ...
#include <X11/keysym.h>                         // XK_P

// Combinations of the lock modifiers so the hotkey fires regardless of
// CapsLock (LockMask) / NumLock (Mod2Mask) state.
static const unsigned int kLockMasks[] = { 0, LockMask, Mod2Mask, LockMask | Mod2Mask };
static const unsigned int kWantedMods  = ControlMask | Mod1Mask;   // Ctrl + Alt

HotKeyFilter::HotKeyFilter(QObject *parent)
    : QObject(parent)
{
    // Use Qt's OWN X connection. Grabbing on a separate XOpenDisplay() connection
    // would deliver events somewhere Qt never reads, so the filter never fires.
    if (auto *x11 = qApp->nativeInterface<QNativeInterface::QX11Application>())
        m_display = x11->display();
}

HotKeyFilter::~HotKeyFilter()
{
    if (m_display && m_root && m_keycode) {
        for (unsigned int lock : kLockMasks)
            XUngrabKey(m_display, m_keycode, kWantedMods | lock, m_root);
        XFlush(m_display);
    }
}

#include <QDebug>

static bool g_grabFailed = false;
static int grabErrorHandler(Display *, XErrorEvent *e)
{
    if (e->error_code == BadAccess)
        g_grabFailed = true;
    return 0;
}

void HotKeyFilter::registerGlobalHotkey(WId /*windowId*/)
{
    if (!m_display) {
        qWarning() << "HotKeyFilter: no X display (Wayland? not xcb?)";
        return;
    }

    m_root    = DefaultRootWindow(m_display);
    m_keycode = XKeysymToKeycode(m_display, XK_P);
    qDebug() << "HotKeyFilter: keycode for P =" << m_keycode;

    g_grabFailed = false;
    XErrorHandler old = XSetErrorHandler(grabErrorHandler);

    for (unsigned int lock : kLockMasks)
        XGrabKey(m_display, m_keycode, kWantedMods | lock, m_root,
                 True, GrabModeAsync, GrabModeAsync);

    XSync(m_display, False);          // flush so errors arrive now
    XSetErrorHandler(old);

    if (g_grabFailed)
        qWarning() << "HotKeyFilter: Ctrl+Alt+P is already grabbed by another app";
    else
        qDebug() << "HotKeyFilter: grab installed OK";
}

bool HotKeyFilter::nativeEventFilter(const QByteArray &eventType, void *message, qint64 *result)
{
    Q_UNUSED(result);

    if (eventType != "xcb_generic_event_t")
        return false;

    auto *ev = static_cast<xcb_generic_event_t *>(message);
    if ((ev->response_type & ~0x80) != XCB_KEY_PRESS)
        return false;

    auto *kp = reinterpret_cast<xcb_key_press_event_t *>(ev);

    // Strip the lock modifiers before comparing, then require Ctrl + Alt.
    const unsigned int mods = kp->state & ~(LockMask | Mod2Mask);
    if (kp->detail == m_keycode && (mods & kWantedMods) == kWantedMods) {
        emit playPausePressed();
        return true;   // consume so it doesn't leak to other apps
    }

    return false;
}
