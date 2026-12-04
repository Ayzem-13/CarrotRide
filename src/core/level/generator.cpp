module carrotRide.generator;

import std;
import carrotRide.course;
import carrotRide.geometry;
import carrotRide.item;
import carrotRide.live;
import carrotRide.obstacle;
import carrotRide.missile;
import carrotRide.prop;
import carrotRide.sprite;
import carrotRide.theme;
import carrotRide.zapper;
import carrotRide.player;

namespace carrotRide
{
    namespace
    {
        constexpr float barThickness{32.0f};
        constexpr float wallMargin{10.0f};
        constexpr float minY{world::wallThickness + wallMargin};
        constexpr float maxY{world::height - world::wallThickness - wallMargin};
        constexpr float laneSlack{35.0f};
        constexpr float routeAboveChance{0.5f};
        constexpr float shiftSafetyFactor{1.2f};
        constexpr float minLength{100.0f};
        constexpr Ramp calmPause{.easy = 1.5f, .hard = 2.0f};
        constexpr int minBarsBetweenCalms{5};
        constexpr int maxBarsBetweenCalms{8};
        constexpr float rotatingFromX{Player::startX + world::MetresToPixels(200.0f)};
        constexpr float maxRotatingLength{200.0f};
        constexpr float rotationSpeed{2.0f};
        constexpr float clockwiseChance{0.5f};
        constexpr Ramp propChance{.easy = 0.5f, .hard = 0.9f};
        constexpr float goldenCarrotChance{0.75f};

        Point GetHalfBar(const Point direction, const float length)
        {
            const auto scale = length / 2.0f / std::hypot(direction.x, direction.y);
            return Point{.x = direction.x * scale, .y = direction.y * scale};
        }

        Box MeasureBar(const Point half, const bool rotates)
        {
            const auto start = Point{.x = -half.x, .y = -half.y};
            return rotates
                       ? RotatingZapper{start, half, barThickness, rotationSpeed}.GetBounds()
                       : Zapper{start, half, barThickness}.GetBounds();
        }

        float MissileSeconds(const float gravity)
        {
            const auto flightSeconds = (Missile::warningAhead + Missile::width / 2.0f)
                                       / (Missile::speed + Player::runSpeed);
            const auto returnSeconds = TimeToShift(Missile::height + Player::height, gravity) * shiftSafetyFactor;
            return Missile::warningTime + Missile::lockTime + flightSeconds + returnSeconds;
        }
    }

    std::vector<std::unique_ptr<Obstacle>> Generator::Next()
    {
        const auto difficulty = std::min((endX - Player::startX) / difficultyDistance, 1.0f);
        if (livePending)
        {
            livePending = false;
            barsBeforeCalm = 0;
            auto stage = MakeLiveStage(endX, random, difficulty);
            endX = stage.endX;
            goldenCarrotX = endX + goldenCarrotAfterLive;
            return std::move(stage.items);
        }
        auto obstacles = std::vector<std::unique_ptr<Obstacle>>{};
        auto pause = NextPause(difficulty);
        if (pause.calm && ChooseMissile(difficulty))
        {
            const auto count = static_cast<int>(std::round(missileCount.At(difficulty)));
            const auto spacing = missileInterval * RunSpeedAt(endX);
            for (auto index = 0; index < count; ++index)
            {
                obstacles.push_back(std::make_unique<Missile>(endX + static_cast<float>(index) * spacing,
                                                             ThemeOf(course).missile));
            }
            const auto salvoSeconds = MissileSeconds(ThemeOf(course).gravity)
                                      + static_cast<float>(count - 1) * missileInterval;
            pause.seconds = std::max(pause.seconds, salvoSeconds);
        }
        if (pause.calm && ChooseGoldenCarrot())
        {
            const auto center = Point{.x = endX + Player::width / 2.0f + pause.seconds / 2.0f * RunSpeedAt(endX),
                                      .y = routeY + Player::height / 2.0f};
            obstacles.push_back(std::make_unique<Item>(Item::goldenCarrot, center));
        }
        const auto choice = ChooseBar(pause.calm, difficulty);
        previousBarRotated = choice.rotates;
        const auto previousIndex = directionIndex;
        directionIndex = PickDirection(previousIndex, previousIndex);
        const auto length = std::uniform_real_distribution{minLength, choice.maxLength}(random);
        const auto half = GetHalfBar(directions[directionIndex], length);
        const auto shape = MeasureBar(half, choice.rotates);
        const auto fromY = routeY;
        const auto area = PlaceBarAndShiftRoute(shape, choice.aimed, pause.seconds);

        if (!pause.calm)
        {
            const auto passage = Box{.x = endX, .y = std::min(fromY, routeY) - laneSlack, .width = area.x - endX,
                                     .height = std::abs(routeY - fromY) + Player::height + 2.0f * laneSlack};
            const auto frameDirection = directions[PickDirection(previousIndex, directionIndex)];
            if (auto frame = MakeFrame(frameDirection, passage, difficulty); frame != nullptr)
            {
                obstacles.push_back(std::move(frame));
            }
            if (auto prop = MakeProp(passage, obstacles, difficulty); prop != nullptr)
            {
                obstacles.push_back(std::move(prop));
            }
        }
        obstacles.push_back(MakeBar(half, area, choice.rotates));
        const auto bounds = obstacles.back()->GetBounds();
        endX = bounds.x + bounds.width;
        return obstacles;
    }

