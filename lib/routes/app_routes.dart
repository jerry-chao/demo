import 'package:get/get.dart';
import '../views/home_page.dart';
import '../views/car_list_page.dart';
import '../views/car_details_page.dart';
import '../views/car_control_page.dart';
import '../views/add_car_page.dart';
import '../views/edit_car_page.dart';
import '../views/settings_page.dart';
import '../views/about_page.dart';
import '../controllers/car_controller.dart';
import '../utils/constants.dart';

class AppRoutes {
  static const String home = '/';
  static const String carList = '/cars';
  static const String carDetails = '/car-details';
  static const String carControl = '/car-control';
  static const String addCar = '/add-car';
  static const String editCar = '/edit-car';
  static const String settings = '/settings';
  static const String about = '/about';

  static final routes = [
    GetPage(
      name: home,
      page: () => const HomePage(),
      binding: HomeBinding(),
      transition: Transition.fadeIn,
      transitionDuration: const Duration(milliseconds: 300),
    ),
    GetPage(
      name: carList,
      page: () => const CarListPage(),
      binding: CarListBinding(),
      transition: Transition.rightToLeft,
      transitionDuration: const Duration(milliseconds: 300),
    ),
    GetPage(
      name: carDetails,
      page: () => const CarDetailsPage(),
      transition: Transition.rightToLeft,
      transitionDuration: const Duration(milliseconds: 300),
    ),
    GetPage(
      name: carControl,
      page: () => const CarControlPage(),
      transition: Transition.rightToLeft,
      transitionDuration: const Duration(milliseconds: 300),
    ),
    GetPage(
      name: addCar,
      page: () => const AddCarPage(),
      binding: AddCarBinding(),
      transition: Transition.downToUp,
      transitionDuration: const Duration(milliseconds: 400),
    ),
    GetPage(
      name: editCar,
      page: () => const EditCarPage(),
      binding: EditCarBinding(),
      transition: Transition.rightToLeft,
      transitionDuration: const Duration(milliseconds: 300),
    ),
    GetPage(
      name: settings,
      page: () => const SettingsPage(),
      binding: SettingsBinding(),
      transition: Transition.rightToLeft,
      transitionDuration: const Duration(milliseconds: 300),
    ),
    GetPage(
      name: about,
      page: () => const AboutPage(),
      transition: Transition.rightToLeft,
      transitionDuration: const Duration(milliseconds: 300),
    ),
  ];
}

// Bindings for dependency injection
class HomeBinding extends Bindings {
  @override
  void dependencies() {
    Get.lazyPut<CarController>(() => CarController());
  }
}

class CarListBinding extends Bindings {
  @override
  void dependencies() {
    Get.lazyPut<CarController>(() => CarController());
  }
}

class AddCarBinding extends Bindings {
  @override
  void dependencies() {
    Get.lazyPut<CarController>(() => CarController());
  }
}

class EditCarBinding extends Bindings {
  @override
  void dependencies() {
    Get.lazyPut<CarController>(() => CarController());
  }
}

class SettingsBinding extends Bindings {
  @override
  void dependencies() {
    // Add settings controller when created
    // Get.lazyPut<SettingsController>(() => SettingsController());
  }
}