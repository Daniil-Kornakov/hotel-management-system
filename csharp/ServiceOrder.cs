namespace HotelManagement
{
    public class ServiceOrder
    {
        private readonly BaseService _service;

        public int Quantity { get; private set; }
        public int UnitPrice { get; }

        public ServiceOrder(BaseService service, int quantity)
        {
            ArgumentNullException.ThrowIfNull(service);

            _service = service;
            Quantity = 1;
            UnitPrice = service.Price;

            if (service.CalculateCost(quantity) >= 0)
            {
                Quantity = quantity;
            }
            else
            {
                Console.WriteLine(
                    "В заказе установлено количество 1.");
            }

            Console.WriteLine(
                $"Создан заказ услуги: {_service.Name}");
        }

        public bool AddQuantity(int quantity)
        {
            if (quantity <= 0)
            {
                Console.WriteLine(
                    "Ошибка: добавляемое количество должно быть положительным.");

                return false;
            }

            if (quantity > int.MaxValue - Quantity)
            {
                Console.WriteLine(
                    "Ошибка: слишком большое количество.");

                return false;
            }

            int newQuantity = Quantity + quantity;

            if (UnitPrice > int.MaxValue / newQuantity)
            {
                Console.WriteLine(
                    "Ошибка: слишком большая стоимость.");

                return false;
            }

            Quantity = newQuantity;
            return true;
        }

        public int CalculateCost()
        {
            return UnitPrice * Quantity;
        }

        public override string ToString()
        {
            return $"Заказ: {_service.Name}, количество: {Quantity}, " +
                $"единица учёта: {_service.Unit}, " +
                $"цена единицы: {UnitPrice} руб., " +
                $"стоимость: {CalculateCost()} руб.";
        }
    }
}