    void Generator::StartLive(const float x)
    {
        endX = x;
        livePending = true;
    }

    void Generator::Resume(const float x)
    {
        endX = x;
        livePending = false;
        barsBeforeCalm = 0;
        goldenCarrotX = x + goldenCarrotAfterLive;
    }

    Generator::Generator(const unsigned int seed, const Course course) : random{seed}, course{course}
    {
    }

    Pause Generator::NextPause(const float difficulty)
    {
        if (barsBeforeCalm > 0)
        {
            --barsBeforeCalm;
            return Pause{.seconds = barPause.At(difficulty)};
        }
        barsBeforeCalm = std::uniform_int_distribution{minBarsBetweenCalms, maxBarsBetweenCalms}(random);
        return Pause{.seconds = calmPause.At(difficulty), .calm = true};
    }

    bool Generator::ChooseMissile(const float difficulty)
    {
        return endX >= missileFromX
               && std::bernoulli_distribution{missileChance.At(difficulty)}(random);
    }

    bool Generator::ChooseGoldenCarrot()
    {
        return endX >= goldenCarrotX && std::bernoulli_distribution{goldenCarrotChance}(random);
    }

    BarChoice Generator::ChooseBar(const bool warmUp, const float difficulty)
    {
        if (warmUp)
        {
            return BarChoice{.maxLength = maxLength.easy};
        }
        const auto canRotate = !previousBarRotated && endX > rotatingFromX;
        if (canRotate && std::bernoulli_distribution{rotatingChance.At(difficulty)}(random))
        {
            return BarChoice{.maxLength = maxRotatingLength, .aimed = true, .rotates = true};
        }
        return BarChoice{.maxLength = maxLength.At(difficulty),
                         .aimed = std::bernoulli_distribution{aimChance.At(difficulty)}(random)};
    }

    std::size_t Generator::PickDirection(const std::size_t avoided, const std::size_t alsoAvoided)
    {
        auto allowed = std::array<std::size_t, directions.size()>{};
        auto count = std::size_t{0};
        for (auto index = std::size_t{0}; index < directions.size(); ++index)
        {
            if (index != avoided && index != alsoAvoided)
            {
                allowed[count] = index;
                ++count;
            }
        }
        return allowed[std::uniform_int_distribution<std::size_t>{0, count - 1}(random)];
    }

