namespace HotelManagement
{
    public abstract class BaseService
    {
        private sealed class Tariff
        {
            public int Price { get; set; }

            public Tariff(int price)
            {
                Price = price;
            }
        }

        private readonly Tariff _tariff;

        private static int _createdCount;

        public string Name { get; }
        public string Unit { get; }
        public int Price => _tariff.Price;

        protected BaseService(string name, string unit, int price)
        {
            Name = name;
            Unit = unit;

            if (price < 0)
            {
                Console.WriteLine(
                    "Ошибка: цена не может быть отрицательной. " +
                    "Установлена цена 0.");

                price = 0;
            }

            _tariff = new Tariff(price);

            _createdCount++;

            Console.WriteLine($"Создан BaseService: {Name}");
        }

        protected BaseService(BaseService other)
        {
            Name = other.Name;
            Unit = other.Unit;

            _tariff = new Tariff(other.Price);

            _createdCount++;

            Console.WriteLine($"Копирование BaseService: {Name}");
        }

        public bool SetPrice(int price)
        {
            if (price < 0)
            {
                Console.WriteLine(
                    "Ошибка: цена не может быть отрицательной.");

                return false;
            }

            _tariff.Price = price;
            return true;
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

        public BaseService ShallowCopy()
        {
            BaseService copy = (BaseService)MemberwiseClone();

            _createdCount++;

            Console.WriteLine($"Поверхностное копирование: {Name}");

            return copy;
        }

        public static int GetCreatedCount()
        {
            return _createdCount;
        }

        public abstract bool IncludesInPrice(bool isLuxuryRoom);

        public abstract BaseService Clone();

        protected string FormatInfo()
        {
            return $"Услуга: {Name}, единица учёта: {Unit}, " +
                $"цена: {Price} руб.";
        }

        public override string ToString()
        {
            return FormatInfo();
        }

        public override bool Equals(object? obj)
        {
            return obj is BaseService other &&
                GetType() == other.GetType() &&
                Name == other.Name &&
                Unit == other.Unit &&
                Price == other.Price;
        }

        public override int GetHashCode()
        {
            return HashCode.Combine(GetType(), Name, Unit, Price);
        }
    }
}