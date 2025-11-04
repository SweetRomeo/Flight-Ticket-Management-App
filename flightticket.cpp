#include "flightticket.h"
#include <random>

FlightTicket::FlightTicket()
{
    qInfo() << "FlightTicket default ctor";
}

std::string FlightTicket::generateRandomTicketId()
{
    std::string ticketId;
    std::string letters = "0123456789ABCDEFGHIJKLMNPRTSVWXYZ";
    std::random_device rd;
    std::mt19937 generator(rd());
    std::uniform_int_distribution<int> rValue(0, letters.size());
    do
    {
        ticketId.clear();
        for (auto i = 0; i < TICKET_ID_SIZE; ++i)
        {
            ticketId += letters[i];
        }
    } while(!isAlreadyExists(ticketId));

    return ticketId;
}

void FlightTicket::removeFlightTicket(const std::string ticketId)
{
    for (auto iter = tickets.begin(); iter != tickets.end(); ++iter)
    {
        if (iter->ticketId == ticketId)
        {
            tickets.erase(iter);
            return;
        }
    }
    throw std::invalid_argument{"This ticket doesn't exist"};
}

void FlightTicket::addFlightTicket(const TicketInfo &ticket)
{
    if (isAlreadyExists(ticket.ticketId))
    {
        throw std::invalid_argument("This ticket is already exist");
    }
    tickets.emplace_back(ticket);
}

std::vector<TicketInfo> FlightTicket::getTicketInfo()const
{
    return tickets;
}

TicketInfo FlightTicket::getTicketInfoById(const std::string ticketId)
{
    for (const auto ticket : tickets)
    {
        if (ticket.ticketId == ticketId)
        {
            return ticket;
        }
    }
    throw std::invalid_argument("There is no ticket with such id");
}

std::vector<TicketInfo> FlightTicket::getTicketInfoByDateTime(Date dateFrom, std::string timeFrom, Date dateUntil, std::string timeUntil)
{
    std::vector<TicketInfo> filteredTickets;

    if (dateUntil < dateFrom)
    {
        throw std::invalid_argument("End date cannot be greater than before date");
    }

    if (dateFrom == dateUntil && timeUntil < timeFrom)
    {
        throw std::invalid_argument("End time cannot be before start time on the same date");
    }

    for (const auto& ticket : tickets)
    {
        if (isTicketInDateTimeRange(ticket, dateFrom, timeFrom, dateUntil, timeUntil))
        {
            filteredTickets.emplace_back(ticket);
        }
    }
    return filteredTickets;
}

bool FlightTicket::isAlreadyExists(const std::string ticketId)
{
    for (const auto ticket : tickets)
    {
        if (ticket.ticketId == ticketId)
        {
            return true;
        }
    }
    return false;
}

bool FlightTicket::isTicketInDateTimeRange(const TicketInfo &ticket, Date dateFrom, const std::string &timeFrom, Date dateUntil, const std::string &timeUntil)
{
    // Case 1: Ticket date is after start date and before end date
    if (dateFrom < ticket.date && ticket.date < dateUntil) {
        return true;
    }

    // Case 2: Ticket date equals start date - check time
    if (ticket.date == dateFrom) {
        // Start date'te zaman kontrolü: ticket time >= start time olmalı
        if (ticket.time >= timeFrom) {
            return true;
        }
    }

    // Case 3: Ticket date equals end date - check time
    if (ticket.date == dateUntil) {
        // End date'te zaman kontrolü: ticket time <= end time olmalı
        if (ticket.time <= timeUntil) {
            return true;
        }
    }

    return false;
}
