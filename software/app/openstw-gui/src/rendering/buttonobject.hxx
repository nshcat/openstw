#pragma once

#include <QGraphicsObject>

#include <spdr/button.hxx>

#include "buttonlatcher.hxx"
#include "icontextmenuprovider.hxx"
#include "tilefeaturegraphicsobject.hxx"

namespace Rendering
{
    // Base class for graphics objects that represent buttons on SpDr tiles.
    // It latches on mouse click, allowing users to perform multi-button
    // chords with a standard computer mouse.
    class ButtonObject : public QGraphicsObject, public IContextMenuProvider
    {
        Q_OBJECT;

    public:
        // Construct new button object based on given SpDr button, with given descriptive name.
        explicit ButtonObject(Openstw::SpDr::Button* button, QStringView name, TileFeatureGraphicsObject* parent);

    public:
        // Descriptive name for the button.
        QStringView name() const;

        // The SpDr button associated with this button object.
        Openstw::SpDr::Button* button() const;

    public:
        // Finish setting up the button object. This needs to be called from
        // within the `afterSetup` method implementation inside the feature object
        // that created this button object.
        void setup(const QRectF& boundingRect);

    public:
        virtual QRectF boundingRect() const override;
        virtual void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
        virtual bool providesContextMenu() const override;

    protected:
        virtual void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
        virtual void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;
        virtual void contextMenuEvent(QGraphicsSceneContextMenuEvent* event) override;

    protected slots:
        // Emitted by the button latcher when all buttons should be
        // unlatched.
        void onButtonsReleased();

        // Emitted when the state of the button associated with this object
        // changes.
        void onButtonStateChanged(Openstw::SpDr::ButtonState newState);

    protected:
        // The tile feature object this button belongs to.
        TileFeatureGraphicsObject* m_featureObject;

        // The SpDr button this button object is associated with.
        Openstw::SpDr::Button* m_button;

        // Bounding rect for the button graphic.
        QRectF m_boundingRect;

        // Descriptive name for the button. Is shown in the context menu.
        QString m_name;

        // Button latcher object we use to allow the user to input multi
        // chord button inputs with a mouse.
        ButtonLatcher* m_latcher;
    };
}
