#ifndef LOGO_INIT_H
#define LOGO_INIT_H

#include <QObject>
#include <QPixmap>

class Logo_init : public QObject {
    Q_OBJECT

public:
    static Logo_init* createInstance(QObject* parent = nullptr);
    static Logo_init* getInstance() { return instance; }

   static QPixmap logo32();
   static QPixmap logo64();
   static QPixmap logo128();
  static  QPixmap logo256();
   static QPixmap logo512();

    void load();

private:
    explicit Logo_init(QObject* parent = nullptr);
    QPixmap getMainPixmap();

    QPixmap m_logo32;
    QPixmap m_logo64;
    QPixmap m_logo128;
    QPixmap m_logo256;
    QPixmap m_logo512;

    static Logo_init* instance;
};

#endif // LOGO_INIT_H
