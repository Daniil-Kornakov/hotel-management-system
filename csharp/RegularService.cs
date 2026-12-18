namespace HotelManagement
{
    public class RegularService : BaseService
    {
        public RegularService()
            : this("Дополнительная услуга", "штука", 0)
        {
        }

        public RegularService(string name, string unit, int price)
            : base(name, unit, price)
        {
            Console.WriteLine("Создан RegularService");
        }

        public RegularService(RegularService other)
            : base(other)
        {
            Console.WriteLine("Копирование RegularService");
        }

        public override bool IncludesInPrice(bool isLuxuryRoom)
        {
            return false;
        }

        public override BaseService Clone()
        {
            return new RegularService(this);
        }

        public override string ToString()
        {
            return base.ToString() + " Оплата: отдельно.";
        }
    }
}