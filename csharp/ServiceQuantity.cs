namespace HotelManagement
{
    public struct ServiceQuantity
    {
        public int Quantity { get; private set; }

        public ServiceQuantity(int quantity)
        {
            Quantity = quantity > 0 ? quantity : 1;
        }

        public bool AddQuantity(int quantity)
        {
            if (quantity <= 0 ||
                quantity > int.MaxValue - Quantity)
            {
                return false;
            }

            Quantity += quantity;
            return true;
        }

        public override string ToString()
        {
            return $"Количество: {Quantity}";
        }
    }
}