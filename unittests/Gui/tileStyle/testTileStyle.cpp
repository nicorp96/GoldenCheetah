#include "Gui/TileStyle.h"

#include <QTest>
#include <limits>

// tile backgrounds of the built-in themes, plus the extremes and the awkward middle
static const QList<QColor> backgrounds = {
    QColor(Qt::black), QColor(39,39,39), QColor(52,52,52), QColor(84,84,84),
    QColor(127,127,127), QColor(0xe7,0xf1,0xfa), QColor(Qt::white)
};

class TestTileStyle: public QObject
{
    Q_OBJECT

private slots:

    void contrastMatchesWcag() {
        QCOMPARE(TileStyle::contrast(Qt::black, Qt::white), 21.0);
        QCOMPARE(TileStyle::contrast(Qt::white, Qt::black), 21.0);
        QCOMPARE(TileStyle::contrast(Qt::red, Qt::red), 1.0);
    }

    void textIsReadableOnEveryBackground() {
        for (const QColor &bg : backgrounds) {
            QVERIFY(TileStyle::contrast(TileStyle::text(bg), bg) >= 4.5);
            QVERIFY(TileStyle::contrast(TileStyle::muted(bg), bg) >= 4.5);
            QVERIFY(TileStyle::contrast(TileStyle::good(bg), bg) >= 4.5);
            QVERIFY(TileStyle::contrast(TileStyle::bad(bg), bg) >= 4.5);
        }
    }

    void titlesAreQuieterThanValues() {
        for (const QColor &bg : { QColor(39,39,39), QColor(Qt::white) })
            QVERIFY(TileStyle::contrast(TileStyle::muted(bg), bg) < TileStyle::contrast(TileStyle::text(bg), bg));
    }

    void legibleKeepsColorsThatAlreadyWork() {
        QCOMPARE(TileStyle::legible(QColor(85,170,255), QColor(39,39,39)), QColor(85,170,255));
    }

    void legibleFixesColorsThatDoNot() {
        // the yellow "detraining" color on a white tile
        QColor fixed = TileStyle::legible(Qt::yellow, Qt::white);
        QVERIFY(fixed != QColor(Qt::yellow));
        QVERIFY(TileStyle::contrast(fixed, Qt::white) >= 4.5);
    }

    void linesAreVisibleButSubtle() {
        for (const QColor &bg : backgrounds) {
            QVERIFY(TileStyle::track(bg) != bg);
            QVERIFY(TileStyle::contrast(TileStyle::track(bg), bg) < 3);
        }
    }

    void percentChange_data() {
        QTest::addColumn<double>("value");
        QTest::addColumn<double>("reference");
        QTest::addColumn<QString>("expected");

        QTest::newRow("up") << 112.0 << 100.0 << "+12%";
        QTest::newRow("down") << 88.0 << 100.0 << QString(QChar(0x2212)) + "12%";
        QTest::newRow("rounds to nothing") << 100.2 << 100.0 << "0%";
        QTest::newRow("negative reference") << -5.0 << -10.0 << "+50%";
        QTest::newRow("no reference") << 10.0 << 0.0 << "";
        QTest::newRow("nan") << std::numeric_limits<double>::quiet_NaN() << 1.0 << "";
        QTest::newRow("infinite") << 1.0 << std::numeric_limits<double>::infinity() << "";
        QTest::newRow("silly") << 5000.0 << 1.0 << ">999%";
    }

    void percentChange() {
        QFETCH(double, value);
        QFETCH(double, reference);
        QFETCH(QString, expected);
        QCOMPARE(TileStyle::percentChange(value, reference), expected);
    }

    void signedNumber() {
        QCOMPARE(TileStyle::signedNumber(6.4), QString("+6"));
        QCOMPARE(TileStyle::signedNumber(-6.4), QString(QChar(0x2212)) + "6");
        QCOMPARE(TileStyle::signedNumber(-0.3), QString("0"));
    }
};

QTEST_MAIN(TestTileStyle)
#include "testTileStyle.moc"
