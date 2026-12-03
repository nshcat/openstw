#pragma once

#include <QDateTime>
#include <QObject>
#include <QUuid>
#include <optional>
#include <type_traits>

#include <core/exception.hxx>

#include "requestcategory.hxx"
#include "requestdenialreason.hxx"
#include "requeststate.hxx"

namespace Openstw::Interlocking
{
    // Base class for requests aimed at the interlocking system.
    class Request : public QObject
    {
        Q_OBJECT

    public:
        // Base class constructor for interlocking requests.
        explicit Request(RequestCategory category, QObject* parent = nullptr);

    public:
        // Unique identifier of this request.
        const QUuid& identifier() const;

        // Category of this request.
        RequestCategory category() const;

        // Current state of this request.
        RequestState state() const;

        // Whether the request is still pending.
        bool isPending() const;

        // Whether the request was denied.
        bool wasDenied() const;

        // If this request was denied, the reason for said denial.
        RequestDenialReason denialReason() const;

        // Whether the request was completed.
        bool wasCompleted() const;

        // Timestamp describing when this request was issued.
        const QDateTime& timestamp() const;

    public:
        // Down-cast request to one of its base classes.
        template <typename T, typename = std::enable_if_t<std::is_base_of_v<Request, T>>>
        T* as();

        // Down-cast request to one of its base classes.
        template <typename T, typename = std::enable_if_t<std::is_base_of_v<Request, T>>>
        const T* as() const;

    public:
        // Mark the request as completed.
        void complete();

        // Mark the request as denied, with given reason.
        void deny(RequestDenialReason reason);

    signals:
        // Emitted whenever the requests state changes.
        void stateChanged(RequestState newState);

        // Emitted if the request is completed.
        void completed();

        // Emitted if the request gets denied.
        void denied(RequestDenialReason reason);

    protected:
        // Unique identifier of this request.
        QUuid m_id{QUuid::createUuid()};

        // General category of this request.
        RequestCategory m_category;

        // Current state of this request.
        RequestState m_state{RequestState::Pending};

        // If this request was denied, the reason for said denial.
        std::optional<RequestDenialReason> m_denialReason{};

        // Timestamp describing when this request was issued.
        QDateTime m_timestamp{QDateTime::currentDateTime()};
    };

    // Down-cast request to one of its base classes.
    template <typename T, typename>
    T* Request::as()
    {
        auto* derived = dynamic_cast<T*>(this);

        if (!derived)
        {
            throw Core::RuntimeError("Unexpected type mismatch in interlocking request");
        }

        return derived;
    }

    // Down-cast request to one of its base classes.
    template <typename T, typename>
    const T* Request::as() const
    {
        auto* derived = dynamic_cast<const T*>(this);

        if (!derived)
        {
            throw Core::RuntimeError("Unexpected type mismatch in interlocking request");
        }

        return derived;
    }
}
