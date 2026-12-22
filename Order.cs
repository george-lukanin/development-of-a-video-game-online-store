namespace GameStore;

public enum OrderStatus
{
    PendingPayment,
    Paid,
    Cancelled
}

public sealed class Order
{
    private static int _nextId = 1;

    public Order(int buyerId, IEnumerable<BaseVideoGame> games)
    {
        Id = _nextId++;
        BuyerId = buyerId;
        Items = games.Select(g => new OrderItem(g, g.GetEffectivePrice())).ToList();

        if (Items.Count == 0)
            throw new GameStoreException("Нельзя оформить пустую корзину.");

        Total = Items.Sum(x => x.Price);
        Status = OrderStatus.PendingPayment;
    }

    public int Id { get; }

    public int BuyerId { get; }

    public IReadOnlyList<OrderItem> Items { get; }

    public decimal Total { get; }

    public OrderStatus Status { get; private set; }

    public void MarkPaid()
    {
        if (Status != OrderStatus.PendingPayment)
            throw new GameStoreException("Оплатить можно только ожидающий заказ.");

        Status = OrderStatus.Paid;
    }

    public bool Cancel()
    {
        if (Status == OrderStatus.Cancelled)
            return false;

        if (Status == OrderStatus.Paid)
            throw new GameStoreException("Оплаченный заказ нельзя отменить этим способом.");

        Status = OrderStatus.Cancelled;

        return true;
    }

    public override string ToString() => $"Заказ #{Id}: {Status}, сумма {Total}, позиций: {Items.Count}";
}