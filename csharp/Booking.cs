using System.Text;

namespace HotelManagement
{
    public class Booking
    {
        public enum BookingStatus
        {
            Confirmed,
            Staying,
            Completed,
            Cancelled
        }

        private readonly List<ServiceOrder> _orders;

        public int Id { get; }
        public bool IsLuxuryRoom { get; }
        public BookingStatus Status { get; private set; }

        public Booking(int id, bool isLuxuryRoom)
        {
            Id = id;
            IsLuxuryRoom = isLuxuryRoom;
            Status = BookingStatus.Confirmed;

            _orders = new List<ServiceOrder>();

            Console.WriteLine($"Создано бронирование N {Id}");
        }

        public bool StartStay()
        {
            if (Status != BookingStatus.Confirmed)
            {
                Console.WriteLine(
                    "Ошибка: начать проживание можно только " +
                    "по подтверждённому бронированию.");

                return false;
            }

            Status = BookingStatus.Staying;

            Console.WriteLine(
                $"Начато проживание по бронированию N {Id}");

            return true;
        }

        public bool FinishStay()
        {
            if (Status != BookingStatus.Staying)
            {
                Console.WriteLine(
                    "Ошибка: завершить можно только начатое проживание.");

                return false;
            }

            Status = BookingStatus.Completed;

            Console.WriteLine(
                $"Завершено проживание по бронированию N {Id}");

            return true;
        }

        public bool Cancel()
        {
            if (Status != BookingStatus.Confirmed)
            {
                Console.WriteLine(
                    "Ошибка: отменить можно только " +
                    "подтверждённое бронирование.");

                return false;
            }

            Status = BookingStatus.Cancelled;

            Console.WriteLine($"Отменено бронирование N {Id}");

            return true;
        }

        public int CalculateServicesCost()
        {
            int total = 0;

            foreach (ServiceOrder order in _orders)
            {
                total += order.CalculateCost();
            }

            return total;
        }

        public bool AddService(Service service, int quantity)
        {
            ArgumentNullException.ThrowIfNull(service);

            if (Status != BookingStatus.Staying)
            {
                Console.WriteLine(
                    "Ошибка: услуги можно добавлять только во время проживания.");

                return false;
            }

            int cost = service.CalculateCost(quantity);

            if (cost < 0)
            {
                return false;
            }

            if (IsLuxuryRoom && service.Type == ServiceType.Breakfast)
            {
                Console.WriteLine(
                    "Завтрак уже включён в стоимость люкса. " +
                    "Платный заказ не оформлен.");

                return false;
            }

            int total = CalculateServicesCost();

            if (cost > int.MaxValue - total)
            {
                Console.WriteLine(
                    "Ошибка: слишком большая общая стоимость услуг.");

                return false;
            }

            ServiceOrder? order = service.CreateOrder(quantity);

            if (order is null)
            {
                return false;
            }

            _orders.Add(order);

            Console.WriteLine(
                $"Услуга добавлена к бронированию N {Id}");

            return true;
        }

        public override string ToString()
        {
            string statusText = Status switch
            {
                BookingStatus.Confirmed => "подтверждено",
                BookingStatus.Staying => "проживание",
                BookingStatus.Completed => "завершено",
                BookingStatus.Cancelled => "отменено",
                _ => "неизвестно"
            };

            StringBuilder text = new StringBuilder();

            text.AppendLine($"Бронирование N {Id}");
            text.AppendLine(
                $"Категория номера: {(IsLuxuryRoom ? "люкс" : "стандарт")}");
            text.AppendLine($"Состояние: {statusText}");

            if (_orders.Count == 0)
            {
                text.AppendLine("Заказанных услуг нет.");
            }
            else
            {
                foreach (ServiceOrder order in _orders)
                {
                    text.AppendLine(order.ToString());
                }
            }

            text.Append(
                $"Общая стоимость услуг: {CalculateServicesCost()} руб.");

            return text.ToString();
        }

    }
}