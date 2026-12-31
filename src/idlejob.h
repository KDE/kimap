/*
    SPDX-FileCopyrightText: 2009 Kevin Ottens <ervin@kde.org>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once

#include "kimap_export.h"

#include "imapset.h"
#include "job.h"

#include <KMime/Message>

namespace KIMAP
{
class Session;
struct Response;
class IdleJobPrivate;

/*!
 * \class KIMAP::IdleJob
 * \inmodule KIMAP
 * \inheaderfile KIMAP/IdleJob
 *
 * \brief Idles the connection to the IMAP server.
 *
 * This job can be run while the client has no other use
 * for the connection, and the server will send updates
 * about the selected mailbox.
 *
 * The job reports message removals and flag changes separately
 * from mailbox statistics. EXISTS and RECENT are paired when
 * possible. A missing count is reported as -1.
 *
 * It only makes sense to run this job when the session is
 * in the selected state.
 *
 * This job requires that the server supports the IDLE
 * capability, defined in
 * \l{https://tools.ietf.org/html/rfc2177}{RFC 2177}.
 */
class KIMAP_EXPORT IdleJob : public Job
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(IdleJob)

public:
    /*!
     */
    explicit IdleJob(Session *session);
    /*!
     */
    ~IdleJob() override;

    /*!
     * The last mailbox status that was reported.
     *
     * This is just the session's selected mailbox.
     */
    [[nodiscard]] QString lastMailBox() const;
    /*!
     * The last message count that was reported.
     *
     * The server will send updates about the number of
     * messages in the mailbox when that number changes.
     * This is the last number it reported.
     *
     * Returns the last message count the server reported,
     *          or -1 if it has not reported a message count
     *          since the job started.
     */
    [[nodiscard]] int lastMessageCount() const;
    /*!
     * The last recent message count that was reported.
     *
     * The server will send updates about the number of
     * messages in the mailbox that are tagged with Recent
     * when that number changes. This is the last number it
     * reported.
     *
     * Returns the last recent message count the server reported,
     *          or -1 if it has not reported a recent message count
     *          since the job started.
     */
    [[nodiscard]] int lastRecentCount() const;

public Q_SLOTS:
    /*!
     * Stops the idle job.
     */
    void stop();

Q_SIGNALS:
    /*!
     * Signals that the server has notified that the total and
     * recent message counts have changed.
     *
     * \a job           this object
     *
     * \a mailBox       the selected mailbox
     *
     * \a messageCount  the new total message count reported by the server
     *
     * \a recentCount   the new "recent message" count reported by the server
     */
    void mailBoxStats(KIMAP::IdleJob *job, const QString &mailBox, int messageCount, int recentCount);

    /*!
     * Signals that the server has notified that the some messages flags
     * have changed
     *
     * \a job this object
     *
     * \a uid UID of message that has changed
     *
     * \since 4.12
     */
    void mailBoxMessageFlagsChanged(KIMAP::IdleJob *job, qint64 uid);

    /*!
     * Signals that \a job received an EXPUNGE or VANISHED notification
     * for one or more messages in the selected mailbox.
     *
     * \since 6.10
     */
    void mailBoxMessagesRemoved(KIMAP::IdleJob *job);

protected:
    /*!
     */
    void doStart() override;
    /*!
     */
    void handleResponse(const Response &response) override;
};

}
