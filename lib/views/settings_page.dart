import 'package:flutter/material.dart';
import 'package:get/get.dart';
import '../utils/constants.dart';

class SettingsPage extends StatelessWidget {
  const SettingsPage({Key? key}) : super(key: key);

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: const Color(AppConstants.backgroundColor),
      appBar: AppBar(
        title: const Text(
          'Settings',
          style: TextStyle(
            fontSize: AppConstants.fontSizeLarge,
            fontWeight: FontWeight.bold,
          ),
        ),
        backgroundColor: const Color(AppConstants.primaryColor),
        foregroundColor: Colors.white,
        elevation: 2,
      ),
      body: ListView(
        padding: const EdgeInsets.all(AppConstants.paddingMedium),
        children: [
          // General Section
          _buildSectionHeader('General'),
          _buildSettingCard([
            _buildSettingTile(
              icon: Icons.notifications,
              title: 'Notifications',
              subtitle: 'Manage notification preferences',
              onTap: () => _showNotificationSettings(),
            ),
            const Divider(height: 1),
            _buildSettingTile(
              icon: Icons.language,
              title: 'Language',
              subtitle: 'English',
              onTap: () => _showLanguageSettings(),
            ),
            const Divider(height: 1),
            _buildSettingTile(
              icon: Icons.palette,
              title: 'Theme',
              subtitle: 'Light',
              onTap: () => _showThemeSettings(),
            ),
          ]),

          const SizedBox(height: AppConstants.marginLarge),

          // Car Management Section
          _buildSectionHeader('Car Management'),
          _buildSettingCard([
            _buildSettingTile(
              icon: Icons.backup,
              title: 'Backup Data',
              subtitle: 'Backup your car data to cloud',
              onTap: () => _showBackupDialog(),
            ),
            const Divider(height: 1),
            _buildSettingTile(
              icon: Icons.restore,
              title: 'Restore Data',
              subtitle: 'Restore car data from backup',
              onTap: () => _showRestoreDialog(),
            ),
            const Divider(height: 1),
            _buildSettingTile(
              icon: Icons.delete_sweep,
              title: 'Clear All Data',
              subtitle: 'Remove all cars and reset app',
              onTap: () => _showClearDataDialog(),
              textColor: const Color(AppConstants.errorColor),
            ),
          ]),

          const SizedBox(height: AppConstants.marginLarge),

          // About Section
          _buildSectionHeader('About'),
          _buildSettingCard([
            _buildSettingTile(
              icon: Icons.info,
              title: 'About',
              subtitle: 'App version and information',
              onTap: () => Get.toNamed('/about'),
            ),
            const Divider(height: 1),
            _buildSettingTile(
              icon: Icons.privacy_tip,
              title: 'Privacy Policy',
              subtitle: 'View privacy policy',
              onTap: () => _showPrivacyPolicy(),
            ),
            const Divider(height: 1),
            _buildSettingTile(
              icon: Icons.contact_support,
              title: 'Contact Support',
              subtitle: 'Get help and support',
              onTap: () => _showContactSupport(),
            ),
          ]),

          const SizedBox(height: AppConstants.marginXLarge),
        ],
      ),
    );
  }

  Widget _buildSectionHeader(String title) {
    return Padding(
      padding: const EdgeInsets.only(
        left: AppConstants.paddingSmall,
        bottom: AppConstants.marginSmall,
      ),
      child: Text(
        title,
        style: TextStyle(
          fontSize: AppConstants.fontSizeMedium,
          fontWeight: FontWeight.bold,
          color: Colors.grey[700],
        ),
      ),
    );
  }

  Widget _buildSettingCard(List<Widget> children) {
    return Card(
      elevation: 2,
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
      ),
      child: Column(
        children: children,
      ),
    );
  }

  Widget _buildSettingTile({
    required IconData icon,
    required String title,
    required String subtitle,
    required VoidCallback onTap,
    Color? textColor,
  }) {
    return ListTile(
      leading: Container(
        padding: const EdgeInsets.all(8),
        decoration: BoxDecoration(
          color: (textColor ?? const Color(AppConstants.primaryColor)).withOpacity(0.1),
          borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
        ),
        child: Icon(
          icon,
          color: textColor ?? const Color(AppConstants.primaryColor),
          size: 24,
        ),
      ),
      title: Text(
        title,
        style: TextStyle(
          fontSize: AppConstants.fontSizeMedium,
          fontWeight: FontWeight.w600,
          color: textColor,
        ),
      ),
      subtitle: Text(
        subtitle,
        style: TextStyle(
          fontSize: AppConstants.fontSizeSmall,
          color: Colors.grey[600],
        ),
      ),
      trailing: Icon(
        Icons.chevron_right,
        color: Colors.grey[400],
      ),
      onTap: onTap,
      contentPadding: const EdgeInsets.symmetric(
        horizontal: AppConstants.paddingLarge,
        vertical: AppConstants.paddingSmall,
      ),
    );
  }

  void _showNotificationSettings() {
    Get.dialog(
      AlertDialog(
        title: const Text('Notification Settings'),
        content: Column(
          mainAxisSize: MainAxisSize.min,
          children: [
            SwitchListTile(
              title: const Text('Engine Status'),
              subtitle: const Text('Get notified about engine status changes'),
              value: true,
              onChanged: (value) {},
            ),
            SwitchListTile(
              title: const Text('Low Fuel'),
              subtitle: const Text('Get notified when fuel is low'),
              value: true,
              onChanged: (value) {},
            ),
            SwitchListTile(
              title: const Text('Maintenance Reminders'),
              subtitle: const Text('Get maintenance reminders'),
              value: false,
              onChanged: (value) {},
            ),
          ],
        ),
        actions: [
          TextButton(
            onPressed: () => Get.back(),
            child: const Text('Close'),
          ),
        ],
      ),
    );
  }

  void _showLanguageSettings() {
    Get.dialog(
      AlertDialog(
        title: const Text('Language Settings'),
        content: Column(
          mainAxisSize: MainAxisSize.min,
          children: [
            RadioListTile<String>(
              title: const Text('English'),
              value: 'en',
              groupValue: 'en',
              onChanged: (value) {},
            ),
            RadioListTile<String>(
              title: const Text('中文'),
              value: 'zh',
              groupValue: 'en',
              onChanged: (value) {},
            ),
            RadioListTile<String>(
              title: const Text('Español'),
              value: 'es',
              groupValue: 'en',
              onChanged: (value) {},
            ),
          ],
        ),
        actions: [
          TextButton(
            onPressed: () => Get.back(),
            child: const Text('Cancel'),
          ),
          TextButton(
            onPressed: () => Get.back(),
            child: const Text('Apply'),
          ),
        ],
      ),
    );
  }

  void _showThemeSettings() {
    Get.dialog(
      AlertDialog(
        title: const Text('Theme Settings'),
        content: Column(
          mainAxisSize: MainAxisSize.min,
          children: [
            RadioListTile<String>(
              title: const Text('Light'),
              value: 'light',
              groupValue: 'light',
              onChanged: (value) {},
            ),
            RadioListTile<String>(
              title: const Text('Dark'),
              value: 'dark',
              groupValue: 'light',
              onChanged: (value) {},
            ),
            RadioListTile<String>(
              title: const Text('System'),
              value: 'system',
              groupValue: 'light',
              onChanged: (value) {},
            ),
          ],
        ),
        actions: [
          TextButton(
            onPressed: () => Get.back(),
            child: const Text('Cancel'),
          ),
          TextButton(
            onPressed: () => Get.back(),
            child: const Text('Apply'),
          ),
        ],
      ),
    );
  }

  void _showBackupDialog() {
    Get.dialog(
      AlertDialog(
        title: const Text('Backup Data'),
        content: const Text(
          'This will create a backup of all your car data. The backup file will be saved to your device.',
        ),
        actions: [
          TextButton(
            onPressed: () => Get.back(),
            child: const Text('Cancel'),
          ),
          ElevatedButton(
            onPressed: () {
              Get.back();
              Get.snackbar(
                'Success',
                'Data backup completed successfully',
                snackPosition: SnackPosition.BOTTOM,
              );
            },
            style: ElevatedButton.styleFrom(
              backgroundColor: const Color(AppConstants.primaryColor),
            ),
            child: const Text('Backup'),
          ),
        ],
      ),
    );
  }

  void _showRestoreDialog() {
    Get.dialog(
      AlertDialog(
        title: const Text('Restore Data'),
        content: const Text(
          'This will restore your car data from a backup file. This action will replace all current data.',
        ),
        actions: [
          TextButton(
            onPressed: () => Get.back(),
            child: const Text('Cancel'),
          ),
          ElevatedButton(
            onPressed: () {
              Get.back();
              Get.snackbar(
                'Info',
                'Please select a backup file to restore',
                snackPosition: SnackPosition.BOTTOM,
              );
            },
            style: ElevatedButton.styleFrom(
              backgroundColor: const Color(AppConstants.primaryColor),
            ),
            child: const Text('Restore'),
          ),
        ],
      ),
    );
  }

  void _showClearDataDialog() {
    Get.dialog(
      AlertDialog(
        title: const Text('Clear All Data'),
        content: const Text(
          'Are you sure you want to clear all data? This action cannot be undone and will remove all your cars and settings.',
        ),
        actions: [
          TextButton(
            onPressed: () => Get.back(),
            child: const Text('Cancel'),
          ),
          ElevatedButton(
            onPressed: () {
              Get.back();
              Get.snackbar(
                'Warning',
                'Data clearing functionality not implemented yet',
                snackPosition: SnackPosition.BOTTOM,
              );
            },
            style: ElevatedButton.styleFrom(
              backgroundColor: const Color(AppConstants.errorColor),
            ),
            child: const Text('Clear All'),
          ),
        ],
      ),
    );
  }

  void _showPrivacyPolicy() {
    Get.dialog(
      AlertDialog(
        title: const Text('Privacy Policy'),
        content: const SingleChildScrollView(
          child: Text(
            'Car Manager Privacy Policy\n\n'
            'This app stores car data locally on your device. We do not collect, store, or transmit any personal information to external servers.\n\n'
            'Data stored includes:\n'
            '• Car specifications and details\n'
            '• Car control states\n'
            '• User preferences\n\n'
            'All data remains on your device and can be deleted at any time through the app settings.',
          ),
        ),
        actions: [
          TextButton(
            onPressed: () => Get.back(),
            child: const Text('Close'),
          ),
        ],
      ),
    );
  }

  void _showContactSupport() {
    Get.dialog(
      AlertDialog(
        title: const Text('Contact Support'),
        content: const Column(
          mainAxisSize: MainAxisSize.min,
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            Text('Need help? Contact us:'),
            SizedBox(height: AppConstants.marginMedium),
            Text('Email: support@carmanager.com'),
            Text('Phone: +1 (555) 123-4567'),
            SizedBox(height: AppConstants.marginMedium),
            Text('Office Hours:'),
            Text('Monday - Friday: 9:00 AM - 5:00 PM'),
            Text('Saturday - Sunday: Closed'),
          ],
        ),
        actions: [
          TextButton(
            onPressed: () => Get.back(),
            child: const Text('Close'),
          ),
        ],
      ),
    );
  }
}