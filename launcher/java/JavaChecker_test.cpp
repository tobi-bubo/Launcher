#include <QTest>

#include "java/JavaChecker.h"

class JavaCheckerTest : public QObject
{
    Q_OBJECT
private
slots:
    void test_64BitArchitecture_data()
    {
        QTest::addColumn<QString>("architecture");
        QTest::addColumn<bool>("is64Bit");

        QTest::newRow("x86_64") << "x86_64" << true;
        QTest::newRow("amd64") << "amd64" << true;
        QTest::newRow("aarch64") << "aarch64" << true;
        QTest::newRow("arm64") << "arm64" << true;
        QTest::newRow("x86") << "x86" << false;
        QTest::newRow("i386") << "i386" << false;
    }

    void test_64BitArchitecture()
    {
        QFETCH(QString, architecture);
        QFETCH(bool, is64Bit);
        QCOMPARE(JavaChecker::is64BitArchitecture(architecture), is64Bit);
    }
};

QTEST_GUILESS_MAIN(JavaCheckerTest)

#include "JavaChecker_test.moc"