    Box Generator::PlaceBarAndShiftRoute(const Box& shape, const bool aimed, const float pauseSeconds)
    {
        constexpr auto middleY = (Player::ceilingY + Player::floorY) / 2.0f;
        auto top = routeY > middleY ? minY : maxY - shape.height;
        if (aimed)
        {
            top = std::uniform_real_distribution{std::max(minY, routeY - shape.height),
                                                 std::min(maxY - shape.height, routeY + Player::height)}(random);
        }
        const auto lastTopWithRoomBelow = Player::floorY - laneSlack - shape.height;
        const auto firstTopWithRoomAbove = Player::ceilingY + Player::height + laneSlack;
        if (top > lastTopWithRoomBelow && top < firstTopWithRoomAbove)
        {
            top = top - lastTopWithRoomBelow < firstTopWithRoomAbove - top
                      ? lastTopWithRoomBelow
                      : firstTopWithRoomAbove;
        }
        const auto fromY = routeY;
        const auto above = top - Player::height - laneSlack;
        const auto below = top + shape.height + laneSlack;
        if (routeY > above && routeY < below)
        {
            const auto aboveFits = above >= Player::ceilingY;
            const auto belowFits = below <= Player::floorY;
            routeY = aboveFits ? above : below;
            if (aboveFits && belowFits)
            {
                routeY = std::bernoulli_distribution{routeAboveChance}(random) ? above : below;
            }
        }
        const auto freeTime = TimeToShift(std::abs(routeY - fromY), ThemeOf(course).gravity) * shiftSafetyFactor
                              + pauseSeconds;
        const auto farthestX = endX + freeTime * Player::maxRunSpeed;
        return Box{.x = endX + Player::width + freeTime * RunSpeedAt(farthestX), .y = top,
                   .width = shape.width, .height = shape.height};
    }

    std::unique_ptr<Obstacle> Generator::MakeFrame(const Point frameDirection, const Box& passage,
                                                   const float difficulty)
    {
        const auto length = std::uniform_real_distribution{minLength, maxLength.At(difficulty)}(random);
        const auto half = GetHalfBar(frameDirection, length);
        const auto shape = MeasureBar(half, false);
        const auto roomAbove = passage.y - minY;
        const auto roomBelow = maxY - (passage.y + passage.height);
        const auto spareWidth = passage.width - shape.width - 2.0f * Player::width;
        const auto spareHeight = std::max(roomAbove, roomBelow) - shape.height;
        if (spareWidth < 0.0f || spareHeight < 0.0f)
        {
            return nullptr;
        }
        const auto left = passage.x + Player::width + std::uniform_real_distribution{0.0f, spareWidth}(random);
        const auto top = (roomAbove > roomBelow ? minY : passage.y + passage.height)
                         + std::uniform_real_distribution{0.0f, spareHeight}(random);
        return MakeBar(half, Box{.x = left, .y = top, .width = shape.width, .height = shape.height}, false);
    }

    std::unique_ptr<Obstacle> Generator::MakeBar(const Point half, const Box& area, const bool rotates)
    {
        const auto middle = Point{.x = area.x + area.width / 2.0f, .y = area.y + area.height / 2.0f};
        const auto start = Point{.x = middle.x - half.x, .y = middle.y - half.y};
        const auto end = Point{.x = middle.x + half.x, .y = middle.y + half.y};
        const auto& theme = ThemeOf(course);
        if (rotates)
        {
            const auto clockwise = std::bernoulli_distribution{clockwiseChance}(random);
            const auto speed = clockwise ? rotationSpeed : -rotationSpeed;
            return std::make_unique<RotatingZapper>(start, end, barThickness, speed, theme.barrierPost,
                                                    theme.barrierBeam);
        }
        return std::make_unique<Zapper>(start, end, barThickness, theme.barrierPost, theme.barrierBeam);
    }

    std::unique_ptr<Obstacle> Generator::MakeProp(const Box& passage,
                                                  const std::vector<std::unique_ptr<Obstacle>>& placed,
                                                  const float difficulty)
    {
        const auto& theme = ThemeOf(course);
        if (endX < theme.sceneryChanges.front() || !std::bernoulli_distribution{propChance.At(difficulty)}(random))
        {
            return nullptr;
        }
        const auto& kind = theme.props[std::uniform_int_distribution<std::size_t>{0, theme.props.size() - 1}(random)];
        const auto spareWidth = passage.width - kind.size.x * Sprite::scale - 2.0f * Player::width;
        if (spareWidth < 0.0f)
        {
            return nullptr;
        }
        const auto left = passage.x + Player::width + std::uniform_real_distribution{0.0f, spareWidth}(random);
        auto prop = std::make_unique<Prop>(kind, left);
        const auto bounds = prop->GetBounds();
        const auto clearOfPassage = bounds.y + bounds.height <= passage.y || bounds.y >= passage.y + passage.height;
        const auto clearOfOthers = std::ranges::none_of(placed, [&](const auto& obstacle)
        {
            return obstacle->GetBounds().Overlaps(bounds);
        });
        if (!clearOfPassage || !clearOfOthers)
        {
            return nullptr;
        }
        return prop;
    }
}
