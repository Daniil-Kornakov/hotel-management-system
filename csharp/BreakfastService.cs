namespace HotelManagement
{
    public sealed class BreakfastService : BaseService
    {
        public BreakfastService()
            : this(0)
        {
        }

        public BreakfastService(int price)
            : base("Завтрак", "порция", price)
        {
            Console.WriteLine("Создан BreakfastService");
        }

        public BreakfastService(BreakfastService other)
            : base(other)
        {
            Console.WriteLine("Копирование BreakfastService");
        }

        public override bool IncludesInPrice(bool isLuxuryRoom)
        {
            return isLuxuryRoom;
        }

        public override BaseService Clone()
        {
            return new BreakfastService(this);
        }

        public override string ToString()
        {
            return FormatInfo() +
                ", для люкса включён в стоимость проживания.";
        }
    }
}