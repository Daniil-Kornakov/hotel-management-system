namespace HotelManagement
{
    public class Service
    {
        public string Name { get; }
        public string Unit { get; }
        public int Price { get; }
        public ServiceType Type { get; }

        public Service(
            string name,
            string unit,
            int price,
            ServiceType type = ServiceType.Other)
        {
            Name = name;
            Unit = unit;
            Type = type;

            if (price < 0)
            {
                Console.WriteLine(
                    "Ошибка: цена не может быть отрицательной. " +
                    "Установлена цена 0.");

                price = 0;
            }

            Price = price;

            Console.WriteLine($"Создана услуга: {Name}");
        }

        public int CalculateCost(int quantity)
        {
            if (quantity <= 0)
            {
                Console.WriteLine(
                    "Ошибка: количество должно быть положительным.");

                return -1;
            }

            if (Price > int.MaxValue / quantity)
            {
                Console.WriteLine(
                    "Ошибка: слишком большая стоимость.");

                return -1;
            }

            return Price * quantity;
        }

        public ServiceOrder? CreateOrder(int quantity)
        {
            if (CalculateCost(quantity) < 0)
            {
                return null;
            }

            return new ServiceOrder(this, quantity);
        }

        public override string ToString()
        {
            return $"Услуга: {Name}, единица учёта: {Unit}, " +
                $"цена: {Price} руб.";
        }
    }
}