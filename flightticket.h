#ifndef FLIGHTTICKET_H
#define FLIGHTTICKET_H
#include <QDebug>
#include <vector>
#include <string>

struct Date{
    int day, month, year;
};

struct TicketInfo {
    std::string ticketId;
    std::string time;
    Date date;
    enum class ticketType {
        economy,
        business
    };
};

class FlightTicket
{
public:
    FlightTicket();
    std::string generateRandomTicketId();
    void removeFlightTicket(const std::string ticketId);
    void addFlightTicket(const TicketInfo& ticket);
    std::vector<TicketInfo> getTicketInfo()const;
    TicketInfo getTicketInfoById(const std::string ticketId);
private:
    std::vector<TicketInfo> tickets;
    static constexpr int TICKET_ID_SIZE = 20;
    bool isAlreadyExists(const std::string ticketId);
};

#endif // FLIGHTTICKET_H
