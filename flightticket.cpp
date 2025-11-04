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

bool FlightTicket::isAlreadyExists(const std::string ticketId)
{
    for (const auto& [id, time] : tickets)
    {
        if (id == ticketId)
        {
            return true;
        }
    }
    return false;
}
