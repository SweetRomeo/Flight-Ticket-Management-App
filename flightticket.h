#ifndef FLIGHTTICKET_H
#define FLIGHTTICKET_H
#include <QDebug>
#include <vector>
#include <string>

struct Date{
    int day, month, year;

    bool operator<(const Date& other) const {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        return day < other.day;
    }

    bool operator==(const Date& other) const {
        return year == other.year && month == other.month && day == other.day;
    }

    bool operator<=(const Date& other) const {
        return *this < other || *this == other;
    }
};

struct TicketInfo {
    std::string ticketId;
    std::string time;
    Date date;
    enum class ticketType {
        economy,
        business
    };
    int price;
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
    std::vector<TicketInfo> getTicketInfoByDateTime(Date, std::string, Date, std::string);
private:
    std::vector<TicketInfo> tickets;
    static constexpr int TICKET_ID_SIZE = 20;
    bool isAlreadyExists(const std::string ticketId);
    bool isTicketInDateTimeRange(const TicketInfo& ticket, Date dateFrom, const std::string& timeFrom,
                                 Date dateUntil, const std::string& timeUntil);
};

#endif // FLIGHTTICKET_H
