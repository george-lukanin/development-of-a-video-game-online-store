namespace GameStore;

public sealed class Buyer(int id, string name)
{
    private readonly List<Order> _orders = [];

    private readonly List<Payment> _payments = [];

    public int Id { get; } = id;

    public string Name { get; } = name;

    public Cart Cart { get; } = new();

    public Library Library { get; } = new();

    public IReadOnlyList<Order> Orders => _orders;

    public IReadOnlyList<Payment> Payments => _payments;

    public void AddGameToCart(BaseVideoGame game) => Cart.AddGame(game);

    public void RemoveGameFromCart(int gameId) => Cart.RemoveGame(gameId);

    public Order Checkout()
    {
        var order = new Order(Id, Cart.Items);

        _orders.Add(order);

        Cart.Clear();

        return order;
    }

    public Payment Pay(int orderId, bool paymentAccepted)
    {
        var order = GetOrder(orderId);

        if (order.Status == OrderStatus.Cancelled)
            throw new GameStoreException("Отменённый заказ оплачивать нельзя.");

        if (order.Status == OrderStatus.Paid)
        {
            var previous = _payments.LastOrDefault(p => p.OrderId == orderId && p.Status == PaymentStatus.Success);

            if (previous is not null)
                return previous;

            throw new GameStoreException("Заказ уже оплачен.");
        }

        var payment = new Payment(order.Id, order.Total, paymentAccepted ? PaymentStatus.Success : PaymentStatus.Rejected);

        _payments.Add(payment);

        if (paymentAccepted)
        {
            order.MarkPaid();

            foreach (var item in order.Items)
                Library.AddLicense(new DigitalLicense(Id, item.GameId, order.Id));
        }

        return payment;
    }

    public bool CancelOrder(int orderId) => GetOrder(orderId).Cancel();

    public Order GetOrder(int orderId) => _orders.FirstOrDefault(x => x.Id == orderId) ?? throw new GameStoreException("Заказ не найден у этого покупателя.");
}