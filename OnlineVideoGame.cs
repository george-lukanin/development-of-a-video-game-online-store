using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace game_store
{
    public sealed class OnlineVideoGame : BaseVideoGame
    {
        public OnlineVideoGame(String title, String genre, double price) : base(title, genre, price, "Онлайн-видеоигра с сетевым режимом")
        {
            Console.WriteLine($"Создана онлайн-видеоигра: {Title}");
        }

        public OnlineVideoGame() : this("Unknown Online", "Online", 0)
        {
        }

        public override void Describe()
        {
            Console.WriteLine($"Онлайн-игра: {Title}, жанр: {Genre}, цена: {Price:F2}");
        }

        public override String GetPlatform()
        {
            return "Online / Multiplayer";
        }

        public override BaseVideoGame Clone()
        {
            return new OnlineVideoGame(Title, Genre, Price);
        }
    }
}