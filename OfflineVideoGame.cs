using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace game_store
{
    public class OfflineVideoGame : BaseVideoGame
    {
        public OfflineVideoGame(String title, String genre, double price) : base(title, genre, price, "Обычная видеоигра")
        {
            Console.WriteLine($"Создана видеоигра: {Title}");
        }

        public OfflineVideoGame() : this("Unknown", "Unknown", 0)
        {
        }

        public OfflineVideoGame(OfflineVideoGame other) : base(other)
        {
            Console.WriteLine($"Копирование VideoGame: {Title}");
        }

        public override void Describe()
        {
            base.Describe();

            Console.WriteLine("Тип: обычная видеоигра");
        }

        public override String GetPlatform()
        {
            return "PC / Console";
        }

        public override BaseVideoGame Clone()
        {
            return new OfflineVideoGame(this);
        }
    }
}